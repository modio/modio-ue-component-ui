/*
 *  Copyright (C) 2025 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io UE Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue/blob/main/LICENSE>)
 *
 */
#pragma once

#include "CoreMinimal.h"
#include "UI/Interfaces/IModioModCollectionInfoUIDetails.h"
#include "UI/Interfaces/IModioReportInfoUIDetails.h"
#include "UObject/Object.h"
#include "ModioModCollectionInfoUI.generated.h"

/**
 * @brief Wrapper around FModioModCollectionInfo when consumer needs UObject-representable data (e.g. for UMG as a list item or data source)
 */
UCLASS(BlueprintType, Category = "mod.io|UI|ModioModCollectionInfoUI")
class MODIOUICORE_API UModioModCollectionInfoUI : public UObject, public IModioModCollectionInfoUIDetails, public IModioReportInfoUIDetails
{
	GENERATED_BODY()

protected:
	//~ Begin IModioModInfoUIDetails Interface
	virtual FModioModCollectionInfo GetFullModCollectionInfo_Implementation() override
	{
		return Underlying;
	}

	virtual FModioModCollectionID GetModCollectionID_Implementation() override
	{
		return Underlying.Id;
	}

	virtual int64 GetAvailableModCount_Implementation() override
	{
		return AvailableModCount != INDEX_NONE ? AvailableModCount : Underlying.Stats.NumberOfMods;
	}
	//~ End IModioModInfoUIDetails Interface

	//~ Begin IModioReportInfoUIDetails Interface
	void GetResourceID_Implementation(FModioResourceID& ResourceID, bool& bSuccess) override
	{
		ResourceID = FModioResourceID(Underlying.Id);
		bSuccess = true;
	}

	void GetName_Implementation(FString& Name, bool& bSuccess) override
	{
		Name = Underlying.ProfileName;
		bSuccess = true;
	}

	void GetVersion_Implementation(FString& Version, bool& bSuccess) override
	{
		bSuccess = false;
	}
	//~ End IModioReportInfoUIDetails Interface

public:
	/**
	 * @brief Underlying mod info
	 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "mod.io|UI|ModioModInfoUI")
	FModioModCollectionInfo Underlying;

	/**
	 * @brief Number of mods in the collection available to this user, or INDEX_NONE until the collection's mods have
	 * been fetched
	 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "mod.io|UI|ModioModInfoUI")
	int64 AvailableModCount = INDEX_NONE;
};