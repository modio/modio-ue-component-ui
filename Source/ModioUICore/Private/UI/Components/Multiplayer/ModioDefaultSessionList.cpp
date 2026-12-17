/*
 *  Copyright (C) 2026 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io UE Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue/blob/main/LICENSE>)
 *
 */

#include "UI/Components/Multiplayer/ModioDefaultSessionList.h"
#include "UI/Interfaces/IModioUISelectableWidget.h"
#include "UI/Interfaces/IModioUIClickableWidget.h"

void UModioDefaultSessionList::NativeSetListItems(const TArray<UObject*>& InListItems, bool bAddToExisting)
{
	UObject* CurrentSelectedItem = IModioUIObjectSelector::Execute_GetSingleSelectedValue(this);

	if (bAddToExisting)
	{
		TArray<UObject*> ExistingItems = GetListItems();
		ExistingItems.Append(InListItems);
		SetListItems(ExistingItems);
	}
	else
	{
		SetListItems(InListItems);
	}

	if (CurrentSelectedItem && !InListItems.Contains(CurrentSelectedItem))
	{
		IModioUIObjectSelector::Execute_SetSingleSelectionByValue(this, nullptr, true);
	}
}

void UModioDefaultSessionList::AddClickedHandler_Implementation(const FModioClickableOnClicked& Handler)
{
	OnSessionClicked.AddUnique(Handler);
}

void UModioDefaultSessionList::RemoveClickedHandler_Implementation(const FModioClickableOnClicked& Handler)
{
	OnSessionClicked.Remove(Handler);
}

UUserWidget& UModioDefaultSessionList::OnGenerateEntryWidgetInternal(
	UObject* Item, TSubclassOf<UUserWidget> DesiredEntryClass, const TSharedRef<STableViewBase>& OwnerTable)
{
	UUserWidget& Result = Super::OnGenerateEntryWidgetInternal(Item, DesiredEntryClass, OwnerTable);

	if (ensure(Result.GetClass()->ImplementsInterface(UModioUIDataSourceWidget::StaticClass())))
	{
		IModioUIDataSourceWidget::Execute_SetDataSource(&Result, Item);
	}

	if (ensure(Result.GetClass()->ImplementsInterface(UModioUIClickableWidget::StaticClass())))
	{
		FModioClickableOnClicked OnItemClickedDelegate;
		OnItemClickedDelegate.BindDynamic(this, &UModioDefaultSessionList::OnSessionItemClicked);
		IModioUIClickableWidget::Execute_AddClickedHandler(&Result, OnItemClickedDelegate);
	}

	return Result;
}

void UModioDefaultSessionList::OnSessionItemClicked_Implementation(UObject* ClickContext)
{
	if (!ensure(ClickContext && ClickContext->GetClass()->ImplementsInterface(UModioUIDataSourceWidget::StaticClass())))
	{
		return;
	}

	OnSessionClicked.Broadcast(ClickContext);

	IModioUIObjectSelector::Execute_SetSingleSelectionByValue(this, IModioUIDataSourceWidget::Execute_GetDataSource(ClickContext),
															  true);
}

void UModioDefaultSessionList::OnSelectionChangedInternal(NullableItemType FirstSelectedItem)
{
	Super::OnSelectionChangedInternal(FirstSelectedItem);

	TArray<UObject*> SelectedItems;
	if (FirstSelectedItem && GetSelectedItems(SelectedItems) > 0 && SelectedItems.Contains(FirstSelectedItem))
	{
		LastSelectedIndex = GetIndexForItem(FirstSelectedItem);
	}
}

void UModioDefaultSessionList::NativeSetObjects(const TArray<UObject*>& InObjects)
{
	ClearListItems();
	ClearSelection();
	SetListItems(InObjects);

	RegenerateAllEntries();
}

TArray<UObject*> UModioDefaultSessionList::NativeGetObjects()
{
	return GetListItems();
}

UObject* UModioDefaultSessionList::NativeGetObjectAt(int32 Index) const
{
	return GetItemAt(Index);
}

void UModioDefaultSessionList::NativeAddObjectWidgetCreatedHandler(const FModioObjectListOnObjectWidgetCreated& Handler)
{
	OnWidgetCreated.AddUnique(Handler);
}

void UModioDefaultSessionList::NativeRemoveObjectWidgetCreatedHandler(
	const FModioObjectListOnObjectWidgetCreated& Handler)
{
	OnWidgetCreated.Remove(Handler);
}

void UModioDefaultSessionList::SetValues_Implementation(const TArray<UObject*>& InValues)
{
	ClearListItems();
	ClearSelection();
	SetListItems(InValues);
	RegenerateAllEntries();
}

int32 UModioDefaultSessionList::GetNumEntries_Implementation()
{
	return GetNumItems();
}

UObject* UModioDefaultSessionList::GetSingleSelectedValue_Implementation()
{
	return GetSelectedItem();
}

int32 UModioDefaultSessionList::GetSingleSelectionIndex_Implementation()
{
	return GetIndexForItem(GetSelectedItem());
}

void UModioDefaultSessionList::ClearSelectedValues_Implementation()
{
	ClearSelection();
	if (GetSelectionMode() == ESelectionMode::Single)
	{
		// Sometimes the selection is not fully cleared by ClearSelection for the displayed entries
		// so we need to manually clear the selection state for each displayed entry
		for (UUserWidget* CurrentWidget : GetDisplayedEntryWidgets())
		{
			IUserListEntry::UpdateItemSelection(*CurrentWidget, false);
		}
	}
	NotifySelectionChanged(nullptr);
}

void UModioDefaultSessionList::SetSingleSelectionByIndex_Implementation(int32 Index, bool bEmitSelectionEvent)
{
	EmitSelectionEvents.Push(bEmitSelectionEvent);
	SetSelectedIndex(Index);
	NotifySelectionChanged(GetItemAt(Index));
	EmitSelectionEvents.Pop();
}

void UModioDefaultSessionList::SetSingleSelectionByValue_Implementation(UObject* Value, bool bEmitSelectionEvent)
{
	EmitSelectionEvents.Push(bEmitSelectionEvent);
	SetSelectedItem(Value);
	NotifySelectionChanged(Value);
	EmitSelectionEvents.Pop();
}

void UModioDefaultSessionList::AddSelectionChangedHandler_Implementation(const FModioOnObjectSelectionChanged& Handler)
{
	OnSelectedValueChanged.AddUnique(Handler);
}

void UModioDefaultSessionList::RemoveSelectionChangedHandler_Implementation(
	const FModioOnObjectSelectionChanged& Handler)
{
	OnSelectedValueChanged.Remove(Handler);
}

void UModioDefaultSessionList::SetSelectedStateForIndex_Implementation(int32 Index, bool bNewSelectionState,
																	   bool bEmitSelectionEvent)
{
	IModioUIObjectSelector::Execute_SetSelectedStateForValue(this, GetItemAt(Index), bNewSelectionState,
															 bEmitSelectionEvent);
}

void UModioDefaultSessionList::SetSelectedStateForValue_Implementation(UObject* Value, bool bNewSelectionState,
																	   bool bEmitSelectionEvent)
{
	EmitSelectionEvents.Push(bEmitSelectionEvent);
	SetItemSelection(Value, bNewSelectionState, ESelectInfo::Direct);
	NotifySelectionChanged(Value);
	EmitSelectionEvents.Pop();
}

TArray<UObject*> UModioDefaultSessionList::GetSelectedValues_Implementation()
{
	TArray<UObject*> OutArray;
	GetSelectedItems(OutArray);
	return OutArray;
}

int32 UModioDefaultSessionList::GetLastSelectionIndex_Implementation()
{
	return LastSelectedIndex;
}

void UModioDefaultSessionList::SetMultiSelectionAllowed_Implementation(bool bMultiSelectionAllowed)
{
	SetSelectionMode(bMultiSelectionAllowed ? ESelectionMode::Multi : ESelectionMode::Single);
}

bool UModioDefaultSessionList::GetMultiSelectionAllowed_Implementation()
{
	return SelectionMode == ESelectionMode::Multi;
}

void UModioDefaultSessionList::SetListEntryWidgetClass_Implementation(TSubclassOf<UWidget> InNewEntryClass)
{
	EntryWidgetClass = InNewEntryClass;
}

int32 UModioDefaultSessionList::GetIndexForValue_Implementation(UObject* Value) const
{
	return GetIndexForItem(Value);
}

UUserWidget* UModioDefaultSessionList::GetWidgetForValue_Implementation(UObject* Value) const
{
	return GetEntryWidgetFromItem(Value);
}

void UModioDefaultSessionList::ScrollToTop_Implementation()
{
	Cast<UListViewBase>(this)->ScrollToTop();
}

void UModioDefaultSessionList::ScrollToBottom_Implementation()
{
	Cast<UListViewBase>(this)->ScrollToBottom();
}

void UModioDefaultSessionList::SetScrollOffset_Implementation(float Offset)
{
	Cast<UListViewBase>(this)->SetScrollOffset(Offset);
}

float UModioDefaultSessionList::GetScrollOffset_Implementation() const
{
	return Cast<UListViewBase>(this)->GetScrollOffset();
}

void UModioDefaultSessionList::AddScrollableOffsetChangedHandler_Implementation(
	const FModioScrollableOffsetChanged& Handler)
{
	OnScroll.AddUnique(Handler);
}

void UModioDefaultSessionList::RemoveScrollableOffsetChangedHandler_Implementation(
	const FModioScrollableOffsetChanged& Handler)
{
	OnScroll.Remove(Handler);
}

void UModioDefaultSessionList::NotifySelectionChanged(UObject* SelectedItem)
{
	// If we had an existing selection, make sure we notify it that it is no longer selected
	if (!GetMultiSelectionAllowed_Implementation())
	{
		if (PreviouslySelectedWidget != GetEntryWidgetFromItem(SelectedItem))
		{
			if (PreviouslySelectedWidget.IsValid() &&
				PreviouslySelectedWidget->GetClass()->ImplementsInterface(UModioUISelectableWidget::StaticClass()))
			{
				IModioUISelectableWidget::Execute_SetSelectedState(PreviouslySelectedWidget.Get(), false);
			}
			PreviouslySelectedWidget = GetEntryWidgetFromItem(SelectedItem);
		}
	}

	if (EmitSelectionEvents.Peek(true))
	{
		OnSelectedValueChanged.Broadcast(SelectedItem);
	}

	LastSelectedIndex = GetIndexForItem(SelectedItem);
}