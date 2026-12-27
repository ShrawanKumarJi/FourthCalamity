extends StaticBody3D
class_name ResourceNode

## Mirrors UE 5.5 AFCResourceNode with finite harvests and timed respawn.

signal harvested(resource_id: String, amount: int, remaining: int)

@export var resource_id: String = "scrap_metal"
@export var display_name: String = "Scrap Metal"
@export var yield_per_harvest: int = 2
@export var max_harvests: int = 3
@export var respawn_seconds: float = 20.0

var remaining: int = 3
var depleted: bool = false
var _respawn_timer: float = 0.0

func _ready() -> void:
	remaining = maxi(1, max_harvests)
	depleted = false

func _process(delta: float) -> void:
	if not depleted or respawn_seconds <= 0.0:
		return
	_respawn_timer -= delta
	if _respawn_timer <= 0.0:
		remaining = maxi(1, max_harvests)
		depleted = false
		visible = true
		set_collision_layer_value(1, true)

func can_interact() -> bool:
	return not depleted and remaining > 0

func get_prompt_text() -> String:
	return "[E] Harvest %s (%d left)" % [display_name, remaining]

func interact() -> Dictionary:
	if not can_interact():
		return {"ok": false}
	remaining = maxi(0, remaining - 1)
	harvested.emit(resource_id, yield_per_harvest, remaining)
	if remaining == 0:
		depleted = true
		_respawn_timer = respawn_seconds
		visible = false
		set_collision_layer_value(1, false)
	return {"ok": true, "resource_id": resource_id, "amount": yield_per_harvest}
