// Copyright Fourth Calamity. All Rights Reserved.

#include "Multiplayer/FCBackendClientSubsystem.h"
#include "HttpModule.h"
#include "Interfaces/IHttpRequest.h"
#include "Interfaces/IHttpResponse.h"
#include "Dom/JsonObject.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonWriter.h"
#include "FourthCalamity.h"

void UFCBackendClientSubsystem::SetBackendBaseUrl(const FString& InBaseUrl)
{
	FString Trimmed = InBaseUrl;
	Trimmed.TrimStartAndEndInline();
	while (Trimmed.EndsWith(TEXT("/")))
	{
		Trimmed.LeftChopInline(1);
	}
	BackendBaseUrl = Trimmed;
}

void UFCBackendClientSubsystem::SetServerApiKey(const FString& InServerApiKey)
{
	ServerApiKey = InServerApiKey.TrimStartAndEnd();
}

void UFCBackendClientSubsystem::SetSessionToken(const FString& InSessionToken)
{
	SessionToken = InSessionToken.TrimStartAndEnd();
}

void UFCBackendClientSubsystem::SendShardHeartbeat(
	const FString& ShardId,
	const FString& RegionId,
	const FString& Host,
	int32 Port,
	int32 PlayerCount,
	int32 MaxPlayers)
{
	TSharedRef<FJsonObject> Payload = MakeShared<FJsonObject>();
	Payload->SetStringField(TEXT("shardId"), ShardId);
	Payload->SetStringField(TEXT("regionId"), RegionId);
	Payload->SetStringField(TEXT("host"), Host);
	Payload->SetNumberField(TEXT("port"), Port);
	Payload->SetNumberField(TEXT("playerCount"), PlayerCount);
	Payload->SetNumberField(TEXT("maxPlayers"), MaxPlayers);

	SendJson(TEXT("POST"), TEXT("/shards/heartbeat"), Payload, OnHeartbeatResponse);
}

void UFCBackendClientSubsystem::PrepareShardTransfer(
	const FString& CharacterId,
	const FString& SourceShardId,
	const FString& DestinationRegionId,
	const FVector& Position)
{
	TSharedRef<FJsonObject> Payload = MakeShared<FJsonObject>();
	Payload->SetStringField(TEXT("characterId"), CharacterId);
	Payload->SetStringField(TEXT("sourceShardId"), SourceShardId);
	Payload->SetStringField(TEXT("destinationRegionId"), DestinationRegionId);
	Payload->SetNumberField(TEXT("positionX"), Position.X);
	Payload->SetNumberField(TEXT("positionY"), Position.Y);
	Payload->SetNumberField(TEXT("positionZ"), Position.Z);

	SendJson(TEXT("POST"), TEXT("/transfers/prepare"), Payload, OnTransferResponse);
}

void UFCBackendClientSubsystem::ClaimShardTransfer(const FString& TransferToken)
{
	TSharedRef<FJsonObject> Payload = MakeShared<FJsonObject>();
	Payload->SetStringField(TEXT("transferToken"), TransferToken);

	SendJson(TEXT("POST"), TEXT("/transfers/claim"), Payload, OnTransferResponse);
}

void UFCBackendClientSubsystem::SaveCharacterState(
	const FString& CharacterId,
	const FString& RegionId,
	const FVector& Position,
	float Health,
	float Stamina,
	float Hunger,
	float Hydration,
	float Radiation)
{
	TSharedRef<FJsonObject> Payload = MakeShared<FJsonObject>();
	Payload->SetStringField(TEXT("regionId"), RegionId);
	Payload->SetNumberField(TEXT("positionX"), Position.X);
	Payload->SetNumberField(TEXT("positionY"), Position.Y);
	Payload->SetNumberField(TEXT("positionZ"), Position.Z);
	Payload->SetNumberField(TEXT("health"), Health);
	Payload->SetNumberField(TEXT("stamina"), Stamina);
	Payload->SetNumberField(TEXT("hunger"), Hunger);
	Payload->SetNumberField(TEXT("hydration"), Hydration);
	Payload->SetNumberField(TEXT("radiation"), Radiation);

	const FString Path = FString::Printf(TEXT("/characters/%s/state"), *CharacterId);
	SendJson(TEXT("PATCH"), Path, Payload, OnCharacterStateResponse);
}

void UFCBackendClientSubsystem::ExecuteServerCraft(
	const FString& IdempotencyKey,
	const FString& CharacterId,
	const FString& RecipeId,
	int32 OutputSlotIndex)
{
	TSharedRef<FJsonObject> Payload = MakeShared<FJsonObject>();
	Payload->SetStringField(TEXT("idempotencyKey"), IdempotencyKey);
	Payload->SetStringField(TEXT("characterId"), CharacterId);
	Payload->SetStringField(TEXT("recipeId"), RecipeId);
	Payload->SetNumberField(TEXT("outputSlotIndex"), OutputSlotIndex);

	SendJson(TEXT("POST"), TEXT("/crafting/execute"), Payload, OnCraftResponse);
}

void UFCBackendClientSubsystem::RecordDiscovery(const FString& CharacterId, const FString& DiscoveryId)
{
	TSharedRef<FJsonObject> Payload = MakeShared<FJsonObject>();
	Payload->SetStringField(TEXT("characterId"), CharacterId);
	Payload->SetStringField(TEXT("discoveryId"), DiscoveryId);

	SendJson(TEXT("POST"), TEXT("/research/discover"), Payload, OnDiscoveryResponse);
}

void UFCBackendClientSubsystem::ClaimTerritory(
	const FString& ZoneId,
	const FString& RegionId,
	const FString& FactionId,
	const FString& ActorCharacterId)
{
	TSharedRef<FJsonObject> Payload = MakeShared<FJsonObject>();
	Payload->SetStringField(TEXT("zoneId"), ZoneId);
	Payload->SetStringField(TEXT("regionId"), RegionId);
	Payload->SetStringField(TEXT("factionId"), FactionId);
	Payload->SetStringField(TEXT("actorCharacterId"), ActorCharacterId);

	SendJson(TEXT("POST"), TEXT("/territories/claim"), Payload, OnTerritoryResponse);
}

void UFCBackendClientSubsystem::SendPresence(
	const FString& ShardId,
	const FString& CharacterId,
	const FString& DisplayName,
	const FString& RegionId,
	const FString& FactionId,
	const FVector& Position)
{
	TSharedRef<FJsonObject> Payload = MakeShared<FJsonObject>();
	Payload->SetStringField(TEXT("characterId"), CharacterId);
	Payload->SetStringField(TEXT("displayName"), DisplayName);
	Payload->SetStringField(TEXT("regionId"), RegionId);
	Payload->SetStringField(TEXT("factionId"), FactionId);
	Payload->SetNumberField(TEXT("x"), Position.X);
	Payload->SetNumberField(TEXT("y"), Position.Y);
	Payload->SetNumberField(TEXT("z"), Position.Z);

	const FString Path = FString::Printf(TEXT("/shards/%s/presence"), *ShardId);
	SendJson(TEXT("POST"), Path, Payload, OnPresenceResponse);
}

void UFCBackendClientSubsystem::FetchPresence(const FString& ShardId, const FString& RegionId)
{
	const FString Path = RegionId.IsEmpty()
		? FString::Printf(TEXT("/shards/%s/presence"), *ShardId)
		: FString::Printf(TEXT("/shards/%s/presence?regionId=%s"), *ShardId, *RegionId);
	SendJson(TEXT("GET"), Path, MakeShared<FJsonObject>(), OnPresenceResponse);
}

void UFCBackendClientSubsystem::SendJson(
	const FString& Verb,
	const FString& RelativePath,
	const TSharedRef<FJsonObject>& JsonBody,
	FFCOnBackendResponse& CallbackEvent)
{
	const bool bHasBody = !Verb.Equals(TEXT("GET"), ESearchCase::IgnoreCase);
	FString BodyString;
	if (bHasBody)
	{
		const TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&BodyString);
		if (!FJsonSerializer::Serialize(JsonBody, Writer))
		{
			UE_LOG(LogFourthCalamity, Error, TEXT("Failed to serialize JSON payload for '%s'."), *RelativePath);
			CallbackEvent.Broadcast(false, TEXT("JSON serialization failed."));
			return;
		}
	}

	const FString Url = BackendBaseUrl + RelativePath;
	TSharedRef<IHttpRequest, ESPMode::ThreadSafe> Request = FHttpModule::Get().CreateRequest();
	Request->SetURL(Url);
	Request->SetVerb(Verb);
	Request->SetHeader(TEXT("Content-Type"), TEXT("application/json"));
	if (!ServerApiKey.IsEmpty())
	{
		Request->SetHeader(TEXT("X-Server-Key"), ServerApiKey);
	}
	if (!SessionToken.IsEmpty())
	{
		Request->SetHeader(TEXT("Authorization"), FString::Printf(TEXT("Bearer %s"), *SessionToken));
	}
	if (bHasBody)
	{
		Request->SetContentAsString(BodyString);
	}

	TWeakObjectPtr<UFCBackendClientSubsystem> WeakThis(this);
	FFCOnBackendResponse* EventPtr = &CallbackEvent;

	Request->OnProcessRequestComplete().BindLambda(
		[WeakThis, Verb, Url, EventPtr](FHttpRequestPtr Req, FHttpResponsePtr Resp, bool bConnectedSuccessfully)
		{
			if (!WeakThis.IsValid())
			{
				return;
			}

			const bool bOk = bConnectedSuccessfully && Resp.IsValid() && EHttpResponseCodes::IsOk(Resp->GetResponseCode());
			const FString Body = Resp.IsValid() ? Resp->GetContentAsString() : TEXT("No HTTP response.");
			if (!bOk)
			{
				const int32 Code = Resp.IsValid() ? Resp->GetResponseCode() : -1;
				UE_LOG(LogFourthCalamity, Warning, TEXT("Backend %s '%s' failed (HTTP %d): %s"), *Verb, *Url, Code, *Body);
			}
			EventPtr->Broadcast(bOk, Body);
		}
	);

	Request->ProcessRequest();
}
