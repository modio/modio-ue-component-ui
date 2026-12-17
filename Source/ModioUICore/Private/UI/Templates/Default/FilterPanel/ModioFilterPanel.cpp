/*
 *  Copyright (C) 2024 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io UE Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue/blob/main/LICENSE>)
 *
 */

#include "UI/Templates/Default/FilterPanel/ModioFilterPanel.h"
#include "Engine.h"

#include "ModioSubsystem.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(ModioFilterPanel)

void UModioFilterPanel::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (UModioSubsystem* Subsystem = GEngine->GetEngineSubsystem<UModioSubsystem>())
	{
		if (bUseCollectionTags)
		{
			FOnGetCollectionTagOptionsDelegateFast GetCollectionTagOptionsCallback;
			GetCollectionTagOptionsCallback.BindUObject(this, &UModioFilterPanel::SetModTagOptions);
			Subsystem->GetCollectionTagOptionsAsync(GetCollectionTagOptionsCallback);
		}
		else
		{
			FOnGetModTagOptionsDelegateFast GetModTagOptionsCallback;
			GetModTagOptionsCallback.BindUObject(this, &UModioFilterPanel::SetModTagOptions);
			Subsystem->GetModTagOptionsAsync(GetModTagOptionsCallback);
		}
	}
}

void UModioFilterPanel::SetModTagOptions(FModioErrorCode ErrorCode, TOptional<FModioModTagOptions> ModTagOptions)
{
	if (ErrorCode || !ModTagOptions.IsSet())
	{
		UE_LOG(LogTemp, Error, TEXT("Bad response requesting %s tag options: %s"),
			   bUseCollectionTags ? TEXT("collection") : TEXT("mod"), *ErrorCode.GetErrorMessage());
		return;
	}
	if (GetTagSelectorWidget())
	{
		IModioUIModTagSelector::Execute_SetAvailableTagsFromModTagOptions(GetTagSelectorWidget().GetObject(),
																		  *ModTagOptions);
	}
}

void UModioFilterPanel::AddTagSelectionChangedHandler_Implementation(const FModioOnTagSelectionChanged& Handler) 
{
	if (ModioUI::GetInterfaceWidgetChecked(GetTagSelectorWidget()))
	{
		IModioUIModTagSelector::Execute_AddTagSelectionChangedHandler(GetTagSelectorWidget().GetObject(), Handler);
	}
}

TArray<FString> UModioFilterPanel::GetSelectedTags_Implementation()
{
	if (ModioUI::GetInterfaceWidgetChecked(GetTagSelectorWidget()))
	{
		return IModioUIModTagSelector::Execute_GetSelectedTags(GetTagSelectorWidget().GetObject());
	}
	return {};
}

void UModioFilterPanel::SetTagSelectedState_Implementation(const TArray<FString>& InTags, bool bSelectedState)
{
	if (ModioUI::GetInterfaceWidgetChecked(GetTagSelectorWidget()))
	{
		IModioUIModTagSelector::Execute_SetTagSelectedState(GetTagSelectorWidget().GetObject(), InTags, bSelectedState);
	}
}

void UModioFilterPanel::ClearSelectedTags_Implementation()
{
	if (ModioUI::GetInterfaceWidgetChecked(GetTagSelectorWidget()))
	{
		IModioUIModTagSelector::Execute_ClearSelectedTags(GetTagSelectorWidget().GetObject());
	}
}
