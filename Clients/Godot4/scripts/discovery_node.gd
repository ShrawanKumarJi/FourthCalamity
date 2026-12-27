extends StaticBody3D
class_name DiscoveryNode

## Interactable lore/research beacon matching Backend discovery_definitions.

@export var discovery_id: String = "log_shelter_zero"
@export var title: String = "Shelter Zero Audio Log"
@export var xp_reward: int = 50

var discovered: bool = false

func can_interact() -> bool:
	return not discovered

func get_prompt_text() -> String:
	return "[E] Scan %s (+%d XP)" % [title, xp_reward]

func interact() -> Dictionary:
	if discovered:
		return {"ok": false}
	discovered = true
	var mesh_node := get_node_or_null("MeshInstance3D") as MeshInstance3D
	if mesh_node != null:
		var mat := StandardMaterial3D.new()
		mat.albedo_color = Color(0.32, 0.36, 0.42, 1.0)
		mesh_node.set_surface_override_material(0, mat)
	return {
		"ok": true,
		"discovery_id": discovery_id,
		"title": title,
		"xp_reward": xp_reward,
	}

func mark_discovered_silent() -> void:
	discovered = true
	var mesh_node := get_node_or_null("MeshInstance3D") as MeshInstance3D
	if mesh_node != null:
		var mat := StandardMaterial3D.new()
		mat.albedo_color = Color(0.32, 0.36, 0.42, 1.0)
		mesh_node.set_surface_override_material(0, mat)
