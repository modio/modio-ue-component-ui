/*
 *  Copyright (C) 2024 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io UE Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue/blob/main/LICENSE>)
 *
 */

#include "UI/Interfaces/IModioUIGuideListViewInterface.h"

#include "Algo/Transform.h"
#include "Core/ModioGuideInfoUI.h"
#include "Engine/Engine.h"
#include "ModioSubsystem.h"
#include "Types/ModioGuideInfo.h"
#include "Types/ModioGuideInfoList.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(IModioUIGuideListViewInterface)

void IModioUIGuideListViewInterface::SetGuidesFromGuideInfoList_Implementation(const FModioGuideInfoList& InList,
																			   bool bAddToExisting)
{
	TArray<UObject*> WrappedModList;
	Algo::Transform(InList.GetRawList(), WrappedModList, [](const FModioGuideInfo& In) {
		UModioGuideInfoUI* WrappedMod = NewObject<UModioGuideInfoUI>();
		WrappedMod->Underlying = In;
		return WrappedMod;
	});
	NativeSetListItems(WrappedModList, bAddToExisting);
}
