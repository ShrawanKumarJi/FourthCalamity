# Fourth Calamity — Master Game Design Document (v1.0)

## 1. Confirmed Production Direction

| Decision | Specification |
| :--- | :--- |
| Title | Fourth Calamity |
| Engine | Unreal Engine 5.5 (locked baseline) |
| Genre | Third-person sci-fi survival, base-building, open-world MMO |
| Platform | Windows PC first; consoles later |
| Visual Direction | Realistic AAA sci-fi, dark post-apocalyptic |
| Multiplayer | Persistent shared dedicated-server shards |
| Programming | C++ (core/networking) + Blueprints (UI/designer workflows) |
| Monetization | Cosmetic-first, optional expansions (no mandatory pay-to-win) |

## 2. Core Fantasy & Design Pillars

Humanity survived three world-ending disasters. The fourth is an awakening planetary intelligence reshaping Earth, its ecosystems, and its survivors.

1. **Survival matters** — every expedition carries risk and resource consequence.
2. **Build to survive** — settlements provide power, water, oxygen, defense, and Calamity Shields.
3. **Cooperation creates power** — communities and factions tackle hazards no solo survivor can hold back.
4. **The world evolves** — dynamic storms, radiation fronts, and anomalies alter the map.
5. **Every discovery matters** — research and ruins reveal the truth behind the extinction cycles.

## 3. Initial Engineering Targets (to be validated by profiling)

- **Prototype players:** 2–8
- **Vertical slice:** 16–32
- **First MMO test server:** 32–64 (default cap: 32)
- **Future target:** 100+ after spatial partitioning & profiling
- **Client frame rate:** 60 FPS @ 1080p baseline
- **Server simulation:** 30 ticks/second

## 4. Core Loops

- **Short loop (5–20 min):** Explore → Gather → Craft → Survive.
- **Medium loop (1–3 hr):** Build/upgrade shelter → Missions → Tech unlocks → Defend against hazards.
- **Long loop (weeks/months):** Permanent settlements → Factions → Territory control → World bosses → Regional calamity progression.

## 5. Character Attributes & Survival

Attributes: `Health`, `Stamina`, `Hunger`, `Hydration`, `Temperature`, `Radiation`, `Infection`, `Energy`.

- **Phase 1 (active scope):** Health, Stamina, Hunger, Hydration, Radiation.
- **Post-Phase 1:** Temperature, Infection, Energy, durability, sleep/recovery, toxic atmosphere.

## 6. Signature Systems

1. **The Calamity System** — radiation storms, biological outbreaks, EM disruptions, terrain mutations.
2. **Living Settlements** — modular snap-grid bases (Foundation, Survival, Energy, Production, Research, Defense, Farming, Advanced) + **Calamity Shield** power demand.
3. **Discovery & Research** — lost tech, alien structures, bio-samples unlocking crafting tiers (T1–T5).
4. **Evolution System** — technological, biological, or hybrid builds with trade-offs.
5. **Faction Warfare** — territory claims, strategic resource hubs, controlled PvP zones.
6. **World Boss Convergence** — cooperative planetary encounters changing regional state.

## 7. Priority Matrix

| Priority | Systems |
| :--- | :--- |
| **P0 (Prototype)** | Character movement, Survival, Interaction, Inventory, Gathering, Crafting, Construction |
| **P1 (Vertical Slice)** | Combat, Enemy AI, World Events, Persistence, Multiplayer Replication |
| **P2 (MMO Alpha)** | Factions, Economy/Trading, Territory Control |
| **P3 (Endgame)** | Raids, World Bosses, Cross-server Convergence Events |

## 8. Player Progression Stages

1. **The Survivor** — emergency suit, scanner, improvised weapon, find shelter.
2. **The Settler** — modular construction, water purification, power, defenses.
3. **The Engineer** — advanced weapons, electronics, labs, environmental protection.
4. **The Pioneer** — bio-research, anomalies, faction missions, rare T4 materials.
5. **The Architect** — settlement command, faction territory, regional infrastructure, T5 Calamity Cores.

## 9. Resource Tiers

| Tier | Examples | Purpose |
| :--- | :--- | :--- |
| 1 | Scrap, stone, wood | Initial survival |
| 2 | Iron, copper, polymers | Basic construction |
| 3 | Advanced alloys, electronics | Technology & generators |
| 4 | Alien crystals, bio-materials | Advanced research |
| 5 | Calamity cores | Endgame infrastructure |
