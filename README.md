# FOURTH CALAMITY

> Persistent-world, third-person sci-fi survival MMO built with **Unreal Engine 5.5** (C++ & Blueprints), **TypeScript/NestJS**, **PostgreSQL**, and **Redis**.

## Production Decisions

| Decision | Specification |
| :--- | :--- |
| Engine | Unreal Engine 5.5 (locked) |
| Platform | Windows PC first (consoles later) |
| Genre | Persistent open-world sci-fi survival MMO |
| Visual Direction | Realistic AAA sci-fi |
| Programming | C++ (core & networking) + Blueprints (designer workflows) |
| Networking | Server-authoritative dedicated servers (target 32 players/instance initially) |
| Backend | TypeScript + NestJS, PostgreSQL, Redis, Docker |
| Starter Map | `LV_Ashlands_Prototype` |

## Repository Structure

```text
FourthCalamity/
├── Config/                  # UE 5.5 engine, game, input, and scalability configs
├── Content/                 # Unreal assets (Characters, Enemies, Environment, Maps, UI...)
├── Source/FourthCalamity/   # UE 5.5 C++ gameplay module & server/client/editor targets
├── Backend/                 # NestJS persistence API, SQL migrations, Docker Compose & tests
├── Documentation/           # GDD, Story, Mechanics, World, Architecture, Multiplayer, DB, Standards
├── Tests/                   # Test plans and automated UE test directories
├── Build/                   # Packaging scripts and build output target
└── .agent/                  # AI agent rules and 10-agent role definitions
```

## Quick Start

### 1. Backend Service Stack (Linux / Docker / Windows)

```bash
cd Backend
cp .env.example .env
docker compose up -d postgres redis
npm install
npm run build
npm test
npm run start:dev
```

Health check: `GET http://localhost:3000/api/health`

### 2. Unreal Engine 5.5 Project (Windows PC)

> **Note:** Unreal Engine 5.5 compilation and editor launch require a Windows 10/11 64-bit PC with UE 5.5, Visual Studio 2022 (Game Development with C++ workload), and a DirectX 12 GPU. The UE 5.5 C++ files in this repository are **scaffolded for UE 5.5** and must be compiled on Windows before opening the editor.

1. Install **Unreal Engine 5.5** via Epic Games Launcher and **Visual Studio 2022** with the *Game development with C++* workload.
2. Right-click `FourthCalamity.uproject` → **Generate Visual Studio project files**.
3. Open `FourthCalamity.sln`, set configuration to **Development Editor** (`Win64`), and build `FourthCalamityEditor`.
4. Launch `FourthCalamity.uproject` and create the `LV_Ashlands_Prototype` level under `Content/Maps/`.
5. For dedicated server builds (requires source-built UE 5.5 engine), select **Development Server** and build `FourthCalamityServer`.

See [Documentation/BUILD_AND_SETUP.md](Documentation/BUILD_AND_SETUP.md) for full details.

## Branch Strategy

- `main` — stable baseline
- `develop` — active integration branch (all Phase 1 tasks branch from and merge here)
- `feat/<task-id>-<short-name>` — individual task branches / worktrees
