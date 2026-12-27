# Fourth Calamity — Phase 1 QA Acceptance Test Plan

Matches Section 16 of the Master Blueprint. Status distinguishes what has been **verified here** (Backend Docker + Static C++ checks + 3D Browser Prototype) from what still requires **Windows UE 5.5 compilation and PIE/packaged execution**.

| # | Area | Passing Condition | Current Status |
| :--- | :--- | :--- | :--- |
| 1 | Launch | Windows build launches cleanly into `LV_Ashlands_Prototype` | Pending Windows UE 5.5 |
| 2 | Movement | Walk, sprint, jump, crouch, camera rotation with no blockers | C++ ready; browser prototype OK; UE 5.5 pending |
| 3 | Interaction | Look shows prompt, look away hides, `E` activates, cooldown blocks spam, out-of-range rejected | C++ audited + fixed; browser prototype OK; UE 5.5 pending |
| 4 | Gathering | Harvest yields exact count, full inventory rejects harvest without depleting node, respawns on timer | C++ ready; browser prototype OK; UE 5.5 pending |
| 5 | Inventory | Stacking fills existing slots first, no partial adds, `COND_OwnerOnly` replication | C++ ready; Backend DB atomic stacking **PASSED** (`10+5=15`, `409` conflict); UE 5.5 pending |
| 6 | Survival | Hunger/Hydration drain, passive radiation decay, anomaly spike, damage on critical thresholds | C++ ready; browser prototype OK; UE 5.5 pending |
| 7 | Crafting | All ingredients & free slot verified before deducting; rollback on error | C++ ready; browser prototype OK; UE 5.5 pending |
| 8 | Building | `2 m` grid snap, overlap rejected, material refunded on blocked spawn, Calamity Shield blocks rad | C++ ready; browser prototype OK; UE 5.5 pending |
| 9 | Enemy AI | `Infected` patrols, detects player, chases, attacks on cooldown, drops scrap on death | C++ ready; browser prototype OK; UE 5.5 pending |
| 10 | Combat | Server validates ammo/cooldown, traces hit, applies damage via `UFCHealthComponent` | C++ ready; browser prototype OK; UE 5.5 pending |
| 11 | Save / Load | Progress survives restart (local prototype in Phase 1; PostgreSQL before public tests) | `UFCSaveGame` ready; browser `localStorage` OK; Backend PostgreSQL **PASSED**; UE 5.5 pending |
| 12 | Multiplayer | Two clients observe shared state (beacons, nodes, structures, enemies, combat) | Replication ready; requires Windows PIE / 2-client test |
| 13 | Dedicated Server | Headless `FourthCalamityServer` runs without local player at 30 Hz target | Target & `DefaultEngine.ini` ready; requires UE 5.5 source build |
| 14 | Regression | Backend unit + integration tests and static UE 5.5 C++ checks remain green | **PASSED** (`5/5` unit, live Docker integration, `45/45` C++ static checks) |

## Pre-Release Checklist (Windows PC)

- [ ] Build `FourthCalamityEditor` (`Win64 Development Editor`) with 0 errors.
- [ ] Create `LV_Ashlands_Prototype`, Enhanced Input assets, and `WBP_HUD` / `WBP_InteractionPrompt`.
- [ ] Run PIE 2-player test verifying all rows above.
- [ ] Run `Build\package_windows_client.ps1` and launch the resulting `.exe`.
- [ ] Run `Build\package_dedicated_server.ps1` (source engine) and `Build\launch_local_2client_test.ps1`.
