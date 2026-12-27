extends Node3D
class_name BuildingSystem

## Modular 2m grid base builder with working Calamity Shield protection radius.

signal structure_placed(piece_type: String, grid_pos: Vector3)

const GRID_SIZE: float = 2.0
const SHIELD_RADIUS: float = 4.6
const POWER_BASE: int = 6
const POWER_SOLAR: int = 10
const POWER_DRAW: Dictionary = {
	"shield": 4,
	"turret": 3,
	"hydro": 2,
}
const TURRET_RANGE: float = 9.5
const TURRET_DAMAGE: float = 18.0
const TURRET_COOLDOWN: float = 1.1
const HYDRO_INTERVAL: float = 25.0

const PIECE_ITEMS: Dictionary = {
	"floor": "floor_module",
	"wall": "wall_module",
	"shield": "calamity_shield",
	"solar": "solar_panel",
	"turret": "auto_turret",
	"hydro": "hydro_pod",
}

var build_mode: bool = false
var selected_piece: String = "wall"
var placed: Array[Dictionary] = []

func get_power_grid() -> Dictionary:
	var produced: int = POWER_BASE
	var used: int = 0
	for entry in placed:
		var t: String = str(entry["type"])
		if t == "solar":
			produced += POWER_SOLAR
		elif POWER_DRAW.has(t):
			used += int(POWER_DRAW[t])
	return {
		"produced": produced,
		"used": used,
		"balance": produced - used,
		"powered": produced >= used,
	}

func snap_to_grid(world_pos: Vector3) -> Vector3:
	return Vector3(
		snappedf(world_pos.x, GRID_SIZE),
		0.0,
		snappedf(world_pos.z, GRID_SIZE)
	)

func is_cell_occupied(piece_type: String, grid_pos: Vector3) -> bool:
	for entry in placed:
		if entry["type"] == piece_type and entry["pos"].distance_to(grid_pos) < 0.2:
			return true
	return false

func is_point_shielded(world_pos: Vector3) -> bool:
	if not bool(get_power_grid()["powered"]):
		return false
	for entry in placed:
		if entry["type"] == "shield":
			var p: Vector3 = entry["pos"]
			if Vector2(world_pos.x - p.x, world_pos.z - p.z).length() <= SHIELD_RADIUS:
				return true
	return false

func tick_automation(delta: float, enemies: Array, inventory: InventoryAndCrafting) -> void:
	if not bool(get_power_grid()["powered"]):
		return
	for entry in placed:
		var t: String = str(entry["type"])
		var p: Vector3 = entry["pos"]
		if t == "turret":
			var cd: float = float(entry.get("timer", 0.0)) - delta
			if cd <= 0.0:
				var best_enemy: Node = null
				var best_dist: float = TURRET_RANGE
				for en in enemies:
					if en == null or not is_instance_valid(en) or not (en is InfectedEnemy):
						continue
					if en.state == "Dead" or en.hp <= 0.0:
						continue
					var d: float = Vector2(en.global_position.x - p.x, en.global_position.z - p.z).length()
					if d <= best_dist:
						best_dist = d
						best_enemy = en
				if best_enemy != null:
					best_enemy.apply_damage(TURRET_DAMAGE)
					cd = TURRET_COOLDOWN
				else:
					cd = 0.0
			entry["timer"] = cd
		elif t == "hydro":
			var grown: float = float(entry.get("timer", 0.0)) + delta
			if grown >= HYDRO_INTERVAL:
				grown -= HYDRO_INTERVAL
				inventory.add_item("ration_pack", 1)
			entry["timer"] = grown

func try_place(raw_pos: Vector3, inventory: InventoryAndCrafting, yaw: float = 0.0) -> bool:
	if not build_mode or not PIECE_ITEMS.has(selected_piece):
		return false
	var grid_pos: Vector3 = snap_to_grid(raw_pos)
	if is_cell_occupied(selected_piece, grid_pos):
		return false
	var item_id: String = str(PIECE_ITEMS[selected_piece])
	if not inventory.remove_item(item_id, 1):
		return false

	_spawn_piece(selected_piece, grid_pos, snappedf(yaw, PI * 0.5))
	structure_placed.emit(selected_piece, grid_pos)
	return true

func _spawn_piece(piece_type: String, grid_pos: Vector3, yaw_rad: float) -> void:
	var mesh_instance := MeshInstance3D.new()
	var body := StaticBody3D.new()
	var col := CollisionShape3D.new()
	var mat := StandardMaterial3D.new()

	var box_mesh := BoxMesh.new()
	var box_shape := BoxShape3D.new()
	if piece_type == "floor":
		box_mesh.size = Vector3(1.98, 0.16, 1.98)
		mat.albedo_color = Color(0.39, 0.45, 0.55, 1.0)
		body.position = grid_pos + Vector3(0.0, 0.08, 0.0)
	elif piece_type == "wall":
		box_mesh.size = Vector3(2.0, 2.2, 0.28)
		mat.albedo_color = Color(0.28, 0.34, 0.42, 1.0)
		body.position = grid_pos + Vector3(0.0, 1.1, 0.0)
		body.rotation.y = yaw_rad
	elif piece_type == "solar":
		box_mesh.size = Vector3(1.5, 0.24, 1.1)
		mat.albedo_color = Color(0.01, 0.52, 0.78, 1.0)
		body.position = grid_pos + Vector3(0.0, 1.0, 0.0)
	elif piece_type == "turret":
		box_mesh.size = Vector3(0.65, 1.45, 0.65)
		mat.albedo_color = Color(0.13, 0.83, 0.93, 1.0)
		body.position = grid_pos + Vector3(0.0, 0.72, 0.0)
	elif piece_type == "hydro":
		box_mesh.size = Vector3(1.25, 1.1, 0.95)
		mat.albedo_color = Color(0.06, 0.73, 0.51, 1.0)
		body.position = grid_pos + Vector3(0.0, 0.55, 0.0)
	else:
		box_mesh.size = Vector3(0.75, 1.9, 0.75)
		mat.albedo_color = Color(0.02, 0.71, 0.83, 1.0)
		body.position = grid_pos + Vector3(0.0, 0.95, 0.0)

	box_shape.size = box_mesh.size
	mesh_instance.mesh = box_mesh
	mesh_instance.set_surface_override_material(0, mat)
	col.shape = box_shape
	body.add_child(mesh_instance)
	body.add_child(col)
	add_child(body)

	placed.append({"type": piece_type, "pos": grid_pos, "yaw": yaw_rad, "timer": 0.0, "node": body})

func serialize_structures() -> Array:
	var out: Array = []
	for entry in placed:
		var p: Vector3 = entry["pos"]
		out.append({
			"type": str(entry["type"]),
			"x": p.x,
			"y": p.y,
			"z": p.z,
			"yaw": float(entry.get("yaw", 0.0)),
		})
	return out

func clear_structures() -> void:
	for entry in placed:
		var n: Node = entry.get("node")
		if n != null and is_instance_valid(n):
			n.queue_free()
	placed.clear()

func load_structures(entries: Array) -> void:
	clear_structures()
	for raw in entries:
		if not (raw is Dictionary):
			continue
		var ptype := str(raw.get("type", ""))
		if not PIECE_ITEMS.has(ptype):
			continue
		var pos := Vector3(float(raw.get("x", 0.0)), float(raw.get("y", 0.0)), float(raw.get("z", 0.0)))
		var yaw := float(raw.get("yaw", 0.0))
		_spawn_piece(ptype, snap_to_grid(pos), yaw)
