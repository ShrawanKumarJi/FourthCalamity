# Fourth Calamity — Low-Spec Godot 4 Client Starter

A lightweight native **Godot 4.3+ (`gl_compatibility` / OpenGL 3)** client tailored for older laptops (**4 GB RAM / 1 GB VRAM**, e.g., Intel i7-4702MQ + Radeon HD 8600/8700M) where Unreal Engine 5.5 cannot run. Shares the **exact same `Backend/` API** as the UE 5.5 AAA project.

## Quick Start (Windows / Linux)
1. Download **Godot 4.3+** (~100 MB, no installer needed) from [godotengine.org](https://godotengine.org/download/).
2. Open Godot → **Import** → select `Clients/Godot4/project.godot`.
3. Press **Play (`F5`)** to enter the Ashlands starter scene (`WASD` move, mouse look, `Space` jump, `E` harvest scrap, `Esc` free cursor).

## Included Scripts
- `scripts/player_controller.gd` — Movement, mouse look, `3.5 m` interaction raycast, `0.35 s` cooldown guard
- `scripts/survival_system.gd` — Health, Stamina, Hunger, Hydration, Radiation, Calamity Shield flag
- `scripts/resource_node.gd` — Harvest limits, depletion hide, timed respawn
- `scripts/backend_client.gd` — `HTTPRequest` integration (`dev_login`, `create_character`, `save_character_state` → `http://127.0.0.1:3000/api`)
