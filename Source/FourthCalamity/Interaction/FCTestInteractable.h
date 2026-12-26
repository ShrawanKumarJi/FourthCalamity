// Copyright Fourth Calamity. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interaction/FCInteractableInterface.h"
#include "FCTestInteractable.generated.h"

class UStaticMeshComponent;

/**
 * Reusable test actor implementing IFCInteractableInterface for verifying Task 002 in Editor/PIE.
 * Supports both repeatable and single-use modes with replicated activation state.
 */
UCLASS()
class FOURTHCALAMITY_API AFCTestInteractable : public AActor, public IFCInteractableInterface
{
	GENERATED_BODY()

public:
	AFCTestInteractable();

	// IFCInteractableInterface
	virtual bool CanInteract_Implementation(AActor* Interactor) const override;
	virtual FText GetInteractionText_Implementation(AActor* Interactor) const override;
	virtual bool Interact_Implementation(AActor* Interactor) override;

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Interaction")
	int32 GetInteractionCount() const { return InteractionCount; }

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Interaction")
	bool HasBeenUsed() const { return bHasBeenUsed; }

protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION()
	void OnRep_HasBeenUsed();

	/** Optional Blueprint hook for VFX, sound, door animation, or UI popups. */
	UFUNCTION(BlueprintImplementableEvent, Category = "FourthCalamity|Interaction")
	void BP_OnInteracted(AActor* Interactor, int32 NewCount);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> MeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "FourthCalamity|Interaction")
	FText InteractionPrompt = NSLOCTEXT("FourthCalamity", "TestBeaconPrompt", "Inspect Test Beacon");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "FourthCalamity|Interaction")
	bool bSingleUse = false;

	UPROPERTY(ReplicatedUsing = OnRep_HasBeenUsed, BlueprintReadOnly, Category = "FourthCalamity|Interaction")
	bool bHasBeenUsed = false;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "FourthCalamity|Interaction")
	int32 InteractionCount = 0;
};
