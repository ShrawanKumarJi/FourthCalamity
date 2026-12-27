# Fourth Calamity — Phase 1 Implementation Checklist (30 Days)

## Task Board (0/12 Completed — Task 001 Scaffolded, Pending Windows UE 5.5 Compile)

### Week 1 — Foundation
- [ ] **001. Create project architecture** *(Scaffolded & audited in `ENVIRONMENT_AUDIT.md`; pending Windows UE 5.5 compile & `LV_Ashlands_Prototype` map)*
- [ ] **002. Implement third-person character** *(Base camera/input bindings ready; Enhanced Input `.uasset` creation pending Windows Editor)*
- [ ] **003. Implement interaction system** *(C++ complete: `IFCInteractableInterface`, `UFCInteractionComponent`, `AFCTestInteractable`; Blueprint UI & UE 5.5 compile pending Windows PC — see `TASK_002_INTERACTION_GUIDE.md`)*

### Week 2 — Survival & Inventory
- [ ] **004. Implement survival components** *(C++ complete: `UFCHealthComponent`, `UFCSurvivalComponent` wired on `AFCPlayerCharacter`; HUD & UE 5.5 compile pending Windows PC)*
- [ ] **005. Implement resource gathering** *(C++ complete: `AFCResourceNode` hooked atomically to `UFCInventoryComponent::AddItem`)*
- [ ] **006. Implement inventory** *(C++ complete: `FFCInventorySlot`, `UFCItemDefinition`, `UFCInventoryComponent` with `COND_OwnerOnly` replication and `Server_UseSlot`; UI & UE 5.5 compile pending Windows PC)*

### Week 3 — Crafting & Construction
- [ ] **007. Implement crafting** *(C++ complete: `UFCCraftingRecipe`, `UFCCraftingComponent` with atomic ingredient deduction & rollback; UI & UE 5.5 compile pending Windows PC)*
- [ ] **008. Implement building** *(C++ complete: `UFCStructureDefinition`, `AFCBaseStructure` w/ Calamity Shield support, `UFCBuildingComponent` 2m grid snap; UI & UE 5.5 compile pending Windows PC)*
- [ ] **009. Implement saving** *(C++ complete: versioned `UFCSaveGame` mirroring PostgreSQL schema; UE 5.5 compile pending Windows PC)*

### Week 4 — Combat & Multiplayer Foundation
- [ ] **010. Implement enemy and combat** *(C++ complete: `AFCWeaponBase`, `AFCEnemyCharacter` ("Infected") Patrol/Chase/Attack/Dead + loot; UE 5.5 compile & assets pending Windows PC)*
- [ ] **011. Configure dedicated server** *(Target, `30 Hz` config, `Build/package_dedicated_server.ps1`, `launch_local_2client_test.ps1`, and `DEDICATED_SERVER_GUIDE.md` ready; source build required on Windows)*
- [ ] **012. Package and QA** *(`Build/package_windows_client.ps1` and `Tests/PHASE1_QA_TEST_PLAN.md` ready; execution requires Windows UE 5.5)*

## 14-Prompt Execution Sequence

| Order | Task |
| :--- | :--- |
| 001 | Create Unreal Engine 5.5 project foundation *(scaffolded)* |
| 002 | Implement third-person movement and camera |
| 003 | Create interaction framework |
| 004 | Implement survival attributes |
| 005 | Implement resource gathering |
| 006 | Create inventory |
| 007 | Create crafting |
| 008 | Create modular construction |
| 009 | Implement save/load |
| 010 | Create enemy AI |
| 011 | Implement combat |
| 012 | Configure dedicated server |
| 013 | Test two-client multiplayer |
| 014 | Package Windows prototype |

## Acceptance Criteria

- Windows build launches into `LV_Ashlands_Prototype`.
- Movement, camera, jumping, crouching work with no blocking bugs.
- Resource harvesting yields accurate server-validated quantities.
- Inventory slots/stacking and crafting consume ingredients exactly once.
- Invalid building placements are rejected.
- Enemy detects, pursues, and damages player; combat damage is server-authoritative.
- Progress survives restart (local prototype in Phase 1; PostgreSQL before public tests).
- Dedicated server runs headless; two clients see replicated state.
