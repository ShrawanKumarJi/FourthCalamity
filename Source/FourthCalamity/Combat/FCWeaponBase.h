// Copyright Fourth Calamity. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FCWeaponBase.generated.h"

class UStaticMeshComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FFCOnWeaponFired, bool, bHitActor, AActor*, HitActor, FVector, ImpactPoint);

/**
 * Server-authoritative base ranged weapon (Pulse Pistol / Rifle).
 * Clients send fire requests; the server validates cooldown/ammo, runs the trace, and applies damage.
 */
UCLASS()
class FOURTHCALAMITY_API AFCWeaponBase : public AActor
{
	GENERATED_BODY()

public:
	AFCWeaponBase();

	/** Client entry point to fire from the owning pawn's camera viewpoint. */
	UFUNCTION(BlueprintCallable, Category = "FourthCalamity|Combat")
	void RequestFire();

	UFUNCTION(BlueprintCallable, Category = "FourthCalamity|Combat")
	void RequestReload();

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Combat")
	int32 GetCurrentAmmo() const { return CurrentAmmo; }

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Combat")
	int32 GetMagazineSize() const { return MagazineSize; }

	UPROPERTY(BlueprintAssignable, Category = "FourthCalamity|Combat|Events")
	FFCOnWeaponFired OnWeaponFired;

protected:
	virtual void BeginPlay() override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(Server, Reliable, WithValidation)
	void Server_Fire();

	UFUNCTION(Server, Reliable, WithValidation)
	void Server_Reload();

	UFUNCTION(Client, Unreliable)
	void Client_NotifyShot(bool bHitActor, AActor* HitActor, FVector ImpactPoint);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> WeaponMesh;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Combat")
	FName WeaponId = TEXT("pulse_pistol");

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Combat", meta = (ClampMin = "1.0"))
	float Damage = 25.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Combat", meta = (ClampMin = "100.0"))
	float Range = 4000.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Combat", meta = (ClampMin = "0.05"))
	float FireCooldownSeconds = 0.25f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Combat", meta = (ClampMin = "1"))
	int32 MagazineSize = 12;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "FourthCalamity|Combat")
	int32 CurrentAmmo = 12;

private:
	double LastServerFireTime = -100.0;
};
