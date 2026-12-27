# Changelog — Fourth Calamity

All notable changes merged into `main` on [ShrawanKumarJi/FourthCalamity](https://github.com/ShrawanKumarJi/FourthCalamity).

## [0.1.0-alpha] — 2026-12-27

### Added
- **PR #1 (Phase 1 & Phase 2 Core):**
  - UE 5.5 project foundation (`FourthCalamity.uproject`, `Config/*.ini`, Game/Editor/Server targets)
  - Modular UE 5.5 C++ (`Core`, `Characters`, `Interaction`, `Survival`, `Gathering`, `Inventory`, `Crafting`, `Building`, `Combat`, `AI`, `Calamity`, `Multiplayer`) — 49 files
  - NestJS + PostgreSQL 16 + Redis 7 Docker Compose backend (`001` & `002` migrations, atomic trades ledger, single-use Redis `GETDEL` shard transfers, Factions, Settlement Permissions, World Events)
  - GitHub Actions CI (`.github/workflows/ci.yml`), `Documentation/`, `.agent/` (5 rule files, 11 role files), `Build/` PowerShell packaging scripts, and `Tests/PHASE1_QA_TEST_PLAN.md`
- **PR #2 (Phase 2 Polish & Offline Prototype):**
  - Settlement `owner`/`builder` authorization (`403` for unauthorized builders), `GET /settlements/:id/structures`, `GET /factions`, `POST /world-events/:id/end`
  - Zero-dependency offline playable 3D prototype (`Prototype/index.html`) + `Prototype/README.md`
- **PR #3 (Phase 3 Vitals, Crafting & Telemetry):**
  - Migration `003_vitals_and_recipes.sql` (persistent survival vitals + server-owned `crafting_recipes`)
  - `PATCH /characters/:id/state`, `GET /crafting/recipes`, `POST /crafting/execute`, `GET /admin/overview`, CORS, UE 5.5 client hooks, and `Documentation/API_REFERENCE.md`
- **PR #4 (Phase 4 Auth & Admin Dashboard):**
  - `GET /auth/session` and `POST /auth/logout` (Redis-backed Bearer token verify/revoke)
  - Offline/Live World Ops Admin Dashboard (`Prototype/admin.html`)
- **PR #5 (Phase 5 Research & Territory Control):**
  - Migration `004_research_and_territory.sql` (`discovery_definitions`, `character_discoveries`, `territory_claims`)
  - `Research` catalog/unlock XP endpoints + `Territories` zone claims (`leader`/`officer` `403` guard)
- **PR #6 (Phase 6 End-to-End Client Sync):**
  - UE 5.5 `RecordDiscovery()` and `ClaimTerritory()` client calls
  - Optional **`API: Offline / LIVE`** sync toggle in `Prototype/index.html`
- **PR #7 & PR #8 (Phase 7 & 8 Low-Spec Godot 4 Vertical Slice):**
  - Godot 4.3+ OpenGL 3 Compatibility client (`Clients/Godot4/`) with survival, gathering, crafting, `2 m` grid building, Calamity Shield, `Infected` AI, Pulse Pistol combat, Radiation Storms, and Godot CI static checks
- **PR #9 (Final VM Polish & Sync):**
  - Wired `[O]` backend sync hotkey in `Clients/Godot4/scripts/player_controller.gd`
  - Updated root `README.md` and added `CHANGELOG.md`
