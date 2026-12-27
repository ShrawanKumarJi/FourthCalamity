# Fourth Calamity — Backend API Reference

Base URL (local Docker): `http://localhost:3000/api`

| Method | Path | Description |
| :--- | :--- | :--- |
| `GET` | `/health` | Liveness + PostgreSQL & Redis status |
| `POST` | `/auth/dev-login` | Dev/prototype login (disabled when `NODE_ENV=production`) |
| `GET` | `/auth/session` | Verify Bearer session token against Redis (`401` if invalid/expired) |
| `POST` | `/auth/logout` | Revoke Bearer session token in Redis |
| `POST` | `/characters` | Create persistent character |
| `GET` | `/characters/:id` | Fetch character transform, progression, and survival vitals |
| `PATCH` | `/characters/:id/state` | Persist validated transform, region, and vitals snapshot |
| `GET` | `/characters/:id/inventory` | List ordered inventory slots |
| `POST` | `/characters/:id/inventory/items` | Atomically add/stack item into slot (`409` on mismatch) |
| `GET` | `/crafting/recipes` | List server-owned crafting recipes |
| `POST` | `/crafting/execute` | Atomic, idempotent server-side crafting (`409` on replay/shortage) |
| `POST` | `/trades/transfer` | Atomic player-to-player transfer w/ double-entry ledger |
| `POST` | `/settlements` | Create settlement (creator auto-granted `owner`) |
| `GET` | `/settlements/:id/structures` | List saved settlement structures |
| `POST` | `/settlements/:id/structures` | Place structure (checks `owner`/`builder` if `actorCharacterId` set) |
| `POST` / `GET` | `/settlements/:id/permissions` | Grant/list shared settlement access roles |
| `GET` / `POST` | `/factions` | List factions (w/ `member_count`) or create faction |
| `POST` / `GET` | `/factions/:id/members` | Add/update or list faction members |
| `POST` | `/shards/heartbeat` | Register/refresh dedicated server shard in Redis (`30 s` TTL) |
| `GET` | `/shards?regionId=ashlands` | List active shards in a region (auto-prunes expired) |
| `POST` | `/transfers/prepare` | Commit character snapshot + issue single-use Redis transfer token |
| `POST` | `/transfers/claim` | Atomically consume transfer token via Redis `GETDEL` |
| `POST` | `/world-events` | Start regional calamity event |
| `POST` | `/world-events/:id/end` | Mark world event ended |
| `GET` | `/world-events?regionId=ashlands` | List recent regional events |
| `GET` | `/research/catalog` | List server-owned discoveries (optional `?regionId=ashlands`) |
| `GET` | `/research/characters/:id` | List discoveries unlocked by a character |
| `POST` | `/research/discover` | Unlock discovery once & award XP atomically (`409` on duplicate) |
| `GET` | `/territories?regionId=ashlands` | List faction-controlled strategic zones |
| `POST` | `/territories/claim` | Claim zone (requires faction `leader` or `officer`; `403` otherwise) |
| `GET` | `/admin/overview` | Telemetry snapshot (counts, active shards, recent events & tx) |
