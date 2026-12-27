// Copyright Fourth Calamity. All Rights Reserved.

#include "Building/FCPowerGridComponent.h"
#include "Net/UnrealNetwork.h"

UFCPowerGridComponent::UFCPowerGridComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

void UFCPowerGridComponent::BeginPlay()
{
	Super::BeginPlay();

	if (GetOwner() && GetOwner()->HasAuthority())
	{
		ProducedKW = BasePowerKW;
		ConsumedKW = 0;
		bIsPowered = ProducedKW >= ConsumedKW;
	}
}

void UFCPowerGridComponent::SetNodeCounts(int32 SolarPanels, int32 Shields, int32 Turrets, int32 HydroPods)
{
	if (!GetOwner() || !GetOwner()->HasAuthority())
	{
		return;
	}

	const int32 SafeSolar = FMath::Max(0, SolarPanels);
	const int32 SafeShields = FMath::Max(0, Shields);
	const int32 SafeTurrets = FMath::Max(0, Turrets);
	const int32 SafeHydro = FMath::Max(0, HydroPods);

	ProducedKW = BasePowerKW + SafeSolar * SolarPanelKW;
	ConsumedKW = SafeShields * ShieldDrawKW + SafeTurrets * TurretDrawKW + SafeHydro * HydroDrawKW;
	bIsPowered = ProducedKW >= ConsumedKW;

	OnPowerGridChanged.Broadcast(ProducedKW, ConsumedKW, bIsPowered);
}

void UFCPowerGridComponent::OnRep_PowerGrid()
{
	OnPowerGridChanged.Broadcast(ProducedKW, ConsumedKW, bIsPowered);
}

void UFCPowerGridComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UFCPowerGridComponent, ProducedKW);
	DOREPLIFETIME(UFCPowerGridComponent, ConsumedKW);
	DOREPLIFETIME(UFCPowerGridComponent, bIsPowered);
}
