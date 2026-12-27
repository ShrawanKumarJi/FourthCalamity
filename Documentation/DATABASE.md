# Fourth Calamity — Database & Persistence Design

## Storage Split

- **PostgreSQL 16** — durable source of truth (accounts, characters, inventory, settlements, structures, factions, transaction ledger).
- **Redis 7** — ephemeral state (session tokens, cross-server transfer tokens, active shard heartbeats, rate limits).

## Initial Schema

Defined in `Backend/migrations/001_initial_schema.sql`:

| Table | Purpose |
| :--- | :--- |
| `accounts` | Permanent player accounts (`id`, unique `provider_id`) |
| `characters` | Character stats, region, last committed world coordinates |
| `player_inventory` | Unique `(character_id, slot_index)` stacks with positive quantity check & JSONB metadata |
| `settlements` | Player-owned settlement records per region |
| `settlement_structures` | Modular placed structures with JSONB transform, health, and state data |
| `factions` | Unique faction definitions |
| `faction_members` | `(faction_id, character_id)` membership and role |

### Migration `002_economy_and_transfer.sql`

| Table | Purpose |
| :--- | :--- |
| `item_transactions` | Immutable double-entry ledger with unique `idempotency_key` (replay & dupe prevention) |
| `settlement_permissions` | Shared settlement access (`owner`, `builder`, `member`) |
| `world_events` | Regional calamity phase & event history |

### Migrations `003_vitals_and_recipes.sql` & `004_research_and_territory.sql`

| Table / Change | Purpose |
| :--- | :--- |
| `characters` *(columns)* | Added `health`, `stamina`, `hunger`, `hydration`, `radiation` (`0..100`) |
| `crafting_recipes` | Server-owned recipe catalog seeded with starter recipes |
| `discovery_definitions` | Server-owned lore, anomaly, bio-sample, and blueprint catalog |
| `character_discoveries` | Idempotent per-character discovery unlocks |
| `territory_claims` | Faction control of strategic zones per region |

## Transactional Rules

1. Never write per-frame movement updates to PostgreSQL; commit on interval snapshots, logout, shard transfer, and critical actions.
2. Item grants, crafting deductions, and player-to-player trades must execute inside a PostgreSQL transaction.
3. Prevent duplication and replay attacks with idempotency keys / transaction ledgers (planned in `002_ledger_and_permissions.sql`).
4. Enforce `CHECK (quantity > 0)` and foreign key integrity at the database layer.

## Redis Key Conventions

| Key Pattern | TTL | Value |
| :--- | :--- | :--- |
| `session:<token>` | 24h | JSON `{ accountId, characterId }` |
| `transfer:<token>` | 60s | Single-use handoff payload |
| `shard:<shardId>` | 30s | Heartbeat JSON `{ regionId, host, port, playerCount, maxPlayers }` |
| `shards:region:<regionId>` | - | Redis Set of active `shardId` values |
