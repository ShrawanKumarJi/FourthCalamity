extends Node
class_name InventoryAndCrafting

## Mirrors UE 5.5 UFCInventoryComponent + UFCCraftingComponent (and Backend crafting_recipes).

signal inventory_changed(items: Dictionary)
signal crafted(recipe_id: String, output_item: String, qty: int)

const RECIPES: Dictionary = {
	"floor":      {"cost": {"scrap_metal": 1}, "output": "floor_module",    "qty": 1, "label": "Floor Module"},
	"wall":       {"cost": {"scrap_metal": 2}, "output": "wall_module",     "qty": 1, "label": "Wall Module"},
	"shield":     {"cost": {"scrap_metal": 4}, "output": "calamity_shield", "qty": 1, "label": "Calamity Shield"},
	"solar":      {"cost": {"scrap_metal": 3}, "output": "solar_panel",     "qty": 1, "label": "Solar Panel (+10kW)"},
	"turret":     {"cost": {"scrap_metal": 4}, "output": "auto_turret",     "qty": 1, "label": "Defense Turret (-3kW)"},
	"hydro":      {"cost": {"scrap_metal": 3}, "output": "hydro_pod",       "qty": 1, "label": "Hydroponics Pod (-2kW)"},
	"water":      {"cost": {"scrap_metal": 2}, "output": "purified_water",  "qty": 1, "label": "Purified Water"},
	"antirad":    {"cost": {"scrap_metal": 3}, "output": "anti_rad",        "qty": 1, "label": "Anti-Rad Dose"},
	"overcharge": {"cost": {"scrap_metal": 4, "calamity_core": 1}, "output": "pulse_upgrade", "qty": 1, "label": "Overcharged Pulse (+15 Dmg)"},
}

var items: Dictionary = {
	"scrap_metal": 4,
	"ration_pack": 1,
	"purified_water": 1,
	"anti_rad": 1,
	"floor_module": 1,
	"wall_module": 1,
	"calamity_shield": 0,
	"solar_panel": 0,
	"auto_turret": 0,
	"hydro_pod": 0,
	"calamity_core": 0,
	"pulse_upgrade": 0,
}

func get_count(item_id: String) -> int:
	return int(items.get(item_id, 0))

func add_item(item_id: String, qty: int) -> void:
	if qty <= 0:
		return
	items[item_id] = get_count(item_id) + qty
	inventory_changed.emit(items)

func remove_item(item_id: String, qty: int) -> bool:
	if qty <= 0 or get_count(item_id) < qty:
		return false
	items[item_id] = get_count(item_id) - qty
	inventory_changed.emit(items)
	return true

func can_craft(recipe_id: String) -> bool:
	if not RECIPES.has(recipe_id):
		return false
	var cost: Dictionary = RECIPES[recipe_id]["cost"]
	for ing_id in cost.keys():
		if get_count(str(ing_id)) < int(cost[ing_id]):
			return false
	return true

func craft(recipe_id: String) -> bool:
	if not can_craft(recipe_id):
		return false
	var recipe: Dictionary = RECIPES[recipe_id]
	var cost: Dictionary = recipe["cost"]
	for ing_id in cost.keys():
		remove_item(str(ing_id), int(cost[ing_id]))
	var out_id: String = str(recipe["output"])
	var out_qty: int = int(recipe["qty"])
	add_item(out_id, out_qty)
	crafted.emit(recipe_id, out_id, out_qty)
	return true
