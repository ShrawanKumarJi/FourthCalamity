// Copyright Fourth Calamity. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "FCBuildingComponent.generated.h"

class UFCStructureDefinition;
class AFCBaseStructure;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(
	FFCOnBuildResult,
	bool, bSuccess,
	FName, StructureId,
	const FText&, FeedbackMessage
);

/**
 * Server-authoritative modular base-building component.
 * Snaps placement onto a configurable grid, validates range and cell occupancy,
 * deducts required kit/material atomically, and spawns replicated AFCBaseStructure actors.
 */
UCLASS(ClassGroup = (FourthCalamity), meta = (BlueprintSpawnableComponent))
class FOURTHCALAMITY_API UFCBuildingComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UFCBuildingComponent();

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Building")
	const UFCStructureDefinition* FindStructureDefinition(FName StructureId) const;

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Building")
	static FVector ComputeSnappedLocation(const FVector& RawLocation, float GridSize);

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Building")
	bool CanPlaceStructure(FName StructureId, const FVector& WorldLocation, FText& OutFailureReason) const;

	/** Client entry point to request modular structure placement on the server. */
	UFUNCTION(BlueprintCallable, Category = "FourthCalamity|Building")
	void RequestPlaceStructure(FName StructureId, const FVector& WorldLocation, const FRotator& WorldRotation);

	UPROPERTY(BlueprintAssignable, Category = "FourthCalamity|Building|Events")
	FFCOnBuildResult OnBuildResult;

protected:
	UFUNCTION(Server, Reliable, WithValidation)
	void Server_PlaceStructure(FName StructureId, const FVector& WorldLocation, const FRotator& WorldRotation);

	UFUNCTION(Client, Reliable)
	void Client_NotifyBuildResult(bool bSuccess, FName StructureId, const FText& FeedbackMessage);

	/** Assign DA_Structure_* assets here (data-driven). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Building")
	TArray<TObjectPtr<UFCStructureDefinition>> StructureDefinitions;

	/** Maximum distance from player pawn to structure placement point (cm). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Building", meta = (ClampMin = "100.0", ClampMax = "2500.0"))
	float MaxPlaceDistance = 700.0f;

	/** Extra distance slack allowed on server for network latency (cm). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Building", meta = (ClampMin = "0.0", ClampMax = "500.0"))
	float ServerRangeTolerance = 150.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Building", meta = (ClampMin = "0.1", ClampMax = "5.0"))
	float PlaceCooldownSeconds = 0.35f;

private:
	bool IsCellOccupied(FName StructureId, const FVector& SnappedLocation, float GridSize) const;

	double LastServerPlaceTime = -100.0;
};
