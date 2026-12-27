// Copyright Fourth Calamity. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "FCSaveGame.generated.h"

/** Mirrors Backend PostgreSQL player_inventory rows for seamless Phase 3 migration. */
USTRUCT(BlueprintType)
struct FOURTHCALAMITY_API FFCSavedInventoryItem
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	FName ItemId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	int32 Quantity = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	int32 SlotIndex = 0;
};

/** Mirrors Backend PostgreSQL settlement_structures rows. */
USTRUCT(BlueprintType)
struct FOURTHCALAMITY_API FFCSavedStructure
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	FName StructureId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	FString OwnerPersistentId;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	FTransform Transform = FTransform::Identity;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	float Health = 500.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	bool bProvidesCalamityShield = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	float ShieldRadius = 460.0f;
};

/**
 * Versioned Phase 1 local prototype save game.
 * Before public MMO testing, persistence moves to Backend/ NestJS + PostgreSQL.
 */
UCLASS()
class FOURTHCALAMITY_API UFCSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	static constexpr int32 CurrentSaveVersion = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	int32 SaveVersion = CurrentSaveVersion;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	FName RegionId = TEXT("ashlands");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save|Player")
	FTransform PlayerTransform = FTransform::Identity;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save|Player")
	float Health = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save|Player")
	float Stamina = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save|Player")
	float Hunger = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save|Player")
	float Hydration = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save|Player")
	float Radiation = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save|Player")
	TArray<FFCSavedInventoryItem> InventoryItems;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save|World")
	TArray<FFCSavedStructure> Structures;

	UFUNCTION(BlueprintCallable, Category = "FourthCalamity|Save", meta = (WorldContext = "WorldContextObject"))
	static bool SavePrototypeWorld(const UObject* WorldContextObject, const FString& SlotName = TEXT("FC_Prototype_Slot0"), int32 UserIndex = 0);

	UFUNCTION(BlueprintCallable, Category = "FourthCalamity|Save")
	static UFCSaveGame* LoadPrototypeWorld(const FString& SlotName = TEXT("FC_Prototype_Slot0"), int32 UserIndex = 0);
};
