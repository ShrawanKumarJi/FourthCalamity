extends CharacterBody3D

## Lightweight Godot 4 player controller mirroring UE 5.5 Tasks 002–003 rules
## (3.5m interaction raycast, 0.35s duplicate-press cooldown, survival stats).

@export var move_speed: float = 5.0
@export var jump_velocity: float = 5.2
@export var mouse_sensitivity: float = 0.003
@export var interact_cooldown: float = 0.35

@onready var camera: Camera3D = $Camera3D
@onready var interact_ray: RayCast3D = $Camera3D/InteractRay
@onready var survival: SurvivalSystem = $SurvivalSystem
@onready var prompt_label: Label = $"../HUD/PromptLabel"
@onready var stats_label: Label = $"../HUD/StatsLabel"

var _gravity: float = ProjectSettings.get_setting("physics/3d/default_gravity")
var _last_interact_time: float = -10.0
var _scrap: int = 0
var _current_target: Node = null

func _ready() -> void:
	Input.mouse_mode = Input.MOUSE_MODE_CAPTURED
	survival.stats_changed.connect(_update_stats_hud)
	_update_stats_hud(survival.health, survival.stamina, survival.hunger, survival.hydration, survival.radiation)

func _unhandled_input(event: InputEvent) -> void:
	if event is InputEventMouseMotion and Input.mouse_mode == Input.MOUSE_MODE_CAPTURED:
		rotate_y(-event.relative.x * mouse_sensitivity)
		camera.rotate_x(-event.relative.y * mouse_sensitivity)
		camera.rotation.x = clampf(camera.rotation.x, -1.1, 1.1)
	elif event.is_action_pressed("ui_cancel"):
		Input.mouse_mode = Input.MOUSE_MODE_VISIBLE if Input.mouse_mode == Input.MOUSE_MODE_CAPTURED else Input.MOUSE_MODE_CAPTURED
	elif event.is_action_pressed("interact"):
		_try_interact()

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
	_update_interaction_target()

func _update_interaction_target() -> void:
	_current_target = null
	if interact_ray.is_colliding():
		var collider := interact_ray.get_collider()
		if collider is ResourceNode and collider.can_interact():
			_current_target = collider
			prompt_label.text = collider.get_prompt_text()
			prompt_label.visible = true
			return
	prompt_label.visible = false

func _try_interact() -> void:
	var now := Time.get_ticks_msec() / 1000.0
	if now - _last_interact_time < interact_cooldown:
		return
	if _current_target == null:
		return
	_last_interact_time = now
	var res: Dictionary = _current_target.interact()
	if res.get("ok", false) and str(res.get("resource_id", "")) == "scrap_metal":
		_scrap += int(res.get("amount", 0))
		_update_stats_hud(survival.health, survival.stamina, survival.hunger, survival.hydration, survival.radiation)

func _update_stats_hud(hp: float, _stam: float, hun: float, hyd: float, rad: float) -> void:
	stats_label.text = "HP %.0f | HUN %.0f | HYD %.0f | RAD %.0f | Scrap: %d" % [hp, hun, hyd, rad, _scrap]
