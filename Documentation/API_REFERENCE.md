# Fourth Calamity — Backend API Reference

Base URL (local Docker): `http://localhost:3000/api`

| Method | Path | Description |
| :--- | :--- | :--- |
| `GET` | `/health` | Liveness + PostgreSQL & Redis status |
| `POST` | `/auth/dev-login` | Dev/prototype login (disabled when `NODE_ENV=production`) |
| `POST` | `/auth/exchange` | Production JWT/EOS ID-token exchange (`RS256` JWKS/PEM or `HS256` → Redis session) |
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
| `POST` | `/shards/:shardId/presence` | Upsert survivor live co-op presence in Redis (`PRESENCE_TTL_SECONDS`, default `15 s`) |
| `GET` | `/shards/:shardId/presence?regionId=ashlands` | List active survivors in a shard (optional region filter; auto-prunes expired) |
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
| `GET` | `/admin/overview` | Telemetry snapshot (counts, active shards, recent events & tx) — **server key only** |

## Authentication & Security Controls (`Phase 10`)

Global `SessionGuard` protects routes based on `AUTH_ENFORCEMENT` (always forced to `strict` when `NODE_ENV=production`):

| Env Var | Default | Behavior |
| :--- | :--- | :--- |
| `AUTH_ENFORCEMENT` | `optional` (`strict` in prod) | `strict` requires valid credentials on all non-`@Public()` routes. In `optional` mode, supplied invalid credentials still return `401`. |
| `BACKEND_SERVER_KEY` | _(unset)_ | Dedicated server / World Ops credential passed via `X-Server-Key` (compared with `crypto.timingSafeEqual`). Required for `/admin/overview`, `/shards/heartbeat`, and `/transfers/*` in `strict` mode. |
| `CORS_ALLOWED_ORIGINS` | local dev allowlist | Comma-separated origin allowlist. Defaults to `localhost` / `127.0.0.1` / `file://` (`null`) in dev, and `false` (disabled) in `production`. |
| `RATE_LIMIT_WINDOW_MS` | `60000` | Fixed-window rate limit duration in milliseconds (skips `/api/health`). |
| `RATE_LIMIT_MAX_REQUESTS` | `120` | Max requests per IP per window (`429 Too Many Requests` + `Retry-After` when exceeded). |
| `PRESENCE_TTL_SECONDS` | `15` | Redis TTL for live shard co-op presence entries posted via `/shards/:shardId/presence`. |
| `AUTH_PROVIDER_PREFIX` | `eos` | Account `provider_id` prefix used by `POST /auth/exchange` (`<prefix>:<sub>`). |
| `AUTH_JWKS_URL` | _(unset)_ | Identity provider JWKS URL for `RS256` verification (cached 10 min; e.g., Epic Online Services). |
| `AUTH_JWT_PUBLIC_KEY` | _(unset)_ | Inline RSA PEM public key for `RS256` verification (alternative to JWKS). |
| `AUTH_JWT_HS256_SECRET` | _(unset)_ | Shared secret for `HS256` JWT verification (staging/CI). |
| `AUTH_JWT_ISSUER` / `AUTH_JWT_AUDIENCE` | _(unset)_ | Optional expected `iss` / `aud` claim constraints. |

- **Public (`@Public()`):** `GET /health`, `POST /auth/dev-login` (disabled in production), `POST /auth/exchange`, `GET /auth/session`, `POST /auth/logout`, `GET /shards`, `GET /crafting/recipes`, `GET /research/catalog`, `GET /territories`, `GET /world-events`, `GET /factions`.
- **Server-Key Only (`@RequireServerKey()`):** `GET /admin/overview`, `POST /shards/heartbeat`, `POST /transfers/prepare`, `POST /transfers/claim` (player Bearer tokens receive `403`).
- **Protected (Bearer Session OR `X-Server-Key`):** All remaining character, inventory, crafting, trade, settlement, faction mutation, territory claim, research discovery, shard presence (`POST`/`GET /shards/:shardId/presence`), and world event mutation endpoints.
- **Response headers:** `X-Content-Type-Options: nosniff`, `X-Frame-Options: DENY`, `Referrer-Policy: no-referrer`, `X-Request-Id`, `X-RateLimit-Limit`, `X-RateLimit-Remaining` (plus `Retry-After` on `429`).
- **Observability:** Structured JSON request logs with sanitized `X-Request-Id` propagation (skips noisy healthy `/api/health` polls).
