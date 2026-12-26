# Fourth Calamity — Coding Standards (UE 5.5 + Backend)

## Unreal Engine 5.5 C++

1. **Engine lock:** Target **UE 5.5** (`BuildSettingsVersion.V5`, `EngineIncludeOrderVersion.Unreal5_5`).
2. **Prefixes:** `AFC*` for Actors/Controllers/GameMode/GameState, `UFC*` for Components/UObjects/DataAssets, `IFC*` for Interfaces, `FFC*` for Structs, `EFC*` for Enums.
3. **Header hygiene:** Include `#pragma once`, minimal headers + forward declarations in `.h`, and own header first in `.cpp`.
4. **Object pointers:** Use `TObjectPtr<T>` for `UPROPERTY` member references.
5. **Data-driven design:** Use `UPrimaryDataAsset` / DataTables for items, recipes, structures, and weapons—never hardcode definitions inside components.
6. **Tick discipline:** Disable `PrimaryComponentTick.bCanEverTick` / `PrimaryActorTick.bCanEverTick` unless genuinely needed per frame; prefer timers or events.
7. **Authority checks:** Guard every server-only mutation with `HasAuthority()` and mark server RPCs `_Validate` / `_Implementation`.
8. **Replication:** Declare replicated properties explicitly inside `GetLifetimeReplicatedProps` with `DOREPLIFETIME` / `DOREPLIFETIME_CONDITION`.
9. **Modular files:** One class per header/source pair inside its feature folder (`Source/FourthCalamity/<Module>/`).

## Asset Naming (Content/)

| Asset Type | Prefix | Example |
| :--- | :--- | :--- |
| Level / Map | `LV_` | `LV_Ashlands_Prototype` |
| Blueprint Class | `BP_` | `BP_FCPlayerCharacter` |
| Widget Blueprint | `WBP_` | `WBP_HUD` |
| Data Asset | `DA_` | `DA_Item_Scrap` |
| Input Action | `IA_` | `IA_Move` |
| Input Mapping Context | `IMC_` | `IMC_Default` |
| Material / Instance | `M_` / `MI_` | `MI_Concrete_Ash` |
| Static / Skeletal Mesh | `SM_` / `SK_` | `SM_Wall_Metal_01` |
| Texture | `T_` | `T_Wall_Metal_D` |
| Niagara System | `NS_` | `NS_AshStorm` |

## Backend (TypeScript / NestJS)

- Strict TypeScript (`strict: true`).
- Parameterized SQL only (never string-concatenate user input).
- Validate all DTOs and return explicit HTTP errors.
- Separate controllers (HTTP), services (domain logic), and repositories/DB pool access.
- Every new endpoint requires unit or integration test coverage.
