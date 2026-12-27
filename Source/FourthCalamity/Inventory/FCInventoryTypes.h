// Copyright Fourth Calamity. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "FCInventoryTypes.generated.h"

UENUM(BlueprintType)
enum class EFCItemCategory : uint8
{
	Resource   UMETA(DisplayName = "Resource"),
	Consumable UMETA(DisplayName = "Consumable"),
	Tool       UMETA(DisplayName = "Tool"),
	Weapon     UMETA(DisplayName = "Weapon"),
	Building   UMETA(DisplayName = "Building"),
	Research   UMETA(DisplayName = "Research")
};

/**
 * Replicated inventory slot payload.
 * Mirrors Backend PostgreSQL table player_inventory (item_id, quantity, slot_index).
 */
USTRUCT(BlueprintType)
struct FOURTHCALAMITY_API FFCInventorySlot
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "FourthCalamity|Inventory")
	FName ItemId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "FourthCalamity|Inventory", meta = (ClampMin = "0"))
	int32 Quantity = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "FourthCalamity|Inventory", meta = (ClampMin = "1"))
	int32 MaxStackSize = 99;

	bool IsEmpty() const
	{
		return ItemId.IsNone() || Quantity <= 0;
	}

	void Clear()
	{
		ItemId = NAME_None;
		Quantity = 0;
		MaxStackSize = 99;
	}
};
