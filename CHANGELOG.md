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
- **PR #10 (Phase 10 Security & Session Enforcement Hardening):**
  - Global `SessionGuard` (`AUTH_ENFORCEMENT=optional|strict`, forced `strict` when `NODE_ENV=production`) with `@Public()` and `@RequireServerKey()` decorators and timing-safe `X-Server-Key` comparison
  - Env-gated `CORS_ALLOWED_ORIGINS` allowlist + HTTP security headers (`nosniff`, `DENY`, `no-referrer`)
  - Auth header support wired into UE 5.5 `UFCBackendClientSubsystem` (`SetServerApiKey`, `SetSessionToken`), `Prototype/index.html` (`Authorization: Bearer`), and `Prototype/admin.html` (optional `X-Server-Key` toolbar input)
  - Expanded unit tests (`11/11`) and strict-auth live integration tests in `Backend/` and GitHub Actions CI
- **PR #11 (Phase 11 Observability, Rate Limiting & Godot 4 Save/Load + Discoveries):**
  - Zero-dependency `createRateLimiterMiddleware()` (`429`, `X-RateLimit-*`, `Retry-After`) and `createRequestLoggerMiddleware()` (structured JSON logs + sanitized `X-Request-Id`)
  - Godot 4 `DiscoveryNode` (`log_shelter_zero`, `+50 XP`) wired to `BackendClient.record_discovery()`, plus `K`/`L` local JSON save/load (`user://fourth_calamity_save.json`) restoring vitals, XP, ammo, inventory, discoveries, and placed structures
  - Extended CI Godot 4 checks (`ExtResource`, `SubResource`, `load_steps`) and unit tests (`13/13`)
- **PR #12 (Phase 12 Production JWT/EOS Auth Exchange Adapter):**
  - Zero-dependency `JwtVerifier` (`Backend/src/auth/jwt-verifier.ts`) supporting `RS256` (cached JWKS URL or inline PEM) and `HS256` via Node `crypto`, rejecting `alg: none` and algorithm confusion, enforcing `sub`/`exp`/`nbf`/`iss`/`aud`, and failing closed (`503`) when unconfigured
  - `POST /api/auth/exchange` (`@Public()`) exchanges verified external ID tokens for Redis-backed `sessionToken`s (works in `NODE_ENV=production` where `dev-login` is disabled)
  - Expanded unit tests (`17/17`) and live strict-auth CI verification of `/api/auth/exchange`
- **PR #13 (Phase 13 Ashlands Gameplay Expansion — Discovery Beacons, Lore Codex, Radar & 3D/Storm Fixes):**
  - **Fixed pre-existing 3D rendering bug** in `Prototype/index.html` (`getCamera()` missed `pitch: player.pitch`, causing `NaN` `sy` vertices across the entire 3D scene)
  - Fixed Radiation Storm bug so unshielded players actually take `+6 RAD/sec` during storms (plus amber atmospheric storm tint & drifting yellow ash)
  - Added 4 interactive gold Discovery Beacons matching `004_research_and_territory.sql` (`log_shelter_zero`, `signal_broken_metro`, `sample_crimson_basin`, `bp_calamity_shield` w/ bonus Calamity Shield kit) with concise overhead labels
  - Added **Ashlands Research & Lore Codex** panel with audio-log reader, **XP (`0/520`)**, **Survivor Rank** (`Survivor` → `Architect`), Save/Load `v2`, inline SVG favicon, and optional `/api/research/discover` sync
  - Added circular **Tactical Ashlands Radar Minimap** drawn inside the 3D canvas
- **PR #14 (Phase 14 Living Settlements Power Grid, Automation & Web Audio SFX):**
  - Added **Settlement Power Grid** (`+6 kW` Shelter Zero base, `+10 kW` **Solar Panel `[V]`**, `-4 kW` **Calamity Shield**, `-3 kW` **Auto-Turret `[Y]`**, `-2 kW` **Hydroponics Pod `[H]`**) with live brownout shutoff & recovery
  - Powered **Auto-Turrets** acquire and fire cyan laser beams at `Infected` within `9.5 m` (`18` dmg, `+3 scrap` on kill)
  - Powered **Hydroponics Pods** grow `+1 Ration Pack` every `25 s`
  - Added zero-dependency procedural **Web Audio SFX** engine with `SFX: ON / OFF` toggle (Pulse Pistol, turret, build, craft, discovery chime, storm alarm, Geiger counter clicks)
- **PR #15 (Phase 15 Ash Stalker & Ashlands Colossus World Boss):**
  - Added fast **Ash Stalker** ambush hunter (`60 HP`, `3.2 m/s`, `10.5 m` aggro, `+5 Scrap`, `+30 XP`)
  - Added towering **Ashlands Colossus** World Boss (`320 HP`) with glowing **magenta Weak-Point Core (`1.6×` crit)**, dynamic Boss Health Bar HUD, dodgable **`Charge → Shockwave Slam`** (`4.8 m` warning ring), and **`Enraged`** phase below `50%` HP
  - Added Tier-5 **Calamity Core** drop (`+15 Scrap, +1 Core, +150 XP`) and **Overcharged Pulse** crafting upgrade (`4 Scrap + 1 Core → +15` permanent weapon damage, persisted in Save/Load v2)
- **PR #16 (Phase 16 Factions, Territory Relays & Broken Metro Portal):**
  - Added 4 selectable GDD factions with active perks (**The Vanguard** `+5` dmg, **Genesis Collective** `-30%` RAD, **The Outlanders** `+1` scrap/harvest, **The Ascended** `+25%` XP)
  - Added claimable **Territory Relay Flags** (`rust_district`, `metro_hub`) awarding `+100 XP` on first capture with faction-colored beacons & radar triangles
  - Added second playable subterranean region (**Broken Metro — Sector 4**) accessible via **`METRO PORTAL`** / **`SURFACE LIFT`**, sheltered from surface storms, with high-yield scrap nodes, 2 `Metro Stalkers`, and region-scoped base structures/power grid
- **PR #17 (Phase 17 Main Story Mission Tracker & The Convergence 3-Ending Finale):**
  - Added **Main Story Progression** panel tracking all 7 GDD chapters (**Prologue: Awakening** → **Ch 6: The Truth**, `+40 XP` per milestone, persisted in Save/Load v2 with backward-compatible defaults)
  - Added **`CONVERGENCE RIFT`** portal in Broken Metro leading to the 3rd endgame region (**The Convergence**): cosmic violet sky/grid, pulsing **`SILENT CORE NEXUS`** ground ring, **`CONVERGENCE RADAR`** minimap label, `Calamity Alloy` & `Convergence Injector` nodes, **`Convergence Sentinel`**, and **`METRO LIFT`** return portal
  - Added **Chapter 6 3-Ending Finale Modal** (**Preserve Humanity**, **Adapt Biology**, **Cooperate**), awarding `+250 XP` on first selection with **Continue Exploring** and **Play Again** actions
