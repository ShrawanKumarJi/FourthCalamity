// Copyright Fourth Calamity. All Rights Reserved.

#include "Characters/FCCharacterMovementComponent.h"

UFCCharacterMovementComponent::UFCCharacterMovementComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	NavAgentProps.bCanCrouch = true;
	bOrientRotationToMovement = true;
	RotationRate = FRotator(0.0f, 540.0f, 0.0f);

	MaxWalkSpeed = WalkSpeed;
	MaxWalkSpeedCrouched = CrouchWalkSpeed;
	JumpZVelocity = 520.0f;
	AirControl = 0.2f;
}
