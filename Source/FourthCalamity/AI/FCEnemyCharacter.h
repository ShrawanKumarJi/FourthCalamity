// Copyright Fourth Calamity. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "FCEnemyCharacter.generated.h"

class UFCHealthComponent;

UENUM(BlueprintType)
enum class EFCEnemyState : uint8
{
	Patrol UMETA(DisplayName = "Patrol"),
	Chase  UMETA(DisplayName = "Chase"),
	Attack UMETA(DisplayName = "Attack"),
	Dead   UMETA(DisplayName = "Dead")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FFCOnEnemyKilled, AActor*, Killer, FName, LootItemId, int32, LootAmount);

/**
 * First Phase 1 enemy ("Infected") with a lightweight, server-authoritative state machine
 * (Patrol -> Chase -> Attack -> Dead) and scrap loot reward hook.
 */
UCLASS()
class FOURTHCALAMITY_API AFCEnemyCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AFCEnemyCharacter();

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|AI")
	EFCEnemyState GetEnemyState() const { return CurrentState; }

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|AI")
	UFCHealthComponent* GetHealthComponent() const { return HealthComponent; }

	UPROPERTY(BlueprintAssignable, Category = "FourthCalamity|AI|Events")
	FFCOnEnemyKilled OnEnemyKilled;

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	void UpdateAI();

	UFUNCTION()
	void HandleDeath(AActor* InstigatorActor);

	UFUNCTION()
	void OnRep_EnemyState();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UFCHealthComponent> HealthComponent;

	UPROPERTY(ReplicatedUsing = OnRep_EnemyState, BlueprintReadOnly, Category = "FourthCalamity|AI")
	EFCEnemyState CurrentState = EFCEnemyState::Patrol;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|AI", meta = (ClampMin = "100.0"))
	float DetectionRadius = 1100.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|AI", meta = (ClampMin = "50.0"))
	float AttackRange = 190.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|AI", meta = (ClampMin = "1.0"))
	float AttackDamage = 12.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|AI", meta = (ClampMin = "0.25"))
	float AttackCooldownSeconds = 1.4f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|AI", meta = (ClampMin = "0.1"))
	float AIUpdateIntervalSeconds = 0.25f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "FourthCalamity|AI|Patrol", meta = (ClampMin = "50.0"))
	float PatrolRadius = 450.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|AI|Loot")
	FName LootItemId = TEXT("scrap_metal");

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|AI|Loot", meta = (ClampMin = "0"))
	int32 LootAmount = 3;

private:
	FVector HomeLocation = FVector::ZeroVector;
	FTimerHandle AITimerHandle;
	double LastAttackTime = -100.0;
};
