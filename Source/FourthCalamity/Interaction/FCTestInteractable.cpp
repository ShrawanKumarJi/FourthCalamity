// Copyright Fourth Calamity. All Rights Reserved.

#include "Interaction/FCTestInteractable.h"
#include "Components/StaticMeshComponent.h"
#include "Net/UnrealNetwork.h"
#include "FourthCalamity.h"

AFCTestInteractable::AFCTestInteractable()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	RootComponent = MeshComponent;
	MeshComponent->SetCollisionProfileName(TEXT("BlockAll"));
}

bool AFCTestInteractable::CanInteract_Implementation(AActor* Interactor) const
{
	if (!IsValid(Interactor))
	{
		return false;
	}

	if (bSingleUse && bHasBeenUsed)
	{
		return false;
	}

	return true;
}

FText AFCTestInteractable::GetInteractionText_Implementation(AActor* Interactor) const
{
	return InteractionPrompt;
}

bool AFCTestInteractable::Interact_Implementation(AActor* Interactor)
{
	if (!HasAuthority() || !CanInteract_Implementation(Interactor))
	{
		return false;
	}

	InteractionCount += 1;
	if (bSingleUse)
	{
		bHasBeenUsed = true;
	}

	UE_LOG(LogFourthCalamity, Log, TEXT("AFCTestInteractable '%s' activated by '%s' (count=%d, singleUse=%s)"),
		*GetName(), *Interactor->GetName(), InteractionCount, bSingleUse ? TEXT("true") : TEXT("false"));

	BP_OnInteracted(Interactor, InteractionCount);
	ForceNetUpdate();
	return true;
}

void AFCTestInteractable::OnRep_HasBeenUsed()
{
	UE_LOG(LogFourthCalamity, Verbose, TEXT("AFCTestInteractable '%s' bHasBeenUsed=%s"),
		*GetName(), bHasBeenUsed ? TEXT("true") : TEXT("false"));
}

void AFCTestInteractable::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AFCTestInteractable, bHasBeenUsed);
	DOREPLIFETIME(AFCTestInteractable, InteractionCount);
}
