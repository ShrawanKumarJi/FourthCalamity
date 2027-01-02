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
| **`Avatar` button** | Open **Character & Identity Creator** (**4 offline AI-generated Anime & Realistic Human portraits**, 5 hair styles, 22 swatches, Callsign, & **local Face Photo upload**) |
| **`World & Transit`** | Open **Ashlands Republic — Living World, Transit & Asset Atlas** (2 wide AI murals, **6 Fast-Travel buttons**, full district & asset directory) |

## World Features (`Phase 13–30`)
- **AI-Generated Anime & Realistic Human Characters (`Phase 30`)**:
  - Live **circular HUD Portrait badge** inside the top-left Survival card showing your chosen AI character preset (`Anime Hero`, `Anime Scientist`, `Human Ranger`, `Human Medic` from `Prototype/assets/*.jpg`, `~21–33 KB` each) or your uploaded Face Photo.
  - All 6 AI-generated assets (`assets/*.jpg`) total just **`332 KB`** for instant offline loading on low-spec laptops (`4 GB RAM / 1 GB VRAM`).
- **Living Town, Transportation, Gardens & Mines (`Phase 30`)**:
  - **City, Village & Roads**: Distant **Dead City skyline**, **Survivor Village Home**, **paved asphalt road** with dashed yellow centerlines & glowing streetlights.
  - **Transportation**: **Live moving sleek Maglev Train**, **Airport / VTOL Dropship Pad** with parked hovering shuttle, underground **Broken Metro** station, and **Teleportation Center** warp dome (`[E]` opens fast-travel!).
  - **Botanical Garden, Fruits & Medicinal Herbs**: **Ash Apple** & **Bio-Citrus** trees (`[E]` pick → `+22 Hun, +15 Hyd, +1 Ration`), **Medicinal Bio-Aloe** raised bed (`[E]` harvest → `+25 HP, -20 RAD, +1 Anti-Rad`), and **Iron & Crystal Mine** vein + ore cart (`[E]` mine → `+4 Scrap, +1 Anti-Rad`).
- **Character & Identity Creator (`Phase 29`)**:
  - Click **`Avatar`** in the header to customize your survivor with a live animated preview canvas (`#avatarPreviewCanvas`).
  - Switch between **Anime Sci-Fi** (expressive anime eyes, highlights, blush/smile) and **Human Tactical** (sleek holographic visor & tactical brow), choose **5 hair styles** (`Anime Spiky`, `Sleek Bob`, `Long Ponytail`, `Ranger Hood`, `Tactical Buzz`), customize **Skin Tone / Hair Color / Armor Suit / Eyes & Visor**, and set your **Callsign**.
  - **Upload Face Photo**: crop/resize your own face photo locally to a `96×96` JPEG inside `localStorage` (**never uploaded to any server**). Non-photo avatar traits sync live to nearby co-op tabs via `BroadcastChannel`.
- **Detailed Buildings, Dungeons, Enemies & Props (`Phase 29`)**:
  - **Articulated Characters & Enemies**: Flowing faction cape, armor chestplate, shoulder pauldrons, backpack thrusters, walking stride, held Pulse Pistol, `Infected` & `Ash Stalker` silhouettes, and the towering **`Ashlands Colossus`** World Boss (spiked pauldrons, horned visor crown, pulsing chest core).
  - **Regional Landmarks & Dungeons**: Multi-tier **`Shelter Zero Bunker`** (airlock blast door, O2/fuel tanks, blinking comms mast), **`Broken Metro — Sector 4`** (3 ribbed vaulted tunnel arches, hazard yellow strips, hanging cyan lamps), and **`The Convergence Sanctum`** (stepped dais, 4 hovering rune monoliths, cosmic **`Silent Core Nexus`**).
  - **Upgradeable Structures & Props**: Multi-part reinforced walls, rotating-core Calamity Shields, tilted solar arrays, twin-barrel auto-turrets, illuminated hydroponics pods, clustered resource wrecks, waving Relay flags, stargate portals, and beacon masts.
- **Full 3D Rigged Asset Production Pipeline (`UE 5.5` & `Godot 4`)**:
  - See [Documentation/WORLD_ASSETS_PIPELINE.md](../Documentation/WORLD_ASSETS_PIPELINE.md) for the complete mapping of **MetaHuman** (realistic humans / face scans), **VRoid Studio `.vrm`** (anime avatars), **Meshy AI / Blender / Quixel Megascans / UE 5.5 PCG** across cities, villages, countries, dungeons, mines, roads, airports, metro, trains, gardens, fruits, medicinal herbs, property, and life activities.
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
