# Fourth Calamity — Project Architecture (Task 001 Summary)

## Overview

Fourth Calamity uses a **modular, server-authoritative Unreal Engine 5.5 C++** client/server module paired with a separate **TypeScript/NestJS + PostgreSQL + Redis** persistence backend.

## Core Class Map (`Source/FourthCalamity/`)

| Class | File | Responsibility |
| :--- | :--- | :--- |
| `AFCGameMode` | `Core/FCGameMode.h/.cpp` | Server-only rules, default classes, shard `RegionId` & `MaxConcurrentPlayers` (32) |
| `AFCGameState` | `Core/FCGameState.h/.cpp` | Replicated world state (`WorldRegionId`, `CalamityPhase`) |
| `AFCPlayerController` | `Core/FCPlayerController.h/.cpp` | Local Enhanced Input mapping context registration (`IMC_Default`) |
| `AFCPlayerCharacter` | `Characters/FCPlayerCharacter.h/.cpp` | Third-person pawn, spring-arm camera, Enhanced Input bindings, owns `UFCInteractionComponent` |
| `UFCCharacterMovementComponent` | `Characters/FCCharacterMovementComponent.h/.cpp` | Walk/sprint/crouch speed defaults, crouch nav support |
| `IFCInteractableInterface` | `Interaction/FCInteractableInterface.h/.cpp` | Reusable C++/Blueprint contract for any interactable actor |
| `UFCInteractionComponent` | `Interaction/FCInteractionComponent.h/.cpp` | Camera line trace, prompt events, cooldown/duplicate guard, server-authoritative `Server_RequestInteract` RPC |
| `AFCTestInteractable` | `Interaction/FCTestInteractable.h/.cpp` | Replicated test actor demonstrating prompt, range, single-use, and feedback |

## Interaction Data Flow (Server-Authoritative)

```text
[Client Timer Trace] Camera Location + Forward * TraceDistance
        │
        ├─ Hit implements IFCInteractableInterface & CanInteract() == true
        │       └─ Fires OnTargetChanged(Target, PromptText) ──► WBP_InteractionPrompt (shows "[E] ...")
        │
        └─ Player presses E (IA_Interact)
                │
                ▼
     UFCInteractionComponent::TryInteract()
        ├─ Checks local cooldown / bIsInteracting (prevents E-spam duplicates)
        └─ Calls Server_RequestInteract(Target) [Reliable Server RPC]
                │
                ▼
     Server_RequestInteract_Implementation(Target)
        ├─ Re-validates Target != nullptr, implements IFCInteractableInterface
        ├─ Re-validates distance <= TraceDistance + ServerRangeTolerance
        ├─ Re-validates server cooldown & CanInteract(Owner)
        ├─ Invokes IFCInteractableInterface::Execute_Interact(Target, Owner)
        └─ Sends Client_NotifyInteractionResult(bSuccess, FeedbackText)
```

## Planned Next Systems (Not Yet Implemented)

- `Survival/` — Health, Stamina, Hunger, Hydration, Radiation
- `Gathering/` — Harvestable resource nodes built on `IFCInteractableInterface`
- `Inventory/` — Server-authoritative slot/stack inventory + `UFCItemDefinition`
- `Crafting/` — Data-driven recipes & atomic material consumption
- `Building/` — Modular snap-grid placement & validation
- `Combat/` & `AI/` — Weapons, damage, first enemy (`Infected`)

See [ARCHITECTURE.md](ARCHITECTURE.md) for the full MMO & backend topology diagram.
