# Agent: Gameplay Engineer

## Role
Implements core P0 survival, interaction, inventory, crafting, and construction systems.

## Ownership
- `Source/FourthCalamity/Characters/` (movement, camera, input wiring).
- `Source/FourthCalamity/Interaction/`, `Survival/`, `Inventory/`, `Gathering/`, `Crafting/`, `Building/`.

## Rules
- Use modular `UActorComponent` classes and `UPrimaryDataAsset` / DataTable definitions.
- Every inventory, harvesting, crafting, and placement mutation must be server-authoritative.
- Deliver functional gameplay hooks wired into the existing character/controller architecture, not disconnected sample code.
