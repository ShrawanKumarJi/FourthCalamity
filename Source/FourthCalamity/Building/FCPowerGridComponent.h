// Copyright Fourth Calamity. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "FCPowerGridComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(
	FFCOnPowerGridChanged,
	int32, ProducedKW,
	int32, ConsumedKW,
	bool, bIsPowered
);

/**
 * Server-authoritative settlement power grid matching Prototype & Godot 4 parity:
 * +6 kW Shelter Zero baseline, +10 kW per Solar Panel, -4 kW Shield, -3 kW Turret, -2 kW Hydroponics.
 */
UCLASS(ClassGroup = (FourthCalamity), meta = (BlueprintSpawnableComponent))
class FOURTHCALAMITY_API UFCPowerGridComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UFCPowerGridComponent();

	UFUNCTION(BlueprintAuthorityOnly, BlueprintCallable, Category = "FourthCalamity|Power")
	void SetNodeCounts(int32 SolarPanels, int32 Shields, int32 Turrets, int32 HydroPods);

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Power")
	int32 GetProducedKW() const { return ProducedKW; }

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Power")
	int32 GetConsumedKW() const { return ConsumedKW; }

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Power")
	int32 GetBalanceKW() const { return ProducedKW - ConsumedKW; }

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Power")
	bool IsPowered() const { return bIsPowered; }

	UPROPERTY(BlueprintAssignable, Category = "FourthCalamity|Power|Events")
	FFCOnPowerGridChanged OnPowerGridChanged;

protected:
	virtual void BeginPlay() override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION()
	void OnRep_PowerGrid();

	UPROPERTY(ReplicatedUsing = OnRep_PowerGrid, BlueprintReadOnly, Category = "FourthCalamity|Power")
	int32 ProducedKW = 6;

	UPROPERTY(ReplicatedUsing = OnRep_PowerGrid, BlueprintReadOnly, Category = "FourthCalamity|Power")
	int32 ConsumedKW = 0;

	UPROPERTY(ReplicatedUsing = OnRep_PowerGrid, BlueprintReadOnly, Category = "FourthCalamity|Power")
	bool bIsPowered = true;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Power|Config", meta = (ClampMin = "0"))
	int32 BasePowerKW = 6;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Power|Config", meta = (ClampMin = "0"))
	int32 SolarPanelKW = 10;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Power|Config", meta = (ClampMin = "0"))
	int32 ShieldDrawKW = 4;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Power|Config", meta = (ClampMin = "0"))
	int32 TurretDrawKW = 3;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Power|Config", meta = (ClampMin = "0"))
	int32 HydroDrawKW = 2;
};
