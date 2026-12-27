// Copyright Fourth Calamity. All Rights Reserved.

#include "World/FCFactionComponent.h"
#include "Net/UnrealNetwork.h"

UFCFactionComponent::UFCFactionComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

bool UFCFactionComponent::Server_SelectFaction_Validate(EFCFaction NewFaction)
{
	return NewFaction == EFCFaction::Vanguard
		|| NewFaction == EFCFaction::GenesisCollective
		|| NewFaction == EFCFaction::Outlanders
		|| NewFaction == EFCFaction::Ascended;
}

void UFCFactionComponent::Server_SelectFaction_Implementation(EFCFaction NewFaction)
{
	if (!GetOwner() || !GetOwner()->HasAuthority() || ActiveFaction == NewFaction)
	{
		return;
	}

	ActiveFaction = NewFaction;
	OnFactionChanged.Broadcast(ActiveFaction);
}

float UFCFactionComponent::GetWeaponDamageBonus() const
{
	return ActiveFaction == EFCFaction::Vanguard ? 5.0f : 0.0f;
}

float UFCFactionComponent::GetRadiationMultiplier() const
{
	return ActiveFaction == EFCFaction::GenesisCollective ? 0.7f : 1.0f;
}

int32 UFCFactionComponent::GetScrapHarvestBonus() const
{
	return ActiveFaction == EFCFaction::Outlanders ? 1 : 0;
}

float UFCFactionComponent::GetXpMultiplier() const
{
	return ActiveFaction == EFCFaction::Ascended ? 1.25f : 1.0f;
}

void UFCFactionComponent::OnRep_ActiveFaction()
{
	OnFactionChanged.Broadcast(ActiveFaction);
}

void UFCFactionComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UFCFactionComponent, ActiveFaction);
}
