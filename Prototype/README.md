# Fourth Calamity — Playable 3D Browser Prototype (Offline)

A zero-dependency, **100% offline** HTML5 Canvas 3D prototype mirroring the UE 5.5 C++ rules (Tasks 002–006 & Phase 2). Runs smoothly on low-spec laptops (including **4 GB RAM / 1 GB VRAM**).

## How to Play
Double-click `index.html` in Chrome, Edge, or Firefox (no server or internet required).

| Control | Action |
| :--- | :--- |
| `WASD` / Arrow Keys | Move |
| Mouse Drag or `Q` / `R` | Rotate camera |
| `Space` / `Shift` | Jump / Sprint |
| `E` | Interact / Harvest resource nodes (`3.5 m` pawn-clamped ray, `0.35 s` cooldown) |
| `B` | Toggle `2 m` grid Build Mode (`Z` Floor, `X` Wall, `C` Calamity Shield, `F`/Click place) |
| Left-Click / `G` | Fire Pulse Pistol (`T` to reload) |
| `1` / `2` / `3` | Consume Ration / Water / Anti-Rad |
| **Storm** button | Trigger/clear a **Radiation Storm** (blocked by placed Calamity Shields) |
| **Save / Load** | Persist world state in browser `localStorage` |
| **API: Offline / LIVE** | Optional sync to `http://localhost:3000/api` (dev-login, vitals `PATCH` on Save, storm `world-events` logging) |

## World Ops & Admin Dashboard (`admin.html`)
Open `admin.html` to view live counts, active Redis shards, item ledger transactions, and trigger/end regional calamity events against `http://localhost:3000/api` (falls back cleanly to **Demo Mode** if Docker isn't running).
