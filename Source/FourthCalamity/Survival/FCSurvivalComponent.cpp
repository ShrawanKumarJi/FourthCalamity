// Copyright Fourth Calamity. All Rights Reserved.

#include "Survival/FCSurvivalComponent.h"
#include "Survival/FCHealthComponent.h"
#include "World/FCFactionComponent.h"
#include "Engine/World.h"
#include "Net/UnrealNetwork.h"
#include "TimerManager.h"

UFCSurvivalComponent::UFCSurvivalComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

void UFCSurvivalComponent::BeginPlay()
{
	Super::BeginPlay();

	if (AActor* OwnerActor = GetOwner())
	{
		CachedHealthComponent = OwnerActor->FindComponentByClass<UFCHealthComponent>();

		if (OwnerActor->HasAuthority() && GetWorld())
		{
			GetWorld()->GetTimerManager().SetTimer(
				SurvivalTimerHandle,
				this,
				&UFCSurvivalComponent::UpdateSurvival,
				UpdateIntervalSeconds,
				true
			);
		}
	}
}

void UFCSurvivalComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().ClearTimer(SurvivalTimerHandle);
	}

	Super::EndPlay(EndPlayReason);
}

void UFCSurvivalComponent::UpdateSurvival()
{
	AActor* OwnerActor = GetOwner();
	if (!OwnerActor || !OwnerActor->HasAuthority())
	{
		return;
	}

	if (CachedHealthComponent.IsValid() && CachedHealthComponent->IsDead())
	{
		return;
	}

	Hunger = FMath::Clamp(Hunger - HungerDrainPerTick, 0.0f, 100.0f);
	Hydration = FMath::Clamp(Hydration - HydrationDrainPerTick, 0.0f, 100.0f);
	Stamina = FMath::Clamp(Stamina + StaminaRegenPerTick, 0.0f, 100.0f);

	const UFCFactionComponent* Faction = OwnerActor->FindComponentByClass<UFCFactionComponent>();
	const float RadMult = Faction ? Faction->GetRadiationMultiplier() : 1.0f;
	const float NetRadiationDelta = (ActiveRadiationExposurePerTick > 0.0f)
		? (ActiveRadiationExposurePerTick * RadMult)
		: -PassiveRadiationDecayPerTick;
	Radiation = FMath::Clamp(Radiation + NetRadiationDelta, 0.0f, 100.0f);

	float EnvironmentalDamage = 0.0f;
	if (Hunger <= 0.0f)
	{
		EnvironmentalDamage += CriticalDamagePerTick;
	}
	if (Hydration <= 0.0f)
	{
		EnvironmentalDamage += CriticalDamagePerTick;
	}
	if (Radiation >= HighRadiationThreshold)
	{
		EnvironmentalDamage += CriticalDamagePerTick;
	}

	if (EnvironmentalDamage > 0.0f && CachedHealthComponent.IsValid())
	{
		CachedHealthComponent->ApplyDamage(EnvironmentalDamage, nullptr);
	}

	OnSurvivalStatsChanged.Broadcast(Stamina, Hunger, Hydration, Radiation);
}

void UFCSurvivalComponent::ConsumeFood(float Amount)
{
	AActor* OwnerActor = GetOwner();
	if (!OwnerActor || !OwnerActor->HasAuthority() || Amount <= 0.0f)
	{
		return;
	}

	Hunger = FMath::Clamp(Hunger + Amount, 0.0f, 100.0f);
	OnSurvivalStatsChanged.Broadcast(Stamina, Hunger, Hydration, Radiation);
	OwnerActor->ForceNetUpdate();
}

void UFCSurvivalComponent::ConsumeWater(float Amount)
{
	AActor* OwnerActor = GetOwner();
	if (!OwnerActor || !OwnerActor->HasAuthority() || Amount <= 0.0f)
	{
		return;
	}

	Hydration = FMath::Clamp(Hydration + Amount, 0.0f, 100.0f);
	OnSurvivalStatsChanged.Broadcast(Stamina, Hunger, Hydration, Radiation);
	OwnerActor->ForceNetUpdate();
}

void UFCSurvivalComponent::ReduceRadiation(float Amount)
{
	AActor* OwnerActor = GetOwner();
	if (!OwnerActor || !OwnerActor->HasAuthority() || Amount <= 0.0f)
	{
		return;
	}

	Radiation = FMath::Clamp(Radiation - Amount, 0.0f, 100.0f);
	OnSurvivalStatsChanged.Broadcast(Stamina, Hunger, Hydration, Radiation);
	OwnerActor->ForceNetUpdate();
}

bool UFCSurvivalComponent::TryConsumeStamina(float Amount)
{
	AActor* OwnerActor = GetOwner();
	if (!OwnerActor || !OwnerActor->HasAuthority() || Amount <= 0.0f || Stamina < Amount)
	{
		return false;
	}

	Stamina = FMath::Clamp(Stamina - Amount, 0.0f, 100.0f);
	OnSurvivalStatsChanged.Broadcast(Stamina, Hunger, Hydration, Radiation);
	return true;
}

void UFCSurvivalComponent::SetRadiationExposurePerTick(float ExposureRate)
{
	if (GetOwner() && GetOwner()->HasAuthority())
	{
		ActiveRadiationExposurePerTick = FMath::Max(0.0f, ExposureRate);
	}
}

void UFCSurvivalComponent::OnRep_SurvivalStats()
{
	OnSurvivalStatsChanged.Broadcast(Stamina, Hunger, Hydration, Radiation);
}

void UFCSurvivalComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(UFCSurvivalComponent, Stamina);
	DOREPLIFETIME(UFCSurvivalComponent, Hunger);
	DOREPLIFETIME(UFCSurvivalComponent, Hydration);
	DOREPLIFETIME(UFCSurvivalComponent, Radiation);
}
