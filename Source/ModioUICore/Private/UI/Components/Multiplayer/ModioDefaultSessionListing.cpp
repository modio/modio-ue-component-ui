/*
 *  Copyright (C) 2026 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io UE Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue/blob/main/LICENSE>)
 *
 */

#include "UI/Components/Multiplayer/ModioDefaultSessionListing.h"
#include "UI/Interfaces/IModioSessionInfoUIDetails.h"
#include "UI/Interfaces/IModioUIHasTextWidget.h"

void UModioDefaultSessionListing::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (TScriptInterface<IModioUIClickableWidget> OverlayButton = GetOverlayButtonWidgetInterface())
	{
		FModioClickableOnClicked OnClickedDelegate;
		OnClickedDelegate.BindDynamic(this, &UModioDefaultSessionListing::OnOverlayButtonClicked);
		IModioUIClickableWidget::Execute_AddClickedHandler(OverlayButton.GetObject(), OnClickedDelegate);
	}
}

void UModioDefaultSessionListing::OnOverlayButtonClicked(UObject* ClickContext)
{
	NotifyClicked();
}

void UModioDefaultSessionListing::NativeSetDataSource(UObject* InDataSource)
{
	Super::NativeSetDataSource(InDataSource);

	OnSessionInfoUIDetailsUpdated(InDataSource);
}

void UModioDefaultSessionListing::OnSessionInfoUIDetailsUpdated_Implementation(
	const TScriptInterface<IModioSessionInfoUIDetails>& ModioSessionInfoUIDetailsInterface)
{
	if (!ModioSessionInfoUIDetailsInterface)
	{
		return;
	}

	FBlueprintSessionResult SessionResult =
		IModioSessionInfoUIDetails::Execute_GetSessionResult(ModioSessionInfoUIDetailsInterface.GetObject());

	TScriptInterface<IModioUIHasTextWidget> SessionNameTextWidgetInterface = GetSessionNameTextWidgetInterface();
	if (SessionNameTextWidgetInterface)
	{
		FText SessionName = IModioSessionInfoUIDetails::Execute_GetSessionInfoValue(
			ModioSessionInfoUIDetailsInterface.GetObject(), SessionNameKey);

		if (SessionName.IsEmpty())
		{
			SessionName = FText::FromString(TEXT("Unnamed Server"));
		}
		IModioUIHasTextWidget::Execute_SetWidgetText(SessionNameTextWidgetInterface.GetObject(), SessionName);
	}

	TScriptInterface<IModioUIHasTextWidget> SessionUGCCountTextWidgetInterface = GetSessionUGCCountTextWidgetInterface();
	if (SessionUGCCountTextWidgetInterface)
	{
		FText UGCCount = IModioSessionInfoUIDetails::Execute_GetSessionInfoValue(
			ModioSessionInfoUIDetailsInterface.GetObject(), SessionNumModsKey);

		if (UGCCount.IsEmpty())
		{
			UGCCount = FText::AsNumber(0);
		}

		IModioUIHasTextWidget::Execute_SetWidgetText(SessionUGCCountTextWidgetInterface.GetObject(), UGCCount);
	}

	TScriptInterface<IModioUIHasTextWidget> SessionMapNameTextWidgetInterface = GetSessionMapNameTextWidgetInterface();
	if (SessionMapNameTextWidgetInterface)
	{
		FText MapName = IModioSessionInfoUIDetails::Execute_GetSessionInfoValue(
			ModioSessionInfoUIDetailsInterface.GetObject(), SessionMapNameKey);

		if (MapName.IsEmpty())
		{
			MapName = FText::FromString(TEXT("Unknown Map"));
		}

		IModioUIHasTextWidget::Execute_SetWidgetText(SessionMapNameTextWidgetInterface.GetObject(), MapName);
	}

	TScriptInterface<IModioUIHasTextWidget> SessionPlayersCountTextWidgetInterface =
		GetSessionPlayersCountTextWidgetInterface();
	if (SessionPlayersCountTextWidgetInterface)
	{
		FText MaxPlayers = FText::AsNumber(SessionResult.OnlineResult.Session.SessionSettings.NumPublicConnections);
		FText CurrentPlayers = FText::AsNumber(SessionResult.OnlineResult.Session.SessionSettings.NumPublicConnections -
											   SessionResult.OnlineResult.Session.NumOpenPublicConnections);

		IModioUIHasTextWidget::Execute_SetWidgetText(
			SessionPlayersCountTextWidgetInterface.GetObject(),
			FText::Format(SessionPlayersCountFormatText, CurrentPlayers, MaxPlayers));
	}

	TScriptInterface<IModioUIHasTextWidget> SessionPingTextWidgetInterface = GetSessionPingTextWidgetInterface();
	if (SessionPingTextWidgetInterface)
	{
		IModioUIHasTextWidget::Execute_SetWidgetText(
			SessionPingTextWidgetInterface.GetObject(),
			FText::Format(SessionPingFormatText, FText::AsNumber(SessionResult.OnlineResult.PingInMs)));
	}
}

bool UModioDefaultSessionListing::GetSelectedStateEx()
{
#if WITH_EDITOR
	if (IsDesignTime())
	{
		return false;
	}
#endif
	if (!IUserObjectListEntry::GetListItem())
	{
		return false;
	}
	if (IUserListEntry::GetOwningListView() != nullptr)
	{
		return IUserListEntry::IsListItemSelected();
	}
	else
	{
		return bSelected;
	}
}

void UModioDefaultSessionListing::DisableClick_Implementation()
{
	bEmitClickEvents = false;
}

void UModioDefaultSessionListing::EnableClick_Implementation()
{
	bEmitClickEvents = true;
}

void UModioDefaultSessionListing::SimulateClick_Implementation(UObject* ClickContext)
{
	NotifyClicked();
}

void UModioDefaultSessionListing::RemoveClickedHandler_Implementation(const FModioClickableOnClicked& Handler)
{
	OnClicked.Remove(Handler);
}

void UModioDefaultSessionListing::AddClickedHandler_Implementation(const FModioClickableOnClicked& Handler)
{
	OnClicked.AddUnique(Handler);
}

void UModioDefaultSessionListing::GetSelectable_Implementation(bool& bIsSelectable)
{
	bIsSelectable = bSelectable;
}

void UModioDefaultSessionListing::SetSelectable_Implementation(bool bNewSelectableState)
{
	bSelectable = bNewSelectableState;
}

void UModioDefaultSessionListing::RemoveSelectedStateChangedHandler_Implementation(
	const FModioSelectableOnSelectionChanged& Handler)
{
	OnSelected.Remove(Handler);
}

void UModioDefaultSessionListing::AddSelectedStateChangedHandler_Implementation(
	const FModioSelectableOnSelectionChanged& Handler)
{
	OnSelected.AddUnique(Handler);
}

void UModioDefaultSessionListing::GetSelectedState_Implementation(bool& bCurrentSelectedState)
{
	if (bSelectable)
	{
		bCurrentSelectedState = GetSelectedStateEx();
	}
	else
	{
		bCurrentSelectedState = false;
	}
}

void UModioDefaultSessionListing::ToggleSelectedState_Implementation()
{
	if (bSelectable)
	{
		bool bCurrentSelectionState;
		IModioUISelectableWidget::Execute_GetSelectedState(this, bCurrentSelectionState);
		IModioUISelectableWidget::Execute_SetSelectedState(this, !bCurrentSelectionState);
	}
}

void UModioDefaultSessionListing::SetSelectedState_Implementation(bool bNewSelectedState)
{
	if (bSelectable)
	{
		bool bCurrentSelectedState = GetSelectedStateEx();
		if (bCurrentSelectedState != bNewSelectedState)
		{
			bSelected = bNewSelectedState;
			NativeOnItemSelectionChanged(bNewSelectedState);
		}
	}
}

void UModioDefaultSessionListing::GetToggleable_Implementation(bool& bIsToggleable)
{
	bIsToggleable = bToggleable;
}

void UModioDefaultSessionListing::SetToggleable_Implementation(bool bNewToggleableState)
{
	bToggleable = bNewToggleableState;
}

void UModioDefaultSessionListing::DisableHoverEvents_Implementation()
{
	bEmitHoverEvents = false;
}

void UModioDefaultSessionListing::EnableHoverEvents_Implementation()
{
	bEmitHoverEvents = true;
}

void UModioDefaultSessionListing::RemoveHoverStateChangedHandler_Implementation(
	const FModioHoverableOnHoverStateChanged& Handler)
{
	OnHoverStateChanged.Remove(Handler);
}

void UModioDefaultSessionListing::AddHoverStateChangedHandler_Implementation(
	const FModioHoverableOnHoverStateChanged& Handler)
{
	OnHoverStateChanged.AddUnique(Handler);
}

void UModioDefaultSessionListing::NotifyClicked_Implementation()
{
	IModioUISelectableWidget::Execute_SetSelectedState(this, true);
	if (bEmitClickEvents)
	{
		OnClicked.Broadcast(this);
	}
}
