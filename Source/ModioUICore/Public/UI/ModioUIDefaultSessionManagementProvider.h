/*
 *  Copyright (C) 2026 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io UE Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue/blob/main/LICENSE>)
 *
 */

#pragma once

#include "CoreMinimal.h"
#include "FindSessionsCallbackProxy.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "OnlineSessionSettings.h"
#include "UI/Interfaces/IModioUISessionManagementProvider.h"
#include "UObject/Object.h"

#include "ModioUIDefaultSessionManagementProvider.generated.h"

/**
 * @brief Default implementation of IModioUISessionManagementProvider that uses the OnlineSubsystem session interface
 */
UCLASS(Blueprintable, BlueprintType)
class MODIOUICORE_API UModioUIDefaultSessionManagementProvider : public UObject,
																 public IModioUISessionManagementProvider
{
	GENERATED_BODY()

public:
	virtual UWorld* GetWorld() const override;

	/**
	 * @brief Map to travel to after successfully creating a session
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "mod.io|UI|Session Management")
	FName LobbyMapName;

	/**
	 * @brief Number of public connections to use when the session settings don't specify one
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "mod.io|UI|Session Management")
	int32 DefaultNumPublicConnections = 8;

	/**
	 * @brief Maximum number of results returned by FindSessions
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "mod.io|UI|Session Management")
	int32 MaxSearchResults = 10;

	/**
	 * @brief Timeout in seconds for FindSessions
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "mod.io|UI|Session Management")
	float SearchTimeoutInSeconds = 5.0f;

	/**
	 * @brief Opens the chosen level, listening for connections if currently standalone
	 * @param InMap Map to open
	 */
	UFUNCTION(BlueprintCallable, Category = "mod.io|UI|Session Management")
	static void OpenLevel(FName InMap);

protected:
	virtual void FindSessions_Implementation(const FOnFindSessionsCompleteModioDelegate& OnFindSessionsComplete) override;

	virtual void CreateSession_Implementation(FName SessionName,
											  const FBlueprintOnlineSessionSettings& SessionSettings,
											  const FOnCreateSessionCompleteModioDelegate& OnCreateSessionComplete) override;

	virtual void StartSession_Implementation(FName SessionName,
											 const FOnStartSessionCompleteModioDelegate& OnStartSessionComplete) override;

	virtual void EndSession_Implementation(FName SessionName,
										   const FOnEndSessionCompleteModioDelegate& OnEndSessionComplete) override;

	virtual void DestroySession_Implementation(FName SessionName,
											   const FOnDestroySessionCompleteModioDelegate& OnDestroySessionComplete) override;

	virtual void JoinSession_Implementation(FName SessionName, const FBlueprintSessionResult& SessionResult,
											const FOnJoinSessionCompleteModioDelegate& OnJoinSessionComplete) override;

	virtual bool TryTravelToCurrentSession_Implementation(const FBlueprintSessionResult& SessionResult) override;

	void OnCreateSessionComplete(FName SessionName, bool bSuccess);
	void OnFindSessionsComplete(bool bSuccess);
	void OnJoinSessionComplete(FName SessionName, EOnJoinSessionCompleteResult::Type Result);
	void OnDestroySessionComplete(FName SessionName, bool bSuccess);
	void OnEndSessionComplete(FName SessionName, bool bSuccess);
	void OnStartSessionComplete(FName SessionName, bool bSuccess);

private:
	TSharedPtr<FOnlineSessionSearch> LastSessionSearch;

	FDelegateHandle FindSessionHandle;
	FOnFindSessionsCompleteDelegate FindSessionsCompleteDelegate;
	FOnFindSessionsCompleteModioDelegate FindSessionsCompleteEvent;

	FDelegateHandle CreateSessionHandle;
	FOnCreateSessionCompleteDelegate SessionCompleteDelegate;
	FOnCreateSessionCompleteModioDelegate CreateSessionCompleteEvent;

	FDelegateHandle JoinSessionHandle;
	FOnJoinSessionCompleteDelegate SessionJoinDelegate;
	FOnJoinSessionCompleteModioDelegate JoinSessionCompleteEvent;

	FDelegateHandle DestroySessionHandle;
	FOnDestroySessionCompleteDelegate SessionDestroyDelegate;
	FOnDestroySessionCompleteModioDelegate DestroySessionCompleteEvent;

	FDelegateHandle EndSessionHandle;
	FOnEndSessionCompleteDelegate SessionEndDelegate;
	FOnEndSessionCompleteModioDelegate EndSessionCompleteEvent;

	FDelegateHandle StartSessionHandle;
	FOnStartSessionCompleteDelegate StartSessionDelegate;
	FOnStartSessionCompleteModioDelegate StartSessionCompleteEvent;
};
