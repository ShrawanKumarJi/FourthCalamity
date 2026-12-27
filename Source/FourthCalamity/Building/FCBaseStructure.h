// Copyright Fourth Calamity. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interaction/FCInteractableInterface.h"
#include "FCBaseStructure.generated.h"

class UStaticMeshComponent;
class UFCHealthComponent;

/**
 * Replicated modular base structure actor ready for Backend settlement persistence.
 * Mirrors PostgreSQL settlement_structures (structure_type, transform, health, structure_data).
 */
UCLASS()
class FOURTHCALAMITY_API AFCBaseStructure : public AActor, public IFCInteractableInterface
{
	GENERATED_BODY()

public:
	AFCBaseStructure();

	/** Server-only initializer called immediately after spawning from UFCBuildingComponent. */
	void InitializeStructure(FName InStructureId, const FString& InOwnerId, bool bInShield, float InShieldRadius);

	// IFCInteractableInterface
	virtual bool CanInteract_Implementation(AActor* Interactor) const override;
	virtual FText GetInteractionText_Implementation(AActor* Interactor) const override;
	virtual bool Interact_Implementation(AActor* Interactor) override;

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Building")
	FName GetStructureId() const { return StructureId; }

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Building")
	FString GetOwnerPersistentId() const { return OwnerPersistentId; }

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Building")
	bool ProvidesCalamityShield() const { return bProvidesCalamityShield; }

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Building")
	float GetShieldRadius() const { return ShieldRadius; }

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Building")
	UFCHealthComponent* GetHealthComponent() const { return HealthComponent; }

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Building")
	bool IsPointProtectedByShield(const FVector& WorldPoint) const;

protected:
	virtual void BeginPlay() override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION()
	void HandleStructureDestroyed(AActor* InstigatorActor);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> MeshComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UFCHealthComponent> HealthComponent;

	UPROPERTY(Replicated, EditAnywhere, BlueprintReadOnly, Category = "FourthCalamity|Building")
	FName StructureId = TEXT("wall_module");

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "FourthCalamity|Building")
	FString OwnerPersistentId;

	UPROPERTY(Replicated, EditAnywhere, BlueprintReadOnly, Category = "FourthCalamity|Building|CalamityShield")
	bool bProvidesCalamityShield = false;

	UPROPERTY(Replicated, EditAnywhere, BlueprintReadOnly, Category = "FourthCalamity|Building|CalamityShield")
	float ShieldRadius = 460.0f;
};
