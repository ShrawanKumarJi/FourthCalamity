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
| `E` | Harvest resource node or scan yellow **Discovery Beacon** (`+50 XP`) |
| `C` *(outside Build Mode)* | Craft **Calamity Shield** (`4 Scrap`) |
| `B` | Toggle `2 m` grid Build Mode (`Z` Floor, `X` Wall, `C` Shield, `F` place) |
| `G` / `T` | Fire Pulse Pistol (`25` dmg) / Reload (`12/12`) |
| `1` / `2` / `3` | Consume Ration / Water / Anti-Rad |
| `K` / `L` | Save / Load local state (`user://fourth_calamity_save.json` — vitals, XP, inventory, discoveries, structures) |
| `O` | Sync survival vitals & unlocked discoveries to `Backend/` API (`http://127.0.0.1:3000/api`) |

## Included Scripts
- `scripts/player_controller.gd` — Full vertical slice controller (interaction, discovery XP, crafting, building, combat, storms, local save/load)
- `scripts/survival_system.gd` — Health, Stamina, Hunger, Hydration, Radiation, Calamity Shield check
- `scripts/resource_node.gd` — Finite harvests, depletion hide, timed respawn
- `scripts/discovery_node.gd` — One-time lore/research beacon matching `Backend/` seeded `log_shelter_zero` (`+50 XP`)
- `scripts/inventory_and_crafting.gd` — Slot/count inventory & starter recipes matching `Backend/`
- `scripts/building_system.gd` — `2 m` grid snap, occupancy check, working Calamity Shield radius (`4.6 m`), serialize/load helpers
- `scripts/infected_enemy.gd` — Patrolling `Infected` AI (`Patrol` → `Chase` → `Attack` → `Dead` + loot)
- `scripts/backend_client.gd` — `HTTPRequest` integration with NestJS `Backend/` (login, character, vitals, `record_discovery`)
