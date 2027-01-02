# FOURTH CALAMITY

> Persistent-world, third-person sci-fi survival MMO built with **Unreal Engine 5.5** (C++ & Blueprints), a **TypeScript/NestJS + PostgreSQL 16 + Redis 7** backend, an offline **3D browser prototype & Admin Dashboard**, and a **low-spec Godot 4** starter client.

## What's Inside (Released `v0.4.0-alpha` + Phase 30 PR #30 · see [CHANGELOG.md](CHANGELOG.md))

| Component | Path | Status |
| :--- | :--- | :--- |
| **UE 5.5 C++ Project** | `FourthCalamity.uproject`, `Source/FourthCalamity/`, `Config/` | **55 C++ files** (incl. `FCPowerGrid`, `FCFaction`, `FCStoryProgression`, **Redis presence**; static checks passing in CI; compile on UE 5.5 Windows PC) |
| **Backend Persistence API** | `Backend/` | **34 REST endpoints** (incl. Redis shard presence), 4 SQL migrations (`001`–`004`), JWT/EOS `/auth/exchange`, `SessionGuard`, CORS allowlist, rate limiter, structured JSON logs (`X-Request-Id`), Docker Compose, `18/18` unit tests + dual-mode live Postgres/Redis integration tests |
| **GitHub Actions CI** | `.github/workflows/ci.yml` | Automated UE 5.5 + Godot 4 (`ExtResource`/`SubResource`/`load_steps`) static checks + Backend build/unit/integration/strict-auth tests on every push/PR |
| **Offline 3D Prototype** | `Prototype/index.html`, `Prototype/assets/` | Zero-dependency (`332 KB` offline AI art): **4 AI Anime/Realistic Human presets + Face Photo upload + HUD Portrait**, **World & Transit Fast-Travel Hub**, **Roads, Maglev Train, Airport/VTOL, Village Home, Crystal Mine, Fruit Orchard & Medicinal Bio-Aloe**, **Live Co-Op**, **3 regions**, **7 Chapters + 3 Endings**, **4 Factions**, **Power Grid**, **SFX**, **`Colossus` Boss**, Save/Load v2 |
| **World Ops Admin Dashboard** | `Prototype/admin.html` | Live KPI telemetry, Redis shard directory, Calamity event triggers, immutable ledger (with Demo Mode & optional `X-Server-Key`) |
| **Low-Spec Godot 4 Client** | `Clients/Godot4/` | OpenGL 3 Compatibility **full vertical slice** (`~100 MB` engine) w/ **3 regions**, **dynamic sky/fog/storm atmosphere**, **Territory Relays**, **7 Chapters + 3 Endings**, **Power Grid + Turrets + Hydro**, **4 Factions (`[J]`)**, **`Stalker` + `Colossus` Boss (`[U]`)**, **Redis presence (`[O]`)**, & **`K`/`L` save v3** |
| **Docs & AI Agent Specs** | `Documentation/`, `.agent/` | Full GDD, story, world design, **[WORLD_ASSETS_PIPELINE.md](Documentation/WORLD_ASSETS_PIPELINE.md)**, API reference, dedicated server guide, 5 rules & 11 agent role files |
| **Packaging & QA** | `Build/`, `Tests/` | Windows client, dedicated server, 2-client test PowerShell scripts + Phase 1 QA matrix |

## Quick Start

### 1. Play Immediately (Zero Install — Any Laptop)
Double-click [`Prototype/index.html`](Prototype/index.html) (or [`Prototype/admin.html`](Prototype/admin.html) for the World Ops dashboard). Works 100% offline.

### 2. Run the Backend Stack (Docker Compose)
```bash
cd Backend
cp .env.example .env
docker compose up -d --build --wait
npm install && npm run build && npm test
RUN_INTEGRATION_TESTS=1 npm run test:integration
```
Full endpoint list: [Documentation/API_REFERENCE.md](Documentation/API_REFERENCE.md).

### 3. Low-Spec Native Engine (`Clients/Godot4/`)
Open `Clients/Godot4/project.godot` in **Godot 4.3+** and press `F5`. See [Clients/Godot4/README.md](Clients/Godot4/README.md).

### 4. Unreal Engine 5.5 Project (Windows PC / Cloud GPU)
Requires UE 5.5, Visual Studio 2022 (*Game development with C++*), and a DX12 SM6 GPU (`16–32 GB RAM` recommended). See [Documentation/BUILD_AND_SETUP.md](Documentation/BUILD_AND_SETUP.md) and [Documentation/DEDICATED_SERVER_GUIDE.md](Documentation/DEDICATED_SERVER_GUIDE.md).

## Branch Strategy
- `main` — stable, CI-verified releases
- `develop` — active integration branch (PRs merge into `main`)
