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
#include "UI/Interfaces/IModioSessionInfoUIDetails.h"
#include "FindSessionsCallbackProxy.h"
#include "UObject/NoExportTypes.h"

#include "ModioSessionInfoUI.generated.h"

/**
 * @brief Provides values for the IModioSessionInfoUIDetails interface
 */
UCLASS(BlueprintType, Category = "mod.io|UI|ModioSessionInfoUI")
class MODIOUICORE_API UModioSessionInfoUI : public UObject, public IModioSessionInfoUIDetails
{
	GENERATED_BODY()

public:
	virtual void SetSessionResult(const FBlueprintSessionResult& InSessionResult)
	{
		Underlying = InSessionResult;
	}

protected:
	//~ Begin IModioSessionInfoUIDetails Interface
	virtual FText GetSessionInfoValue_Implementation(const FName& SessionInfoKey) override
	{
		if (FOnlineSessionSetting* FoundSetting = Underlying.OnlineResult.Session.SessionSettings.Settings.Find(SessionInfoKey))
		{
			return FText::FromString(FoundSetting->Data.ToString());
		}
		
		return FText::GetEmpty();
	}

	virtual FBlueprintSessionResult GetSessionResult_Implementation() override
	{
		return Underlying;
	}
	//~ End IModioSessionInfoUIDetails Interface

	UPROPERTY(BlueprintReadOnly, Category = "mod.io|UI|ModioSessionInfoUI")
	FBlueprintSessionResult Underlying;
};
