// Copyright Fourth Calamity. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "FCSurvivalComponent.generated.h"

class UFCHealthComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(
	FFCOnSurvivalStatsChanged,
	float, Stamina,
	float, Hunger,
	float, Hydration,
	float, Radiation
);

/**
 * Server-authoritative Phase 1 survival stats (Stamina, Hunger, Hydration, Radiation).
 * Updates on a configurable timer and routes critical penalties to UFCHealthComponent.
 */
UCLASS(ClassGroup = (FourthCalamity), meta = (BlueprintSpawnableComponent))
class FOURTHCALAMITY_API UFCSurvivalComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UFCSurvivalComponent();

	UFUNCTION(BlueprintAuthorityOnly, BlueprintCallable, Category = "FourthCalamity|Survival")
	void ConsumeFood(float Amount);

	UFUNCTION(BlueprintAuthorityOnly, BlueprintCallable, Category = "FourthCalamity|Survival")
	void ConsumeWater(float Amount);

	UFUNCTION(BlueprintAuthorityOnly, BlueprintCallable, Category = "FourthCalamity|Survival")
	void ReduceRadiation(float Amount);

	UFUNCTION(BlueprintAuthorityOnly, BlueprintCallable, Category = "FourthCalamity|Survival")
	bool TryConsumeStamina(float Amount);

	/** Set by radiation storm/anomaly volumes on the server (units per update interval). */
	UFUNCTION(BlueprintAuthorityOnly, BlueprintCallable, Category = "FourthCalamity|Survival")
	void SetRadiationExposurePerTick(float ExposureRate);

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Survival")
	float GetStamina() const { return Stamina; }

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Survival")
	float GetHunger() const { return Hunger; }

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Survival")
	float GetHydration() const { return Hydration; }

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Survival")
	float GetRadiation() const { return Radiation; }

	UPROPERTY(BlueprintAssignable, Category = "FourthCalamity|Survival|Events")
	FFCOnSurvivalStatsChanged OnSurvivalStatsChanged;

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	void UpdateSurvival();

	UFUNCTION()
	void OnRep_SurvivalStats();

	UPROPERTY(ReplicatedUsing = OnRep_SurvivalStats, BlueprintReadOnly, Category = "FourthCalamity|Survival")
	float Stamina = 100.0f;

	UPROPERTY(ReplicatedUsing = OnRep_SurvivalStats, BlueprintReadOnly, Category = "FourthCalamity|Survival")
	float Hunger = 100.0f;

	UPROPERTY(ReplicatedUsing = OnRep_SurvivalStats, BlueprintReadOnly, Category = "FourthCalamity|Survival")
	float Hydration = 100.0f;

	UPROPERTY(ReplicatedUsing = OnRep_SurvivalStats, BlueprintReadOnly, Category = "FourthCalamity|Survival")
	float Radiation = 0.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Survival|Rates", meta = (ClampMin = "0.5"))
	float UpdateIntervalSeconds = 5.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Survival|Rates", meta = (ClampMin = "0.0"))
	float HungerDrainPerTick = 0.75f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Survival|Rates", meta = (ClampMin = "0.0"))
	float HydrationDrainPerTick = 1.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Survival|Rates", meta = (ClampMin = "0.0"))
	float StaminaRegenPerTick = 12.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Survival|Rates", meta = (ClampMin = "0.0"))
	float PassiveRadiationDecayPerTick = 0.5f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Survival|Rates", meta = (ClampMin = "0.0"))
	float CriticalDamagePerTick = 3.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Survival|Rates", meta = (ClampMin = "10.0", ClampMax = "100.0"))
	float HighRadiationThreshold = 75.0f;

private:
	float ActiveRadiationExposurePerTick = 0.0f;
	FTimerHandle SurvivalTimerHandle;
	TWeakObjectPtr<UFCHealthComponent> CachedHealthComponent;
};
