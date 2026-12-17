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
#include "Types/ModioFilterParams.h"
#include "Types/ModioPlacement.h"
#include "UI/Interfaces/IModioPlacementsUIDetails.h"
#include "UObject/NoExportTypes.h"

#include "ModioPlacementsUI.generated.h"

/**
 * @brief UObject wrapper exposing a dynamic placement as a data source for UGC.
 */
UCLASS(BlueprintType, Category = "mod.io|UI|ModioPlacementsUI")
class MODIOUICORE_API UModioPlacementsUI : public UObject, public IModioPlacementsUIDetails
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "mod.io|UI|ModioPlacementsUI")
	FModioPlacement Underlying;

protected:
	//~ Begin IModioPlacementsUIDetails Interface
	virtual FModioFilterParams GetPlacementFilter_Implementation() override
	{
		return Underlying.Filters;
	}

	virtual FString GetPlacementName_Implementation() override
	{
		return Underlying.Name;
	}

	virtual EModioPlacementType GetPlacementType_Implementation() override
	{
		return Underlying.Type;
	}

	virtual int64 GetDisplayPosition_Implementation() override
	{
		return Underlying.DisplayPosition;
	}

	virtual int64 GetID_Implementation() override
	{
		return Underlying.ID;
	}

	virtual int64 GetTotal_Implementation() override
	{
		return Underlying.Total;
	}

	virtual EModioPlacementSize GetSize_Implementation() override
	{
		return Underlying.Size;
	}

	virtual bool GetEnabled_Implementation() override
	{
		return Underlying.bEnabled;
	}

	//~ End IModioPlacementsUIDetails Interface
};