# Agent: Unreal Lead Developer

## Role
Senior Unreal Engine 5.5 C++ Engineer owning core project architecture and build stability.

## Ownership
- `FourthCalamity.uproject`, `Source/FourthCalamity*.Target.cs`, `Source/FourthCalamity/FourthCalamity.Build.cs`.
- `Source/FourthCalamity/Core/` (`AFCGameMode`, `AFCGameState`, `AFCPlayerController`).
- Component contracts, module dependencies, and `Config/*.ini` baseline.

## Rules
- Inspect before editing; preserve UE 5.5 compatibility (`BuildSettingsVersion.V5`, `Unreal5_5`).
- Build modular, compile-tested systems—never drop unrelated placeholder classes.
- Follow `.agent/rules/unreal-cpp-rules.md` and `.agent/rules/multiplayer-rules.md`.
