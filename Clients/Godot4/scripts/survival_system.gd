extends Node
class_name SurvivalSystem

## Mirrors UE 5.5 UFCHealthComponent + UFCSurvivalComponent (Phase 1 stats).

signal stats_changed(health: float, stamina: float, hunger: float, hydration: float, radiation: float)
signal died

@export var tick_interval: float = 2.0
@export var hunger_drain_per_tick: float = 0.75
@export var hydration_drain_per_tick: float = 1.0
@export var critical_damage_per_tick: float = 3.0
@export var high_radiation_threshold: float = 75.0

var health: float = 100.0
var stamina: float = 100.0
var hunger: float = 100.0
var hydration: float = 100.0
var radiation: float = 0.0
var radiation_exposure_per_tick: float = 0.0
var is_shielded: bool = false
var is_dead: bool = false

var _accum: float = 0.0

func _process(delta: float) -> void:
	if is_dead:
		return
	_accum += delta
	if _accum < tick_interval:
		return
	_accum -= tick_interval

	hunger = clampf(hunger - hunger_drain_per_tick, 0.0, 100.0)
	hydration = clampf(hydration - hydration_drain_per_tick, 0.0, 100.0)
	stamina = clampf(stamina + 12.0, 0.0, 100.0)

	var rad_delta: float = -1.5 if is_shielded or radiation_exposure_per_tick <= 0.0 else radiation_exposure_per_tick
	radiation = clampf(radiation + rad_delta, 0.0, 100.0)

	var dmg: float = 0.0
	if hunger <= 0.0:
		dmg += critical_damage_per_tick
	if hydration <= 0.0:
		dmg += critical_damage_per_tick
	if radiation >= high_radiation_threshold:
		dmg += critical_damage_per_tick
	if dmg > 0.0:
		apply_damage(dmg)

	stats_changed.emit(health, stamina, hunger, hydration, radiation)

func apply_damage(amount: float) -> void:
	if is_dead or amount <= 0.0:
		return
	health = clampf(health - amount, 0.0, 100.0)
	if health <= 0.0:
		is_dead = true
		died.emit()

func consume_food(amount: float) -> void:
	hunger = clampf(hunger + amount, 0.0, 100.0)
	stats_changed.emit(health, stamina, hunger, hydration, radiation)

func consume_water(amount: float) -> void:
	hydration = clampf(hydration + amount, 0.0, 100.0)
	stats_changed.emit(health, stamina, hunger, hydration, radiation)

func reduce_radiation(amount: float) -> void:
	radiation = clampf(radiation - amount, 0.0, 100.0)
	stats_changed.emit(health, stamina, hunger, hydration, radiation)
