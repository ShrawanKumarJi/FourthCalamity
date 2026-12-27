// Copyright Fourth Calamity. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "FCStoryProgressionComponent.generated.h"

class UFCFactionComponent;

/**
 * Chapter 6 ideological endings at the Silent Core Nexus (GDD Section 5).
 */
UENUM(BlueprintType)
enum class EFCEndingChoice : uint8
{
	None               UMETA(DisplayName = "Undecided"),
	PreserveHumanity   UMETA(DisplayName = "Preserve Humanity"),
	AdaptBiology       UMETA(DisplayName = "Adapt Biology"),
	CooperateWithPlanet UMETA(DisplayName = "Cooperate with the Planet")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FFCOnStoryChapterCompleted, FName, ChapterId, int32, TotalXP);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FFCOnEndingChosen, EFCEndingChoice, Ending);

/**
 * Server-authoritative Main Story Progression (Prologue -> Chapter 6), Survivor Rank XP,
 * and Chapter 6 3-Ending Nexus resolution.
 */
UCLASS(ClassGroup = (FourthCalamity), meta = (BlueprintSpawnableComponent))
class FOURTHCALAMITY_API UFCStoryProgressionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UFCStoryProgressionComponent();

	UFUNCTION(BlueprintAuthorityOnly, BlueprintCallable, Category = "FourthCalamity|Story")
	void RecordHarvest(int32 Count = 1);

	UFUNCTION(BlueprintAuthorityOnly, BlueprintCallable, Category = "FourthCalamity|Story")
	void RecordDiscovery(FName DiscoveryId, int32 BaseXP);

	UFUNCTION(BlueprintAuthorityOnly, BlueprintCallable, Category = "FourthCalamity|Story")
	void RecordStructurePlaced(int32 TotalStructures);

	UFUNCTION(BlueprintAuthorityOnly, BlueprintCallable, Category = "FourthCalamity|Story")
	void RecordEnemyDefeated(int32 BaseXP = 25);

	UFUNCTION(BlueprintAuthorityOnly, BlueprintCallable, Category = "FourthCalamity|Story")
	void RecordRelayClaimed();

	UFUNCTION(BlueprintAuthorityOnly, BlueprintCallable, Category = "FourthCalamity|Story")
	void RecordConvergenceVisited();

	UFUNCTION(BlueprintAuthorityOnly, BlueprintCallable, Category = "FourthCalamity|Story")
	int32 AwardXP(int32 BaseXP);

	UFUNCTION(Server, Reliable, WithValidation, BlueprintCallable, Category = "FourthCalamity|Story")
	void Server_ChooseEnding(EFCEndingChoice Choice);

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Story")
	FString GetSurvivorRank() const;

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Story")
	int32 GetResearchXP() const { return ResearchXP; }

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Story")
	EFCEndingChoice GetChosenEnding() const { return ChosenEnding; }

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Story")
	int32 GetCompletedChapterCount() const { return CompletedChapters.Num(); }

	UPROPERTY(BlueprintAssignable, Category = "FourthCalamity|Story|Events")
	FFCOnStoryChapterCompleted OnStoryChapterCompleted;

	UPROPERTY(BlueprintAssignable, Category = "FourthCalamity|Story|Events")
	FFCOnEndingChosen OnEndingChosen;

protected:
	virtual void BeginPlay() override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	void EvaluateChapters();
	void TryCompleteChapter(FName ChapterId, bool bCondition, bool bAwardMilestoneXP = true);

	UFUNCTION()
	void OnRep_StoryState();

	UPROPERTY(ReplicatedUsing = OnRep_StoryState, BlueprintReadOnly, Category = "FourthCalamity|Story")
	int32 ResearchXP = 0;

	UPROPERTY(ReplicatedUsing = OnRep_StoryState, BlueprintReadOnly, Category = "FourthCalamity|Story")
	TArray<FName> CompletedChapters;

	UPROPERTY(ReplicatedUsing = OnRep_StoryState, BlueprintReadOnly, Category = "FourthCalamity|Story")
	EFCEndingChoice ChosenEnding = EFCEndingChoice::None;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "FourthCalamity|Story")
	int32 HarvestCount = 0;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "FourthCalamity|Story")
	int32 DiscoveryCount = 0;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "FourthCalamity|Story")
	int32 StructureCount = 0;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "FourthCalamity|Story")
	int32 KillCount = 0;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "FourthCalamity|Story")
	bool bRelayClaimed = false;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "FourthCalamity|Story")
	bool bVisitedConvergence = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Story|Rewards", meta = (ClampMin = "0"))
	int32 MilestoneRewardXP = 40;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Story|Rewards", meta = (ClampMin = "0"))
	int32 EndingRewardXP = 250;

private:
	TSet<FName> UnlockedDiscoveries;
	TWeakObjectPtr<UFCFactionComponent> CachedFactionComponent;
};
