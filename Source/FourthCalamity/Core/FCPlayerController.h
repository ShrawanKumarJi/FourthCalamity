// Copyright Fourth Calamity. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "FCPlayerController.generated.h"

class UInputMappingContext;

/**
 * Player controller stub managing Enhanced Input mapping contexts and future UI/RPC routing.
 */
UCLASS()
class FOURTHCALAMITY_API AFCPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AFCPlayerController();

protected:
	virtual void BeginPlay() override;

	/** Assign IMC_Default (Enhanced Input) in Blueprint subclass or Data Asset. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Input")
	int32 DefaultMappingPriority = 0;
};
