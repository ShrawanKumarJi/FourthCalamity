// Copyright Fourth Calamity. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interaction/FCInteractableInterface.h"
#include "FCResourceNode.generated.h"

class UStaticMeshComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(
	FFCOnResourceHarvested,
	AActor*, Harvester,
	FName, ResourceId,
	int32, YieldAmount
);

/**
 * Data-configurable harvestable resource node implementing IFCInteractableInterface.
 * Validates harvests on the server, replicates depletion, and optionally respawns via timer.
 * Future Task 006 UFCInventoryComponent can bind to OnResourceHarvested to grant items atomically.
 */
UCLASS()
class FOURTHCALAMITY_API AFCResourceNode : public AActor, public IFCInteractableInterface
{
	GENERATED_BODY()

public:
	AFCResourceNode();

	// IFCInteractableInterface
	virtual bool CanInteract_Implementation(AActor* Interactor) const override;
	virtual FText GetInteractionText_Implementation(AActor* Interactor) const override;
	virtual bool Interact_Implementation(AActor* Interactor) override;

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Gathering")
	FName GetResourceId() const { return ResourceId; }

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Gathering")
	int32 GetRemainingHarvests() const { return RemainingHarvests; }

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Gathering")
	bool IsDepleted() const { return bDepleted; }

	UPROPERTY(BlueprintAssignable, Category = "FourthCalamity|Gathering|Events")
	FFCOnResourceHarvested OnResourceHarvested;

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	void RespawnNode();

	UFUNCTION()
	void OnRep_Depleted();

	UFUNCTION(BlueprintImplementableEvent, Category = "FourthCalamity|Gathering")
	void BP_OnHarvested(AActor* Harvester, int32 Remaining);

	UFUNCTION(BlueprintImplementableEvent, Category = "FourthCalamity|Gathering")
	void BP_OnDepleted();

	UFUNCTION(BlueprintImplementableEvent, Category = "FourthCalamity|Gathering")
	void BP_OnRespawned();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> MeshComponent;

	/** Logical item ID (e.g. "scrap_metal", "ration_pack", "water_filter"). Never hardcoded in components. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "FourthCalamity|Gathering")
	FName ResourceId = TEXT("scrap_metal");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "FourthCalamity|Gathering")
	FText DisplayName = NSLOCTEXT("FourthCalamity", "DefaultResourceName", "Scrap Metal");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "FourthCalamity|Gathering", meta = (ClampMin = "1"))
	int32 YieldPerHarvest = 2;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "FourthCalamity|Gathering", meta = (ClampMin = "1"))
	int32 MaxHarvests = 3;

	/** Seconds until a depleted node regenerates (0 = never respawns). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "FourthCalamity|Gathering", meta = (ClampMin = "0.0"))
	float RespawnSeconds = 60.0f;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "FourthCalamity|Gathering")
	int32 RemainingHarvests = 3;

	UPROPERTY(ReplicatedUsing = OnRep_Depleted, BlueprintReadOnly, Category = "FourthCalamity|Gathering")
	bool bDepleted = false;

private:
	FTimerHandle RespawnTimerHandle;
};
