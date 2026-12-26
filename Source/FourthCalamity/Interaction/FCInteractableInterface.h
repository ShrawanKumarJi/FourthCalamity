// Copyright Fourth Calamity. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "FCInteractableInterface.generated.h"

UINTERFACE(MinimalAPI, BlueprintType)
class UFCInteractableInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * Reusable interaction contract for doors, resource nodes, workbenches, containers, and consoles.
 * Implement in C++ or Blueprints to participate in UFCInteractionComponent traces.
 */
class FOURTHCALAMITY_API IFCInteractableInterface
{
	GENERATED_BODY()

public:
	/** Returns true if Interactor is currently allowed to interact with this object. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "FourthCalamity|Interaction")
	bool CanInteract(AActor* Interactor) const;

	/** Returns the localized prompt text displayed to the player (e.g. "Salvage Scrap Pile"). */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "FourthCalamity|Interaction")
	FText GetInteractionText(AActor* Interactor) const;

	/**
	 * Executes the interaction. Called on the server (or standalone authority) after validation.
	 * Returns true if the interaction succeeded.
	 */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "FourthCalamity|Interaction")
	bool Interact(AActor* Interactor);
};
