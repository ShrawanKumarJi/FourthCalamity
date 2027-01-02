extends StaticBody3D
class_name WorldLandmark

## Interactable world landmark supporting:
## - "relay": Claimable faction Territory Relay (+100 XP first capture)
## - "portal": Region travel portal (ashlands <-> broken_metro <-> convergence)
## - "nexus": Chapter 6 Silent Core Nexus (triggers 3-ending finale choice)

@export_enum("relay", "portal", "nexus") var landmark_kind: String = "portal"
@export var region_id: String = "ashlands"
@export var landmark_label: String = "Portal"
@export var zone_id: String = ""
@export var target_region: String = ""
@export var spawn_pos: Vector3 = Vector3(0.0, 1.0, 4.0)
@export var base_color: Color = Color(0.02, 0.71, 0.83, 1.0)

var _mesh: MeshInstance3D = null

func _ready() -> void:
	var box := BoxMesh.new()
	var col := CollisionShape3D.new()
	var shape := BoxShape3D.new()
	if landmark_kind == "nexus":
		box.size = Vector3(1.4, 2.8, 1.4)
	elif landmark_kind == "relay":
		box.size = Vector3(0.6, 2.4, 0.6)
	else:
		box.size = Vector3(1.4, 2.6, 0.5)
	shape.size = box.size
	col.shape = shape
	_mesh = MeshInstance3D.new()
	_mesh.mesh = box
	_mesh.position = Vector3(0.0, box.size.y * 0.5, 0.0)
	col.position = _mesh.position
	add_child(_mesh)
	add_child(col)
	set_tint(base_color)

func set_tint(color: Color) -> void:
	if _mesh == null:
		return
	var mat := StandardMaterial3D.new()
	mat.albedo_color = color
	mat.emission_enabled = true
	mat.emission = color * 0.45
	_mesh.set_surface_override_material(0, mat)

func set_region_active(active_region: String) -> void:
	var is_here := (region_id == active_region)
	visible = is_here
	set_collision_layer_value(1, is_here)
	set_collision_mask_value(1, is_here)

func can_interact() -> bool:
	return visible

func get_prompt_text() -> String:
	if landmark_kind == "relay":
		return "[E] Claim %s (+100 XP)" % landmark_label
	elif landmark_kind == "nexus":
		return "[E] Interface with %s (Choose Ending)" % landmark_label
	return "[E] Enter %s" % landmark_label

func interact() -> Dictionary:
	return {
		"ok": true,
		"kind": landmark_kind,
		"zone_id": zone_id,
		"target_region": target_region,
		"spawn_pos": spawn_pos,
		"label": landmark_label,
	}
