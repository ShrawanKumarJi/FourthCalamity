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

	UPROPERTY(BlueprintAssignable, Category = "FourthCalamity|Backend|Events")
	FFCOnBackendResponse OnHeartbeatResponse;

	UPROPERTY(BlueprintAssignable, Category = "FourthCalamity|Backend|Events")
	FFCOnBackendResponse OnTransferResponse;

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Backend")
	FString BackendBaseUrl = TEXT("http://127.0.0.1:3000/api");

private:
	void PostJson(
		const FString& RelativePath,
		const TSharedRef<class FJsonObject>& JsonBody,
		FFCOnBackendResponse& CallbackEvent
	);
};
