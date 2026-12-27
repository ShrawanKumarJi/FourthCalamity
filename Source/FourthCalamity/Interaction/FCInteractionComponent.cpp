// Copyright Fourth Calamity. All Rights Reserved.

#include "Interaction/FCInteractionComponent.h"
#include "Interaction/FCInteractableInterface.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "TimerManager.h"
#include "FourthCalamity.h"

UFCInteractionComponent::UFCInteractionComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

void UFCInteractionComponent::BeginPlay()
{
	Super::BeginPlay();

	const APawn* OwnerPawn = Cast<APawn>(GetOwner());
	if (OwnerPawn && OwnerPawn->IsLocallyControlled() && GetWorld())
	{
		GetWorld()->GetTimerManager().SetTimer(
			TraceTimerHandle,
			this,
			&UFCInteractionComponent::PerformInteractionTrace,
			TraceIntervalSeconds,
			true
		);
	}
}

void UFCInteractionComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().ClearTimer(TraceTimerHandle);
	}

	Super::EndPlay(EndPlayReason);
}

void UFCInteractionComponent::PerformInteractionTrace()
{
	APawn* OwnerPawn = Cast<APawn>(GetOwner());
	if (!OwnerPawn || !OwnerPawn->IsLocallyControlled())
	{
		return;
	}

	APlayerController* PC = Cast<APlayerController>(OwnerPawn->GetController());
	UWorld* World = GetWorld();
	if (!PC || !World)
	{
		UpdateCurrentTarget(nullptr, FText::GetEmpty());
		return;
	}

	FVector ViewLocation;
	FRotator ViewRotation;
	PC->GetPlayerViewPoint(ViewLocation, ViewRotation);

	const FVector ViewForward = ViewRotation.Vector();
	const FVector PawnLocation = OwnerPawn->GetActorLocation();
	const float CameraToPawnOffset = FMath::Max(0.0f, FVector::DotProduct(PawnLocation - ViewLocation, ViewForward));
	const FVector TraceEnd = ViewLocation + (ViewForward * (CameraToPawnOffset + TraceDistance));

	FHitResult HitResult;
	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(FCInteractionTrace), false, OwnerPawn);
	const bool bHit = World->LineTraceSingleByChannel(HitResult, ViewLocation, TraceEnd, TraceChannel, QueryParams);

	if (bDebugDrawTrace)
	{
		const FColor LineColor = bHit ? FColor::Green : FColor::Red;
		DrawDebugLine(World, ViewLocation, bHit ? HitResult.ImpactPoint : TraceEnd, LineColor, false, TraceIntervalSeconds * 1.5f, 0, 1.0f);
	}

	AActor* HitActor = bHit ? HitResult.GetActor() : nullptr;
	const bool bWithinPawnRange = bHit && (FVector::DistSquared(PawnLocation, HitResult.ImpactPoint) <= FMath::Square(TraceDistance));
	if (bWithinPawnRange && HitActor && HitActor->GetClass()->ImplementsInterface(UFCInteractableInterface::StaticClass()))
	{
		if (IFCInteractableInterface::Execute_CanInteract(HitActor, OwnerPawn))
		{
			const FText Prompt = IFCInteractableInterface::Execute_GetInteractionText(HitActor, OwnerPawn);
			UpdateCurrentTarget(HitActor, Prompt);
			return;
		}
	}

	UpdateCurrentTarget(nullptr, FText::GetEmpty());
}

void UFCInteractionComponent::TryInteract()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	// Refresh trace right before sending so fast camera turns stay accurate.
	PerformInteractionTrace();

	AActor* Target = CurrentTarget.Get();
	if (!IsValid(Target))
	{
		return;
	}

	const double Now = World->GetTimeSeconds();
	if ((Now - LastClientRequestTime) < InteractionCooldownSeconds)
	{
		UE_LOG(LogFourthCalamity, Verbose, TEXT("Interaction ignored on client due to cooldown."));
		return;
	}

	LastClientRequestTime = Now;
	Server_RequestInteract(Target);
}

bool UFCInteractionComponent::Server_RequestInteract_Validate(AActor* Target)
{
	// Return true to avoid disconnecting clients for stale/destroyed targets; validate in Implementation.
	return true;
}

void UFCInteractionComponent::Server_RequestInteract_Implementation(AActor* Target)
{
	UWorld* World = GetWorld();
	AActor* OwnerActor = GetOwner();
	if (!World || !IsValid(OwnerActor))
	{
		return;
	}

	const double Now = World->GetTimeSeconds();
	if ((Now - LastServerInteractTime) < InteractionCooldownSeconds)
	{
		return;
	}

	if (!IsValid(Target) || !Target->GetClass()->ImplementsInterface(UFCInteractableInterface::StaticClass()))
	{
		Client_NotifyInteractionResult(false, Target, NSLOCTEXT("FourthCalamity", "InvalidTarget", "Cannot interact with that object."));
		return;
	}

	if (!IsTargetWithinServerRange(Target))
	{
		Client_NotifyInteractionResult(false, Target, NSLOCTEXT("FourthCalamity", "OutOfRange", "Target is out of range."));
		return;
	}

	if (!IFCInteractableInterface::Execute_CanInteract(Target, OwnerActor))
	{
		Client_NotifyInteractionResult(false, Target, NSLOCTEXT("FourthCalamity", "CannotInteract", "Object cannot be used right now."));
		return;
	}

	LastServerInteractTime = Now;
	const FText ActionPrompt = IFCInteractableInterface::Execute_GetInteractionText(Target, OwnerActor);
	const bool bSuccess = IFCInteractableInterface::Execute_Interact(Target, OwnerActor);
	const FText Feedback = bSuccess
		? FText::Format(NSLOCTEXT("FourthCalamity", "InteractSucceeded", "Activated: {0}"), ActionPrompt)
		: NSLOCTEXT("FourthCalamity", "InteractFailed", "Interaction failed.");

	UE_LOG(LogFourthCalamity, Log, TEXT("Server interaction: actor='%s' target='%s' success=%s"),
		*OwnerActor->GetName(), *Target->GetName(), bSuccess ? TEXT("true") : TEXT("false"));

	Client_NotifyInteractionResult(bSuccess, Target, Feedback);
}

void UFCInteractionComponent::Client_NotifyInteractionResult_Implementation(bool bSuccess, AActor* Target, const FText& FeedbackMessage)
{
	OnInteractionResult.Broadcast(bSuccess, Target, FeedbackMessage);
	// Refresh prompt immediately after interaction (e.g. hide prompt on single-use objects).
	PerformInteractionTrace();
}

void UFCInteractionComponent::UpdateCurrentTarget(AActor* NewTarget, const FText& NewPromptText)
{
	const bool bTargetChanged = (CurrentTarget.Get() != NewTarget);
	const bool bPromptChanged = !CurrentPromptText.EqualTo(NewPromptText);

	if (bTargetChanged || bPromptChanged)
	{
		CurrentTarget = NewTarget;
		CurrentPromptText = NewPromptText;
		OnTargetChanged.Broadcast(NewTarget, NewPromptText);
	}
}

bool UFCInteractionComponent::IsTargetWithinServerRange(const AActor* Target) const
{
	const AActor* OwnerActor = GetOwner();
	if (!OwnerActor || !Target)
	{
		return false;
	}

	const double MaxAllowedDistance = static_cast<double>(TraceDistance) + static_cast<double>(ServerRangeTolerance);
	const FVector OwnerLocation = OwnerActor->GetActorLocation();
	const FBox TargetBounds = Target->GetComponentsBoundingBox(false, true);
	const double DistSq = TargetBounds.IsValid
		? TargetBounds.ComputeSquaredDistanceToPoint(OwnerLocation)
		: FVector::DistSquared(OwnerLocation, Target->GetActorLocation());

	return DistSq <= FMath::Square(MaxAllowedDistance);
}
