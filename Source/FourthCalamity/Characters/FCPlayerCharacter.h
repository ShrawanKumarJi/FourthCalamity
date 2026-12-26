// Copyright Fourth Calamity. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "FCPlayerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UFCInteractionComponent;
class UInputAction;
struct FInputActionValue;

/**
 * Third-person survivor character.
 * Owns camera boom, Enhanced Input bindings, and server-authoritative UFCInteractionComponent.
 */
UCLASS()
class FOURTHCALAMITY_API AFCPlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	explicit AFCPlayerCharacter(const FObjectInitializer& ObjectInitializer);

	USpringArmComponent* GetCameraBoom() const { return CameraBoom; }
	UCameraComponent* GetFollowCamera() const { return FollowCamera; }
	UFCInteractionComponent* GetInteractionComponent() const { return InteractionComponent; }

protected:
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	void HandleMove(const FInputActionValue& Value);
	void HandleLook(const FInputActionValue& Value);
	void HandleInteract();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "FourthCalamity|Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "FourthCalamity|Camera")
	TObjectPtr<UCameraComponent> FollowCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "FourthCalamity|Interaction")
	TObjectPtr<UFCInteractionComponent> InteractionComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Input")
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Input")
	TObjectPtr<UInputAction> InteractAction;
};
