// Copyright Fourth Calamity. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FCCalamityManager.generated.h"

UENUM(BlueprintType)
enum class EFCCalamityType : uint8
{
	Calm           UMETA(DisplayName = "Calm"),
	RadiationStorm UMETA(DisplayName = "Radiation Storm"),
	BioOutbreak    UMETA(DisplayName = "Biological Outbreak"),
	EMDisruption   UMETA(DisplayName = "EM Disruption"),
	Convergence    UMETA(DisplayName = "Convergence")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FFCOnCalamityChanged, EFCCalamityType, NewCalamity);

/**
 * Server-authoritative regional calamity controller.
 * Replicates phase changes through AFCGameState and applies storm radiation to unshielded players.
 * Players standing inside an active AFCBaseStructure Calamity Shield are protected automatically.
 */
UCLASS()
class FOURTHCALAMITY_API AFCCalamityManager : public AActor
{
	GENERATED_BODY()

public:
	AFCCalamityManager();

	UFUNCTION(BlueprintAuthorityOnly, BlueprintCallable, Category = "FourthCalamity|Calamity")
	void SetActiveCalamity(EFCCalamityType NewCalamity);

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Calamity")
	EFCCalamityType GetActiveCalamity() const { return ActiveCalamity; }

	UPROPERTY(BlueprintAssignable, Category = "FourthCalamity|Calamity|Events")
	FFCOnCalamityChanged OnCalamityChanged;

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	void UpdateHazardExposure();
	void AdvanceCalamityCycle();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "FourthCalamity|Calamity")
	EFCCalamityType ActiveCalamity = EFCCalamityType::Calm;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "FourthCalamity|Calamity")
	bool bAutoCycle = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "FourthCalamity|Calamity", meta = (ClampMin = "10.0"))
	float CycleDurationSeconds = 180.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "FourthCalamity|Calamity", meta = (ClampMin = "0.5"))
	float HazardUpdateIntervalSeconds = 2.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "FourthCalamity|Calamity", meta = (ClampMin = "0.0"))
	float RadiationStormExposurePerTick = 8.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "FourthCalamity|Calamity", meta = (ClampMin = "0.0"))
	float ConvergenceExposurePerTick = 12.0f;

private:
	bool IsLocationShielded(const FVector& WorldLocation) const;

	FTimerHandle CycleTimerHandle;
	FTimerHandle HazardTimerHandle;
};
