// Copyright Fourth Calamity. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "FCCraftingComponent.generated.h"

class UFCCraftingRecipe;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(
	FFCOnCraftResult,
	bool, bSuccess,
	FName, RecipeId,
	const FText&, FeedbackMessage
);

/**
 * Server-authoritative crafting component.
 * Verifies all ingredients and output capacity before deducting materials atomically.
 */
UCLASS(ClassGroup = (FourthCalamity), meta = (BlueprintSpawnableComponent))
class FOURTHCALAMITY_API UFCCraftingComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UFCCraftingComponent();

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Crafting")
	const UFCCraftingRecipe* FindRecipe(FName RecipeId) const;

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Crafting")
	bool CanCraft(FName RecipeId) const;

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Crafting")
	const TArray<TObjectPtr<UFCCraftingRecipe>>& GetRecipes() const { return Recipes; }

	/** Client entry point to request crafting a recipe on the server. */
	UFUNCTION(BlueprintCallable, Category = "FourthCalamity|Crafting")
	void RequestCraft(FName RecipeId);

	UPROPERTY(BlueprintAssignable, Category = "FourthCalamity|Crafting|Events")
	FFCOnCraftResult OnCraftResult;

protected:
	UFUNCTION(Server, Reliable, WithValidation)
	void Server_RequestCraft(FName RecipeId);

	UFUNCTION(Client, Reliable)
	void Client_NotifyCraftResult(bool bSuccess, FName RecipeId, const FText& FeedbackMessage);

	/** Assign DA_Recipe_* assets here (data-driven, never hardcoded). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Crafting")
	TArray<TObjectPtr<UFCCraftingRecipe>> Recipes;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Crafting", meta = (ClampMin = "0.05", ClampMax = "5.0"))
	float CraftCooldownSeconds = 0.25f;

private:
	double LastServerCraftTime = -100.0;
};
