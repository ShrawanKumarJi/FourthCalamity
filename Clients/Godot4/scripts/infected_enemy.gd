extends CharacterBody3D
class_name InfectedEnemy

## Mirrors UE 5.5 AFCEnemyCharacter & Prototype enemy roster:
## "infected" (75 HP), "stalker" (60 HP, fast), and "boss" (Ashlands Colossus, 320 HP, Slam + Enraged).

signal killed(loot_item_id: String, loot_amount: int)

@export_enum("infected", "stalker", "boss") var enemy_kind: String = "infected"
@export var max_hp: float = 75.0
@export var detection_radius: float = 10.0
@export var attack_range: float = 1.9
@export var attack_damage: float = 12.0
@export var attack_cooldown: float = 1.4
@export var move_speed: float = 2.4
@export var patrol_radius: float = 3.0
@export var loot_item_id: String = "scrap_metal"
@export var loot_amount: int = 3
@export var bonus_loot_item_id: String = ""
@export var bonus_loot_amount: int = 0
@export var xp_reward: int = 25
@export var boss_charge_seconds: float = 1.35
@export var boss_slam_radius: float = 4.8
@export var boss_slam_damage: float = 28.0

var hp: float = 75.0
var state: String = "Patrol"
var _home: Vector3 = Vector3.ZERO
var _phase: float = 0.0
var _last_attack: float = -10.0
var _charge_timer: float = 0.0
var _gravity: float = ProjectSettings.get_setting("physics/3d/default_gravity")

func _ready() -> void:
	if enemy_kind == "stalker":
		max_hp = 60.0
		detection_radius = 10.5
		move_speed = 3.2
		loot_amount = 5
		xp_reward = 30
	elif enemy_kind == "boss":
		max_hp = 320.0
		detection_radius = 13.5
		attack_range = 2.6
		attack_damage = 18.0
		move_speed = 1.9
		loot_amount = 15
		bonus_loot_item_id = "calamity_core"
		bonus_loot_amount = 1
		xp_reward = 150
	hp = max_hp
	_home = global_position

func is_enraged() -> bool:
	return enemy_kind == "boss" and hp <= max_hp * 0.5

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
	elif state != "Charge":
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
	var now: float = Time.get_ticks_msec() / 1000.0
	var speed_mult: float = 1.35 if is_enraged() else 1.0

	if enemy_kind == "boss" and state == "Charge":
		velocity.x = 0.0
		velocity.z = 0.0
		_charge_timer += delta
		if _charge_timer >= (boss_charge_seconds * (0.78 if is_enraged() else 1.0)):
			_charge_timer = 0.0
			_last_attack = now
			if dist <= boss_slam_radius and player.has_method("receive_enemy_damage"):
				player.receive_enemy_damage(boss_slam_damage)
			state = "Chase"
		move_and_slide()
		return

	if enemy_kind == "boss" and dist <= boss_slam_radius + 0.8 and (now - _last_attack) >= 3.2:
		state = "Charge"
		_charge_timer = 0.0
		velocity.x = 0.0
		velocity.z = 0.0
		move_and_slide()
		return

	if dist <= attack_range:
		state = "Attack"
		velocity.x = 0.0
		velocity.z = 0.0
		if now - _last_attack >= attack_cooldown:
			_last_attack = now
			if player.has_method("receive_enemy_damage"):
				player.receive_enemy_damage(attack_damage)
	elif dist <= detection_radius or hp < max_hp:
		state = "Chase"
		var dir: Vector3 = to_player.normalized()
		velocity.x = dir.x * move_speed * speed_mult
		velocity.z = dir.z * move_speed * speed_mult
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
