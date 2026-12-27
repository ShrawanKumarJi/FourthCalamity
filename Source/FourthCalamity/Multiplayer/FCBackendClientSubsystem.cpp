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

	PostJson(TEXT("/shards/heartbeat"), Payload, OnHeartbeatResponse);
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

	PostJson(TEXT("/transfers/prepare"), Payload, OnTransferResponse);
}

void UFCBackendClientSubsystem::ClaimShardTransfer(const FString& TransferToken)
{
	TSharedRef<FJsonObject> Payload = MakeShared<FJsonObject>();
	Payload->SetStringField(TEXT("transferToken"), TransferToken);

	PostJson(TEXT("/transfers/claim"), Payload, OnTransferResponse);
}

void UFCBackendClientSubsystem::PostJson(
	const FString& RelativePath,
	const TSharedRef<FJsonObject>& JsonBody,
	FFCOnBackendResponse& CallbackEvent)
{
	FString BodyString;
	const TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&BodyString);
	if (!FJsonSerializer::Serialize(JsonBody, Writer))
	{
		UE_LOG(LogFourthCalamity, Error, TEXT("Failed to serialize JSON payload for '%s'."), *RelativePath);
		CallbackEvent.Broadcast(false, TEXT("JSON serialization failed."));
		return;
	}

	const FString Url = BackendBaseUrl + RelativePath;
	TSharedRef<IHttpRequest, ESPMode::ThreadSafe> Request = FHttpModule::Get().CreateRequest();
	Request->SetURL(Url);
	Request->SetVerb(TEXT("POST"));
	Request->SetHeader(TEXT("Content-Type"), TEXT("application/json"));
	Request->SetContentAsString(BodyString);

	TWeakObjectPtr<UFCBackendClientSubsystem> WeakThis(this);
	FFCOnBackendResponse* EventPtr = &CallbackEvent;

	Request->OnProcessRequestComplete().BindLambda(
		[WeakThis, Url, EventPtr](FHttpRequestPtr Req, FHttpResponsePtr Resp, bool bConnectedSuccessfully)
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
				UE_LOG(LogFourthCalamity, Warning, TEXT("Backend POST '%s' failed (HTTP %d): %s"), *Url, Code, *Body);
			}
			EventPtr->Broadcast(bOk, Body);
		}
	);

	Request->ProcessRequest();
}
