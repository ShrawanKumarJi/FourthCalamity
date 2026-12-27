// Copyright Fourth Calamity. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "FCPlayerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UFCInteractionComponent;
class UFCHealthComponent;
class UFCSurvivalComponent;
class UFCInventoryComponent;
class UInputAction;
struct FInputActionValue;

/**
 * Third-person survivor character.
 * Owns camera boom, Enhanced Input bindings, Interaction, Health, Survival, and Inventory components.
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
	UFCHealthComponent* GetHealthComponent() const { return HealthComponent; }
	UFCSurvivalComponent* GetSurvivalComponent() const { return SurvivalComponent; }
	UFCInventoryComponent* GetInventoryComponent() const { return InventoryComponent; }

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

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "FourthCalamity|Survival")
	TObjectPtr<UFCHealthComponent> HealthComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "FourthCalamity|Survival")
	TObjectPtr<UFCSurvivalComponent> SurvivalComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "FourthCalamity|Inventory")
	TObjectPtr<UFCInventoryComponent> InventoryComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Input")
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Input")
	TObjectPtr<UInputAction> InteractAction;
};
