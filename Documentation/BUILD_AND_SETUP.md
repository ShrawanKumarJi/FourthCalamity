# Fourth Calamity — Build & Setup Guide

## Hardware Tuning Profile (Windows PC)

Current confirmed spec: **Intel i7 CPU** (exact RAM & GPU model not yet confirmed).

`Config/DefaultEngine.ini` uses safe mid-to-high **DirectX 12 + SM6 + Nanite + Software Lumen + Virtual Shadow Maps** defaults (`r.Streaming.PoolSize=2500`, `r.Lumen.HardwareRayTracing=False`). Once you confirm RAM & GPU (Windows: **Task Manager → Performance**), adjust `Config/DefaultEngine.ini`:

| GPU VRAM | Recommended `r.Streaming.PoolSize` | Hardware RT (`r.Lumen.HardwareRayTracing`) | Scalability Target |
| :--- | :--- | :--- | :--- |
| 6 GB (RTX 3050 / similar) | `1500` | `False` | Medium (`@1`–`@2`) |
| 8 GB (RTX 4060 / similar) | `2500` *(current default)* | `False` | High (`@2`) |
| 12 GB (RTX 4070 / similar) | `4000` | Optional (`True` if 60 FPS holds) | High/Epic (`@2`–`@3`) |
| 16–24 GB (RTX 4080/4090) | `6000` | `True` | Epic (`@3`) |

> **RAM guidance:** 32 GB recommended for UE 5.5 + VS 2022; 64 GB ideal for large World Partition maps and simultaneous tooling.

## Windows UE 5.5 Setup

1. Install **Unreal Engine 5.5** via Epic Games Launcher.
   - Note: Building `FourthCalamityServer` (dedicated server target) requires an **Unreal Engine 5.5 source build** from GitHub (`EpicGames/UnrealEngine`, tag `5.5.x`), whereas `FourthCalamityEditor` works with the Launcher build.
2. Install **Visual Studio 2022** with the **Game development with C++** workload (and Windows 10/11 SDK + .NET Desktop Build Tools).
3. Clone this repo and checkout `develop`:
   ```powershell
   git clone <repo-url> FourthCalamity
   cd FourthCalamity
   git checkout develop
   ```
4. Right-click `FourthCalamity.uproject` → **Generate Visual Studio project files**.
5. Open `FourthCalamity.sln` → select **Development Editor | Win64** → Build `FourthCalamityEditor`.
6. Open `FourthCalamity.uproject`. Create `Content/Maps/LV_Ashlands_Prototype` (matching `DefaultEngine.ini` startup map).

## Backend Service Stack (Docker + Node 22)

```bash
cd Backend
cp .env.example .env
docker compose up -d postgres redis
npm install
npm run build
npm test
npm run start:dev
```

API endpoints:
- `GET /api/health` — liveness + PostgreSQL & Redis status
- `POST /api/auth/dev-login` — account upsert & session token (dev/prototype only)
- `POST /api/characters` / `GET /api/characters/:id` — persistent characters
- `GET /api/characters/:id/inventory` / `POST /api/characters/:id/inventory/items` — atomic slot/stack management
- `POST /api/settlements` / `POST /api/settlements/:id/structures` — persistent settlement structures
- `POST /api/shards/heartbeat` / `GET /api/shards?regionId=ashlands` — Redis shard directory
