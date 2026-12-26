// Copyright Fourth Calamity. All Rights Reserved.

#include "Core/FCPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "Engine/LocalPlayer.h"

AFCPlayerController::AFCPlayerController()
{
	bShowMouseCursor = false;
}

void AFCPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (IsLocalController() && DefaultMappingContext)
	{
		if (UEnhancedInputLocalPlayerSubsystem* InputSubsystem =
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			InputSubsystem->AddMappingContext(DefaultMappingContext, DefaultMappingPriority);
		}
	}
}
