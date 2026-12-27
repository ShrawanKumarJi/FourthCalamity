// Copyright Fourth Calamity. All Rights Reserved.

#include "Building/FCBaseStructure.h"
#include "Survival/FCHealthComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Net/UnrealNetwork.h"
#include "FourthCalamity.h"

AFCBaseStructure::AFCBaseStructure()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	RootComponent = MeshComponent;
	MeshComponent->SetCollisionProfileName(TEXT("BlockAll"));

	HealthComponent = CreateDefaultSubobject<UFCHealthComponent>(TEXT("HealthComponent"));
}

void AFCBaseStructure::BeginPlay()
{
	Super::BeginPlay();

	if (HasAuthority() && HealthComponent)
	{
		HealthComponent->OnDeath.AddDynamic(this, &AFCBaseStructure::HandleStructureDestroyed);
	}
}

void AFCBaseStructure::InitializeStructure(FName InStructureId, const FString& InOwnerId, bool bInShield, float InShieldRadius)
{
	if (!HasAuthority())
	{
		return;
	}

	StructureId = InStructureId;
	OwnerPersistentId = InOwnerId;
	bProvidesCalamityShield = bInShield;
	ShieldRadius = FMath::Max(0.0f, InShieldRadius);
	ForceNetUpdate();
}

bool AFCBaseStructure::CanInteract_Implementation(AActor* Interactor) const
{
	return IsValid(Interactor) && (!HealthComponent || !HealthComponent->IsDead());
}

FText AFCBaseStructure::GetInteractionText_Implementation(AActor* Interactor) const
{
	const float CurrentHp = HealthComponent ? HealthComponent->GetHealth() : 0.0f;
	const float MaxHp = HealthComponent ? HealthComponent->GetMaxHealth() : 0.0f;
	return FText::Format(
		NSLOCTEXT("FourthCalamity", "StructureInspectPrompt", "Inspect {0} ({1}/{2} HP)"),
		FText::FromName(StructureId),
		FText::AsNumber(FMath::RoundToInt(CurrentHp)),
		FText::AsNumber(FMath::RoundToInt(MaxHp))
	);
}

bool AFCBaseStructure::Interact_Implementation(AActor* Interactor)
{
	if (!HasAuthority() || !CanInteract_Implementation(Interactor))
	{
		return false;
	}

	UE_LOG(LogFourthCalamity, Log, TEXT("Structure '%s' (%s) inspected by '%s'."),
		*GetName(), *StructureId.ToString(), *Interactor->GetName());
	return true;
}

bool AFCBaseStructure::IsPointProtectedByShield(const FVector& WorldPoint) const
{
	if (!bProvidesCalamityShield || (HealthComponent && HealthComponent->IsDead()))
	{
		return false;
	}

	return FVector::DistSquared(GetActorLocation(), WorldPoint) <= FMath::Square(static_cast<double>(ShieldRadius));
}

void AFCBaseStructure::HandleStructureDestroyed(AActor* InstigatorActor)
{
	UE_LOG(LogFourthCalamity, Log, TEXT("Structure '%s' (%s) destroyed."), *GetName(), *StructureId.ToString());
	Destroy();
}

void AFCBaseStructure::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AFCBaseStructure, StructureId);
	DOREPLIFETIME(AFCBaseStructure, OwnerPersistentId);
	DOREPLIFETIME(AFCBaseStructure, bProvidesCalamityShield);
	DOREPLIFETIME(AFCBaseStructure, ShieldRadius);
}
