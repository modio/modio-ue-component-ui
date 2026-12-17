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

#include "CoreMinimal.h"
#include "Types/ModioGuideInfo.h"
#include "Types/ModioGuideInfoList.h"
#include "UObject/Interface.h"
#include "UObject/StrongObjectPtr.h"

#include "IModioUIGuideListViewInterface.generated.h"

class UModioGuideInfoUI;

/**
 * @brief Interface for any widget that can visualise a list of Guides
 */
UINTERFACE(BlueprintType, Category = "mod.io|UI|Guide List View", Meta = (DocGroup = "UI", Comment = "@brief Interface for any widget that can visualise a list of guides"))
class UModioUIGuideListViewInterface : public UInterface
{
	GENERATED_BODY()
};

class MODIOUICORE_API IModioUIGuideListViewInterface
{
	GENERATED_BODY()

protected:
	/// The default native implementation uses UModioGuideInfoUI for data binding, both of which
	/// implement IModioGuideInfoUIDetails so you can use the same implementing object for handling both types of data
	/// sources

	/**
	 * @brief Default implementation which wraps each mod info in InList in a UModioGuideInfoUI for data binding
	 */
	virtual void SetGuidesFromGuideInfoList_Implementation(const FModioGuideInfoList& InList, bool bAddToExisting);

	
public:
	
	/**
	 * @brief Implement this in derived native classes to set the list items from the provided array of data sources
	 * @param InListItems The new array of UObjects to use as your ListItems in your implementing object
	 * @param bAddToExisting Should the new array be appended or replace the existing one
	 */
	virtual void NativeSetListItems(const TArray<UObject*>& InListItems, bool bAddToExisting) {}


	/**
	 * @brief Populates the list based on the Guides contained in the provided GuideInfoList
	 * @param InList The set of Guides to populate with
	 * @param bAddToExisting Should the new set be merged with the existing Guides or replace them?
	 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Guide List View")
	void SetGuidesFromGuideInfoList(const FModioGuideInfoList& InList, bool bAddToExisting);

};
