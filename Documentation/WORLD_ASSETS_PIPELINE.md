# Fourth Calamity — Real-Life World & AI 3D Asset Production Pipeline

> Honest reality check: **No single HTML5 browser file** can match photorealistic Unreal Engine 5.5 Nanite/Lumen cities on a **4 GB RAM / 1 GB VRAM** laptop. Fourth Calamity therefore uses a **3-tier production strategy**:
> 1. **Instant Offline Prototype (`Prototype/index.html`)** — AI-generated photorealistic & anime portraits, live town/roads/maglev train/airport/garden/mine/teleportation hub (`~332 KB` offline assets).
> 2. **Low-Spec Native 3D (`Clients/Godot4/`)** — OpenGL 3 Compatibility `.glb` / `.vrm` meshes running on older laptops.
> 3. **Photorealistic AAA Production (`FourthCalamity.uproject`, UE 5.5)** — MetaHumans, Nanite buildings, Lumen lighting, World Partition continents, and PCG cities on a DX12 SM6 workstation (`16–32 GB RAM+`).

---

## 1. Characters — Real-Life Humans & AI-Generated Anime Avatars

| Character Type | Recommended Tools | Format | UE 5.5 Folder | Godot 4 Folder |
| :--- | :--- | :--- | :--- | :--- |
| **Realistic Humans (face & skin)** | **MetaHuman Creator** (free w/ UE 5.5), **Character Creator 4**, **Ready Player Me** | Native / `.fbx` / `.glb` | `Content/Characters/Humans/` | `Clients/Godot4/assets/characters/` |
| **Player's Own Face Scan** | **MetaHuman Mesh to MetaHuman** (iPhone/video scan) or **FaceGen / KeenTools** | `.fbx` / MetaHuman DNA | `Content/Characters/Custom/` | `Clients/Godot4/assets/characters/` |
| **AI-Generated Anime Characters** | **VRoid Studio** (free), **Meshy AI** / **Tripo AI** (image → 3D), **Stable Diffusion / Gemini** portrait textures | `.vrm` (via **VRM4U** / **godot-vrm**) or `.glb` | `Content/Characters/Anime/` | `Clients/Godot4/assets/characters/` |
| **Clothing, Armor & Hair** | **Marvelous Designer**, **Blender**, **MetaHuman Groom** | Skeletal `.fbx` / `.glb` | `Content/Characters/Gear/` | `Clients/Godot4/assets/gear/` |
| **Animations & Facial Mocap** | **Mixamo** (free auto-rig), **UE Live Link Face**, **Cascadeur** | `.fbx` / `.uasset` | `Content/Characters/Animations/` | `Clients/Godot4/assets/anims/` |

**Workflow to turn a player's photo or AI anime portrait into a playable 3D avatar:**
1. **Browser Prototype (`Prototype/index.html`)**: Open **Avatar** → pick an AI-generated preset (`Anime Hero`, `Anime Scientist`, `Human Ranger`, `Human Medic`) OR upload your own photo (processed locally on-device; never uploaded).
2. **Godot 4**: Drop exported `.vrm` (anime) or `.glb` (realistic) into `Clients/Godot4/assets/characters/`, add `godot-vrm` addon, and swap the `MeshInstance3D` in `scenes/player.tscn`.
3. **UE 5.5**: Import MetaHuman (via Quixel Bridge) or VRoid `.vrm` (via free `VRM4U` plugin) and assign it to `AFCPlayerCharacter`'s `USkeletalMeshComponent`.

---

## 2. Cities, Villages, Towns, Countries & Player Property

| World Layer | Real-Life Building Approach | Key Tools | Triangle Budget (Low-Spec / AAA) | Target Folder |
| :--- | :--- | :--- | :--- | :--- |
| **Countries & Continents** | `8 km × 8 km` World Partition heightmaps & climate biomes | **Gaea** / **World Machine** + **UE 5.5 World Partition** | Heightmap LODs + HLOD | `Content/Environment/Maps/` |
| **Cities (skyscrapers, plazas, alleys)** | Modular facade kits + procedural city blocks | **UE 5.5 PCG** / **City Sample** / **KitBash3D** | `2k–10k` / Nanite | `Content/Environment/City/` |
| **Villages & Towns (homes, shops, clinics)** | Cozy modular walls, pitched solar roofs, awnings, benches, signs | **Blender** / **Meshy AI** / **Fab** modular kits | `500–4k` / Nanite | `Content/Buildings/Village/` |
| **Player Property & Housing** | Snap-grid plots, ownership deeds, interiors (beds, storage, kitchen, garden) | Existing `UFCPowerGridComponent` + `UFCBuildingComponent` | `200–2k` per piece | `Content/Buildings/Modular/` |
| **Interiors (homes, labs, clinics, markets)** | Reused trim sheets + baked/Lumen interior lighting | **Quixel Megascans** / **Poly Haven** (CC0 PBR) | `1k–5k` per room | `Content/Buildings/Interiors/` |

---

## 3. Dungeons & Mines

| Asset Category | Gameplay Features | Recommended Sources | Target Folder |
| :--- | :--- | :--- | :--- |
| **Underground Dungeons (`Broken Metro`, `The Hollow`)** | Ribbed tunnel arches, flooded floors, flickering lamps, boss chambers, locked doors | **Quixel Megascans** concrete/rust kits, **Blender** modular tunnels | `Content/Environment/Dungeons/` |
| **Iron, Coal & Crystal Mines** | Timber/steel support arches, mine rails, animated ore carts, glowing crystal veins, elevators | **Meshy AI** / **Fab** mining packs | `Content/Environment/Mines/` |
| **Hazards & Lighting** | Sparks, dust fog, poison vents, dynamic headlamp shadows | **Niagara** (UE 5.5) / `GPUParticles3D` (Godot 4) | `Content/VFX/` |

---

## 4. Roads, Airports, Metro, Trains & Teleportation Centers

| Transport Asset | Real-Life Interactive Design | Engine Implementation | Target Folder |
| :--- | :--- | :--- | :--- |
| **Roads, Highways & Streetlights** | Curved asphalt splines, dashed lane markings, sidewalks, bridges, crosswalks | **UE 5.5 Landscape Spline / PCG** + `Path3D` (Godot 4) | `Content/Environment/Roads/` |
| **Trains & Maglev Express** | Elevated steel rails, stations, boarding doors, moving spline passenger/cargo cars | Spline-driven `Actor` replicated via server timeline | `Content/Vehicles/Trains/` |
| **Underground Metro System** | Escalators, turnstiles, platform displays, parked & arriving subway cars | Connected to `Broken Metro` region shard | `Content/Environment/Metro/` |
| **Airports & VTOL Dropship Pads** | Runways, control tower, hangars, flashing beacons, takeoff/landing shuttles | `VTOL` spline flights between distant shards | `Content/Vehicles/Aircraft/` |
| **Teleportation Centers** | Glass atrium domes, spinning energy rings, ticket/destination kiosks | Existing Redis `GETDEL` shard transfer + `Fast Travel` UI | `Content/Buildings/Transit/` |
| **Ground Vehicles (bugs, rovers, bikes)** | Drivable physics vehicles with headlights, trunk storage & fuel | **UE 5.5 Chaos Vehicles** | `Content/Vehicles/Ground/` |

---

## 5. Botanical Gardens, Fruits, Medicinal Herbs & Life Activities

| Category | Real-Life Examples & Gameplay Purpose | Tools / Asset Packs | Target Folder |
| :--- | :--- | :--- | :--- |
| **Gardens & Orchards** | Greenhouses, raised planter beds, irrigation pipes, benches, fountains | **Quixel Megascans** / **SpeedTree** / **Fab** botanical packs | `Content/Environment/Nature/` |
| **Fruits & Crops** | Ash Apples, Bio-Citrus, berries, wheat, vegetables (`+Hunger`, `+Hydration`, trade goods) | **Meshy AI** / **Poly Haven** foliage & food props | `Content/Items/Food/` |
| **Medicinal Plants & Clinic** | Bio-Aloe, healing moss, anti-rad herbs (`+HP`, `-RAD`, craftable medkits) | `UFCInventoryComponent` + `UFCCraftingComponent` | `Content/Items/Medicinal/` |
| **Daily-Life Activities** | Farming, watering, cooking, mining, crafting, trading, clinic healing, housing decoration, transit rides, co-op guild events | Server-authoritative RPCs backed by `Backend/` PostgreSQL ledger | `Source/FourthCalamity/` |

---

## 6. Recommended Free / Starter Asset Stack

- **Characters**: [MetaHuman](https://www.metahuman.com/) (realistic UE 5.5), [VRoid Studio](https://vroid.com/en/studio) (free anime `.vrm`), [Mixamo](https://www.mixamo.com/) (free auto-rigging & animations).
- **Textures & Photoreal Props**: [Fab / Quixel Megascans](https://www.fab.com/), [Poly Haven](https://polyhaven.com/) (100% CC0 textures/HDRIs/models).
- **AI 3D Generation**: [Meshy AI](https://www.meshy.ai/) or **Tripo AI** (concept image → game-ready `.glb`/`.fbx` — always check topology, UVs, collision, and licensing before shipping).
- **3D Editing & Optimization**: [Blender](https://www.blender.org/) (decimate/retopologize/LODs so assets stay fast on mid-range & low-spec PCs).

## 7. Current Offline Asset Inventory (`Prototype/assets/`)

All 6 assets below are already generated and optimized (`332 KB` total) for 100% offline play inside `Prototype/index.html`:
- `anime_vanguard.jpg` (`320×320`, `25.0 KB`) — Anime Sci-Fi Hero preset
- `anime_genesis.jpg` (`320×320`, `32.9 KB`) — Anime Sci-Fi Scientist preset
- `human_ranger.jpg` (`320×320`, `20.9 KB`) — Realistic Human Tactical Ranger preset
- `human_medic.jpg` (`320×320`, `25.0 KB`) — Realistic Human Survival Medic preset
- `world_city_hub.jpg` (`960×540`, `112.8 KB`) — City, Village, Roads, Maglev Train, Airport & Fruit Gardens banner
- `world_transit_hub.jpg` (`960×540`, `115.5 KB`) — Teleportation Center, Metro Station & Crystal Mines banner
