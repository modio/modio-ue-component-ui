/*
 *  Copyright (C) 2024 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io UE Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue/blob/main/LICENSE>)
 *
 */

#pragma once

#include "Types/ModioModInfo.h"
#include "UObject/Interface.h"
#include "FindSessionsCallbackProxy.h"

#include "IModioSessionInfoUIDetails.generated.h"

/**
 * @brief Data binding interface indicating that the implementing object can be queried for an associated Session information
 */
UINTERFACE(BlueprintType, Category = "mod.io|UI|Data Binding|Session Info", Meta = (DocGroup = "Data Binding Interfaces"))
class MODIOUICORE_API UModioSessionInfoUIDetails : public UInterface
{
	GENERATED_BODY()
};

class MODIOUICORE_API IModioSessionInfoUIDetails : public IInterface
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Data Binding|Session Info")
	FText GetSessionInfoValue(const FName& SessionInfoKey);

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Data Binding|Session Info")
	FBlueprintSessionResult GetSessionResult();

protected:

	virtual FText GetSessionInfoValue_Implementation(const FName& SessionInfoKey)
	{
		return FText::GetEmpty();
	}

	virtual FBlueprintSessionResult GetSessionResult_Implementation()
	{
		return FBlueprintSessionResult();
	}
};
