// Copyright Fourth Calamity. All Rights Reserved.

#include "AI/FCEnemyCharacter.h"
#include "Characters/FCPlayerCharacter.h"
#include "Inventory/FCInventoryComponent.h"
#include "Survival/FCHealthComponent.h"
#include "AIController.h"
#include "Components/CapsuleComponent.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "TimerManager.h"
#include "Net/UnrealNetwork.h"
#include "FourthCalamity.h"

AFCEnemyCharacter::AFCEnemyCharacter()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;
	SetReplicateMovement(true);

	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	HealthComponent = CreateDefaultSubobject<UFCHealthComponent>(TEXT("HealthComponent"));
}

void AFCEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();

	HomeLocation = GetActorLocation();

	if (HasAuthority())
	{
		if (HealthComponent)
		{
			HealthComponent->OnDeath.AddDynamic(this, &AFCEnemyCharacter::HandleDeath);
		}
		if (GetWorld())
		{
			GetWorld()->GetTimerManager().SetTimer(
				AITimerHandle,
				this,
				&AFCEnemyCharacter::UpdateAI,
				AIUpdateIntervalSeconds,
				true
			);
		}
	}
}

void AFCEnemyCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().ClearTimer(AITimerHandle);
	}

	Super::EndPlay(EndPlayReason);
}

void AFCEnemyCharacter::UpdateAI()
{
	UWorld* World = GetWorld();
	if (!HasAuthority() || !World || CurrentState == EFCEnemyState::Dead)
	{
		return;
	}

	AFCPlayerCharacter* ClosestPlayer = nullptr;
	double ClosestDistSq = FMath::Square(static_cast<double>(DetectionRadius));
	const FVector MyLocation = GetActorLocation();

	for (TActorIterator<AFCPlayerCharacter> It(World); It; ++It)
	{
		AFCPlayerCharacter* Candidate = *It;
		if (!IsValid(Candidate))
		{
			continue;
		}
		if (const UFCHealthComponent* PlayerHealth = Candidate->GetHealthComponent())
		{
			if (PlayerHealth->IsDead())
			{
				continue;
			}
		}

		const double DistSq = FVector::DistSquared(MyLocation, Candidate->GetActorLocation());
		if (DistSq <= ClosestDistSq)
		{
			ClosestDistSq = DistSq;
			ClosestPlayer = Candidate;
		}
	}

	AAIController* AIController = Cast<AAIController>(GetController());

	if (!ClosestPlayer)
	{
		CurrentState = EFCEnemyState::Patrol;
		if (AIController && FVector::DistSquared2D(MyLocation, HomeLocation) > FMath::Square(static_cast<double>(PatrolRadius)))
		{
			AIController->MoveToLocation(HomeLocation, 50.0f);
		}
		return;
	}

	const double AttackRangeSq = FMath::Square(static_cast<double>(AttackRange));
	if (ClosestDistSq <= AttackRangeSq)
	{
		CurrentState = EFCEnemyState::Attack;
		if (AIController)
		{
			AIController->StopMovement();
		}

		const double Now = World->GetTimeSeconds();
		if ((Now - LastAttackTime) >= AttackCooldownSeconds)
		{
			LastAttackTime = Now;
			if (UFCHealthComponent* PlayerHealth = ClosestPlayer->GetHealthComponent())
			{
				PlayerHealth->ApplyDamage(AttackDamage, this);
				UE_LOG(LogFourthCalamity, Verbose, TEXT("Infected '%s' attacked '%s' for %.1f dmg."),
					*GetName(), *ClosestPlayer->GetName(), AttackDamage);
			}
		}
	}
	else
	{
		CurrentState = EFCEnemyState::Chase;
		if (AIController)
		{
			AIController->MoveToActor(ClosestPlayer, AttackRange * 0.75f);
		}
	}
}

void AFCEnemyCharacter::HandleDeath(AActor* InstigatorActor)
{
	if (!HasAuthority())
	{
		return;
	}

	CurrentState = EFCEnemyState::Dead;
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().ClearTimer(AITimerHandle);
	}
	if (AAIController* AIController = Cast<AAIController>(GetController()))
	{
		AIController->StopMovement();
	}

	if (IsValid(InstigatorActor) && !LootItemId.IsNone() && LootAmount > 0)
	{
		if (UFCInventoryComponent* Inventory = InstigatorActor->FindComponentByClass<UFCInventoryComponent>())
		{
			Inventory->AddItem(LootItemId, LootAmount);
		}
	}

	OnEnemyKilled.Broadcast(InstigatorActor, LootItemId, LootAmount);
	OnRep_EnemyState();
	ForceNetUpdate();
}

void AFCEnemyCharacter::OnRep_EnemyState()
{
	if (CurrentState == EFCEnemyState::Dead)
	{
		GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
}

void AFCEnemyCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AFCEnemyCharacter, CurrentState);
}
