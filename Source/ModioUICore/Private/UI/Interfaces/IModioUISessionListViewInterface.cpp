/*
 *  Copyright (C) 2026 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io UE Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue/blob/main/LICENSE>)
 *
 */

#include "UI/Interfaces/IModioUISessionListViewInterface.h"
#include "UI/Interfaces/IModioUIObjectSelector.h"
#include "UI/Interfaces/IModioUIDataSourceWidget.h"
#include "UI/Interfaces/IModioSessionInfoUIDetails.h"
#include "Core/ModioSessionInfoUI.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(IModioUISessionListViewInterface)

void IModioUISessionListViewInterface::SetSessionList_Implementation(
	const TArray<FBlueprintSessionResult>& SessionResults)
{
	TArray<UObject*> WrappedModList;
	Algo::Transform(SessionResults, WrappedModList, [](const FBlueprintSessionResult& In) {
		UModioSessionInfoUI* WrappedMod = NewObject<UModioSessionInfoUI>();
		WrappedMod->SetSessionResult(In);
		return WrappedMod;
	});
	NativeSetListItems(WrappedModList, false);
}

bool IModioUISessionListViewInterface::GetSelectedSession_Implementation(FBlueprintSessionResult& SessionResult)
{
	UObject* ImplementingObject = Cast<UObject>(this);
	if (!ImplementingObject->GetClass()->ImplementsInterface(UModioUIObjectSelector::StaticClass()))
	{
		return false;
	}

	UObject* SelectedObject = IModioUIObjectSelector::Execute_GetSingleSelectedValue(ImplementingObject);
	if (!SelectedObject || !SelectedObject->GetClass()->ImplementsInterface(UModioUIDataSourceWidget::StaticClass()))
	{
		return false;
	}

	UObject* DataSource = IModioUIDataSourceWidget::Execute_GetDataSource(SelectedObject);
	if (!DataSource || !DataSource->GetClass()->ImplementsInterface(UModioSessionInfoUIDetails::StaticClass()))
	{
		return false;
	}

	SessionResult = IModioSessionInfoUIDetails::Execute_GetSessionResult(DataSource);
	return true;
}
