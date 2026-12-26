# Task 002 — Player Interaction System Guide (Beginner-Friendly)

This guide explains how to connect and test the C++ interaction system inside **Unreal Engine 5.5 Editor** once you are on a UE 5.5-capable Windows PC.

## 1. Files Implemented

| File | Role |
| :--- | :--- |
| `Source/FourthCalamity/Interaction/FCInteractableInterface.h/.cpp` | Shared interface for any interactable object (doors, resources, workbenches, containers) |
| `Source/FourthCalamity/Interaction/FCInteractionComponent.h/.cpp` | Camera line trace, prompt events, cooldown guard, and server-authoritative RPC |
| `Source/FourthCalamity/Interaction/FCTestInteractable.h/.cpp` | Replicated test actor with repeatable and single-use modes |
| `Source/FourthCalamity/Characters/FCPlayerCharacter.h/.cpp` | Owns `InteractionComponent` and triggers `TryInteract()` on `IA_Interact` |

## 2. Step-by-Step Setup in Unreal Editor

### A. Create Enhanced Input for `E`
1. In Content Browser, create `Content/Input/` (if it doesn't exist yet).
2. Right-click → **Input → Input Action** → name it `IA_Interact` (Value Type: `Digital (bool)`).
3. Also create `IA_Move` (`Axis2D`), `IA_Look` (`Axis2D`), `IA_Jump` (`Digital`).
4. Right-click → **Input → Input Mapping Context** → name it `IMC_Default`.
5. Inside `IMC_Default`, add a mapping for `IA_Interact` bound to key **`E`**.

### B. Wire Character & Controller Blueprints
1. Create Blueprint child classes:
   - `BP_FCPlayerCharacter` (parent: `AFCPlayerCharacter`)
   - `BP_FCPlayerController` (parent: `AFCPlayerController`)
   - `BP_FCGameMode` (parent: `AFCGameMode`)
2. In `BP_FCPlayerController`, set **Default Mapping Context** = `IMC_Default`.
3. In `BP_FCPlayerCharacter`, assign `MoveAction`, `LookAction`, `JumpAction`, and `InteractAction` = `IA_Interact`.
4. In `BP_FCGameMode`, set **Default Pawn Class** = `BP_FCPlayerCharacter` and **Player Controller Class** = `BP_FCPlayerController`.
5. Set your level's **World Settings → GameMode Override** = `BP_FCGameMode`.

### C. Create the Interaction Prompt UI (`WBP_InteractionPrompt`)
1. Right-click Content Browser → **User Interface → Widget Blueprint** → name it `WBP_InteractionPrompt`.
2. Add a `TextBlock` near the lower-center of the screen (default visibility: `Collapsed`).
3. In `BP_FCPlayerCharacter` `BeginPlay` (only if `Is Locally Controlled`), create `WBP_InteractionPrompt`, add to viewport, and bind two events from `InteractionComponent`:
   - **`OnTargetChanged(NewTarget, PromptText)`**
     - If `IsValid(NewTarget)`: set text to `"[E] " + PromptText` and set visibility to `Visible`.
     - Else: set visibility to `Collapsed`.
   - **`OnInteractionResult(bSuccess, Target, FeedbackMessage)`**
     - Display `FeedbackMessage` briefly (toast/status text or `Print String` while prototyping).

### D. Place Test Objects in `LV_Ashlands_Prototype`
1. Create `BP_TestInteractable` (parent: `AFCTestInteractable`).
2. Assign a simple visible mesh (e.g., `/Engine/BasicShapes/Cube` or Cylinder) to `MeshComponent`.
3. Place **two** copies in `LV_Ashlands_Prototype`:
   - Beacon A: `bSingleUse = false`, `InteractionPrompt = "Inspect Test Beacon"`
   - Beacon B: `bSingleUse = true`, `InteractionPrompt = "Salvage One-Time Cache"`
4. Optionally enable **Debug Draw Trace** on `InteractionComponent` while testing.

## 3. Manual Test Checklist

| Test | Action | Expected Result |
| :--- | :--- | :--- |
| Look at resource | Aim crosshair at Beacon A within 3.5 m | Prompt `[E] Inspect Test Beacon` appears |
| Look away | Turn camera away from Beacon A | Prompt disappears |
| Press E | Press `E` while aiming at Beacon A | Server logs activation, count increments, feedback says `Activated: Inspect Test Beacon` |
| Press E repeatedly | Mash `E` rapidly (< 0.35 s) | Cooldown blocks duplicate rapid requests |
| Single-use lock | Interact with Beacon B once, then look again | Prompt disappears and second attempt is blocked |
| Move out of range | Walk > 3.5 m away | Prompt disappears; interaction does not trigger |
| Invalid object | Look at a wall / floor / sky and press `E` | No prompt, no interaction |
| Two-player test (PIE: 2 players, Dedicated/Listen) | Client 2 activates Beacon B | Both server and client stay in sync; client cannot re-use Beacon B |
