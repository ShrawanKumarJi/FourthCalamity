// Copyright Fourth Calamity. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "FCInteractionComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FFCOnInteractionTargetChanged, AActor*, NewTarget, const FText&, PromptText);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FFCOnInteractionResult, bool, bSuccess, AActor*, Target, const FText&, FeedbackMessage);

/**
 * Camera-driven, server-authoritative interaction component.
 * Clients trace locally on a timer to drive HUD prompts, and request interactions via a Reliable Server RPC.
 */
UCLASS(ClassGroup = (FourthCalamity), meta = (BlueprintSpawnableComponent))
class FOURTHCALAMITY_API UFCInteractionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UFCInteractionComponent();

	/** Attempts to interact with the currently focused valid target (bind E key here). */
	UFUNCTION(BlueprintCallable, Category = "FourthCalamity|Interaction")
	void TryInteract();

	/** Forces an immediate camera trace update. Called automatically on a timer for local pawns. */
	UFUNCTION(BlueprintCallable, Category = "FourthCalamity|Interaction")
	void PerformInteractionTrace();

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Interaction")
	AActor* GetCurrentTarget() const { return CurrentTarget.Get(); }

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Interaction")
	FText GetCurrentPromptText() const { return CurrentPromptText; }

	UFUNCTION(BlueprintPure, Category = "FourthCalamity|Interaction")
	bool HasValidTarget() const { return CurrentTarget.IsValid(); }

	/** Fired when the looked-at interactable or its prompt text changes (Target == nullptr clears prompt). */
	UPROPERTY(BlueprintAssignable, Category = "FourthCalamity|Interaction|Events")
	FFCOnInteractionTargetChanged OnTargetChanged;

	/** Fired on the owning client after the server validates/executes an interaction request. */
	UPROPERTY(BlueprintAssignable, Category = "FourthCalamity|Interaction|Events")
	FFCOnInteractionResult OnInteractionResult;

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UFUNCTION(Server, Reliable, WithValidation)
	void Server_RequestInteract(AActor* Target);

	UFUNCTION(Client, Reliable)
	void Client_NotifyInteractionResult(bool bSuccess, AActor* Target, const FText& FeedbackMessage);

	/** Maximum trace distance from the player camera viewpoint (cm). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Interaction", meta = (ClampMin = "50.0", ClampMax = "2000.0"))
	float TraceDistance = 350.0f;

	/** Extra distance slack allowed on the server to account for network latency (cm). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Interaction", meta = (ClampMin = "0.0", ClampMax = "500.0"))
	float ServerRangeTolerance = 150.0f;

	/** Interval between automatic camera traces on the local client (seconds). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Interaction", meta = (ClampMin = "0.02", ClampMax = "0.5"))
	float TraceIntervalSeconds = 0.08f;

	/** Minimum cooldown between accepted interaction requests to prevent duplicate E-spam. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Interaction", meta = (ClampMin = "0.05", ClampMax = "5.0"))
	float InteractionCooldownSeconds = 0.35f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Interaction")
	TEnumAsByte<ECollisionChannel> TraceChannel = ECC_Visibility;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "FourthCalamity|Interaction")
	bool bDebugDrawTrace = false;

private:
	void UpdateCurrentTarget(AActor* NewTarget, const FText& NewPromptText);
	bool IsTargetWithinServerRange(const AActor* Target) const;

	TWeakObjectPtr<AActor> CurrentTarget;
	FText CurrentPromptText;
	FTimerHandle TraceTimerHandle;

	double LastClientRequestTime = -100.0;
	double LastServerInteractTime = -100.0;
};
