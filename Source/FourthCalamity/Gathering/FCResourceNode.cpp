// Copyright Fourth Calamity. All Rights Reserved.

#include "Gathering/FCResourceNode.h"
#include "Inventory/FCInventoryComponent.h"
#include "World/FCFactionComponent.h"
#include "World/FCStoryProgressionComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "Net/UnrealNetwork.h"
#include "TimerManager.h"
#include "FourthCalamity.h"

AFCResourceNode::AFCResourceNode()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	RootComponent = MeshComponent;
	MeshComponent->SetCollisionProfileName(TEXT("BlockAll"));
}

void AFCResourceNode::BeginPlay()
{
	Super::BeginPlay();

	if (HasAuthority())
	{
		RemainingHarvests = FMath::Max(1, MaxHarvests);
		bDepleted = false;
	}
}

void AFCResourceNode::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().ClearTimer(RespawnTimerHandle);
	}

	Super::EndPlay(EndPlayReason);
}

bool AFCResourceNode::CanInteract_Implementation(AActor* Interactor) const
{
	return IsValid(Interactor) && !bDepleted && RemainingHarvests > 0;
}

FText AFCResourceNode::GetInteractionText_Implementation(AActor* Interactor) const
{
	return FText::Format(
		NSLOCTEXT("FourthCalamity", "HarvestPrompt", "Harvest {0} ({1} left)"),
		DisplayName,
		FText::AsNumber(RemainingHarvests)
	);
}

bool AFCResourceNode::Interact_Implementation(AActor* Interactor)
{
	if (!HasAuthority() || !CanInteract_Implementation(Interactor))
	{
		return false;
	}

	int32 TotalYield = YieldPerHarvest;
	if (ResourceId == TEXT("scrap_metal"))
	{
		if (const UFCFactionComponent* Faction = Interactor->FindComponentByClass<UFCFactionComponent>())
		{
			TotalYield += Faction->GetScrapHarvestBonus();
		}
	}

	if (UFCInventoryComponent* Inventory = Interactor->FindComponentByClass<UFCInventoryComponent>())
	{
		if (!Inventory->AddItem(ResourceId, TotalYield))
		{
			UE_LOG(LogFourthCalamity, Verbose, TEXT("Harvest rejected: '%s' inventory has no room for %d x %s."),
				*Interactor->GetName(), TotalYield, *ResourceId.ToString());
			return false;
		}
	}

	if (UFCStoryProgressionComponent* Story = Interactor->FindComponentByClass<UFCStoryProgressionComponent>())
	{
		Story->RecordHarvest(1);
	}

	RemainingHarvests = FMath::Max(0, RemainingHarvests - 1);
	UE_LOG(LogFourthCalamity, Log, TEXT("Resource '%s' harvested by '%s': +%d %s (%d remaining)"),
		*GetName(), *Interactor->GetName(), TotalYield, *ResourceId.ToString(), RemainingHarvests);

	OnResourceHarvested.Broadcast(Interactor, ResourceId, TotalYield);
	BP_OnHarvested(Interactor, RemainingHarvests);

	if (RemainingHarvests == 0)
	{
		bDepleted = true;
		OnRep_Depleted();

		if (RespawnSeconds > 0.0f && GetWorld())
		{
			GetWorld()->GetTimerManager().SetTimer(
				RespawnTimerHandle,
				this,
				&AFCResourceNode::RespawnNode,
				RespawnSeconds,
				false
			);
		}
	}

	ForceNetUpdate();
	return true;
}

void AFCResourceNode::RespawnNode()
{
	if (!HasAuthority())
	{
		return;
	}

	RemainingHarvests = FMath::Max(1, MaxHarvests);
	bDepleted = false;
	OnRep_Depleted();
	ForceNetUpdate();
}

void AFCResourceNode::OnRep_Depleted()
{
	MeshComponent->SetVisibility(!bDepleted, true);
	MeshComponent->SetCollisionEnabled(bDepleted ? ECollisionEnabled::NoCollision : ECollisionEnabled::QueryAndPhysics);

	if (bDepleted)
	{
		BP_OnDepleted();
	}
	else
	{
		BP_OnRespawned();
	}
}

void AFCResourceNode::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AFCResourceNode, RemainingHarvests);
	DOREPLIFETIME(AFCResourceNode, bDepleted);
}
