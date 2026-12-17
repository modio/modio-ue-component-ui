/*
 *  Copyright (C) 2026 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io UE Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue/blob/main/LICENSE>)
 *
 */

#include "UI/ModioUIDefaultSessionManagementProvider.h"

#include "Engine/Engine.h"
#include "Engine/LocalPlayer.h"
#include "Engine/World.h"
#include "Kismet/KismetMathLibrary.h"
#include "Misc/CommandLine.h"
#include "Misc/EngineVersionComparison.h"
#include "Online/OnlineSessionNames.h"
#include "OnlineSubsystemUtils.h"
#include "ModioUICore.h"

UWorld* UModioUIDefaultSessionManagementProvider::GetWorld() const
{
	if (HasAnyFlags(RF_ClassDefaultObject))
	{
		return GWorld;
	}

	if (const UObject* Outer = GetOuter())
	{
		if (UWorld* OuterWorld = Outer->GetWorld())
		{
			return OuterWorld;
		}
	}

	if (GEngine)
	{
		for (const FWorldContext& Context : GEngine->GetWorldContexts())
		{
			if ((Context.WorldType == EWorldType::Game || Context.WorldType == EWorldType::PIE) && Context.World())
			{
				return Context.World();
			}
		}
	}

	return GWorld;
}

void UModioUIDefaultSessionManagementProvider::CreateSession_Implementation(
	FName SessionName, const FBlueprintOnlineSessionSettings& SessionSettings,
	const FOnCreateSessionCompleteModioDelegate& OnCreateSessionComplete)
{
	if (SessionName == NAME_None)
	{
		SessionName = NAME_GameSession;
	}

	UWorld* World = GetWorld();
	const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(World);
	if (!World || !SessionInterface)
	{
		OnCreateSessionComplete.ExecuteIfBound(SessionName, false);
		return;
	}

	CreateSessionCompleteEvent = OnCreateSessionComplete;

	FBlueprintOnlineSessionSettings CopiedSettings = SessionSettings;
	IModioUISessionManagementProvider::Execute_AddModsToSessionSettings(this, CopiedSettings);

	if (CopiedSettings.OnlineSessionSettings.NumPublicConnections <= 0)
	{
		CopiedSettings.OnlineSessionSettings.NumPublicConnections = DefaultNumPublicConnections;
	}

	FString ExistingSetting;
	if (!CopiedSettings.OnlineSessionSettings.Get(FName("MapName"), ExistingSetting))
	{
		CopiedSettings.OnlineSessionSettings.Set(FName("MapName"), LobbyMapName.ToString(),
												 EOnlineDataAdvertisementType::ViaOnlineService);
	}

	if (!CopiedSettings.OnlineSessionSettings.Get(FName("GameName"), ExistingSetting))
	{
		CopiedSettings.OnlineSessionSettings.Set(FName("GameName"), FString(TEXT("Unnamed Server")),
												 EOnlineDataAdvertisementType::ViaOnlineService);
	}

	SessionCompleteDelegate.BindUObject(this, &UModioUIDefaultSessionManagementProvider::OnCreateSessionComplete);
	CreateSessionHandle = SessionInterface->AddOnCreateSessionCompleteDelegate_Handle(SessionCompleteDelegate);

	bool bStarted = false;
	if (!IsRunningDedicatedServer())
	{
		const ULocalPlayer* LocalPlayer = World->GetFirstLocalPlayerFromController();
		if (LocalPlayer && LocalPlayer->GetPreferredUniqueNetId().IsValid())
		{
			bStarted = SessionInterface->CreateSession(*LocalPlayer->GetPreferredUniqueNetId(), SessionName,
													   CopiedSettings.OnlineSessionSettings);
		}
		else
		{
			UE_LOG(ModioUICore, Error, TEXT("CreateSession: No valid local player found."));
		}
	}
	else
	{
		bStarted = SessionInterface->CreateSession(0, SessionName, CopiedSettings.OnlineSessionSettings);
	}

	if (!bStarted)
	{
		SessionInterface->ClearOnCreateSessionCompleteDelegate_Handle(CreateSessionHandle);
		CreateSessionHandle.Reset();
		OnCreateSessionComplete.ExecuteIfBound(SessionName, false);
	}
}

void UModioUIDefaultSessionManagementProvider::OnCreateSessionComplete(FName SessionName, bool bSuccess)
{
	UWorld* World = GetWorld();
	const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(World);

	if (SessionInterface)
	{
		SessionInterface->ClearOnCreateSessionCompleteDelegate_Handle(CreateSessionHandle);

		if (bSuccess && World && !IsRunningDedicatedServer())
		{
			// Register the creating player so session searches report 1/Max instead of 0/Max
			const ULocalPlayer* LocalPlayer = World->GetFirstLocalPlayerFromController();
			if (LocalPlayer && LocalPlayer->GetPreferredUniqueNetId().IsValid())
			{
				SessionInterface->RegisterPlayer(SessionName, *LocalPlayer->GetPreferredUniqueNetId().GetUniqueNetId(),
												 false);
			}

			if (LobbyMapName != NAME_None)
			{
				OpenLevel(LobbyMapName);
			}
		}
	}

	CreateSessionHandle.Reset();
	CreateSessionCompleteEvent.ExecuteIfBound(SessionName, bSuccess);
}

void UModioUIDefaultSessionManagementProvider::FindSessions_Implementation(
	const FOnFindSessionsCompleteModioDelegate& OnFindSessionsComplete)
{
	UWorld* World = GetWorld();
	const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(World);
	if (!World || !SessionInterface)
	{
		OnFindSessionsComplete.ExecuteIfBound(TArray<FBlueprintSessionResult>(), false);
		return;
	}

	const ULocalPlayer* LocalPlayer = World->GetFirstLocalPlayerFromController();
	if (!LocalPlayer || !LocalPlayer->GetPreferredUniqueNetId().IsValid())
	{
		UE_LOG(ModioUICore, Error, TEXT("FindSessions: No valid local player found."));
		OnFindSessionsComplete.ExecuteIfBound(TArray<FBlueprintSessionResult>(), false);
		return;
	}

	FindSessionsCompleteEvent = OnFindSessionsComplete;

	LastSessionSearch = MakeShared<FOnlineSessionSearch>();
	LastSessionSearch->MaxSearchResults = MaxSearchResults;
	LastSessionSearch->bIsLanQuery = false;
	LastSessionSearch->TimeoutInSeconds = SearchTimeoutInSeconds;
#if UE_VERSION_OLDER_THAN(5, 5, 0)
	LastSessionSearch->QuerySettings.Set(SEARCH_PRESENCE, true, EOnlineComparisonOp::Equals);
#else
	LastSessionSearch->QuerySettings.Set(SEARCH_LOBBIES, true, EOnlineComparisonOp::Equals);
#endif

	FindSessionsCompleteDelegate.BindUObject(this, &UModioUIDefaultSessionManagementProvider::OnFindSessionsComplete);
	FindSessionHandle = SessionInterface->AddOnFindSessionsCompleteDelegate_Handle(FindSessionsCompleteDelegate);

	if (!SessionInterface->FindSessions(*LocalPlayer->GetPreferredUniqueNetId(), LastSessionSearch.ToSharedRef()))
	{
		SessionInterface->ClearOnFindSessionsCompleteDelegate_Handle(FindSessionHandle);
		FindSessionHandle.Reset();
		OnFindSessionsComplete.ExecuteIfBound(TArray<FBlueprintSessionResult>(), false);
	}
}

void UModioUIDefaultSessionManagementProvider::OnFindSessionsComplete(bool bSuccess)
{
	TArray<FBlueprintSessionResult> SessionResults;

	if (LastSessionSearch.IsValid())
	{
		for (const FOnlineSessionSearchResult& Result : LastSessionSearch->SearchResults)
		{
			FBlueprintSessionResult BPResult;
			BPResult.OnlineResult = Result;
			SessionResults.Add(MoveTemp(BPResult));
		}
	}

	const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());
	if (SessionInterface)
	{
		SessionInterface->ClearOnFindSessionsCompleteDelegate_Handle(FindSessionHandle);
	}

	FindSessionHandle.Reset();
	FindSessionsCompleteEvent.ExecuteIfBound(SessionResults, bSuccess);
}

void UModioUIDefaultSessionManagementProvider::JoinSession_Implementation(
	FName SessionName, const FBlueprintSessionResult& SessionResult,
	const FOnJoinSessionCompleteModioDelegate& OnJoinSessionComplete)
{
	if (SessionName == NAME_None)
	{
		SessionName = NAME_GameSession;
	}

	UWorld* World = GetWorld();
	const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(World);
	if (!World || !SessionInterface)
	{
		OnJoinSessionComplete.ExecuteIfBound(SessionName, false);
		return;
	}

	const ULocalPlayer* LocalPlayer = World->GetFirstLocalPlayerFromController();
	if (!LocalPlayer || !LocalPlayer->GetPreferredUniqueNetId().IsValid())
	{
		UE_LOG(ModioUICore, Error, TEXT("JoinSession: No valid local player found."));
		OnJoinSessionComplete.ExecuteIfBound(SessionName, false);
		return;
	}

	JoinSessionCompleteEvent = OnJoinSessionComplete;

	SessionJoinDelegate.BindUObject(this, &UModioUIDefaultSessionManagementProvider::OnJoinSessionComplete);
	JoinSessionHandle = SessionInterface->AddOnJoinSessionCompleteDelegate_Handle(SessionJoinDelegate);

	if (!SessionInterface->JoinSession(*LocalPlayer->GetPreferredUniqueNetId(), SessionName,
									   SessionResult.OnlineResult))
	{
		UE_LOG(ModioUICore, Error, TEXT("Failed to join session: %s"),
			   *SessionResult.OnlineResult.GetSessionIdStr());
		SessionInterface->ClearOnJoinSessionCompleteDelegate_Handle(JoinSessionHandle);
		JoinSessionHandle.Reset();
		OnJoinSessionComplete.ExecuteIfBound(SessionName, false);
	}
}

void UModioUIDefaultSessionManagementProvider::OnJoinSessionComplete(FName SessionName,
																	 EOnJoinSessionCompleteResult::Type Result)
{
	const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());
	if (SessionInterface)
	{
		SessionInterface->ClearOnJoinSessionCompleteDelegate_Handle(JoinSessionHandle);
	}

	JoinSessionHandle.Reset();
	JoinSessionCompleteEvent.ExecuteIfBound(SessionName, Result == EOnJoinSessionCompleteResult::Success);
}

void UModioUIDefaultSessionManagementProvider::DestroySession_Implementation(
	FName SessionName, const FOnDestroySessionCompleteModioDelegate& OnDestroySessionComplete)
{
	if (SessionName == NAME_None)
	{
		SessionName = NAME_GameSession;
	}

	const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());
	if (!SessionInterface)
	{
		OnDestroySessionComplete.ExecuteIfBound(SessionName, false);
		return;
	}

	DestroySessionCompleteEvent = OnDestroySessionComplete;

	SessionDestroyDelegate.BindUObject(this, &UModioUIDefaultSessionManagementProvider::OnDestroySessionComplete);
	DestroySessionHandle = SessionInterface->AddOnDestroySessionCompleteDelegate_Handle(SessionDestroyDelegate);

	if (!SessionInterface->DestroySession(SessionName))
	{
		SessionInterface->ClearOnDestroySessionCompleteDelegate_Handle(DestroySessionHandle);
		DestroySessionHandle.Reset();
		OnDestroySessionComplete.ExecuteIfBound(SessionName, false);
	}
}

void UModioUIDefaultSessionManagementProvider::OnDestroySessionComplete(FName SessionName, bool bSuccess)
{
	const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());
	if (SessionInterface)
	{
		SessionInterface->ClearOnDestroySessionCompleteDelegate_Handle(DestroySessionHandle);
	}

	DestroySessionHandle.Reset();
	DestroySessionCompleteEvent.ExecuteIfBound(SessionName, bSuccess);
}

void UModioUIDefaultSessionManagementProvider::EndSession_Implementation(
	FName SessionName, const FOnEndSessionCompleteModioDelegate& OnEndSessionComplete)
{
	if (SessionName == NAME_None)
	{
		SessionName = NAME_GameSession;
	}

	const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());
	if (!SessionInterface)
	{
		OnEndSessionComplete.ExecuteIfBound(SessionName, false);
		return;
	}

	EndSessionCompleteEvent = OnEndSessionComplete;

	SessionEndDelegate.BindUObject(this, &UModioUIDefaultSessionManagementProvider::OnEndSessionComplete);
	EndSessionHandle = SessionInterface->AddOnEndSessionCompleteDelegate_Handle(SessionEndDelegate);

	if (!SessionInterface->EndSession(SessionName))
	{
		SessionInterface->ClearOnEndSessionCompleteDelegate_Handle(EndSessionHandle);
		EndSessionHandle.Reset();
		OnEndSessionComplete.ExecuteIfBound(SessionName, false);
	}
}

void UModioUIDefaultSessionManagementProvider::OnEndSessionComplete(FName SessionName, bool bSuccess)
{
	const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());
	if (SessionInterface)
	{
		SessionInterface->ClearOnEndSessionCompleteDelegate_Handle(EndSessionHandle);
	}

	EndSessionHandle.Reset();
	EndSessionCompleteEvent.ExecuteIfBound(SessionName, bSuccess);
}

void UModioUIDefaultSessionManagementProvider::StartSession_Implementation(
	FName SessionName, const FOnStartSessionCompleteModioDelegate& OnStartSessionComplete)
{
	if (SessionName == NAME_None)
	{
		SessionName = NAME_GameSession;
	}

	const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());
	if (!SessionInterface)
	{
		OnStartSessionComplete.ExecuteIfBound(SessionName, false);
		return;
	}

	StartSessionCompleteEvent = OnStartSessionComplete;

	StartSessionDelegate.BindUObject(this, &UModioUIDefaultSessionManagementProvider::OnStartSessionComplete);
	StartSessionHandle = SessionInterface->AddOnStartSessionCompleteDelegate_Handle(StartSessionDelegate);

	if (!SessionInterface->StartSession(SessionName))
	{
		SessionInterface->ClearOnStartSessionCompleteDelegate_Handle(StartSessionHandle);
		StartSessionHandle.Reset();
		OnStartSessionComplete.ExecuteIfBound(SessionName, false);
	}
}

void UModioUIDefaultSessionManagementProvider::OnStartSessionComplete(FName SessionName, bool bSuccess)
{
	const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(GetWorld());
	if (SessionInterface)
	{
		SessionInterface->ClearOnStartSessionCompleteDelegate_Handle(StartSessionHandle);
	}

	StartSessionHandle.Reset();
	StartSessionCompleteEvent.ExecuteIfBound(SessionName, bSuccess);
}

bool UModioUIDefaultSessionManagementProvider::TryTravelToCurrentSession_Implementation(
	const FBlueprintSessionResult& SessionResult)
{
	UWorld* World = GetWorld();
	const IOnlineSessionPtr SessionInterface = Online::GetSessionInterface(World);
	if (!World || !SessionInterface || !GEngine)
	{
		return false;
	}

	FString ConnectString;
	if (!SessionInterface->GetResolvedConnectString(SessionResult.OnlineResult, NAME_GamePort, ConnectString))
	{
		return false;
	}

	FURL NewURL(nullptr, *ConnectString, ETravelType::TRAVEL_Absolute);
	FString BrowseError;
	if (GEngine->Browse(GEngine->GetWorldContextFromWorldChecked(World), NewURL, BrowseError) ==
		EBrowseReturnVal::Failure)
	{
		UE_LOG(ModioUICore, Error, TEXT("Failed to start browse: %s"), *BrowseError);
		return false;
	}

	return true;
}

void UModioUIDefaultSessionManagementProvider::OpenLevel(FName InMap)
{
	UWorld* World = GWorld;
	if (!World)
	{
		UE_LOG(ModioUICore, Error, TEXT("OpenLevel: No valid world."));
		return;
	}

	FString URL = InMap.ToString();
	if (World->GetNetMode() == ENetMode::NM_Standalone)
	{
		URL = FString::Printf(TEXT("%s?listen?NoSeamlessTravel"), *InMap.ToString());
	}

	World->ServerTravel(URL, true);
}