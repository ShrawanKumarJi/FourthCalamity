# Fourth Calamity — Low-Spec Godot 4 Client (Vertical Slice)

A lightweight native **Godot 4.3+ (`gl_compatibility` / OpenGL 3)** client tailored for older laptops (**4 GB RAM / 1 GB VRAM**, e.g., Intel i7-4702MQ + Radeon HD 8600/8700M) where Unreal Engine 5.5 cannot run. Shares the **exact same `Backend/` API** and core gameplay rules as the UE 5.5 AAA project.

## Quick Start (Windows / Linux)
1. Download **Godot 4.3+** (~100 MB, no installer needed) from [godotengine.org](https://godotengine.org/download/).
2. Open Godot → **Import** → select `Clients/Godot4/project.godot`.
3. Press **Play (`F5`)**.

## Controls
| Key | Action |
| :--- | :--- |
| `WASD` / Mouse / `Space` | Move / Look / Jump (`Esc` frees cursor) |
| `E` | Harvest node, scan **Discovery Beacon** (`+50 XP`), claim **Territory Relay** (`+100 XP`), enter **Region Portal**, or open **Silent Core Nexus** (`1/2/3` endings) |
| `C` / `V` / `Y` / `H` *(outside Build)* | Craft **Shield** / **Solar** (`+10 kW`) / **Turret** (`-3 kW`) / **Hydro** (`-2 kW`) |
| `B` | Toggle `2 m` grid Build Mode (`Z` Floor, `X` Wall, `C` Shield, `V` Solar, `Y` Turret, `H` Hydro, `F` place) |
| `J` | Cycle **Faction Allegiance** (`The Vanguard` `+5 Dmg`, `Genesis Collective` `-30% RAD`, `The Outlanders` `+1 Scrap`, `The Ascended` `+25% XP`) |
| `G` / `T` | Fire Pulse Pistol (`25` dmg, `+5` Vanguard, `+15` per Overcharge) / Reload (`12/12`) |
| `U` | Craft **Overcharged Pulse** (`4 Scrap + 1 Calamity Core → +15` perm damage) |
| `1` / `2` / `3` | Consume Ration / Water / Anti-Rad *(or choose **Preserve / Adapt / Cooperate** at the Nexus)* |
| `K` / `L` | Save / Load local state (`v3`: `user://fourth_calamity_save.json` — vitals, XP/rank, faction, region, relays, ending, story chapters, inventory, discoveries, structures) |
| `O` | Sync survival vitals, unlocked discoveries, & **Redis shard presence** (`Co-op N` HUD readout) to `Backend/` API (`http://127.0.0.1:3000/api`) |

## Included Scripts
- `scripts/player_controller.gd` — Full vertical slice controller (interaction, discovery XP/Rank, **4 Factions w/ perks**, **3 Regions w/ dynamic sky/fog/lighting**, **Story Tracker `Prologue → Ch 6`**, **3 Endings**, crafting, **Overcharged Pulse `[U]`**, Boss HUD readout, building, combat, storms, **v3 local save/load**)
- `scripts/world_landmark.gd` — Runtime interactable **Territory Relays** (`rust_district`, `metro_hub`), **Region Portals** (`ashlands ↔ broken_metro ↔ convergence`), and **Silent Core Nexus**
- `scripts/survival_system.gd` — Health, Stamina, Hunger, Hydration, Radiation, **powered** Calamity Shield check
- `scripts/resource_node.gd` — Finite harvests, depletion hide, timed respawn
- `scripts/discovery_node.gd` — One-time lore/research beacon matching `Backend/` seeded `log_shelter_zero` (`+50 XP`)
- `scripts/inventory_and_crafting.gd` — Slot/count inventory & starter + **Power Grid** + **Overcharged Pulse** (`calamity_core`) recipes
- `scripts/building_system.gd` — `2 m` grid snap, occupancy check, **Power Grid (`+6 kW` base, `+10 kW` Solar, brownout gating)**, **Auto-Turret** (`9.5 m`, `18` dmg), **Hydroponics Pod** (`+1 Ration / 25 s`), working Calamity Shield radius (`4.6 m`), serialize/load helpers
- `scripts/infected_enemy.gd` — Enemy AI supporting **`infected`** (`75 HP`), **`stalker`** (`60 HP`, fast), and **`boss`** (**Ashlands Colossus**, `320 HP`, `Charge → Shockwave Slam`, `Enraged <50% HP`, drops **`calamity_core`** + `+150 XP`)
- `scripts/backend_client.gd` — `HTTPRequest` integration with NestJS `Backend/` (login, character, vitals, `record_discovery`, **`send_presence` / `fetch_presence`**)
