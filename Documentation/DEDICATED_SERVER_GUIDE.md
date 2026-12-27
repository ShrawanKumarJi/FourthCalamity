# Fourth Calamity — Dedicated Server & Packaging Guide (Task 007)

## Quick Option (Launcher UE 5.5 — No Source Build Needed)

To smoke-test 2-player networking immediately inside Unreal Editor:
1. Open `FourthCalamity.uproject` and load `LV_Ashlands_Prototype`.
2. Click the **⋮** menu next to **Play**.
3. Set **Number of Players** = `2`.
4. Set **Net Mode** = **Play As Listen Server** (or **Play As Client** to spin up a headless PIE server).
5. Verify both clients see:
   - Replicated player movement
   - Single-use `AFCTestInteractable` locking for everyone
   - Shared `AFCResourceNode` depletion & respawn
   - `COND_OwnerOnly` private inventories
   - Shared `AFCBaseStructure` placement & `AFCEnemyCharacter` combat

## Full Dedicated Server Build (Requires UE 5.5 Source Build)

Epic's Launcher binary does **not** compile `TargetType.Server`. Once you have a UE 5.5 source build (`EpicGames/UnrealEngine`, tag `5.5.x`):

### 1. Package Windows Client
```powershell
.\Build\package_windows_client.ps1 -EngineRoot "C:\Program Files\Epic Games\UE_5.5"
```

### 2. Package Dedicated Server
```powershell
.\Build\package_dedicated_server.ps1 -SourceEngineRoot "C:\UE_5.5_Source"
```

### 3. Run Local 2-Client Smoke Test
```powershell
.\Build\launch_local_2client_test.ps1 -Port 7777
```

## Connecting a Dedicated Server Shard to `Backend/`

With `Backend/docker-compose.yml` running (`GET http://localhost:3000/api/health`), shards register every `10–15 s` (TTL `30 s` in Redis):

```bash
curl -X POST http://localhost:3000/api/shards/heartbeat \
  -H "Content-Type: application/json" \
  -d '{
    "shardId": "ashlands-a",
    "regionId": "ashlands",
    "host": "127.0.0.1",
    "port": 7777,
    "playerCount": 2,
    "maxPlayers": 32
  }'
```

Verify active shards: `GET http://localhost:3000/api/shards?regionId=ashlands`.

## Troubleshooting Common UE 5.5 Build Errors

- **`Missing FourthCalamity.generated.h`:** Right-click `.uproject` → *Generate Visual Studio project files*, then rebuild `FourthCalamityEditor`.
- **`Dedicated server target not supported`:** Ensure `-SourceEngineRoot` points to a **source-built** UE 5.5 folder, not the Launcher install.
- **Shader compilation slow / out of VRAM:** Lower `r.Streaming.PoolSize` in `Config/DefaultEngine.ini` (see `BUILD_AND_SETUP.md`).
