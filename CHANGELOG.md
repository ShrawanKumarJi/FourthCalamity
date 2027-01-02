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

## [0.2.0-alpha] — 2027-01-02
*Tagged release on `main` @ `b33592f` ([v0.2.0-alpha](https://github.com/ShrawanKumarJi/FourthCalamity/releases/tag/v0.2.0-alpha)).*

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
- **PR #18 (Phase 18 Smart Label Declutter, Story Compass & Convergence Monolith):**
  - Added **smart 3D floating label queue** (`queueLabel` / `flushLabels`): dark pill backdrops, distance fade, viewport clamping, top-left HUD / bottom-right radar safe-zone culling, and collision nudging
  - Added **top-center Story Objective Waypoint Compass** (`◀ / ▲ / ▶`) driven by camera basis vectors (`cam.fx`/`cam.fz`/`cam.rx`/`cam.rz`), tracking `Prologue → Ch 6` across all 3 regions and guiding through portals
  - Fixed **The Convergence** landmark (replacing the inherited `BROKEN METRO` arch with dedicated obsidian/violet monolith pillars + pulsing crossbeam) and upgraded the **`SILENT CORE NEXUS`** to a towering floating crystal obelisk with dual energy rings
- **PR #19 (Phase 19 Godot 4 Vertical-Slice Parity — Power Grid, Factions & Story Tracker):**
  - Added **Settlement Power Grid** (`+6 kW` baseline, `+10 kW` **Solar Panel `[V]`**, `-4 kW` **Shield**, `-3 kW` **Auto-Turret `[Y]`**, `-2 kW` **Hydroponics Pod `[H]`**) with brownout gating (`is_point_shielded` & automation pause when load exceeds production)
  - Added **4 GDD Factions** (`[J]` cycle) with live perks (**Vanguard** `+5 Dmg`, **Genesis** `-30% RAD`, **Outlanders** `+1 Scrap`, **Ascended** `+25% XP`)
  - Added **Main Story Progression** (`Prologue → Ch 4`, `+40 XP` per milestone) and **Survivor Rank** HUD readout persisted in local JSON **`save v2`** (backward-compatible with `v1`)
- **PR #20 (Phase 20 UE 5.5 C++ Parity — Power Grid, Factions & Story Progression):**
  - Added **`UFCPowerGridComponent`** (`Building/FCPowerGridComponent.h/.cpp`): server-authoritative replicated `+6 kW` baseline, `+10 kW` Solar, `-4 kW` Shield, `-3 kW` Turret, `-2 kW` Hydroponics, `OnPowerGridChanged` delegate
  - Added **`UFCFactionComponent`** (`World/FCFactionComponent.h/.cpp`): `EFCFaction` (4 GDD factions), validated `Server_SelectFaction` RPC, active perk getters (`+5.0f` dmg, `0.7f` RAD, `+1` scrap, `1.25f` XP)
  - Added **`UFCStoryProgressionComponent`** (`World/FCStoryProgressionComponent.h/.cpp`): `Prologue → Ch 6`, `EFCEndingChoice` (3 endings), validated `Server_ChooseEnding` RPC (`+250` base XP on first choice), `GetSurvivorRank()` (`Survivor → Architect`)
  - Added `"World/"` to local `#include` validation in `.github/workflows/ci.yml` (`55` total C++ files)
- **PR #21 (Phase 21 UE 5.5 Gameplay Wiring — Faction Perks & Story Hooks):**
  - Attached **`UFCFactionComponent`** and **`UFCStoryProgressionComponent`** subobjects + Blueprint-pure getters onto **`AFCPlayerCharacter`**
  - Wired **Genesis Collective** radiation multiplier (`0.7x`) into `UFCSurvivalComponent::UpdateSurvival()`
  - Wired **Outlanders** scrap bonus (`+1` for `scrap_metal`) and `RecordHarvest(1)` into `AFCResourceNode::Interact_Implementation()`
  - Wired **Vanguard** weapon damage bonus (`+5.0f`) into `AFCWeaponBase::Server_Fire_Implementation()`
- **PR #22 (Phase 22 Godot 4 Enemy Roster — Stalker, Colossus World Boss & Overcharged Pulse):**
  - Extended `InfectedEnemy` (`Clients/Godot4/scripts/infected_enemy.gd`) with `enemy_kind` (`infected`, `stalker`, `boss`), **`Ashlands Colossus`** `Charge → Shockwave Slam` (`4.8 m`), `Enraged` `<50% HP` phase, `bonus_loot` (`calamity_core`), and `xp_reward` (`25 / 30 / 150 XP`)
  - Added Tier-5 `calamity_core` and `overcharge` recipe (`4 Scrap + 1 Core → +15` perm damage via **`[U]`** hotkey), Boss HP/SLAM HUD line, and enemy-specific kill rewards in `player_controller.gd`

## [0.3.0-alpha] — 2027-01-02
*Tagged release on `main` @ `f1d6490` ([v0.3.0-alpha](https://github.com/ShrawanKumarJi/FourthCalamity/releases/tag/v0.3.0-alpha)).*

- **PR #23 (Phase 23 Live Co-Op Shard Presence — Redis API & Browser Multi-Tab Co-Op):**
  - Added authenticated **`POST /api/shards/:shardId/presence`** and **`GET /api/shards/:shardId/presence`** endpoints (`ShardsController` / `ShardsService`) backed by Redis TTL (`15 s`) with automatic stale-member pruning (`34` REST endpoints, `18/18` unit tests)
  - Added dual-mode **Co-Op Presence** in `Prototype/index.html`: zero-server multi-tab co-op via **`BroadcastChannel`** (syncs positions, factions, regions, & Territory Relay claims) + online Redis polling when **`API: LIVE`** is enabled
  - Renders remote survivors as faction-colored 3D pawns with floating nameplates, radar minimap dots, and a live **`Co-op: N`** header badge
- **PR #24 (Phase 24 Co-Op Ping Beacons, Storm Sync, API Docs & Godot Presence Client):**
  - Added **`[P]` tactical Co-Op Ping Beacons** (3D vertical glowing column, `[PING]` label, pulsing radar ring, `10 s` lifetime) and **shared Calamity Storm sync** across `BroadcastChannel` tabs in `Prototype/index.html`
  - Wired `send_presence()` and `fetch_presence()` (with `GET` support in `_send_json()`) into `Clients/Godot4/scripts/backend_client.gd`
  - Documented `POST / GET /api/shards/:shardId/presence` and `PRESENCE_TTL_SECONDS` in `Documentation/API_REFERENCE.md`
- **PR #25 (Phase 25 Squad Quick-Comms & Godot Live Presence Loop):**
  - Added **Squad Quick-Comms** (`#chatInput`, `#chatSendBtn`, `Enter` submit, and 3 quick radio presets) under Server Authority Log in `Prototype/index.html`, broadcast across `BroadcastChannel` co-op tabs with `INPUT`/`TEXTAREA` hotkey guard
  - Wired `backend.send_presence()`, `backend.fetch_presence()`, and `_peer_count` (`Co-op %d` HUD readout) into `Clients/Godot4/scripts/player_controller.gd` on `[O]` sync
- **PR #26 (Phase 26 UE 5.5 Redis Shard Presence — Full 3-Client Parity):**
  - Added `SendPresence()`, `FetchPresence()`, and `OnPresenceResponse` (plus body-less `GET` handling in `SendJson()`) to `UFCBackendClientSubsystem` so UE 5.5 joins the same Redis presence pool as the browser prototype and Godot 4 client

## [0.4.0-alpha] — 2027-01-02
*Tagged release on `main` @ `b78168e` ([v0.4.0-alpha](https://github.com/ShrawanKumarJi/FourthCalamity/releases/tag/v0.4.0-alpha)).*
- **PR #27 (Phase 27 Godot 4 Full 3-Region, Territory Relays & 3-Ending Parity):**
  - Added `Clients/Godot4/scripts/world_landmark.gd` (`WorldLandmark`): runtime interactable **Territory Relays** (`rust_district`, `metro_hub`, `+100 XP` first capture), **Region Portals** (`ashlands ↔ broken_metro ↔ convergence`), and **Silent Core Nexus** (keeps `main.tscn` `load_steps=22` unchanged)
  - Expanded Godot Story Tracker to all **7 chapters (`Prologue → Ch 6`)**, suppressed storm radiation outside `ashlands`, added `[1]/[2]/[3]` ending selection (**Preserve / Adapt / Cooperate**, `+250 XP` on first choice), and bumped local save to **`version: 3`** (backward-compatible with `v1` & `v2`)
- **PR #28 (Phase 28 Godot 4 Dynamic Regional Sky, Fog & Storm Atmosphere):**
  - Added runtime `WorldEnvironment` + `DirectionalLight3D` atmosphere controller (`_setup_atmosphere()` / `_apply_atmosphere()`) in `Clients/Godot4/scripts/player_controller.gd` shifting sky, fog density/color, and sunlight across **Ashlands (Calm)**, **Ashlands (Radiation Storm amber haze)**, **Broken Metro (subterranean teal)**, and **The Convergence (cosmic violet)** — keeping `main.tscn` (`load_steps=22`) untouched

## [0.5.0-alpha] — Unreleased
- **PR #29 (Phase 29 Anime/Human Avatar Creator, Face Photo Upload & Detailed Buildings/Dungeons):**
  - Added **Character & Identity Creator** (`#avatarBtn`, `#avatarOverlay`, live animated `#avatarPreviewCanvas`) in `Prototype/index.html` with **Anime Sci-Fi** and **Human Tactical** presets, **5 hair styles**, **22 color swatches** (skin, hair, armor, eyes/visor), **Callsign**, **`localStorage` persistence (`fourth_calamity_avatar_v1`)**, and compact **`BroadcastChannel` avatar profile sync**
  - Added **on-device Face Photo upload** (resized locally to `96×96` JPEG, never uploaded to any server) with `Clear Face Photo` control and guarded `drawImage` rendering
  - Replaced plain-box world geometry with articulated **player & co-op avatars** (`walkPhase` stride, flowing faction cape, pauldrons, backpack thrusters, held Pulse Pistol), articulated **`Infected` / `Ash Stalker` / `Ashlands Colossus` World Boss**, multi-tier **`Shelter Zero Bunker`**, ribbed **`Broken Metro — Sector 4`** dungeon tunnel arches, **`The Convergence Sanctum`**, upgraded base structures, clustered resource wrecks, waving Relay flags, stargate portals, and beacon masts
  - Verified with DOM ID audit (`98/82`, `0` missing), `node --check`, Node VM rendering test (`14,074` draw calls, `0` `NaN`/`Infinity` coords), and headless Chromium visual verification (`0` console errors)
  - Documented the **MetaHuman / VRoid (`.vrm`) / Character Creator / Meshy** full 3D rigged asset import pipeline in `Prototype/README.md`
- **PR #30 (Phase 30 AI Character Portraits, Living Town, Transit Hub, Gardens & Master Asset Pipeline):**
  - Generated & optimized **6 offline AI assets** in `Prototype/assets/` (`332 KB` total): **4 character presets** (`anime_vanguard.jpg`, `anime_genesis.jpg`, `human_ranger.jpg`, `human_medic.jpg`) and **2 wide concept murals** (`world_city_hub.jpg`, `world_transit_hub.jpg`)
  - Added **live circular AI/Photo Portrait badge** inside the top-left Survival HUD (`#hudAvatarImg`), 4-card AI Preset selector inside `#avatarOverlay`, and `#worldBtn` / **`#worldOverlay` ("Ashlands Republic — Living World, Transit & Asset Atlas")** with **6 Fast-Travel Teleportation Center buttons**
  - Expanded Ashlands with **paved asphalt road + streetlights**, **live moving Maglev Train**, **Airport / VTOL Dropship Pad**, **Dead City skyline towers**, **Survivor Village Home**, **Iron & Crystal Mine + ore cart (`[E]` mine `+4 Scrap, +1 Anti-Rad`)**, **Teleportation Center dome**, **Botanical Fruit Orchard (`Ash Apple`, `Bio-Citrus` → `+22 Hun, +15 Hyd, +1 Ration`)**, and **Medicinal Bio-Aloe bed (`+25 HP, -20 RAD, +1 Anti-Rad`)**
  - Added **`Documentation/WORLD_ASSETS_PIPELINE.md`** mapping every requested real-life asset category (humans, AI anime, cities, villages, towns, countries, dungeons, mines, roads, airports, metro, trains, teleportation centers, gardens, fruits, medicinal herbs, player property, and activities) to **UE 5.5 & Godot 4** tools and folders
  - Verified via DOM ID audit (`105/89`, `0` missing), offline asset audit (`6/6`), `node --check`, Node VM render test (`19,854` draw calls, `0` `NaN`/`Infinity` coords), and headless Chromium visual verification (`0` console errors)
