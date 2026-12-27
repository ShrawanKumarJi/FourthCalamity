extends CharacterBody3D

## Lightweight Godot 4 vertical-slice player controller mirroring UE 5.5 Tasks 002–006
## (interaction, survival, inventory/crafting, 2m grid building, Calamity Shield, Pulse Pistol).

@export var move_speed: float = 5.0
@export var jump_velocity: float = 5.2
@export var mouse_sensitivity: float = 0.003
@export var interact_cooldown: float = 0.35
@export var weapon_damage: float = 25.0
@export var weapon_cooldown: float = 0.25
@export var mag_size: int = 12

@onready var camera: Camera3D = $Camera3D
@onready var interact_ray: RayCast3D = $Camera3D/InteractRay
@onready var weapon_ray: RayCast3D = $Camera3D/WeaponRay
@onready var survival: SurvivalSystem = $SurvivalSystem
@onready var inventory: InventoryAndCrafting = $InventoryAndCrafting
@onready var building: BuildingSystem = $"../BuildingSystem"
@onready var backend: BackendClient = $"../BackendClient"
@onready var prompt_label: Label = $"../HUD/PromptLabel"
@onready var stats_label: Label = $"../HUD/StatsLabel"

var _gravity: float = ProjectSettings.get_setting("physics/3d/default_gravity")
var _last_interact_time: float = -10.0
var _last_shot_time: float = -10.0
var _ammo: int = 12
var _current_target: Node = null
var _storm_active: bool = false
var _storm_timer: float = 0.0

func _ready() -> void:
	add_to_group("player")
	_ammo = mag_size
	Input.mouse_mode = Input.MOUSE_MODE_CAPTURED
	survival.stats_changed.connect(_on_stats_changed)
	inventory.inventory_changed.connect(_on_inventory_changed)
	backend.api_response.connect(_on_backend_response)
	for enemy in get_tree().get_nodes_in_group("enemies"):
		if enemy.has_signal("killed"):
			enemy.killed.connect(func(item_id: String, qty: int) -> void:
				inventory.add_item(item_id, qty)
			)
	_refresh_hud()

func _unhandled_input(event: InputEvent) -> void:
	if event is InputEventMouseMotion and Input.mouse_mode == Input.MOUSE_MODE_CAPTURED:
		rotate_y(-event.relative.x * mouse_sensitivity)
		camera.rotate_x(-event.relative.y * mouse_sensitivity)
		camera.rotation.x = clampf(camera.rotation.x, -1.1, 1.1)
	elif event.is_action_pressed("ui_cancel"):
		Input.mouse_mode = Input.MOUSE_MODE_VISIBLE if Input.mouse_mode == Input.MOUSE_MODE_CAPTURED else Input.MOUSE_MODE_CAPTURED
	elif event.is_action_pressed("interact"):
		_try_interact()
	elif event.is_action_pressed("build_toggle"):
		building.build_mode = not building.build_mode
		_refresh_hud()
	elif event.is_action_pressed("place_structure") and building.build_mode:
		var target_pos: Vector3 = global_position + (-transform.basis.z * 3.0)
		building.try_place(target_pos, inventory, rotation.y)
		_refresh_hud()
	elif event.is_action_pressed("craft_shield"):
		if building.build_mode:
			building.selected_piece = "shield"
		else:
			inventory.craft("shield")
		_refresh_hud()
	elif event.is_action_pressed("fire"):
		_try_fire()
	elif event.is_action_pressed("reload"):
		_ammo = mag_size
		_refresh_hud()
	elif event is InputEventKey and event.pressed and not event.echo:
		if event.physical_keycode == KEY_1 and inventory.remove_item("ration_pack", 1):
			survival.consume_food(30.0)
		elif event.physical_keycode == KEY_2 and inventory.remove_item("purified_water", 1):
			survival.consume_water(35.0)
		elif event.physical_keycode == KEY_3 and inventory.remove_item("anti_rad", 1):
			survival.reduce_radiation(40.0)
		elif event.physical_keycode == KEY_Z and building.build_mode:
			building.selected_piece = "floor"
		elif event.physical_keycode == KEY_X and building.build_mode:
			building.selected_piece = "wall"
		elif event.physical_keycode == KEY_O:
			_sync_to_backend()
		_refresh_hud()

func _physics_process(delta: float) -> void:
	if not is_on_floor():
		velocity.y -= _gravity * delta
	if Input.is_action_just_pressed("jump") and is_on_floor():
		velocity.y = jump_velocity

	var input_dir := Input.get_vector("move_left", "move_right", "move_forward", "move_back")
	var direction := (transform.basis * Vector3(input_dir.x, 0, input_dir.y)).normalized()
	if direction:
		velocity.x = direction.x * move_speed
		velocity.z = direction.z * move_speed
	else:
		velocity.x = move_toward(velocity.x, 0, move_speed)
		velocity.z = move_toward(velocity.z, 0, move_speed)

	move_and_slide()
	_update_storm_and_shield(delta)
	_update_interaction_target()

func _update_storm_and_shield(delta: float) -> void:
	_storm_timer += delta
	if _storm_timer >= 45.0:
		_storm_timer = 0.0
		_storm_active = not _storm_active
	survival.is_shielded = building.is_point_shielded(global_position)
	survival.radiation_exposure_per_tick = 6.0 if (_storm_active and not survival.is_shielded) else 0.0

func _update_interaction_target() -> void:
	_current_target = null
	if not building.build_mode and interact_ray.is_colliding():
		var collider := interact_ray.get_collider()
		if collider is ResourceNode and collider.can_interact():
			_current_target = collider
			prompt_label.text = collider.get_prompt_text()
			prompt_label.visible = true
			return
	if building.build_mode:
		prompt_label.text = "[BUILD: %s] Press F to place | Z/X/C switch | B exit" % building.selected_piece.to_upper()
		prompt_label.visible = true
		return
	prompt_label.visible = false

func _try_interact() -> void:
	var now := Time.get_ticks_msec() / 1000.0
	if building.build_mode or now - _last_interact_time < interact_cooldown or _current_target == null:
		return
	_last_interact_time = now
	var res: Dictionary = _current_target.interact()
	if res.get("ok", false):
		inventory.add_item(str(res.get("resource_id", "scrap_metal")), int(res.get("amount", 0)))

func _try_fire() -> void:
	var now := Time.get_ticks_msec() / 1000.0
	if building.build_mode or _ammo <= 0 or now - _last_shot_time < weapon_cooldown:
		return
	_last_shot_time = now
	_ammo -= 1
	if weapon_ray.is_colliding():
		var hit := weapon_ray.get_collider()
		if hit is InfectedEnemy:
			hit.apply_damage(weapon_damage)
	_refresh_hud()

func receive_enemy_damage(amount: float) -> void:
	survival.apply_damage(amount)

func _on_stats_changed(_hp: float, _s: float, _hun: float, _hyd: float, _rad: float) -> void:
	_refresh_hud()

func _on_inventory_changed(_items: Dictionary) -> void:
	_refresh_hud()

func _sync_to_backend() -> void:
	if backend.account_id.is_empty():
		backend.dev_login("godot-lowspec-user")
	elif backend.character_id.is_empty():
		backend.create_character("AshlandsNomad", "ashlands")
	else:
		backend.save_character_state(global_position, survival)

func _on_backend_response(endpoint: String, ok: bool, _data: Variant) -> void:
	if ok and endpoint == "/auth/dev-login":
		backend.create_character("AshlandsNomad", "ashlands")
	elif ok and endpoint == "/characters":
		backend.save_character_state(global_position, survival)
	_api_status = "API:OK" if ok else "API:ERR"
	_refresh_hud()

var _api_status: String = "Offline"

func _refresh_hud() -> void:
	var state_tag := "SHIELDED" if survival.is_shielded else ("STORM" if _storm_active else "Calm")
	stats_label.text = "HP %.0f | HUN %.0f | HYD %.0f | RAD %.0f | Scrap %d | Shield %d | Ammo %d/%d | %s | %s" % [
		survival.health,
		survival.hunger,
		survival.hydration,
		survival.radiation,
		inventory.get_count("scrap_metal"),
		inventory.get_count("calamity_shield"),
		_ammo,
		mag_size,
		state_tag,
		_api_status,
	]
