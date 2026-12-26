# Fourth Calamity — Multiplayer & Authority Specification

## Mandatory Authority Rule

**The server is the single source of truth.** Clients request actions; servers validate and replicate outcomes.

| Action | Client | Server |
| :--- | :--- | :--- |
| Move | Sends input | Validates & reconciles movement |
| Attack | Requests fire/swing | Traces, checks cooldown/ammo, applies damage |
| Collect | Requests harvest | Validates range, node availability, yields |
| Craft | Requests recipe ID | Verifies ingredients, deducts atomically, grants output |
| Build | Requests placement transform | Checks collision, support, permissions, resources |
| Trade | Requests transfer | Performs atomic DB transaction |
| Save | Requests checkpoint | Commits validated state to Backend API |

## Networking Baseline

- **Tick rate:** 30 Hz (`NetServerMaxTickRate=30` in `Config/DefaultEngine.ini`).
- **Shard cap:** 32 concurrent players initial target (`MaxConcurrentPlayers` in `AFCGameMode`).
- **Replication hygiene:** Never replicate all world actors to every client. Use relevancy distance, update frequency throttling, and `ReplicationGraph` once entity counts grow.
- **Persistent IDs:** Every account, character, settlement, and placed structure owns a server-generated UUID.

## Cross-Server Travel Protocol (Post-Phase 1)

1. Player requests transfer to destination region/shard.
2. Source server validates player is alive/out-of-combat lock.
3. Source server commits character snapshot to Backend API.
4. World Gateway selects destination shard via Redis directory.
5. Backend issues single-use transfer token (TTL in Redis).
6. Destination server verifies token and hydrates character from PostgreSQL.
7. Client connects to destination shard and finalizes handoff.
8. On failure, player recovers from the last committed PostgreSQL snapshot.
