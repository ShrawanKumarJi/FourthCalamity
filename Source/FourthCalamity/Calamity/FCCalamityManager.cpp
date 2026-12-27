// Copyright Fourth Calamity. All Rights Reserved.

#include "Calamity/FCCalamityManager.h"
#include "Core/FCGameState.h"
#include "Characters/FCPlayerCharacter.h"
#include "Survival/FCSurvivalComponent.h"
#include "Building/FCBaseStructure.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "TimerManager.h"
#include "FourthCalamity.h"

AFCCalamityManager::AFCCalamityManager()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AFCCalamityManager::BeginPlay()
{
	Super::BeginPlay();

	if (!HasAuthority() || !GetWorld())
	{
		return;
	}

	SetActiveCalamity(ActiveCalamity);

	GetWorld()->GetTimerManager().SetTimer(
		HazardTimerHandle,
		this,
		&AFCCalamityManager::UpdateHazardExposure,
		HazardUpdateIntervalSeconds,
		true
	);

	if (bAutoCycle)
	{
		GetWorld()->GetTimerManager().SetTimer(
			CycleTimerHandle,
			this,
			&AFCCalamityManager::AdvanceCalamityCycle,
			CycleDurationSeconds,
			true
		);
	}
}

void AFCCalamityManager::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().ClearTimer(HazardTimerHandle);
		GetWorld()->GetTimerManager().ClearTimer(CycleTimerHandle);
	}

	Super::EndPlay(EndPlayReason);
}

void AFCCalamityManager::SetActiveCalamity(EFCCalamityType NewCalamity)
{
	if (!HasAuthority())
	{
		return;
	}

	ActiveCalamity = NewCalamity;

	if (UWorld* World = GetWorld())
	{
		if (AFCGameState* FCState = World->GetGameState<AFCGameState>())
		{
			FCState->SetCalamityPhase(static_cast<uint8>(NewCalamity));
		}
	}

	UE_LOG(LogFourthCalamity, Log, TEXT("Calamity changed to phase %u"), static_cast<uint32>(NewCalamity));
	OnCalamityChanged.Broadcast(NewCalamity);
	UpdateHazardExposure();
}

void AFCCalamityManager::AdvanceCalamityCycle()
{
	if (ActiveCalamity == EFCCalamityType::Calm)
	{
		SetActiveCalamity(EFCCalamityType::RadiationStorm);
	}
	else
	{
		SetActiveCalamity(EFCCalamityType::Calm);
	}
}

bool AFCCalamityManager::IsLocationShielded(const FVector& WorldLocation) const
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return false;
	}

	for (TActorIterator<AFCBaseStructure> It(World); It; ++It)
	{
		const AFCBaseStructure* Structure = *It;
		if (IsValid(Structure) && Structure->IsPointProtectedByShield(WorldLocation))
		{
			return true;
		}
	}

	return false;
}

void AFCCalamityManager::UpdateHazardExposure()
{
	UWorld* World = GetWorld();
	if (!HasAuthority() || !World)
	{
		return;
	}

	float BaseExposure = 0.0f;
	if (ActiveCalamity == EFCCalamityType::RadiationStorm)
	{
		BaseExposure = RadiationStormExposurePerTick;
	}
	else if (ActiveCalamity == EFCCalamityType::Convergence)
	{
		BaseExposure = ConvergenceExposurePerTick;
	}

	for (TActorIterator<AFCPlayerCharacter> It(World); It; ++It)
	{
		AFCPlayerCharacter* Player = *It;
		if (!IsValid(Player))
		{
			continue;
		}

		if (UFCSurvivalComponent* Survival = Player->GetSurvivalComponent())
		{
			const bool bShielded = (BaseExposure > 0.0f) && IsLocationShielded(Player->GetActorLocation());
			Survival->SetRadiationExposurePerTick(bShielded ? 0.0f : BaseExposure);
		}
	}
}
