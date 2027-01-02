// Copyright Fourth Calamity. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "FCBackendClientSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FFCOnBackendResponse, bool, bSuccess, const FString&, ResponseBody);

/**
 * HTTP client subsystem for server-to-backend persistence calls
 * (shard heartbeats, cross-server transfer prepare/claim) against Backend/ NestJS API.
 * Never ship admin credentials inside game clients; configure internal URL on dedicated servers.
 */
UCLASS()
class FOURTHCALAMITY_API UFCBackendClientSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "FourthCalamity|Backend")
	void SetBackendBaseUrl(const FString& InBaseUrl);

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Backend")
	FString GetBackendBaseUrl() const { return BackendBaseUrl; }

	/** Configures the dedicated-server X-Server-Key header (never embed this in shipped game clients). */
	UFUNCTION(BlueprintCallable, Category = "FourthCalamity|Backend")
	void SetServerApiKey(const FString& InServerApiKey);

	/** Configures the optional player Bearer session token for client-authenticated requests. */
	UFUNCTION(BlueprintCallable, Category = "FourthCalamity|Backend")
	void SetSessionToken(const FString& InSessionToken);

	/** Registers/refreshes this dedicated server shard in Redis (POST /api/shards/heartbeat). */
	UFUNCTION(BlueprintCallable, Category = "FourthCalamity|Backend")
	void SendShardHeartbeat(
		const FString& ShardId,
		const FString& RegionId,
		const FString& Host,
		int32 Port,
		int32 PlayerCount,
		int32 MaxPlayers
	);

	/** Commits character coordinates and requests a single-use Redis transfer token (POST /api/transfers/prepare). */
	UFUNCTION(BlueprintCallable, Category = "FourthCalamity|Backend")
	void PrepareShardTransfer(
		const FString& CharacterId,
		const FString& SourceShardId,
		const FString& DestinationRegionId,
		const FVector& Position
	);

	/** Claims and atomically consumes a single-use transfer token (POST /api/transfers/claim). */
	UFUNCTION(BlueprintCallable, Category = "FourthCalamity|Backend")
	void ClaimShardTransfer(const FString& TransferToken);

	/** Persists validated character transform and survival vitals (PATCH /api/characters/:id/state). */
	UFUNCTION(BlueprintCallable, Category = "FourthCalamity|Backend")
	void SaveCharacterState(
		const FString& CharacterId,
		const FString& RegionId,
		const FVector& Position,
		float Health,
		float Stamina,
		float Hunger,
		float Hydration,
		float Radiation
	);

	/** Executes an atomic server-owned crafting recipe (POST /api/crafting/execute). */
	UFUNCTION(BlueprintCallable, Category = "FourthCalamity|Backend")
	void ExecuteServerCraft(
		const FString& IdempotencyKey,
		const FString& CharacterId,
		const FString& RecipeId,
		int32 OutputSlotIndex
	);

	/** Unlocks a discovery once and awards server-owned XP (POST /api/research/discover). */
	UFUNCTION(BlueprintCallable, Category = "FourthCalamity|Backend")
	void RecordDiscovery(const FString& CharacterId, const FString& DiscoveryId);

	/** Claims a strategic zone for a faction (POST /api/territories/claim; leader/officer only). */
	UFUNCTION(BlueprintCallable, Category = "FourthCalamity|Backend")
	void ClaimTerritory(
		const FString& ZoneId,
		const FString& RegionId,
		const FString& FactionId,
		const FString& ActorCharacterId
	);

	/** Upserts survivor live presence in Redis (POST /api/shards/:shardId/presence). */
	UFUNCTION(BlueprintCallable, Category = "FourthCalamity|Backend")
	void SendPresence(
		const FString& ShardId,
		const FString& CharacterId,
		const FString& DisplayName,
		const FString& RegionId,
		const FString& FactionId,
		const FVector& Position
	);

	/** Lists active survivors in a shard (GET /api/shards/:shardId/presence). */
	UFUNCTION(BlueprintCallable, Category = "FourthCalamity|Backend")
	void FetchPresence(const FString& ShardId, const FString& RegionId = TEXT(""));

	UPROPERTY(BlueprintAssignable, Category = "FourthCalamity|Backend|Events")
	FFCOnBackendResponse OnHeartbeatResponse;

	UPROPERTY(BlueprintAssignable, Category = "FourthCalamity|Backend|Events")
	FFCOnBackendResponse OnTransferResponse;

	UPROPERTY(BlueprintAssignable, Category = "FourthCalamity|Backend|Events")
	FFCOnBackendResponse OnCharacterStateResponse;

	UPROPERTY(BlueprintAssignable, Category = "FourthCalamity|Backend|Events")
	FFCOnBackendResponse OnCraftResponse;

	UPROPERTY(BlueprintAssignable, Category = "FourthCalamity|Backend|Events")
	FFCOnBackendResponse OnDiscoveryResponse;

	UPROPERTY(BlueprintAssignable, Category = "FourthCalamity|Backend|Events")
	FFCOnBackendResponse OnTerritoryResponse;

	UPROPERTY(BlueprintAssignable, Category = "FourthCalamity|Backend|Events")
	FFCOnBackendResponse OnPresenceResponse;

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Backend")
	FString BackendBaseUrl = TEXT("http://127.0.0.1:3000/api");

private:
	FString ServerApiKey;
	FString SessionToken;

	void SendJson(
		const FString& Verb,
		const FString& RelativePath,
		const TSharedRef<class FJsonObject>& JsonBody,
		FFCOnBackendResponse& CallbackEvent
	);
};
