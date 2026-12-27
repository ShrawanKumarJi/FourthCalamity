// Copyright Fourth Calamity. All Rights Reserved.

#include "Survival/FCHealthComponent.h"
#include "Net/UnrealNetwork.h"
#include "FourthCalamity.h"

UFCHealthComponent::UFCHealthComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

void UFCHealthComponent::BeginPlay()
{
	Super::BeginPlay();

	if (GetOwner() && GetOwner()->HasAuthority())
	{
		CurrentHealth = FMath::Clamp(CurrentHealth, 0.0f, MaxHealth);
		bIsDead = (CurrentHealth <= 0.0f);
	}
}

void UFCHealthComponent::ApplyDamage(float Amount, AActor* InstigatorActor)
{
	AActor* OwnerActor = GetOwner();
	if (!OwnerActor || !OwnerActor->HasAuthority() || bIsDead || Amount <= 0.0f)
	{
		return;
	}

	const float OldHealth = CurrentHealth;
	CurrentHealth = FMath::Clamp(CurrentHealth - Amount, 0.0f, MaxHealth);
	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth, CurrentHealth - OldHealth);

	if (CurrentHealth <= 0.0f)
	{
		bIsDead = true;
		UE_LOG(LogFourthCalamity, Log, TEXT("Actor '%s' died (instigator='%s')."),
			*OwnerActor->GetName(), InstigatorActor ? *InstigatorActor->GetName() : TEXT("Environment"));
		OnDeath.Broadcast(InstigatorActor);
		OwnerActor->ForceNetUpdate();
	}
}

void UFCHealthComponent::Heal(float Amount)
{
	AActor* OwnerActor = GetOwner();
	if (!OwnerActor || !OwnerActor->HasAuthority() || bIsDead || Amount <= 0.0f)
	{
		return;
	}

	const float OldHealth = CurrentHealth;
	CurrentHealth = FMath::Clamp(CurrentHealth + Amount, 0.0f, MaxHealth);
	if (!FMath::IsNearlyEqual(OldHealth, CurrentHealth))
	{
		OnHealthChanged.Broadcast(CurrentHealth, MaxHealth, CurrentHealth - OldHealth);
	}
}

void UFCHealthComponent::ResetHealth()
{
	AActor* OwnerActor = GetOwner();
	if (!OwnerActor || !OwnerActor->HasAuthority())
	{
		return;
	}

	const float OldHealth = CurrentHealth;
	CurrentHealth = MaxHealth;
	bIsDead = false;
	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth, CurrentHealth - OldHealth);
	OwnerActor->ForceNetUpdate();
}

void UFCHealthComponent::OnRep_CurrentHealth(float OldHealth)
{
	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth, CurrentHealth - OldHealth);
}

void UFCHealthComponent::OnRep_IsDead()
{
	if (bIsDead)
	{
		OnDeath.Broadcast(nullptr);
	}
}

void UFCHealthComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(UFCHealthComponent, CurrentHealth);
	DOREPLIFETIME(UFCHealthComponent, bIsDead);
}
