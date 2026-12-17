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

#include "Types/ModioFilterParams.h"
#include "Types/ModioPlacement.h"
#include "UObject/Interface.h"

#include "IModioPlacementsUIDetails.generated.h"

/**
 * @brief Data binding interface indicating that the implementing object represents a dynamic, data driven placement
 * that can be queried for its filter parameters and presentation metadata
 */
UINTERFACE(BlueprintType, Category = "mod.io|UI|Data Binding|Placements", Meta = (DocGroup = "Data Binding Interfaces"))
class MODIOUICORE_API UModioPlacementsUIDetails : public UInterface
{
	GENERATED_BODY()
};

class MODIOUICORE_API IModioPlacementsUIDetails : public IInterface
{
	GENERATED_BODY()

protected:
	virtual FModioFilterParams GetPlacementFilter_Implementation()
	{
		return FModioFilterParams();
	}

	virtual FString GetPlacementName_Implementation()
	{
		return FString();
	}

	virtual EModioPlacementType GetPlacementType_Implementation()
	{
		return EModioPlacementType::Filters;
	}

	virtual int64 GetDisplayPosition_Implementation()
	{
		return 0;
	}

	virtual int64 GetTotal_Implementation()
	{
		return 0;
	}

	virtual int64 GetID_Implementation()
	{
		return 0;
	}

	virtual EModioPlacementSize GetSize_Implementation()
	{
		return EModioPlacementSize::Small;
	}

	virtual bool GetEnabled_Implementation()
	{
		return false;
	}

public:
	/**
	 * @brief Queries the implementing object for the filter parameter that the placement represents
	 * @return FModioFilterParams associated with the placement
	 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Data Binding|Placements")
	FModioFilterParams GetPlacementFilter();

	/**
	 * @brief Queries the implementing object for the display name of the placement
	 * @param Name The name for the placement if there was one present
	 * @return true if the implementing object provides a name for the placement
	 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Data Binding|Placements")
	FString GetPlacementName();

	/**
	 * @brief Queries the placement for its type (e.g. "ModQuery")
	 * @return The placement type identifier
	 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Data Binding|Placements")
	EModioPlacementType GetPlacementType();

	/**
	 * @brief Queries the placement for its intended display position/ordering
	 * @return The display position
	 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Data Binding|Placements")
	int64 GetDisplayPosition();

	/**
	 * @brief Queries the placement for the total number of mods it should display
	 * @return The total number of results to show
	 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Data Binding|Placements")
	int64 GetTotal();

	/**
	 * @brief Queries the placement for the ID
	 * @return The ID of the result to show
	 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Data Binding|Placements")
	int64 GetID();

	/**
	 * @brief Queries the placement for its display size hint (e.g. "large")
	 * @return The display size identifier
	 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Data Binding|Placements")
	EModioPlacementSize GetSize();

	/**
	 * @brief Queries the placement for its enabled status
	 * @return The enabled status of the placement
	 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Data Binding|Placements")
	bool GetEnabled();
};