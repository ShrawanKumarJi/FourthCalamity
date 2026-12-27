// Copyright Fourth Calamity. All Rights Reserved.

#include "Combat/FCWeaponBase.h"
#include "Survival/FCHealthComponent.h"
#include "World/FCFactionComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "Net/UnrealNetwork.h"
#include "FourthCalamity.h"

AFCWeaponBase::AFCWeaponBase()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;

	WeaponMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WeaponMesh"));
	RootComponent = WeaponMesh;
	WeaponMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AFCWeaponBase::BeginPlay()
{
	Super::BeginPlay();

	if (HasAuthority())
	{
		CurrentAmmo = FMath::Max(1, MagazineSize);
	}
}

void AFCWeaponBase::RequestFire()
{
	Server_Fire();
}

void AFCWeaponBase::RequestReload()
{
	Server_Reload();
}

bool AFCWeaponBase::Server_Fire_Validate()
{
	return true;
}

void AFCWeaponBase::Server_Fire_Implementation()
{
	UWorld* World = GetWorld();
	APawn* OwnerPawn = Cast<APawn>(GetOwner());
	if (!World || !IsValid(OwnerPawn))
	{
		return;
	}

	const double Now = World->GetTimeSeconds();
	if ((Now - LastServerFireTime) < FireCooldownSeconds || CurrentAmmo <= 0)
	{
		return;
	}

	FVector ViewLocation;
	FRotator ViewRotation;
	OwnerPawn->GetActorEyesViewPoint(ViewLocation, ViewRotation);
	if (const APlayerController* PC = Cast<APlayerController>(OwnerPawn->GetController()))
	{
		PC->GetPlayerViewPoint(ViewLocation, ViewRotation);
	}

	const FVector ViewForward = ViewRotation.Vector();
	const FVector PawnLocation = OwnerPawn->GetActorLocation();
	const float CameraOffset = FMath::Max(0.0f, FVector::DotProduct(PawnLocation - ViewLocation, ViewForward));
	const FVector TraceEnd = ViewLocation + ViewForward * (CameraOffset + Range);

	FHitResult HitResult;
	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(FCWeaponTrace), false, OwnerPawn);
	QueryParams.AddIgnoredActor(this);
	const bool bHit = World->LineTraceSingleByChannel(HitResult, ViewLocation, TraceEnd, ECC_Visibility, QueryParams);

	LastServerFireTime = Now;
	CurrentAmmo -= 1;

	AActor* HitActor = bHit ? HitResult.GetActor() : nullptr;
	if (HitActor)
	{
		if (UFCHealthComponent* TargetHealth = HitActor->FindComponentByClass<UFCHealthComponent>())
		{
			const UFCFactionComponent* Faction = OwnerPawn->FindComponentByClass<UFCFactionComponent>();
			const float FinalDamage = Damage + (Faction ? Faction->GetWeaponDamageBonus() : 0.0f);
			TargetHealth->ApplyDamage(FinalDamage, OwnerPawn);
			UE_LOG(LogFourthCalamity, Log, TEXT("Weapon '%s' hit '%s' for %.1f damage."),
				*WeaponId.ToString(), *HitActor->GetName(), FinalDamage);
		}
	}

	Client_NotifyShot(HitActor != nullptr, HitActor, bHit ? HitResult.ImpactPoint : TraceEnd);
	ForceNetUpdate();
}

bool AFCWeaponBase::Server_Reload_Validate()
{
	return true;
}

void AFCWeaponBase::Server_Reload_Implementation()
{
	CurrentAmmo = FMath::Max(1, MagazineSize);
	ForceNetUpdate();
}

void AFCWeaponBase::Client_NotifyShot_Implementation(bool bHitActor, AActor* HitActor, FVector ImpactPoint)
{
	OnWeaponFired.Broadcast(bHitActor, HitActor, ImpactPoint);
}

void AFCWeaponBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AFCWeaponBase, CurrentAmmo);
}
