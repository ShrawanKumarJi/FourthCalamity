extends CharacterBody3D
class_name InfectedEnemy

## Mirrors UE 5.5 AFCEnemyCharacter ("Infected"): Patrol -> Chase -> Attack -> Dead.

signal killed(loot_item_id: String, loot_amount: int)

@export var max_hp: float = 75.0
@export var detection_radius: float = 10.0
@export var attack_range: float = 1.9
@export var attack_damage: float = 12.0
@export var attack_cooldown: float = 1.4
@export var move_speed: float = 2.4
@export var patrol_radius: float = 3.0
@export var loot_item_id: String = "scrap_metal"
@export var loot_amount: int = 3

var hp: float = 75.0
var state: String = "Patrol"
var _home: Vector3 = Vector3.ZERO
var _phase: float = 0.0
var _last_attack: float = -10.0
var _gravity: float = ProjectSettings.get_setting("physics/3d/default_gravity")

func _ready() -> void:
	hp = max_hp
	_home = global_position

func apply_damage(amount: float) -> void:
	if state == "Dead" or amount <= 0.0:
		return
	hp = maxf(0.0, hp - amount)
	if hp <= 0.0:
		state = "Dead"
		visible = false
		set_collision_layer_value(1, false)
		set_collision_mask_value(1, false)
		killed.emit(loot_item_id, loot_amount)
	else:
		state = "Chase"

func _physics_process(delta: float) -> void:
	if state == "Dead":
		return
	if not is_on_floor():
		velocity.y -= _gravity * delta

	var player: Node3D = get_tree().get_first_node_in_group("player")
	if player == null:
		return

	var to_player: Vector3 = player.global_position - global_position
	to_player.y = 0.0
	var dist: float = to_player.length()

	if dist <= attack_range:
		state = "Attack"
		velocity.x = 0.0
		velocity.z = 0.0
		var now: float = Time.get_ticks_msec() / 1000.0
		if now - _last_attack >= attack_cooldown:
			_last_attack = now
			if player.has_method("receive_enemy_damage"):
				player.receive_enemy_damage(attack_damage)
	elif dist <= detection_radius or hp < max_hp:
		state = "Chase"
		var dir: Vector3 = to_player.normalized()
		velocity.x = dir.x * move_speed
		velocity.z = dir.z * move_speed
	else:
		state = "Patrol"
		_phase += delta * 0.6
		var target := _home + Vector3(cos(_phase) * patrol_radius, 0.0, sin(_phase) * patrol_radius)
		var delta_home: Vector3 = target - global_position
		delta_home.y = 0.0
		var dir := delta_home.normalized() if delta_home.length() > 0.1 else Vector3.ZERO
		velocity.x = dir.x * (move_speed * 0.65)
		velocity.z = dir.z * (move_speed * 0.65)

	move_and_slide()
