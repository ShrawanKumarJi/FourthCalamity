// Copyright Fourth Calamity. All Rights Reserved.

#include "Core/FCGameMode.h"
#include "Core/FCGameState.h"
#include "Core/FCPlayerController.h"
#include "Characters/FCPlayerCharacter.h"
#include "FourthCalamity.h"

AFCGameMode::AFCGameMode()
{
	DefaultPawnClass = AFCPlayerCharacter::StaticClass();
	PlayerControllerClass = AFCPlayerController::StaticClass();
	GameStateClass = AFCGameState::StaticClass();
}

void AFCGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
	Super::InitGame(MapName, Options, ErrorMessage);

	UE_LOG(LogFourthCalamity, Log, TEXT("AFCGameMode initialized map='%s' region='%s' maxPlayers=%d"),
		*MapName, *RegionId.ToString(), MaxConcurrentPlayers);
}

void AFCGameMode::InitGameState()
{
	Super::InitGameState();

	if (AFCGameState* FCState = GetGameState<AFCGameState>())
	{
		FCState->SetWorldRegionId(RegionId);
	}
}

void AFCGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);

	// Future Task 012/Backend: validate session token and hydrate character state from backend API.
	UE_LOG(LogFourthCalamity, Log, TEXT("Player joined shard '%s'."), *RegionId.ToString());
}

void AFCGameMode::Logout(AController* Exiting)
{
	// Future Task 012/Backend: flush committed character snapshot before disconnect completes.
	UE_LOG(LogFourthCalamity, Log, TEXT("Player left shard '%s'."), *RegionId.ToString());

	Super::Logout(Exiting);
}
