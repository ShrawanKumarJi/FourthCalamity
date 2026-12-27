// Copyright Fourth Calamity. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Inventory/FCInventoryTypes.h"
#include "FCInventoryComponent.generated.h"

class UFCItemDefinition;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FFCOnInventoryUpdated);

/**
 * Server-authoritative, owner-replicated slot inventory.
 * Clients cannot mutate items directly; use/consume actions route through Server_UseSlot.
 */
UCLASS(ClassGroup = (FourthCalamity), meta = (BlueprintSpawnableComponent))
class FOURTHCALAMITY_API UFCInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UFCInventoryComponent();

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Inventory")
	bool CanAddItem(FName ItemId, int32 Quantity) const;

	/** Atomically adds the full Quantity (stacking first, then empty slots). Returns false if not enough room. */
	UFUNCTION(BlueprintAuthorityOnly, BlueprintCallable, Category = "FourthCalamity|Inventory")
	bool AddItem(FName ItemId, int32 Quantity);

	/** Atomically removes the full Quantity across slots. Returns false if insufficient items exist. */
	UFUNCTION(BlueprintAuthorityOnly, BlueprintCallable, Category = "FourthCalamity|Inventory")
	bool RemoveItem(FName ItemId, int32 Quantity);

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Inventory")
	int32 GetItemCount(FName ItemId) const;

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Inventory")
	bool HasItem(FName ItemId, int32 MinQuantity = 1) const { return GetItemCount(ItemId) >= MinQuantity; }

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Inventory")
	const TArray<FFCInventorySlot>& GetSlots() const { return Slots; }

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Inventory")
	const UFCItemDefinition* FindItemDefinition(FName ItemId) const;

	/** Client entry point to use/consume a slot (validated and executed on the server). */
	UFUNCTION(BlueprintCallable, Category = "FourthCalamity|Inventory")
	void RequestUseSlot(int32 SlotIndex);

	UPROPERTY(BlueprintAssignable, Category = "FourthCalamity|Inventory|Events")
	FFCOnInventoryUpdated OnInventoryUpdated;

protected:
	virtual void BeginPlay() override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(Server, Reliable, WithValidation)
	void Server_UseSlot(int32 SlotIndex);

	UFUNCTION()
	void OnRep_Slots();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Inventory", meta = (ClampMin = "1", ClampMax = "200"))
	int32 MaxSlots = 24;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Inventory")
	int32 DefaultMaxStackSize = 99;

	/** Assign DA_Item_* assets here so AddItem/UseSlot remain fully data-driven. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Inventory")
	TArray<TObjectPtr<UFCItemDefinition>> ItemDefinitions;

	/** Replicated owner-only so other players cannot inspect private inventories over the network. */
	UPROPERTY(ReplicatedUsing = OnRep_Slots, BlueprintReadOnly, Category = "FourthCalamity|Inventory")
	TArray<FFCInventorySlot> Slots;

private:
	int32 ResolveMaxStackSize(FName ItemId) const;
};
