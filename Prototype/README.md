# Fourth Calamity — Playable 3D Browser Prototype (Offline)

A zero-dependency, **100% offline** HTML5 Canvas 3D prototype mirroring the UE 5.5 C++ rules (Tasks 002–006 & Phase 2). Runs smoothly on low-spec laptops (including **4 GB RAM / 1 GB VRAM**).

## How to Play
Double-click `index.html` in Chrome, Edge, or Firefox (no server or internet required).

| Control | Action |
| :--- | :--- |
| `WASD` / Arrow Keys | Move |
| Mouse Drag or `Q` / `R` | Rotate camera |
| `Space` / `Shift` | Jump / Sprint |
| `E` | Interact / Harvest resource nodes or scan **gold Discovery Beacons** (`+50` to `+200 XP`) |
| `B` | Toggle `2 m` grid Build Mode (`Z` Floor, `X` Wall, `C` Calamity Shield, `F`/Click place) |
| Left-Click / `G` | Fire Pulse Pistol (`T` to reload) |
| `1` / `2` / `3` | Consume Ration / Water / Anti-Rad |
| **Storm** button | Trigger/clear a **Radiation Storm** (`+6 RAD/sec` unshielded; blocked by Calamity Shields) |
| **Save / Load** | Persist world state (`v2`: vitals, structures, XP, discovered logs, storm) in `localStorage` |
| **API: Offline / LIVE** | Optional sync to `http://localhost:3000/api` (dev-login, Bearer auth, vitals `PATCH`, storm `world-events`, discovery unlocks) |

## World Features (`Phase 13`)
- **Tactical Ashlands Radar Minimap** (bottom-right of canvas): tracks player cone, resources, **gold pulsing Discovery Beacons**, `Infected` enemies, Crimson Anomaly, placed walls/floors, and Calamity Shield rings.
- **Research & Lore Codex**: 4 unlockable Ashlands logs matching `Backend/migrations/004_research_and_territory.sql` (`log_shelter_zero`, `signal_broken_metro`, `sample_crimson_basin`, `bp_calamity_shield`) driving **Survivor Rank** (`Survivor` → `Settler` → `Engineer` → `Pioneer` → `Architect`).

## World Ops & Admin Dashboard (`admin.html`)
Open `admin.html` to view live counts, active Redis shards, item ledger transactions, and trigger/end regional calamity events against `http://localhost:3000/api` (supports optional `X-Server-Key` and falls back cleanly to **Demo Mode** if Docker isn't running).
