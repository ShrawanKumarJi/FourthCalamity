// Copyright Fourth Calamity. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "FCGameState.generated.h"

/**
 * Replicated shard-level world state visible to all connected clients.
 */
UCLASS()
class FOURTHCALAMITY_API AFCGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	AFCGameState();

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|World")
	FName GetWorldRegionId() const { return WorldRegionId; }

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Calamity")
	uint8 GetCalamityPhase() const { return CalamityPhase; }

	/** Server-only setter for the region identifier. */
	void SetWorldRegionId(FName NewRegionId);

	/** Server-only setter for regional calamity phase (0 = calm, higher = escalating hazard). */
	UFUNCTION(BlueprintAuthorityOnly, BlueprintCallable, Category = "FourthCalamity|Calamity")
	void SetCalamityPhase(uint8 NewPhase);

protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION()
	void OnRep_CalamityPhase();

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "FourthCalamity|World")
	FName WorldRegionId = TEXT("ashlands");

	UPROPERTY(ReplicatedUsing = OnRep_CalamityPhase, BlueprintReadOnly, Category = "FourthCalamity|Calamity")
	uint8 CalamityPhase = 0;
};
