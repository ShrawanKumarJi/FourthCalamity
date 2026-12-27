// Copyright Fourth Calamity. All Rights Reserved.

#include "Crafting/FCCraftingRecipe.h"

FPrimaryAssetId UFCCraftingRecipe::GetPrimaryAssetId() const
{
	return FPrimaryAssetId(TEXT("FCRecipe"), RecipeId.IsNone() ? GetFName() : RecipeId);
}
