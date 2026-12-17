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

#include "Brushes/SlateNoResource.h"
#include "CoreMinimal.h"
#include "UI/Interfaces/IModioUICommandMenu.h"
#include "UI/Templates/Default/ModioModBrowser.h"
#include "UObject/NoExportTypes.h"

#include "ModioUISortModsCommand.generated.h"

/**
 * Command that selects one of the mod browser's sort options
 */
UCLASS()
class MODIOUICORE_API UModioUISortModsCommand : public UObject, public IModioUICommandObject
{
	GENERATED_BODY()
protected:
	UPROPERTY(Transient)
	TWeakObjectPtr<UModioModBrowser> ModBrowser;

	UPROPERTY(Transient)
	int32 SortOptionIndex = INDEX_NONE;

	UPROPERTY(Transient)
	FText DisplayName;

	virtual void SetDataSource_Implementation(UObject* InDataSource) override
	{
		ModBrowser = Cast<UModioModBrowser>(InDataSource);
	}

	virtual FText GetCommandDisplayString_Implementation() override
	{
		return DisplayName;
	}

	virtual FSlateBrush GetCommandBrush_Implementation() override
	{
		return FSlateNoResource {};
	}

	virtual void Execute_Implementation(UObject* Context) override
	{
		if (UModioModBrowser* Browser = ModBrowser.Get())
		{
			Browser->SelectSortOption(SortOptionIndex);
		}
	}

	virtual bool CanExecute_Implementation(UObject* Context) override
	{
		return ModBrowser.IsValid();
	}

public:
	void SetSortOption(int32 InSortOptionIndex, const FText& InDisplayName)
	{
		SortOptionIndex = InSortOptionIndex;
		DisplayName = InDisplayName;
	}
};
