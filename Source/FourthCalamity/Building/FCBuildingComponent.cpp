// Copyright Fourth Calamity. All Rights Reserved.

#include "Building/FCBuildingComponent.h"
#include "Building/FCStructureDefinition.h"
#include "Building/FCBaseStructure.h"
#include "Inventory/FCInventoryComponent.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "FourthCalamity.h"

UFCBuildingComponent::UFCBuildingComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

const UFCStructureDefinition* UFCBuildingComponent::FindStructureDefinition(FName StructureId) const
{
	if (StructureId.IsNone())
	{
		return nullptr;
	}

	for (const TObjectPtr<UFCStructureDefinition>& Def : StructureDefinitions)
	{
		if (Def && Def->StructureId == StructureId)
		{
			return Def;
		}
	}

	return nullptr;
}

FVector UFCBuildingComponent::ComputeSnappedLocation(const FVector& RawLocation, float GridSize)
{
	if (GridSize <= KINDA_SMALL_NUMBER)
	{
		return RawLocation;
	}

	return FVector(
		FMath::GridSnap(RawLocation.X, static_cast<double>(GridSize)),
		FMath::GridSnap(RawLocation.Y, static_cast<double>(GridSize)),
		RawLocation.Z
	);
}

bool UFCBuildingComponent::IsCellOccupied(FName StructureId, const FVector& SnappedLocation, float GridSize) const
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return false;
	}

	const double OccupancyRadiusSq = FMath::Square(static_cast<double>(FMath::Max(25.0f, GridSize * 0.4f)));
	for (TActorIterator<AFCBaseStructure> It(World); It; ++It)
	{
		const AFCBaseStructure* Existing = *It;
		if (!IsValid(Existing) || Existing->GetStructureId() != StructureId)
		{
			continue;
		}

		if (FVector::DistSquared2D(Existing->GetActorLocation(), SnappedLocation) <= OccupancyRadiusSq
			&& FMath::Abs(Existing->GetActorLocation().Z - SnappedLocation.Z) < 100.0)
		{
			return true;
		}
	}

	return false;
}

bool UFCBuildingComponent::CanPlaceStructure(FName StructureId, const FVector& WorldLocation, FText& OutFailureReason) const
{
	const AActor* OwnerActor = GetOwner();
	const UFCStructureDefinition* Def = FindStructureDefinition(StructureId);
	if (!OwnerActor || !Def || !Def->StructureClass)
	{
		OutFailureReason = NSLOCTEXT("FourthCalamity", "UnknownStructure", "Unknown structure definition.");
		return false;
	}

	const FVector TargetLocation = Def->bSnapToGrid ? ComputeSnappedLocation(WorldLocation, Def->GridSize) : WorldLocation;
	const double MaxDist = static_cast<double>(MaxPlaceDistance) + static_cast<double>(OwnerActor->HasAuthority() ? ServerRangeTolerance : 0.0f);
	if (FVector::DistSquared(OwnerActor->GetActorLocation(), TargetLocation) > FMath::Square(MaxDist))
	{
		OutFailureReason = NSLOCTEXT("FourthCalamity", "BuildOutOfRange", "Placement location is out of range.");
		return false;
	}

	if (IsCellOccupied(StructureId, TargetLocation, Def->GridSize))
	{
		OutFailureReason = NSLOCTEXT("FourthCalamity", "BuildCellOccupied", "Grid cell is already occupied.");
		return false;
	}

	if (!Def->RequiredItemId.IsNone())
	{
		const UFCInventoryComponent* Inventory = OwnerActor->FindComponentByClass<UFCInventoryComponent>();
		if (!Inventory || !Inventory->HasItem(Def->RequiredItemId, Def->RequiredItemCount))
		{
			OutFailureReason = NSLOCTEXT("FourthCalamity", "BuildMissingKit", "Missing required building materials.");
			return false;
		}
	}

	OutFailureReason = FText::GetEmpty();
	return true;
}

void UFCBuildingComponent::RequestPlaceStructure(FName StructureId, const FVector& WorldLocation, const FRotator& WorldRotation)
{
	if (StructureId.IsNone())
	{
		return;
	}

	Server_PlaceStructure(StructureId, WorldLocation, WorldRotation);
}

bool UFCBuildingComponent::Server_PlaceStructure_Validate(FName StructureId, const FVector& WorldLocation, const FRotator& WorldRotation)
{
	return true;
}

void UFCBuildingComponent::Server_PlaceStructure_Implementation(FName StructureId, const FVector& WorldLocation, const FRotator& WorldRotation)
{
	AActor* OwnerActor = GetOwner();
	UWorld* World = GetWorld();
	if (!OwnerActor || !OwnerActor->HasAuthority() || !World)
	{
		return;
	}

	const double Now = World->GetTimeSeconds();
	if ((Now - LastServerPlaceTime) < PlaceCooldownSeconds)
	{
		return;
	}

	FText FailureReason;
	if (!CanPlaceStructure(StructureId, WorldLocation, FailureReason))
	{
		Client_NotifyBuildResult(false, StructureId, FailureReason);
		return;
	}

	const UFCStructureDefinition* Def = FindStructureDefinition(StructureId);
	const FVector SpawnLocation = Def->bSnapToGrid ? ComputeSnappedLocation(WorldLocation, Def->GridSize) : WorldLocation;
	const FRotator SpawnRotation(0.0f, FMath::GridSnap(WorldRotation.Yaw, 90.0), 0.0f);

	UFCInventoryComponent* Inventory = OwnerActor->FindComponentByClass<UFCInventoryComponent>();
	if (!Def->RequiredItemId.IsNone())
	{
		if (!Inventory || !Inventory->RemoveItem(Def->RequiredItemId, Def->RequiredItemCount))
		{
			Client_NotifyBuildResult(false, StructureId, NSLOCTEXT("FourthCalamity", "BuildDeductFailed", "Could not consume building materials."));
			return;
		}
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = OwnerActor;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::DontSpawnIfColliding;

	AFCBaseStructure* Spawned = World->SpawnActor<AFCBaseStructure>(Def->StructureClass, SpawnLocation, SpawnRotation, SpawnParams);
	if (!Spawned)
	{
		// Refund material atomically if physical spawn was blocked.
		if (Inventory && !Def->RequiredItemId.IsNone())
		{
			Inventory->AddItem(Def->RequiredItemId, Def->RequiredItemCount);
		}
		Client_NotifyBuildResult(false, StructureId, NSLOCTEXT("FourthCalamity", "BuildBlocked", "Placement blocked — materials refunded."));
		return;
	}

	LastServerPlaceTime = Now;
	Spawned->InitializeStructure(
		Def->StructureId,
		OwnerActor->GetName(),
		Def->bProvidesCalamityShield,
		Def->ShieldRadius
	);

	UE_LOG(LogFourthCalamity, Log, TEXT("Server built '%s' at %s for '%s'."),
		*Def->StructureId.ToString(), *SpawnLocation.ToCompactString(), *OwnerActor->GetName());

	const FText Label = Def->DisplayName.IsEmpty() ? FText::FromName(Def->StructureId) : Def->DisplayName;
	Client_NotifyBuildResult(true, Def->StructureId, FText::Format(NSLOCTEXT("FourthCalamity", "BuildSucceeded", "Built: {0}"), Label));
}

void UFCBuildingComponent::Client_NotifyBuildResult_Implementation(bool bSuccess, FName StructureId, const FText& FeedbackMessage)
{
	OnBuildResult.Broadcast(bSuccess, StructureId, FeedbackMessage);
}
