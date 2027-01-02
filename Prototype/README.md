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
| `B` | Toggle `2 m` grid Build Mode (`Z` Floor, `X` Wall, `C` Shield, `V` Solar, `Y` Turret, `H` Hydro, `F`/Click place) |
| Left-Click / `G` | Fire Pulse Pistol (`T` to reload) |
| `1` / `2` / `3` | Consume Ration / Water / Anti-Rad |
| **SFX: ON / OFF** | Toggle procedural **Web Audio** SFX (Pulse Pistol, turret, craft, build, discovery chime, storm alarm, Geiger counter) |
| **Storm** button | Trigger/clear a **Radiation Storm** (`+6 RAD/sec` unshielded; blocked by **powered** Calamity Shields) |
| **Save / Load** | Persist world state (`v2`: vitals, structures, XP, discovered logs, storm) in `localStorage` |
| **API: Offline / LIVE** | Optional sync to `http://localhost:3000/api` (dev-login, Bearer auth, vitals `PATCH`, storm `world-events`, discovery unlocks, **Redis shard presence**) |
| **Co-op: N** | Live survivor presence: **open 2+ tabs** for instant offline multi-tab co-op (`BroadcastChannel`, incl. Territory Relay, **Storm**, **`[P]` Ping Beacon**, & **Squad Comms** sync), or enable **API: LIVE** for Redis-backed cross-client presence |
| **`P` / Comms** | Drop a **10 s tactical Ping Beacon** (`[P]`) or send **Squad Comms** / quick radio presets below the Server Authority Log |

## World Features (`Phase 13–17`)
- **Living Settlements Power Grid**: Shelter Zero provides **`+6 kW`** baseline; each **Solar Panel** adds **`+10 kW`**. **Calamity Shields** (`-4 kW`), **Auto-Turrets** (`-3 kW`, `9.5 m` auto-fire), and **Hydroponics Pods** (`-2 kW`, `+1 Ration / 25 s`) run only while grid power balance is `>= 0` (brownout pauses automation & shields until you add Solar!).
- **Tactical Ashlands Radar Minimap** (bottom-right of canvas): tracks player cone, resources, **gold pulsing Discovery Beacons**, `Infected` enemies, Crimson Anomaly, placed walls/floors, solar panels, turrets, hydroponics, and Calamity Shield rings.
- **Enemies & World Boss (`Phase 15`)**:
  - **`Infected`**: Patrols & chases (`75 HP`, `+3 Scrap`).
  - **`Ash Stalker`**: Fast obsidian-purple ambush hunter (`60 HP`, `3.2 m/s`, `10.5 m` aggro, `+5 Scrap`, `+30 XP`).
  - **`Ashlands Colossus` (World Boss)**: Guards Crimson Basin (`320 HP`) with a glowing **magenta Core weak-point (`1.6×` crit)**, dynamic Boss Health Bar HUD, **`Charge → Shockwave Slam`** (`4.8 m` dodgable warning ring), and **`Enraged`** phase below `50%` HP. Drops **`+1 Calamity Core`** (Tier 5), **`+15 Scrap`**, **`+150 XP`**.
- **Overcharged Pulse Upgrade**: Craft `4 Scrap + 1 Calamity Core` for a permanent **`+15` Pulse Pistol damage** boost.
- **Faction Allegiance, Territory Relays & Multi-Region Travel (`Phase 16`)**:
  - Choose one of the 4 GDD factions (**The Vanguard** `+5 dmg`, **Genesis Collective** `-30% RAD`, **The Outlanders** `+1 Scrap / harvest`, **The Ascended** `+25% XP`).
  - Press `[E]` at **Rust Relay** (Ashlands) or **Metro Relay** (Broken Metro) to claim strategic territory (`+100 XP` first capture, color-coded flag & radar triangle).
  - Enter the glowing **`METRO PORTAL`** at `(-9.5, 4.2)` to descend into **Broken Metro (Underground)** — sheltered from surface Radiation Storms, stocked with high-yield **`+4` Scrap** nodes & `2` fast `Metro Stalkers`, with a **`SURFACE LIFT`** portal back to Shelter Zero.
- **Main Story Mission Tracker & The Convergence Finale (`Phase 17`)**:
  - Tracks all 7 GDD chapters (**Prologue → Chapter 6**, `+40 XP` per milestone) inside the **Main Story Progression** panel.
  - Enter the **`CONVERGENCE RIFT`** at `(8.5, -6.5)` in Broken Metro to reach **The Convergence** (3rd region, guarded by the **Convergence Sentinel**, cosmic violet sky, `CONVERGENCE RADAR`, high-yield `Calamity Alloy` & `Convergence Injector` caches, and a **`METRO LIFT`** return portal).
  - Interact with the pulsing **`SILENT CORE NEXUS`** (`[E]`) to trigger the **3-Ending Finale Modal**: **Preserve Humanity** (Vanguard), **Adapt Biology** (Genesis), or **Cooperate** (Ascended) — awarding **`+250 XP`**, completing Chapter 6, and persisting in Save/Load v2 (with **Continue Exploring** or **Play Again**).
- **HUD & Visual Polish (`Phase 18`)**:
  - **Top-center Story Objective Compass** (`◀ / ▲ / ▶  Objective · Xm`) tracking the active chapter across all 3 regions and guiding through portals.
  - **Smart 3D Label Decluttering** with dark pill backdrops, distance fade, viewport clamping, HUD safe-zone culling, and collision nudging.
  - Dedicated **The Convergence** monolith gate landmark and floating **Silent Core Nexus** crystal obelisk.
- **Research & Lore Codex**: 4 unlockable Ashlands logs matching `Backend/migrations/004_research_and_territory.sql` (`log_shelter_zero`, `signal_broken_metro`, `sample_crimson_basin`, `bp_calamity_shield`) driving **Survivor Rank** (`Survivor` → `Settler` → `Engineer` → `Pioneer` → `Architect`).

## World Ops & Admin Dashboard (`admin.html`)
Open `admin.html` to view live counts, active Redis shards, item ledger transactions, and trigger/end regional calamity events against `http://localhost:3000/api` (supports optional `X-Server-Key` and falls back cleanly to **Demo Mode** if Docker isn't running).
