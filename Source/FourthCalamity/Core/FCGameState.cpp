// Copyright Fourth Calamity. All Rights Reserved.

#include "Core/FCGameState.h"
#include "Net/UnrealNetwork.h"
#include "FourthCalamity.h"

AFCGameState::AFCGameState()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AFCGameState::SetWorldRegionId(FName NewRegionId)
{
	if (HasAuthority())
	{
		WorldRegionId = NewRegionId;
	}
}

void AFCGameState::SetCalamityPhase(uint8 NewPhase)
{
	if (HasAuthority() && CalamityPhase != NewPhase)
	{
		CalamityPhase = NewPhase;
		OnRep_CalamityPhase();
	}
}

void AFCGameState::OnRep_CalamityPhase()
{
	UE_LOG(LogFourthCalamity, Log, TEXT("CalamityPhase updated to %u in region '%s'"),
		static_cast<uint32>(CalamityPhase), *WorldRegionId.ToString());
}

void AFCGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AFCGameState, WorldRegionId);
	DOREPLIFETIME(AFCGameState, CalamityPhase);
}
