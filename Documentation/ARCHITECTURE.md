# Fourth Calamity — Technical Architecture

## High-Level System Topology

```mermaid
flowchart LR
    Client["Unreal PC Client"] --> Auth["Auth / EOS Connect"]
    Client --> Gateway["World Gateway / Matchmaking"]
    Gateway --> Dir["Redis Server Directory"]
    Client --> DS1["Dedicated Server: Ashlands A"]
    Client --> DS2["Dedicated Server: Ashlands B"]
    DS1 --> API["Backend API (NestJS)"]
    DS2 --> API
    API --> PG[("PostgreSQL")]
    API --> Redis[("Redis")]
    API --> Obs["Monitoring / Telemetry"]
```

## Separation of Responsibilities

1. **Unreal Engine 5.5 Dedicated Servers** — movement authority, combat, AI, construction validation, harvesting, survival tick, local world events.
2. **Backend API (`Backend/`, TypeScript + NestJS)** — identity verification, character records, atomic inventory & currency persistence, settlements, factions, shard directory.
3. **PostgreSQL** — durable relational persistence (transactional records & periodic snapshots; never per-tick movement writes).
4. **Redis** — ephemeral session tokens, transfer tokens, shard heartbeat directory, hot caches.
5. **Object Storage (future)** — database backups and versioned config bundles.

## Unreal Engine 5.5 Core Stack

- **C++** (`Source/FourthCalamity/`) — core gameplay, replication, server authority.
- **Blueprints** (`Content/`) — designer configuration, UI layout, VFX wiring.
- **Enhanced Input** — action/context-based input ready for PC + future console controllers.
- **World Partition** — streaming inside a single server shard (not global MMO sharding by itself).
- **Data Assets (`UPrimaryDataAsset`)** — items, recipes, structures, weapons.
- **Gameplay Tags** — statuses, hazards, item categories.
- **Common UI** — controller-ready menu architecture.
- **Replication Graph** — network relevancy scaling beyond Phase 1.
- **Niagara** — storms, anomalies, combat VFX.

## C++ Module Layout (`Source/FourthCalamity/`)

```text
Core/          AFCGameMode, AFCGameState, AFCPlayerController
Characters/    AFCPlayerCharacter, UFCCharacterMovementComponent
Interaction/   (Phase 1 Task 003)
Survival/      (Phase 1 Task 004)
Inventory/     (Phase 1 Task 006)
Gathering/     (Phase 1 Task 005)
Crafting/      (Phase 1 Task 007)
Building/      (Phase 1 Task 008)
Combat/        (Phase 1 Task 011)
AI/            (Phase 1 Task 010)
World/         (World events / shard metadata)
Calamity/      (Calamity manager & storm states)
Multiplayer/   (Relevancy, Replication Graph, backend client)
UI/            (CommonUI / UMG HUD widgets)
```
