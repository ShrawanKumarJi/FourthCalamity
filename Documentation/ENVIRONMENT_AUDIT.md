# Fourth Calamity — Environment Audit (Task 001)

> **Important honesty note:** This audit was executed inside the remote **Linux development VM**, not on a local Windows PC with `D:\FourthCalamity`. Unreal Engine 5.5 compilation, Visual Studio 2022 builds, and Windows packaging **cannot** run in this environment.

## 1. Remote Workspace Environment (Verified Here)

| Component | Status | Verified Value |
| :--- | :--- | :--- |
| Repository Path | Ready | `/home/antigravity/FourthCalamity` (branch: `develop`) |
| OS | Linux VM | Ubuntu 24.04 (`x86_64`) |
| Unreal Engine 5.5 | Not installed | Not available in this VM |
| Visual Studio 2022 / MSVC | Not installed | Not available on Linux (`g++ 13.3`, `clang++ 18.1`, `cmake 3.28`) |
| Git | Installed | `git 2.56.1` |
| Backend Runtime | Installed | `node v22.23.5`, `npm 12.2.2`, `docker 29.10.0`, `docker compose v5.8.0` |
| RAM / Disk | Modest VM | `15 GiB` RAM, `85 GiB` free disk |

## 2. Provided Hardware Profiles (Mismatch Flagged)

Two different Windows PC profiles appeared during planning:

| Profile | Specs | UE 5.5 Viability |
| :--- | :--- | :--- |
| **Actual laptop reported by developer** | Intel Core i7-4702MQ (2013), **4.00 GB RAM** (3.88 GB usable), **AMD Radeon HD 8600/8700M (1 GB VRAM)**, 238 GB SSD | **Cannot run UE 5.5** (insufficient RAM, VRAM, DX12 SM6 support, and disk space) |
| **Target dev profile in Task 001 prompt** | Windows PC, NVIDIA RTX 4060 (8 GB), 32 GB RAM, `D:\FourthCalamity\Game\FourthCalamity.uproject` | **Compatible** with UE 5.5 (Software Lumen / High preset) |

## 3. Project File & Module Audit

| Item | Status |
| :--- | :--- |
| `FourthCalamity.uproject` | Valid JSON, `EngineAssociation: "5.5"`, 8 plugins enabled (`EnhancedInput`, `CommonUI`, `ReplicationGraph`, `Niagara`, `OnlineSubsystem`, `OnlineSubsystemNull`, `ModelingToolsEditorMode`, `GameplayTagsEditor`) |
| Target Rules | `FourthCalamity.Target.cs`, `FourthCalamityEditor.Target.cs`, `FourthCalamityServer.Target.cs` (all `BuildSettingsVersion.V5`, `EngineIncludeOrderVersion.Unreal5_5`) |
| Module Build Rules | `Source/FourthCalamity/FourthCalamity.Build.cs` |
| Existing C++ Classes | `AFCGameMode`, `AFCGameState`, `AFCPlayerController`, `AFCPlayerCharacter`, `UFCCharacterMovementComponent` |
| Existing Configs | `Config/DefaultEngine.ini`, `DefaultGame.ini`, `DefaultInput.ini`, `DefaultScalability.ini` |
| Existing Blueprints / Maps | None yet (`.uasset` / `.umap` files must be created inside Unreal Editor on Windows; startup map configured as `/Game/Maps/LV_Ashlands_Prototype`) |
| Backend Stack | `Backend/` NestJS + PostgreSQL 16 + Redis 7 + Docker Compose — **built and verified passing** (5/5 unit tests + live Docker integration test) |

## 4. What Must Be Done on a UE 5.5-Capable Windows PC

1. Open `FourthCalamity.uproject` in **Unreal Engine 5.5** (with **Visual Studio 2022 + Game development with C++**).
2. Right-click `.uproject` → **Generate Visual Studio project files**.
3. Open `FourthCalamity.sln`, select **Development Editor | Win64**, and build `FourthCalamityEditor`.
4. Create `Content/Maps/LV_Ashlands_Prototype`, Enhanced Input assets (`IA_Move`, `IA_Look`, `IA_Jump`, `IA_Interact`, `IMC_Default`), and test in PIE.
