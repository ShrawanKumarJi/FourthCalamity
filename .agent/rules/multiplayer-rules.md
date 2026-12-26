# Fourth Calamity — Multiplayer & Replication Rules

- **Server is authoritative.** Clients send input or action requests; servers validate and replicate outcomes.
- Clients may **never** grant items, modify currencies, calculate final damage, or spawn permanent structures independently.
- Guard server-only logic with `HasAuthority()`; mark server RPCs with `_Validate` and `_Implementation`.
- Explicitly declare replicated properties in `GetLifetimeReplicatedProps` using `DOREPLIFETIME` or `DOREPLIFETIME_CONDITION`.
- Keep target shard simulation at 30 Hz (`NetServerMaxTickRate=30`) and avoid replicating unneeded actors.
- Use PostgreSQL transactions for permanent state and Redis for ephemeral session/transfer/shard state.
- Do not write per-tick movement updates directly to PostgreSQL.
- Prevent item duplication and replay attacks with atomic transactions and idempotency keys.
