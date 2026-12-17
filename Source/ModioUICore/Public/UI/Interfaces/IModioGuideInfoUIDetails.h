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

#include "Types/ModioGuideInfo.h"
#include "UObject/Interface.h"

#include "IModioGuideInfoUIDetails.generated.h"

/**
 * @brief Data binding interface indicating that the implementing object can be queried for properties of a FModioGuideInfo
 */
UINTERFACE(BlueprintType, Category = "mod.io|UI|Data Binding|Guide Info", Meta = (DocGroup = "Data Binding Interfaces"))
class MODIOUICORE_API UModioGuideInfoUIDetails : public UInterface
{
	GENERATED_BODY()
};

class MODIOUICORE_API IModioGuideInfoUIDetails : public IInterface
{
	GENERATED_BODY()

protected:

	

public:


	/**
	 * Queries the implementing object for the Mod ID for the mod that the object represents
	 * @return Mod ID for the associated mod
	 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Data Binding|Guide Info")
	FModioGuideID GetGuideID();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Data Binding|Guide Info")
	FString GetGuideURL();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Data Binding|Guide Info")
	FDateTime GetDateAdded();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Data Binding|Guide Info")
	FDateTime GetDateUpdated();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Data Binding|Guide Info")
	FDateTime GetDateLive();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Data Binding|Guide Info")
	FModioLogo GetGuideLogo();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Data Binding|Guide Info")
	FString GetGuideName();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Data Binding|Guide Info")
	FString GetGuideSummary();
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Data Binding|Guide Info")
	FString GetGuideDescription();

};
