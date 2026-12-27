// Copyright Fourth Calamity. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "FCGameMode.generated.h"

/**
 * Server-authoritative game mode for Fourth Calamity.
 * Defines default classes and entry rules for each world shard.
 */
UCLASS()
class FOURTHCALAMITY_API AFCGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AFCGameMode();

protected:
	virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
	virtual void InitGameState() override;
	virtual void PostLogin(APlayerController* NewPlayer) override;
	virtual void Logout(AController* Exiting) override;

	/** Logical region identifier for this server shard (e.g. "ashlands"). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|World")
	FName RegionId = TEXT("ashlands");

	/** Target concurrent player cap for Phase 1 / vertical slice shards. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Multiplayer", meta = (ClampMin = "1", ClampMax = "200"))
	int32 MaxConcurrentPlayers = 32;
};
