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
#include "UObject/Interface.h"
#include "IModioReportInfoUIDetails.generated.h"

UINTERFACE(MinimalAPI)
class UModioReportInfoUIDetails : public UInterface
{
	GENERATED_BODY()
};

/**
 * @brief Data binding interface indicating that the implementing object can be queried for data associated with creating a report
 */
class MODIOUICORE_API IModioReportInfoUIDetails
{
	GENERATED_BODY()

protected:

	virtual void GetResourceID_Implementation(FModioResourceID& ResourceID, bool& bSuccess)
	{
		bSuccess = false;
	}

	virtual void GetName_Implementation(FString& Name, bool& bSuccess)
	{
		bSuccess = false;
	}

	virtual void GetVersion_Implementation(FString& Version, bool& bSuccess)
	{
		bSuccess = false;
	}

public:

	/**
	 * @brief Queries the implementing object for the ResourceID to supply in the report
	 * @param ResourceID The ID associated with the report
	 * @param bSuccess true if a valid resource ID was returned
	 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Data Binding|Mod Collection Info")
	void GetResourceID(FModioResourceID& ResourceID, bool& bSuccess);

	/**
	 * @brief Queries the implementing object for the name of the resource to supply in the report
	 * @param Name The name associated with the report
	 * @param bSuccess true if a valid name was returned
	 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Data Binding|Mod Collection Info")
	void GetName(FString& Name, bool& bSuccess);

	/**
	 * @brief Queries the implementing object for the version to supply in the report
	 * @param ResourceID The version associated with the report
	 * @param bSuccess true if a valid version was returned
	 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Data Binding|Mod Collection Info")
	void GetVersion(FString& Version, bool& bSuccess);
};
