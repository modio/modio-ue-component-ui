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

#include "FindSessionsCallbackProxy.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "ModioSubsystem.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Types/ModioCommonTypes.h"
#include "UObject/Interface.h"

#include "IModioUISessionManagementProvider.generated.h"

USTRUCT(BlueprintType)
struct FBlueprintOnlineSessionSettings
{
	GENERATED_BODY()

public:
	FOnlineSessionSettings OnlineSessionSettings;
};

USTRUCT(BlueprintType)
struct FSessionModInfo
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "mod.io|UI|Session Mod Info")
	FString ModName;

	UPROPERTY(BlueprintReadOnly, Category = "mod.io|UI|Session Mod Info")
	FModioModID ModId;
};

DECLARE_DYNAMIC_DELEGATE_TwoParams(FOnFindSessionsCompleteModioDelegate, const TArray<FBlueprintSessionResult>&,
								   SessionResults, bool, bSuccessful);
DECLARE_DYNAMIC_DELEGATE_TwoParams(FOnCreateSessionCompleteModioDelegate, const FName&, SessionName, bool, bSuccessful);
DECLARE_DYNAMIC_DELEGATE_TwoParams(FOnStartSessionCompleteModioDelegate, const FName&, SessionName, bool, bSuccessful);
DECLARE_DYNAMIC_DELEGATE_TwoParams(FOnEndSessionCompleteModioDelegate, const FName&, SessionName, bool, bSuccessful);
DECLARE_DYNAMIC_DELEGATE_TwoParams(FOnDestroySessionCompleteModioDelegate, const FName&, SessionName, bool,
								   bSuccessful);
DECLARE_DYNAMIC_DELEGATE_TwoParams(FOnJoinSessionCompleteModioDelegate, const FName&, SessionName, bool, bSuccessful);

/**
 * @brief Interface for objects that provides functions to interact with sessions
 */
UINTERFACE(BlueprintType, Category = "mod.io|UI|Session Management",
		   Meta = (DocGroup = "UI",
				   Comment = "@brief Interface for objects that provides functions to interact with sessions"))
class MODIOUICORE_API UModioUISessionManagementProvider : public UInterface
{
	GENERATED_BODY()
};

class MODIOUICORE_API IModioUISessionManagementProvider : public IInterface
{
	GENERATED_BODY()

public:
	/*
	 * @docpublic
	 * @brief Finds all available sessions.
	 * @param OnFindSessionsComplete Blueprint bindable delegate to run when FindSessions finishes
	 * executing
	 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Management")
	void FindSessions(const FOnFindSessionsCompleteModioDelegate& OnFindSessionsComplete);

	/**
	 * @docpublic
	 * @brief Create a session, and set the mods required for that session.
	 * @param SessionName What to name the session 
	 * @param SessionSettings Settings for the session
	 * @param OnCreateSessionComplete Blueprint bindable delegate to call when the session creation has finished
	 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Management")
	void CreateSession(FName SessionName, const FBlueprintOnlineSessionSettings& SessionSettings,
					   const FOnCreateSessionCompleteModioDelegate& OnCreateSessionComplete);

	/*
	 * @docpublic
	 * @brief Start the session
	 * @param SessionName What to name the session
	 * @param OnStartSessionCompleteEvent Blueprint bindable delegate to invoke when StartSession completes
	 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Management")
	void StartSession(FName SessionName, const FOnStartSessionCompleteModioDelegate& OnStartSessionComplete);

	/*
	 * @docpublic
	 * @brief End the named session
	 * @param SessionName Name of the session
	 * @param OnEndSessionComplete Blueprint bindable delegate to be called when EndSession completes
	 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Management")
	void EndSession(FName SessionName, const FOnEndSessionCompleteModioDelegate& OnEndSessionComplete);

	/*
	 * @docpublic
	 * @brief Destroy the named session
	 * @param SessionName The name of the session
	 * @param OnDestroySessionComplete Blueprint bindable delegate to invoke on destroy completion
	 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Management")
	void DestroySession(FName SessionName,
						const FOnDestroySessionCompleteModioDelegate& OnDestroySessionComplete);

	/*
	 * @docpublic
	 * @brief Attempt to join SessionResult session.
	 * @param SessionName What to name the session
	 * @param SessionResult The session to try and join
	 * @param OnJoinSessionComplete Blueprint bindable delegate to call when JoinSession finished
	 * executing
	 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Management")
	void JoinSession(FName SessionName, const FBlueprintSessionResult& SessionResult,
					 const FOnJoinSessionCompleteModioDelegate& OnJoinSessionComplete);

	/*
	 * @brief Pulls the session mod data from the SessionSettings
	 * @param SessionResult The session result to parse the mod info from
	 * @return An array of mod IDs and names
	 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Management")
	TArray<FSessionModInfo> GetModsFromSessionResult(const FBlueprintSessionResult& SessionResult);

	/*
	 * @brief Append the mod id's from the servers User Installations to the sessions settings.
	 * These can then be read on the client when searching for a session.
	 * @param SessionSettings The session settings to add the mod info into
	 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Management")
	void AddModsToSessionSettings(FBlueprintOnlineSessionSettings& SessionSettings);
	
	/*
	 * @docpublic
	 * @brief Try and move the client to the server and its current map
	 * @param SessionResult The server result to move the client to
	 * @returns True if successfully travelled
	 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Management")
	bool TryTravelToCurrentSession(const FBlueprintSessionResult& SessionResult);

protected:
	virtual void FindSessions_Implementation(const FOnFindSessionsCompleteModioDelegate& OnFindSessionsComplete)
	{
		OnFindSessionsComplete.ExecuteIfBound(TArray<FBlueprintSessionResult>(), false);
	}

	virtual void CreateSession_Implementation(FName SessionName,
											  const FBlueprintOnlineSessionSettings& SessionSettings,
											  const FOnCreateSessionCompleteModioDelegate& OnCreateSessionComplete)
	{
		OnCreateSessionComplete.ExecuteIfBound(SessionName, false);
	}

	virtual void StartSession_Implementation(FName SessionName,
											 const FOnStartSessionCompleteModioDelegate& OnStartSessionComplete)
	{
		OnStartSessionComplete.ExecuteIfBound(SessionName, false);
	}

	virtual void EndSession_Implementation(FName SessionName,
										   const FOnEndSessionCompleteModioDelegate& OnEndSessionComplete)
	{
		OnEndSessionComplete.ExecuteIfBound(SessionName, false);
	}

	virtual void DestroySession_Implementation(FName SessionName,
											   const FOnDestroySessionCompleteModioDelegate& OnDestroySessionComplete)
	{
		OnDestroySessionComplete.ExecuteIfBound(SessionName, false);
	}

	virtual void JoinSession_Implementation(FName SessionName, const FBlueprintSessionResult& SessionResult,
											const FOnJoinSessionCompleteModioDelegate& OnJoinSessionComplete)
	{
		OnJoinSessionComplete.ExecuteIfBound(SessionName, false);
	}

	virtual bool TryTravelToCurrentSession_Implementation(const FBlueprintSessionResult& SessionResult)
	{
		return false;
	}

	virtual TArray<FSessionModInfo> GetModsFromSessionResult_Implementation(
		const FBlueprintSessionResult& SessionResult);
	virtual void AddModsToSessionSettings_Implementation(FBlueprintOnlineSessionSettings& SessionSettings);
};
