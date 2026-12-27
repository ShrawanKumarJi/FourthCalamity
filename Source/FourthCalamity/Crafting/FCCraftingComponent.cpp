// Copyright Fourth Calamity. All Rights Reserved.

#include "Crafting/FCCraftingComponent.h"
#include "Crafting/FCCraftingRecipe.h"
#include "Inventory/FCInventoryComponent.h"
#include "Engine/World.h"
#include "FourthCalamity.h"

UFCCraftingComponent::UFCCraftingComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

const UFCCraftingRecipe* UFCCraftingComponent::FindRecipe(FName RecipeId) const
{
	if (RecipeId.IsNone())
	{
		return nullptr;
	}

	for (const TObjectPtr<UFCCraftingRecipe>& Recipe : Recipes)
	{
		if (Recipe && Recipe->RecipeId == RecipeId)
		{
			return Recipe;
		}
	}

	return nullptr;
}

bool UFCCraftingComponent::CanCraft(FName RecipeId) const
{
	const AActor* OwnerActor = GetOwner();
	const UFCCraftingRecipe* Recipe = FindRecipe(RecipeId);
	if (!OwnerActor || !Recipe || Recipe->OutputItemId.IsNone() || Recipe->OutputQuantity <= 0)
	{
		return false;
	}

	const UFCInventoryComponent* Inventory = OwnerActor->FindComponentByClass<UFCInventoryComponent>();
	if (!Inventory)
	{
		return false;
	}

	for (const FFCCraftIngredient& Ingredient : Recipe->Ingredients)
	{
		if (Ingredient.ItemId.IsNone() || Ingredient.Quantity <= 0 || !Inventory->HasItem(Ingredient.ItemId, Ingredient.Quantity))
		{
			return false;
		}
	}

	return Inventory->CanAddItem(Recipe->OutputItemId, Recipe->OutputQuantity);
}

void UFCCraftingComponent::RequestCraft(FName RecipeId)
{
	if (RecipeId.IsNone())
	{
		return;
	}

	Server_RequestCraft(RecipeId);
}

bool UFCCraftingComponent::Server_RequestCraft_Validate(FName RecipeId)
{
	return true;
}

void UFCCraftingComponent::Server_RequestCraft_Implementation(FName RecipeId)
{
	AActor* OwnerActor = GetOwner();
	UWorld* World = GetWorld();
	if (!OwnerActor || !OwnerActor->HasAuthority() || !World)
	{
		return;
	}

	const double Now = World->GetTimeSeconds();
	if ((Now - LastServerCraftTime) < CraftCooldownSeconds)
	{
		return;
	}

	const UFCCraftingRecipe* Recipe = FindRecipe(RecipeId);
	if (!Recipe)
	{
		Client_NotifyCraftResult(false, RecipeId, NSLOCTEXT("FourthCalamity", "UnknownRecipe", "Unknown crafting recipe."));
		return;
	}

	UFCInventoryComponent* Inventory = OwnerActor->FindComponentByClass<UFCInventoryComponent>();
	if (!Inventory)
	{
		Client_NotifyCraftResult(false, RecipeId, NSLOCTEXT("FourthCalamity", "NoInventory", "Inventory component missing."));
		return;
	}

	for (const FFCCraftIngredient& Ingredient : Recipe->Ingredients)
	{
		if (Ingredient.ItemId.IsNone() || Ingredient.Quantity <= 0 || !Inventory->HasItem(Ingredient.ItemId, Ingredient.Quantity))
		{
			Client_NotifyCraftResult(false, RecipeId, NSLOCTEXT("FourthCalamity", "MissingIngredients", "Missing required materials."));
			return;
		}
	}

	if (!Inventory->CanAddItem(Recipe->OutputItemId, Recipe->OutputQuantity))
	{
		Client_NotifyCraftResult(false, RecipeId, NSLOCTEXT("FourthCalamity", "InventoryFullCraft", "Inventory full — free a slot first."));
		return;
	}

	LastServerCraftTime = Now;

	// Deduct ingredients atomically with rollback safety if anything unexpectedly fails.
	TArray<FFCCraftIngredient> Removed;
	for (const FFCCraftIngredient& Ingredient : Recipe->Ingredients)
	{
		if (!Inventory->RemoveItem(Ingredient.ItemId, Ingredient.Quantity))
		{
			for (const FFCCraftIngredient& Undo : Removed)
			{
				Inventory->AddItem(Undo.ItemId, Undo.Quantity);
			}
			Client_NotifyCraftResult(false, RecipeId, NSLOCTEXT("FourthCalamity", "CraftDeductFailed", "Crafting failed — materials refunded."));
			return;
		}
		Removed.Add(Ingredient);
	}

	if (!Inventory->AddItem(Recipe->OutputItemId, Recipe->OutputQuantity))
	{
		for (const FFCCraftIngredient& Undo : Removed)
		{
			Inventory->AddItem(Undo.ItemId, Undo.Quantity);
		}
		Client_NotifyCraftResult(false, RecipeId, NSLOCTEXT("FourthCalamity", "CraftGrantFailed", "Could not add crafted item — materials refunded."));
		return;
	}

	UE_LOG(LogFourthCalamity, Log, TEXT("Server crafted '%s' (%d x %s) for '%s'"),
		*RecipeId.ToString(), Recipe->OutputQuantity, *Recipe->OutputItemId.ToString(), *OwnerActor->GetName());

	const FText Label = Recipe->DisplayName.IsEmpty() ? FText::FromName(RecipeId) : Recipe->DisplayName;
	Client_NotifyCraftResult(true, RecipeId, FText::Format(NSLOCTEXT("FourthCalamity", "CraftedOk", "Crafted: {0}"), Label));
}

void UFCCraftingComponent::Client_NotifyCraftResult_Implementation(bool bSuccess, FName RecipeId, const FText& FeedbackMessage)
{
	OnCraftResult.Broadcast(bSuccess, RecipeId, FeedbackMessage);
}
