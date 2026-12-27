// Copyright Fourth Calamity. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "FCStructureDefinition.generated.h"

class AFCBaseStructure;

/**
 * Data-driven modular building definition (DA_Structure_*).
 */
UCLASS(BlueprintType)
class FOURTHCALAMITY_API UFCStructureDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	virtual FPrimaryAssetId GetPrimaryAssetId() const override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building")
	FName StructureId = NAME_None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building")
	FText DisplayName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building")
	TSubclassOf<AFCBaseStructure> StructureClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building")
	FName RequiredItemId = NAME_None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building", meta = (ClampMin = "1"))
	int32 RequiredItemCount = 1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building", meta = (ClampMin = "1.0"))
	float MaxHealth = 500.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building|Placement")
	bool bSnapToGrid = true;

	/** Grid cell size in UE centimeters (200 cm = 2 m). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building|Placement", meta = (ClampMin = "25.0"))
	float GridSize = 200.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building|CalamityShield")
	bool bProvidesCalamityShield = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Building|CalamityShield", meta = (EditCondition = "bProvidesCalamityShield", ClampMin = "100.0"))
	float ShieldRadius = 460.0f;
};
