// Copyright Fourth Calamity. All Rights Reserved.

#include "World/FCStoryProgressionComponent.h"
#include "World/FCFactionComponent.h"
#include "Net/UnrealNetwork.h"

UFCStoryProgressionComponent::UFCStoryProgressionComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

void UFCStoryProgressionComponent::BeginPlay()
{
	Super::BeginPlay();

	if (AActor* OwnerActor = GetOwner())
	{
		CachedFactionComponent = OwnerActor->FindComponentByClass<UFCFactionComponent>();
	}
}

void UFCStoryProgressionComponent::RecordHarvest(int32 Count)
{
	if (!GetOwner() || !GetOwner()->HasAuthority() || Count <= 0)
	{
		return;
	}

	HarvestCount += Count;
	EvaluateChapters();
}

void UFCStoryProgressionComponent::RecordDiscovery(FName DiscoveryId, int32 BaseXP)
{
	if (!GetOwner() || !GetOwner()->HasAuthority() || DiscoveryId.IsNone())
	{
		return;
	}

	if (!UnlockedDiscoveries.Contains(DiscoveryId))
	{
		UnlockedDiscoveries.Add(DiscoveryId);
		DiscoveryCount = UnlockedDiscoveries.Num();
		AwardXP(BaseXP);
		EvaluateChapters();
	}
}

void UFCStoryProgressionComponent::RecordStructurePlaced(int32 TotalStructures)
{
	if (!GetOwner() || !GetOwner()->HasAuthority())
	{
		return;
	}

	StructureCount = FMath::Max(StructureCount, TotalStructures);
	EvaluateChapters();
}

void UFCStoryProgressionComponent::RecordEnemyDefeated(int32 BaseXP)
{
	if (!GetOwner() || !GetOwner()->HasAuthority())
	{
		return;
	}

	KillCount += 1;
	AwardXP(BaseXP);
	EvaluateChapters();
}

void UFCStoryProgressionComponent::RecordRelayClaimed()
{
	if (!GetOwner() || !GetOwner()->HasAuthority())
	{
		return;
	}

	bRelayClaimed = true;
	EvaluateChapters();
}

void UFCStoryProgressionComponent::RecordConvergenceVisited()
{
	if (!GetOwner() || !GetOwner()->HasAuthority())
	{
		return;
	}

	bVisitedConvergence = true;
	EvaluateChapters();
}

int32 UFCStoryProgressionComponent::AwardXP(int32 BaseXP)
{
	if (!GetOwner() || !GetOwner()->HasAuthority() || BaseXP <= 0)
	{
		return 0;
	}

	const float Multiplier = CachedFactionComponent.IsValid() ? CachedFactionComponent->GetXpMultiplier() : 1.0f;
	const int32 Gained = FMath::RoundToInt(static_cast<float>(BaseXP) * Multiplier);
	ResearchXP += Gained;
	return Gained;
}

bool UFCStoryProgressionComponent::Server_ChooseEnding_Validate(EFCEndingChoice Choice)
{
	return Choice == EFCEndingChoice::PreserveHumanity
		|| Choice == EFCEndingChoice::AdaptBiology
		|| Choice == EFCEndingChoice::CooperateWithPlanet;
}

void UFCStoryProgressionComponent::Server_ChooseEnding_Implementation(EFCEndingChoice Choice)
{
	if (!GetOwner() || !GetOwner()->HasAuthority() || Choice == EFCEndingChoice::None)
	{
		return;
	}

	const bool bFirstChoice = (ChosenEnding == EFCEndingChoice::None);
	ChosenEnding = Choice;
	if (bFirstChoice)
	{
		AwardXP(EndingRewardXP);
	}

	EvaluateChapters();
	OnEndingChosen.Broadcast(ChosenEnding);
}

FString UFCStoryProgressionComponent::GetSurvivorRank() const
{
	if (ResearchXP >= 500)
	{
		return TEXT("Architect");
	}
	if (ResearchXP >= 320)
	{
		return TEXT("Pioneer");
	}
	if (ResearchXP >= 180)
	{
		return TEXT("Engineer");
	}
	if (ResearchXP >= 80)
	{
		return TEXT("Settler");
	}
	return TEXT("Survivor");
}

void UFCStoryProgressionComponent::EvaluateChapters()
{
	TryCompleteChapter(TEXT("ch0"), HarvestCount >= 1);
	TryCompleteChapter(TEXT("ch1"), DiscoveryCount >= 1);
	TryCompleteChapter(TEXT("ch2"), StructureCount >= 2);
	TryCompleteChapter(TEXT("ch3"), DiscoveryCount >= 2);
	TryCompleteChapter(TEXT("ch4"), KillCount >= 1);
	TryCompleteChapter(TEXT("ch5"), bRelayClaimed && bVisitedConvergence);
	TryCompleteChapter(TEXT("ch6"), ChosenEnding != EFCEndingChoice::None, false);
}

void UFCStoryProgressionComponent::TryCompleteChapter(FName ChapterId, bool bCondition, bool bAwardMilestoneXP)
{
	if (!bCondition || CompletedChapters.Contains(ChapterId))
	{
		return;
	}

	CompletedChapters.Add(ChapterId);
	if (bAwardMilestoneXP)
	{
		AwardXP(MilestoneRewardXP);
	}
	OnStoryChapterCompleted.Broadcast(ChapterId, ResearchXP);
}

void UFCStoryProgressionComponent::OnRep_StoryState()
{
	if (CompletedChapters.Num() > 0)
	{
		OnStoryChapterCompleted.Broadcast(CompletedChapters.Last(), ResearchXP);
	}
	if (ChosenEnding != EFCEndingChoice::None)
	{
		OnEndingChosen.Broadcast(ChosenEnding);
	}
}

void UFCStoryProgressionComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UFCStoryProgressionComponent, ResearchXP);
	DOREPLIFETIME(UFCStoryProgressionComponent, CompletedChapters);
	DOREPLIFETIME(UFCStoryProgressionComponent, ChosenEnding);
	DOREPLIFETIME(UFCStoryProgressionComponent, HarvestCount);
	DOREPLIFETIME(UFCStoryProgressionComponent, DiscoveryCount);
	DOREPLIFETIME(UFCStoryProgressionComponent, StructureCount);
	DOREPLIFETIME(UFCStoryProgressionComponent, KillCount);
	DOREPLIFETIME(UFCStoryProgressionComponent, bRelayClaimed);
	DOREPLIFETIME(UFCStoryProgressionComponent, bVisitedConvergence);
}
