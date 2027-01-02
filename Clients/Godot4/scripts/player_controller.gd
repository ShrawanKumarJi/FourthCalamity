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

const FACTIONS: Array[Dictionary] = [
	{"id": "vanguard",   "name": "The Vanguard",       "perk": "+5 Dmg"},
	{"id": "genesis",    "name": "Genesis Collective", "perk": "-30% RAD"},
	{"id": "outlanders", "name": "The Outlanders",     "perk": "+1 Scrap"},
	{"id": "ascended",   "name": "The Ascended",       "perk": "+25% XP"},
]

const STORY_CHAPTERS: Array[Dictionary] = [
	{"id": "ch0", "title": "Prologue: Harvest a node"},
	{"id": "ch1", "title": "Ch 1: Scan a Discovery Beacon"},
	{"id": "ch2", "title": "Ch 2: Place 2 base structures"},
	{"id": "ch3", "title": "Ch 3: Build a powered Solar/Shield"},
	{"id": "ch4", "title": "Ch 4: Defeat an Infected"},
]

var _gravity: float = ProjectSettings.get_setting("physics/3d/default_gravity")
var _last_interact_time: float = -10.0
var _last_shot_time: float = -10.0
var _ammo: int = 12
var _current_target: Node = null
var _storm_active: bool = false
var _storm_timer: float = 0.0
var _xp: int = 0
var _discovered_ids: Array[String] = []
var _faction_idx: int = 0
var _harvested: int = 0
var _kills: int = 0
var _completed_chapters: Array[String] = []
var _peer_count: int = 1
var _api_status: String = "Offline"

const SAVE_PATH: String = "user://fourth_calamity_save.json"

func _get_faction() -> Dictionary:
	return FACTIONS[_faction_idx % FACTIONS.size()]

func _get_faction_id() -> String:
	return str(_get_faction()["id"])

func _award_xp(base_xp: int) -> int:
	var gained: int = int(round(float(base_xp) * 1.25)) if _get_faction_id() == "ascended" else base_xp
	_xp += gained
	return gained

func _get_rank() -> String:
	if _xp >= 500:
		return "Architect"
	elif _xp >= 320:
		return "Pioneer"
	elif _xp >= 180:
		return "Engineer"
	elif _xp >= 80:
		return "Settler"
	return "Survivor"

func _evaluate_story() -> void:
	var has_power_piece: bool = false
	for entry in building.placed:
		var t: String = str(entry["type"])
		if t == "solar" or t == "shield":
			has_power_piece = true
			break
	var checks: Dictionary = {
		"ch0": _harvested >= 1,
		"ch1": _discovered_ids.size() >= 1,
		"ch2": building.placed.size() >= 2,
		"ch3": has_power_piece and bool(building.get_power_grid()["powered"]),
		"ch4": _kills >= 1,
	}
	for ch in STORY_CHAPTERS:
		var cid: String = str(ch["id"])
		if bool(checks.get(cid, false)) and not _completed_chapters.has(cid):
			_completed_chapters.append(cid)
			_award_xp(40)

func _active_story_label() -> String:
	for ch in STORY_CHAPTERS:
		if not _completed_chapters.has(str(ch["id"])):
			return str(ch["title"])
	return "All vertical-slice chapters complete!"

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
				_kills += 1
				inventory.add_item(item_id, qty)
				if enemy is InfectedEnemy and not enemy.bonus_loot_item_id.is_empty() and enemy.bonus_loot_amount > 0:
					inventory.add_item(enemy.bonus_loot_item_id, enemy.bonus_loot_amount)
				var reward_xp: int = int(enemy.xp_reward) if enemy is InfectedEnemy else 25
				_award_xp(reward_xp)
				_evaluate_story()
				_refresh_hud()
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
		if building.try_place(target_pos, inventory, rotation.y):
			_evaluate_story()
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
		elif event.physical_keycode == KEY_V:
			if building.build_mode:
				building.selected_piece = "solar"
			else:
				inventory.craft("solar")
		elif event.physical_keycode == KEY_Y:
			if building.build_mode:
				building.selected_piece = "turret"
			else:
				inventory.craft("turret")
		elif event.physical_keycode == KEY_H:
			if building.build_mode:
				building.selected_piece = "hydro"
			else:
				inventory.craft("hydro")
		elif event.physical_keycode == KEY_J:
			_faction_idx = (_faction_idx + 1) % FACTIONS.size()
			_api_status = "FAC:" + _get_faction_id().to_upper()
		elif event.physical_keycode == KEY_U and inventory.craft("overcharge"):
			_api_status = "OVERCHARGED!"
		elif event.physical_keycode == KEY_O:
			_sync_to_backend()
		elif event.physical_keycode == KEY_K:
			_save_local()
		elif event.physical_keycode == KEY_L:
			_load_local()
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
	building.tick_automation(delta, get_tree().get_nodes_in_group("enemies"), inventory)
	_update_storm_and_shield(delta)
	_update_interaction_target()

func _update_storm_and_shield(delta: float) -> void:
	_storm_timer += delta
	if _storm_timer >= 45.0:
		_storm_timer = 0.0
		_storm_active = not _storm_active
	survival.is_shielded = building.is_point_shielded(global_position)
	var base_rad: float = 6.0 if (_storm_active and not survival.is_shielded) else 0.0
	survival.radiation_exposure_per_tick = base_rad * (0.7 if _get_faction_id() == "genesis" else 1.0)

func _update_interaction_target() -> void:
	_current_target = null
	if not building.build_mode and interact_ray.is_colliding():
		var collider := interact_ray.get_collider()
		if (collider is ResourceNode or collider is DiscoveryNode) and collider.can_interact():
			_current_target = collider
			prompt_label.text = collider.get_prompt_text()
			prompt_label.visible = true
			return
	if building.build_mode:
		prompt_label.text = "[BUILD: %s] F place | Z Floor X Wall C Shield V Solar Y Turret H Hydro | B exit" % building.selected_piece.to_upper()
		prompt_label.visible = true
		return
	prompt_label.visible = false

func _try_interact() -> void:
	var now := Time.get_ticks_msec() / 1000.0
	if building.build_mode or now - _last_interact_time < interact_cooldown or _current_target == null:
		return
	_last_interact_time = now
	var res: Dictionary = _current_target.interact()
	if not res.get("ok", false):
		return
	if _current_target is DiscoveryNode:
		var disc_id := str(res.get("discovery_id", ""))
		_award_xp(int(res.get("xp_reward", 0)))
		if not disc_id.is_empty() and not _discovered_ids.has(disc_id):
			_discovered_ids.append(disc_id)
			if not backend.character_id.is_empty():
				backend.record_discovery(disc_id)
	else:
		_harvested += 1
		var res_id: String = str(res.get("resource_id", "scrap_metal"))
		var bonus: int = 1 if (res_id == "scrap_metal" and _get_faction_id() == "outlanders") else 0
		inventory.add_item(res_id, int(res.get("amount", 0)) + bonus)
	_evaluate_story()
	_refresh_hud()

func _try_fire() -> void:
	var now := Time.get_ticks_msec() / 1000.0
	if building.build_mode or _ammo <= 0 or now - _last_shot_time < weapon_cooldown:
		return
	_last_shot_time = now
	_ammo -= 1
	if weapon_ray.is_colliding():
		var hit := weapon_ray.get_collider()
		if hit is InfectedEnemy:
			var overcharge_bonus: float = 15.0 * float(inventory.get_count("pulse_upgrade"))
			var dmg: float = weapon_damage + overcharge_bonus + (5.0 if _get_faction_id() == "vanguard" else 0.0)
			hit.apply_damage(dmg)
	_refresh_hud()

func receive_enemy_damage(amount: float) -> void:
	survival.apply_damage(amount)

func _save_local() -> void:
	var data := {
		"version": 2,
		"pos": {"x": global_position.x, "y": global_position.y, "z": global_position.z},
		"yaw": rotation.y,
		"xp": _xp,
		"ammo": _ammo,
		"faction_idx": _faction_idx,
		"harvested": _harvested,
		"kills": _kills,
		"completed_chapters": _completed_chapters,
		"discovered_ids": _discovered_ids,
		"survival": {
			"health": survival.health,
			"stamina": survival.stamina,
			"hunger": survival.hunger,
			"hydration": survival.hydration,
			"radiation": survival.radiation,
		},
		"items": inventory.items,
		"structures": building.serialize_structures(),
	}
	var file := FileAccess.open(SAVE_PATH, FileAccess.WRITE)
	if file == null:
		_api_status = "SAVE:ERR"
		return
	file.store_string(JSON.stringify(data))
	file.close()
	_api_status = "SAVED:v2"

func _load_local() -> void:
	if not FileAccess.file_exists(SAVE_PATH):
		_api_status = "NO_SAVE"
		return
	var file := FileAccess.open(SAVE_PATH, FileAccess.READ)
	if file == null:
		_api_status = "LOAD:ERR"
		return
	var parsed: Variant = JSON.parse_string(file.get_as_text())
	file.close()
	if not (parsed is Dictionary):
		_api_status = "LOAD:ERR"
		return
	var p: Dictionary = parsed.get("pos", {})
	global_position = Vector3(float(p.get("x", 0.0)), float(p.get("y", 1.0)), float(p.get("z", 2.0)))
	rotation.y = float(parsed.get("yaw", 0.0))
	_xp = int(parsed.get("xp", 0))
	_ammo = int(parsed.get("ammo", mag_size))
	_faction_idx = int(parsed.get("faction_idx", 0)) % FACTIONS.size()
	_harvested = int(parsed.get("harvested", 0))
	_kills = int(parsed.get("kills", 0))
	_completed_chapters.clear()
	var raw_ch: Array = parsed.get("completed_chapters", [])
	for c in raw_ch:
		_completed_chapters.append(str(c))
	var s: Dictionary = parsed.get("survival", {})
	survival.health = float(s.get("health", survival.health))
	survival.stamina = float(s.get("stamina", survival.stamina))
	survival.hunger = float(s.get("hunger", survival.hunger))
	survival.hydration = float(s.get("hydration", survival.hydration))
	survival.radiation = float(s.get("radiation", survival.radiation))
	var loaded_items: Dictionary = parsed.get("items", {})
	for k in loaded_items.keys():
		inventory.items[str(k)] = int(loaded_items[k])
	var raw_disc: Array = parsed.get("discovered_ids", [])
	_discovered_ids.clear()
	for d in raw_disc:
		_discovered_ids.append(str(d))
	for beacon in get_tree().get_nodes_in_group("discoveries"):
		if beacon is DiscoveryNode and _discovered_ids.has(beacon.discovery_id):
			beacon.mark_discovered_silent()
	var structs: Array = parsed.get("structures", [])
	building.load_structures(structs)
	_api_status = "LOADED"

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
		backend.send_presence(global_position, _get_faction_id())
		backend.fetch_presence()

func _on_backend_response(endpoint: String, ok: bool, data: Variant) -> void:
	if ok and endpoint == "/auth/dev-login":
		backend.create_character("AshlandsNomad", "ashlands")
	elif ok and endpoint == "/characters":
		backend.save_character_state(global_position, survival)
		backend.send_presence(global_position, _get_faction_id())
		backend.fetch_presence()
	elif ok and endpoint.contains("/presence") and data is Array:
		_peer_count = maxi(1, data.size())
	_api_status = "API:OK" if ok else "API:ERR"
	_refresh_hud()

func _refresh_hud() -> void:
	var state_tag := "SHIELDED" if survival.is_shielded else ("STORM" if _storm_active else "Calm")
	var grid: Dictionary = building.get_power_grid()
	var pwr_tag := "+%d/-%dkW%s" % [int(grid["produced"]), int(grid["used"]), "" if bool(grid["powered"]) else " BROWNOUT"]
	var fac: Dictionary = _get_faction()
	var boss_tag := ""
	for en in get_tree().get_nodes_in_group("enemies"):
		if en is InfectedEnemy and en.enemy_kind == "boss" and en.state != "Dead":
			var d: float = Vector2(en.global_position.x - global_position.x, en.global_position.z - global_position.z).length()
			if d <= 16.0 or en.hp < en.max_hp:
				var phase := " [SLAM!]" if en.state == "Charge" else (" [ENRAGED]" if en.is_enraged() else "")
				boss_tag = "\nCOLOSSUS %.0f/%.0f HP%s" % [en.hp, en.max_hp, phase]
				break
	stats_label.text = "HP %.0f | HUN %.0f | HYD %.0f | RAD %.0f | %s (%d XP) | Scrap %d | Core %d | Ammo %d/%d | %s\nPWR %s | Faction [J]: %s (%s) | Story %d/%d: %s | Co-op %d | %s%s" % [
		survival.health,
		survival.hunger,
		survival.hydration,
		survival.radiation,
		_get_rank(),
		_xp,
		inventory.get_count("scrap_metal"),
		inventory.get_count("calamity_core"),
		_ammo,
		mag_size,
		state_tag,
		pwr_tag,
		str(fac["name"]),
		str(fac["perk"]),
		_completed_chapters.size(),
		STORY_CHAPTERS.size(),
		_active_story_label(),
		_peer_count,
		_api_status,
		boss_tag,
	]
