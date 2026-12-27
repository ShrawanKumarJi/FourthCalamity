// Copyright Fourth Calamity. All Rights Reserved.

#include "Inventory/FCInventoryComponent.h"
#include "Inventory/FCItemDefinition.h"
#include "Survival/FCHealthComponent.h"
#include "Survival/FCSurvivalComponent.h"
#include "Net/UnrealNetwork.h"
#include "FourthCalamity.h"

UFCInventoryComponent::UFCInventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

void UFCInventoryComponent::BeginPlay()
{
	Super::BeginPlay();

	if (GetOwner() && GetOwner()->HasAuthority() && Slots.Num() != MaxSlots)
	{
		Slots.SetNum(MaxSlots);
	}
}

const UFCItemDefinition* UFCInventoryComponent::FindItemDefinition(FName ItemId) const
{
	if (ItemId.IsNone())
	{
		return nullptr;
	}

	for (const TObjectPtr<UFCItemDefinition>& Def : ItemDefinitions)
	{
		if (Def && Def->ItemId == ItemId)
		{
			return Def;
		}
	}

	return nullptr;
}

int32 UFCInventoryComponent::ResolveMaxStackSize(FName ItemId) const
{
	if (const UFCItemDefinition* Def = FindItemDefinition(ItemId))
	{
		return FMath::Max(1, Def->MaxStackSize);
	}
	return FMath::Max(1, DefaultMaxStackSize);
}

bool UFCInventoryComponent::CanAddItem(FName ItemId, int32 Quantity) const
{
	if (ItemId.IsNone() || Quantity <= 0)
	{
		return false;
	}

	const int32 MaxStack = ResolveMaxStackSize(ItemId);
	int32 Capacity = 0;

	for (const FFCInventorySlot& Slot : Slots)
	{
		if (Slot.IsEmpty())
		{
			Capacity += MaxStack;
		}
		else if (Slot.ItemId == ItemId && Slot.Quantity < MaxStack)
		{
			Capacity += (MaxStack - Slot.Quantity);
		}

		if (Capacity >= Quantity)
		{
			return true;
		}
	}

	return false;
}

bool UFCInventoryComponent::AddItem(FName ItemId, int32 Quantity)
{
	AActor* OwnerActor = GetOwner();
	if (!OwnerActor || !OwnerActor->HasAuthority() || ItemId.IsNone() || Quantity <= 0)
	{
		return false;
	}

	if (Slots.Num() != MaxSlots)
	{
		Slots.SetNum(MaxSlots);
	}

	if (!CanAddItem(ItemId, Quantity))
	{
		return false;
	}

	const int32 MaxStack = ResolveMaxStackSize(ItemId);
	int32 Remaining = Quantity;

	// Pass 1: fill existing matching stacks.
	for (FFCInventorySlot& Slot : Slots)
	{
		if (Remaining <= 0)
		{
			break;
		}
		if (!Slot.IsEmpty() && Slot.ItemId == ItemId && Slot.Quantity < MaxStack)
		{
			const int32 AddCount = FMath::Min(Remaining, MaxStack - Slot.Quantity);
			Slot.Quantity += AddCount;
			Slot.MaxStackSize = MaxStack;
			Remaining -= AddCount;
		}
	}

	// Pass 2: occupy empty slots.
	for (FFCInventorySlot& Slot : Slots)
	{
		if (Remaining <= 0)
		{
			break;
		}
		if (Slot.IsEmpty())
		{
			const int32 AddCount = FMath::Min(Remaining, MaxStack);
			Slot.ItemId = ItemId;
			Slot.Quantity = AddCount;
			Slot.MaxStackSize = MaxStack;
			Remaining -= AddCount;
		}
	}

	OnInventoryUpdated.Broadcast();
	OwnerActor->ForceNetUpdate();
	return true;
}

bool UFCInventoryComponent::RemoveItem(FName ItemId, int32 Quantity)
{
	AActor* OwnerActor = GetOwner();
	if (!OwnerActor || !OwnerActor->HasAuthority() || ItemId.IsNone() || Quantity <= 0)
	{
		return false;
	}

	if (GetItemCount(ItemId) < Quantity)
	{
		return false;
	}

	int32 Remaining = Quantity;
	for (FFCInventorySlot& Slot : Slots)
	{
		if (Remaining <= 0)
		{
			break;
		}
		if (!Slot.IsEmpty() && Slot.ItemId == ItemId)
		{
			const int32 RemoveCount = FMath::Min(Remaining, Slot.Quantity);
			Slot.Quantity -= RemoveCount;
			Remaining -= RemoveCount;
			if (Slot.Quantity <= 0)
			{
				Slot.Clear();
			}
		}
	}

	OnInventoryUpdated.Broadcast();
	OwnerActor->ForceNetUpdate();
	return true;
}

int32 UFCInventoryComponent::GetItemCount(FName ItemId) const
{
	if (ItemId.IsNone())
	{
		return 0;
	}

	int32 Total = 0;
	for (const FFCInventorySlot& Slot : Slots)
	{
		if (!Slot.IsEmpty() && Slot.ItemId == ItemId)
		{
			Total += Slot.Quantity;
		}
	}
	return Total;
}

void UFCInventoryComponent::RequestUseSlot(int32 SlotIndex)
{
	if (!Slots.IsValidIndex(SlotIndex) || Slots[SlotIndex].IsEmpty())
	{
		return;
	}

	Server_UseSlot(SlotIndex);
}

bool UFCInventoryComponent::Server_UseSlot_Validate(int32 SlotIndex)
{
	return true;
}

void UFCInventoryComponent::Server_UseSlot_Implementation(int32 SlotIndex)
{
	AActor* OwnerActor = GetOwner();
	if (!OwnerActor || !OwnerActor->HasAuthority() || !Slots.IsValidIndex(SlotIndex))
	{
		return;
	}

	FFCInventorySlot& Slot = Slots[SlotIndex];
	if (Slot.IsEmpty())
	{
		return;
	}

	const UFCItemDefinition* Def = FindItemDefinition(Slot.ItemId);
	if (!Def || !Def->bIsConsumable)
	{
		UE_LOG(LogFourthCalamity, Verbose, TEXT("Item '%s' in slot %d is not consumable."), *Slot.ItemId.ToString(), SlotIndex);
		return;
	}

	if (UFCHealthComponent* Health = OwnerActor->FindComponentByClass<UFCHealthComponent>())
	{
		if (Health->IsDead())
		{
			return;
		}
		if (Def->HealthRestore > 0.0f)
		{
			Health->Heal(Def->HealthRestore);
		}
	}

	if (UFCSurvivalComponent* Survival = OwnerActor->FindComponentByClass<UFCSurvivalComponent>())
	{
		if (Def->HungerRestore > 0.0f)
		{
			Survival->ConsumeFood(Def->HungerRestore);
		}
		if (Def->HydrationRestore > 0.0f)
		{
			Survival->ConsumeWater(Def->HydrationRestore);
		}
		if (Def->RadiationReduce > 0.0f)
		{
			Survival->ReduceRadiation(Def->RadiationReduce);
		}
	}

	Slot.Quantity -= 1;
	if (Slot.Quantity <= 0)
	{
		Slot.Clear();
	}

	OnInventoryUpdated.Broadcast();
	OwnerActor->ForceNetUpdate();
}

void UFCInventoryComponent::OnRep_Slots()
{
	OnInventoryUpdated.Broadcast();
}

void UFCInventoryComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION(UFCInventoryComponent, Slots, COND_OwnerOnly);
}
