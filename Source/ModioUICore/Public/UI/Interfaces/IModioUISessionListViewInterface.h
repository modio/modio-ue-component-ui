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
#include "UI/Interfaces/IModioUIClickableWidget.h"

#include "IModioUISessionListViewInterface.generated.h"

/**
 * @brief Interface for any widget that can visualise a list of Sessions
 */
UINTERFACE(BlueprintType, Category = "mod.io|UI|Session List View", Meta = (DocGroup = "UI", Comment = "@brief Interface for any widget that can visualise a list of Sessions"))
class UModioUISessionListViewInterface : public UInterface
{
	GENERATED_BODY()
};

class MODIOUICORE_API IModioUISessionListViewInterface
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session List View") 
	bool GetSelectedSession(UPARAM(ref) FBlueprintSessionResult& SessionResult);

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session List View") 
	void SetSessionList(const TArray<FBlueprintSessionResult>& SessionResults);

	/**
	 * @brief Registers a delegate to receive callbacks when a session entry is clicked
	 * @param Handler Delegate to invoke on a click event
	 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Events|Session List View")
	void AddClickedHandler(const FModioClickableOnClicked& Handler);

	/**
	 * @brief Unregisters a delegate so it will no longer receive callbacks when the session entry is clicked
	 * @param Handler Delegate to unsubscribe
	 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Events|Session List View")
	void RemoveClickedHandler(const FModioClickableOnClicked& Handler);

protected:

	virtual void SetSessionList_Implementation(const TArray<FBlueprintSessionResult>& SessionResults);
	virtual bool GetSelectedSession_Implementation(FBlueprintSessionResult& SessionResult);

	virtual void NativeSetListItems(const TArray<UObject*>& InListItems, bool bAddToExisting) {}

};
