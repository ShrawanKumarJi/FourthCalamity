# Fourth Calamity — Security Rules

- Never commit real secrets, tokens, API keys, `.env` files, or private certificates. Use `.env.example` for templates.
- Never trust client-supplied balances, ownership IDs, damage values, or item quantities.
- Use parameterized SQL queries exclusively (`$1, $2, ...`); never interpolate untrusted input into SQL strings.
- Validate all incoming DTOs/RPC payloads (types, ranges, positive quantities, enum bounds).
- Keep dev-only auth helpers (e.g., `/api/auth/dev-login`) explicitly gated off in production environments.
- Require human approval before touching production databases, public server deployments, or cloud spending.
