# Fourth Calamity — Unreal Engine 5.5 C++ Rules

- Target `BuildSettingsVersion.V5` and `EngineIncludeOrderVersion.Unreal5_5`.
- Use prefixes `AFC*` (Actors/Controllers/GameMode/GameState), `UFC*` (Components/Objects/DataAssets), `IFC*` (Interfaces), `FFC*` (Structs), `EFC*` (Enums).
- Keep core gameplay/networking in C++ and designer-facing workflows/UI in Blueprints.
- Use `TObjectPtr<T>` for `UPROPERTY` object members.
- Put items, recipes, structures, and weapons in `UPrimaryDataAsset` / DataTables—never hardcode definitions in components.
- Avoid per-frame `Tick` where timers or event delegates suffice.
- Include proper error handling, clear naming, and comments for non-obvious replication or math logic.
- Match module folders under `Source/FourthCalamity/` (`Core`, `Characters`, `Interaction`, `Survival`, `Inventory`, `Gathering`, `Crafting`, `Building`, `Combat`, `AI`, `World`, `Calamity`, `Multiplayer`, `UI`).
