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
#include "Types/ModioTokenPack.h"
#include "UI/Interfaces/ModioTokenPackUIDetails.h"
#include "UObject/NoExportTypes.h"

#include "ModioTokenPackUI.generated.h"

/**
 * @brief Wrapper around FModioTokenPack when consumer needs UObject-representable data (e.g. for UMG as a list item or
 * data source)
 */
UCLASS(BlueprintType, Category = "mod.io|UI|ModioTokenPackUI")
class MODIOUICORE_API UModioTokenPackUI : public UObject, public IModioTokenPackUIDetails
{
	GENERATED_BODY()

protected:
	//~ Begin IModioTokenPackUIDetails Interface
	virtual FModioTokenPack GetFullTokenPack_Implementation() override
	{ return Underlying; }

	virtual FText GetTitle_Implementation() const override
	{ return Underlying.GetTitle(); }

	virtual FText GetDescription_Implementation() const override
	{ return Underlying.GetDescription(); }

	virtual FText GetLongDescription_Implementation() const override
	{ return Underlying.GetLongDescription(); }

	virtual FText GetRegularPrice_Implementation() const override
	{ return Underlying.GetRegularPrice(); }

	virtual FText GetTokenPackDisplayPrice_Implementation() const override
	{ return Underlying.GetDisplayPrice(); }

	virtual int64 GetNumericPrice_Implementation() const override
	{ return Underlying.GetNumericPrice(); }

	virtual FString GetCurrencyCode_Implementation() const override
	{ return Underlying.GetCurrencyCode(); }

	virtual FDateTime GetReleaseDate_Implementation() const override
	{ return Underlying.GetReleaseDate(); }

	virtual FDateTime GetExpirationDate_Implementation() const override
	{ return Underlying.GetExpirationDate(); }

	virtual bool IsPurchasable_Implementation() const override
	{ return Underlying.IsPurchasable(); }

	virtual TMap<FString, FString> GetFields_Implementation() const override
	{ return Underlying.GetFields(); }

	virtual FModioTokenPackID GetModioId_Implementation() const override
	{ return Underlying.GetModioId(); }
	//~ End IModioTokenPackUIDetails Interface

public:
	/**
	 * @brief Underlying mod info
	 */
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "mod.io|UI|ModioTokenPackUI")
	FModioTokenPack Underlying;
};
