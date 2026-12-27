// Copyright Fourth Calamity. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "FCCharacterMovementComponent.generated.h"

/**
 * Custom movement component stub ready for Phase 1 Task 002 (walk, sprint, crouch, climbing)
 * and network-predicted survival states.
 */
UCLASS()
class FOURTHCALAMITY_API UFCCharacterMovementComponent : public UCharacterMovementComponent
{
	GENERATED_BODY()

public:
	UFCCharacterMovementComponent(const FObjectInitializer& ObjectInitializer);

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "FourthCalamity|Movement", meta = (ClampMin = "100.0"))
	float WalkSpeed = 300.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "FourthCalamity|Movement", meta = (ClampMin = "100.0"))
	float SprintSpeed = 600.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "FourthCalamity|Movement", meta = (ClampMin = "50.0"))
	float CrouchWalkSpeed = 180.0f;
};
