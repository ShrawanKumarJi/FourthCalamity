// Copyright Fourth Calamity. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "FCFactionComponent.generated.h"

/**
 * The four ideological survivor factions from the Fourth Calamity GDD.
 */
UENUM(BlueprintType)
enum class EFCFaction : uint8
{
	Vanguard           UMETA(DisplayName = "The Vanguard"),
	GenesisCollective  UMETA(DisplayName = "Genesis Collective"),
	Outlanders         UMETA(DisplayName = "The Outlanders"),
	Ascended           UMETA(DisplayName = "The Ascended")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FFCOnFactionChanged, EFCFaction, NewFaction);

/**
 * Server-authoritative faction allegiance and active perk modifiers
 * matching Prototype Phase 16 and Godot 4 Phase 19:
 * - Vanguard: +5 weapon damage
 * - Genesis Collective: -30% radiation gain (0.7x)
 * - Outlanders: +1 scrap per harvest
 * - Ascended: +25% XP gain (1.25x)
 */
UCLASS(ClassGroup = (FourthCalamity), meta = (BlueprintSpawnableComponent))
class FOURTHCALAMITY_API UFCFactionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UFCFactionComponent();

	UFUNCTION(Server, Reliable, WithValidation, BlueprintCallable, Category = "FourthCalamity|Factions")
	void Server_SelectFaction(EFCFaction NewFaction);

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Factions")
	EFCFaction GetActiveFaction() const { return ActiveFaction; }

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Factions")
	float GetWeaponDamageBonus() const;

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Factions")
	float GetRadiationMultiplier() const;

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Factions")
	int32 GetScrapHarvestBonus() const;

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Factions")
	float GetXpMultiplier() const;

	UPROPERTY(BlueprintAssignable, Category = "FourthCalamity|Factions|Events")
	FFCOnFactionChanged OnFactionChanged;

protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION()
	void OnRep_ActiveFaction();

	UPROPERTY(ReplicatedUsing = OnRep_ActiveFaction, BlueprintReadOnly, Category = "FourthCalamity|Factions")
	EFCFaction ActiveFaction = EFCFaction::Vanguard;
};
