/*
 *  Copyright (C) 2024 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io UE Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue/blob/main/LICENSE>)
 *
 */

#include "UI/Components/TagDisplay/ModioModTagDisplay.h"

#include "Core/ModioTagOptionsUI.h"
#include "Engine/Engine.h"
#include "ModioUISubsystem.h"
#include "UI/Interfaces/IModioModInfoUIDetails.h"
#include "UI/Interfaces/IModioModCollectionInfoUIDetails.h"
#include "UI/Interfaces/IModioUIObjectListWidget.h"
#include "UI/ModioUICommonFunctionLibrary.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(ModioModTagDisplay)

namespace
{
	// The mod.io API leaves hidden tag categories out of the tag options for users who aren't admins, but still
	// includes their tags on mods, so only keep tags from categories the user can see
	void RemoveHiddenTags(TArray<FModioModTag>& Tags)
	{
		UModioUISubsystem* UISubsystem = GEngine ? GEngine->GetEngineSubsystem<UModioUISubsystem>() : nullptr;
		const TOptional<FModioModTagOptions> TagOptions = UISubsystem ? UISubsystem->GetTagOptionsList() : NullOpt;
		if (!TagOptions.IsSet())
		{
			return;
		}

		TSet<FString> VisibleTags;
		for (const FModioTagInfo& TagCategory : TagOptions->GetRawList())
		{
			if (!TagCategory.bHidden)
			{
				VisibleTags.Append(TagCategory.TagGroupValues);
			}
		}
		Tags.RemoveAll([&VisibleTags](const FModioModTag& Tag) { return !VisibleTags.Contains(Tag.Tag); });
	}
} // namespace

TScriptInterface<IModioUIObjectListWidget> UModioModTagDisplay::GetTagContainerWidget_Implementation() const
{
	return nullptr;
}

void UModioModTagDisplay::NativeSetDataSource(UObject* InDataSource)
{
	Super::NativeSetDataSource(InDataSource);
	if (InDataSource && InDataSource->Implements<UModioModInfoUIDetails>())
	{
		FModioModInfo UnderlyingMod = IModioModInfoUIDetails::Execute_GetFullModInfo(InDataSource);
		RemoveHiddenTags(UnderlyingMod.Tags);
		TArray<UObject*> BoundTags;

		for (UModioModTagUI* BoundTag : UModioUICommonFunctionLibrary::CreateBindableModTagArray(UnderlyingMod.Tags))
		{
			BoundTags.Add(BoundTag);
		}

		if (GetTagContainerWidget().GetObject())
		{
			IModioUIObjectListWidget::Execute_SetObjects(GetTagContainerWidget().GetObject(), BoundTags);
		}
	}
	else if (InDataSource && InDataSource->Implements<UModioModCollectionInfoUIDetails>())
	{
		FModioModCollectionInfo UnderlyingModCollection = IModioModCollectionInfoUIDetails::Execute_GetFullModCollectionInfo(InDataSource);
		TArray<UObject*> BoundTags;

		for (UModioModTagUI* BoundTag :
			 UModioUICommonFunctionLibrary::CreateBindableModTagArrayFromStringArray(UnderlyingModCollection.Tags))
		{
			BoundTags.Add(BoundTag);
		}

		if (GetTagContainerWidget().GetObject())
		{
			IModioUIObjectListWidget::Execute_SetObjects(GetTagContainerWidget().GetObject(), BoundTags);
		}
	}
}

void UModioModTagDisplay::NativePreConstruct()
{
	Super::NativePreConstruct();
#if WITH_EDITORONLY_DATA
	if (EditorDataSource && IsDesignTime())
	{
		IModioUIDataSourceWidget::Execute_SetDataSource(this, EditorDataSource);
	}
#endif
}
