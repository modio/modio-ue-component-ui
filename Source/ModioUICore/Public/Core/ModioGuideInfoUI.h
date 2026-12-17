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
#include "Types/ModioGuideInfo.h"
#include "UI/Interfaces/IModioGuideInfoUIDetails.h"
#include "UObject/NoExportTypes.h"

#include "ModioGuideInfoUI.generated.h"

/**
 * @brief Wrapper around FModioGuideInfo when consumer needs UObject-representable data (e.g. for UMG as a list item or data source)
 */
UCLASS(BlueprintType, Category = "mod.io|UI|ModioGuideInfoUI")
class MODIOUICORE_API UModioGuideInfoUI : public UObject, public IModioGuideInfoUIDetails
{
	GENERATED_BODY()
protected:



 FModioGuideID GetGuideID_Implementation() override
	{
		return Underlying.GuideID;
	}

	FString GetGuideURL_Implementation() override
	{
		return Underlying.URL;
	}

	FDateTime GetDateAdded_Implementation() override
	{
		return Underlying.DateAdded;
	}

	FDateTime GetDateUpdated_Implementation() override
	{
		return Underlying.DateUpdated;
	}

	FDateTime GetDateLive_Implementation() override
	{
		return Underlying.DateLive;
	}

	FModioLogo GetGuideLogo_Implementation() override
	{
		return Underlying.Logo;
	}

	FString GetGuideName_Implementation() override
	{
		return Underlying.Name;
	}

	FString GetGuideSummary_Implementation() override
	{
		return Underlying.Summary;
	}

	FString GetGuideDescription_Implementation() override
	{
		return Underlying.GuideDescription;
	}

public:
	/**
	 * @brief Underlying guide info
	 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "mod.io|UI|ModioGuideInfoUI")
	FModioGuideInfo Underlying;

};
