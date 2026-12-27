# Fourth Calamity — Phase 1 Status

**Last updated:** 2026-12-26 (branch `develop`)

## Task Status

| Task | Description | Status | Verification |
| :--- | :--- | :--- | :--- |
| **Task 001** | Environment Audit & UE 5.5 Foundation | Scaffolded & documented | `.uproject` JSON valid; `Backend/` built + unit & live Docker integration tests **PASSED**. UE 5.5 C++ compile **pending Windows PC**. |
| **Task 002** | Player Interaction System | C++ implemented + audited (`51d052d` + LWC polish) | Static checks passed; UE 5.5 compile/PIE pending Windows PC. |
| **Task 003** | Survival & Resource Gathering | C++ implemented (`UFCHealthComponent`, `UFCSurvivalComponent`, `AFCResourceNode`) | Static checks passed; UE 5.5 compile/PIE pending Windows PC. |
| **Task 004** | Inventory & Item Definitions | C++ implemented (`FFCInventorySlot`, `UFCItemDefinition`, `UFCInventoryComponent`, hooked into `AFCResourceNode`) | Static checks passed; UE 5.5 compile/UI pending Windows PC. |
| **Task 005** | Crafting & Modular Base Building | C++ implemented (`UFCCraftingRecipe`, `UFCCraftingComponent`, `UFCStructureDefinition`, `AFCBaseStructure`, `UFCBuildingComponent`) | Static checks passed; UE 5.5 compile/UI pending Windows PC. |
| **Task 006** | Save/Load, Combat & `Infected` Enemy AI | C++ implemented (`UFCSaveGame`, `AFCWeaponBase`, `AFCEnemyCharacter`) | Static checks passed; UE 5.5 compile/PIE pending Windows PC. Also playable in **3D prototype**. |
| **Task 007** | Dedicated Server, 2-Client Test, Packaging & QA | Scripts & guides ready (`Build/*.ps1`, `DEDICATED_SERVER_GUIDE.md`, `Tests/PHASE1_QA_TEST_PLAN.md`) | All VM-executable work complete; Windows UE 5.5 compile, PIE & `.exe` packaging remain. |

## Important Blockers / Decisions Needed

1. **Unreal Engine 5.5 compilation host:** The reported laptop (i7-4702MQ, 4 GB RAM, Radeon HD 8600/8700M 1 GB, 238 GB SSD) cannot run UE 5.5 or VS 2022. You will need either:
   - The RTX 4060 / 32 GB Windows PC mentioned in the Task 001 prompt (or a cloud Windows GPU workstation), **or**
   - To run a lighter client (Godot 4 Compatibility mode or a `Three.js` browser prototype) on the laptop until you upgrade.
2. **Unreal Content assets to create in Editor (Task 002 completion):**
   - `Content/Maps/LV_Ashlands_Prototype`
   - `IA_Move`, `IA_Look`, `IA_Jump`, `IA_Interact`, `IMC_Default`
   - `BP_FCPlayerCharacter`, `BP_FCPlayerController`, `BP_FCGameMode`
   - `WBP_InteractionPrompt`
   - Test placement of `AFCTestInteractable` (or `BP_TestInteractable`) in the level
