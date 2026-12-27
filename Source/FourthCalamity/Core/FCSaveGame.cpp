// Copyright Fourth Calamity. All Rights Reserved.

#include "Core/FCSaveGame.h"
#include "Characters/FCPlayerCharacter.h"
#include "Survival/FCHealthComponent.h"
#include "Survival/FCSurvivalComponent.h"
#include "Inventory/FCInventoryComponent.h"
#include "Building/FCBaseStructure.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "FourthCalamity.h"

bool UFCSaveGame::SavePrototypeWorld(const UObject* WorldContextObject, const FString& SlotName, int32 UserIndex)
{
	UWorld* World = WorldContextObject ? WorldContextObject->GetWorld() : nullptr;
	if (!World)
	{
		return false;
	}

	UFCSaveGame* SaveObj = Cast<UFCSaveGame>(UGameplayStatics::CreateSaveGameObject(UFCSaveGame::StaticClass()));
	if (!SaveObj)
	{
		return false;
	}

	SaveObj->SaveVersion = CurrentSaveVersion;

	if (const AFCPlayerCharacter* Player = Cast<AFCPlayerCharacter>(UGameplayStatics::GetPlayerCharacter(WorldContextObject, 0)))
	{
		SaveObj->PlayerTransform = Player->GetActorTransform();

		if (const UFCHealthComponent* Health = Player->GetHealthComponent())
		{
			SaveObj->Health = Health->GetHealth();
		}
		if (const UFCSurvivalComponent* Survival = Player->GetSurvivalComponent())
		{
			SaveObj->Stamina = Survival->GetStamina();
			SaveObj->Hunger = Survival->GetHunger();
			SaveObj->Hydration = Survival->GetHydration();
			SaveObj->Radiation = Survival->GetRadiation();
		}
		if (const UFCInventoryComponent* Inventory = Player->GetInventoryComponent())
		{
			const TArray<FFCInventorySlot>& Slots = Inventory->GetSlots();
			for (int32 i = 0; i < Slots.Num(); ++i)
			{
				if (!Slots[i].IsEmpty())
				{
					FFCSavedInventoryItem Item;
					Item.ItemId = Slots[i].ItemId;
					Item.Quantity = Slots[i].Quantity;
					Item.SlotIndex = i;
					SaveObj->InventoryItems.Add(Item);
				}
			}
		}
	}

	for (TActorIterator<AFCBaseStructure> It(World); It; ++It)
	{
		const AFCBaseStructure* Structure = *It;
		if (!IsValid(Structure))
		{
			continue;
		}

		FFCSavedStructure Saved;
		Saved.StructureId = Structure->GetStructureId();
		Saved.OwnerPersistentId = Structure->GetOwnerPersistentId();
		Saved.Transform = Structure->GetActorTransform();
		Saved.Health = Structure->GetHealthComponent() ? Structure->GetHealthComponent()->GetHealth() : 0.0f;
		Saved.bProvidesCalamityShield = Structure->ProvidesCalamityShield();
		Saved.ShieldRadius = Structure->GetShieldRadius();
		SaveObj->Structures.Add(Saved);
	}

	const bool bSaved = UGameplayStatics::SaveGameToSlot(SaveObj, SlotName, UserIndex);
	UE_LOG(LogFourthCalamity, Log, TEXT("Prototype save '%s' (%d items, %d structures): %s"),
		*SlotName, SaveObj->InventoryItems.Num(), SaveObj->Structures.Num(), bSaved ? TEXT("OK") : TEXT("FAILED"));
	return bSaved;
}

UFCSaveGame* UFCSaveGame::LoadPrototypeWorld(const FString& SlotName, int32 UserIndex)
{
	if (!UGameplayStatics::DoesSaveGameExist(SlotName, UserIndex))
	{
		return nullptr;
	}

	UFCSaveGame* Loaded = Cast<UFCSaveGame>(UGameplayStatics::LoadGameFromSlot(SlotName, UserIndex));
	if (Loaded && Loaded->SaveVersion != CurrentSaveVersion)
	{
		UE_LOG(LogFourthCalamity, Warning, TEXT("Save '%s' version mismatch (found %d, expected %d)."),
			*SlotName, Loaded->SaveVersion, CurrentSaveVersion);
	}
	return Loaded;
}
