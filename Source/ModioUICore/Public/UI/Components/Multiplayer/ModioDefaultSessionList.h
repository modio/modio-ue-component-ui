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

#include "Components/ListView.h"
#include "CoreMinimal.h"
#include "UI/Components/ModioUIComponentBase.h"
#include "UI/Interfaces/IModioScrollableWidget.h"
#include "UI/Interfaces/IModioUIObjectListWidget.h"
#include "UI/Interfaces/IModioUIObjectSelector.h"
#include "UI/Interfaces/IModioUISessionListViewInterface.h"
#include "Core/ModioStackedBool.h"

#include "ModioDefaultSessionList.generated.h"

UCLASS()
class MODIOUICORE_API UModioDefaultSessionList : public UListView,
												public IModioUISessionListViewInterface,
												public IModioUIObjectListWidget,
												public IModioUIObjectSelector,
												public IModioScrollableWidget
{
	GENERATED_BODY()

public:
protected:
	//~ Begin IModioUISessionListViewInterface implementation
	virtual void NativeSetListItems(const TArray<UObject*>& InListItems, bool bAddToExisting) override;	
	virtual void AddClickedHandler_Implementation(const FModioClickableOnClicked& Handler) override;
	virtual void RemoveClickedHandler_Implementation(const FModioClickableOnClicked& Handler) override;
	//~ End IModioUISessionListViewInterface implementation

	//~ Begin ITypedUMGListView Interface
	virtual UUserWidget& OnGenerateEntryWidgetInternal(UObject* Item, TSubclassOf<UUserWidget> DesiredEntryClass,
													   const TSharedRef<STableViewBase>& OwnerTable) override;
	virtual void OnSelectionChangedInternal(NullableItemType FirstSelectedItem) override;
	//~ End ITypedUMGListView Interface

	//~ Begin IModioUIObjectListWidget Interface
	FModioObjectListOnObjectWidgetCreatedMulticast OnWidgetCreated;
	virtual void NativeSetObjects(const TArray<UObject*>& InObjects) override;
	virtual TArray<UObject*> NativeGetObjects() override;
	virtual UObject* NativeGetObjectAt(int32 Index) const override;
	virtual void NativeAddObjectWidgetCreatedHandler(const FModioObjectListOnObjectWidgetCreated& Handler) override;
	virtual void NativeRemoveObjectWidgetCreatedHandler(const FModioObjectListOnObjectWidgetCreated& Handler) override;
	//~ End IModioUIObjectListWidget Interface

	//~ Begin IModioUIObjectSelector Interface
	virtual void SetValues_Implementation(const TArray<UObject*>& InValues) override;
	virtual int32 GetNumEntries_Implementation() override;
	virtual UObject* GetSingleSelectedValue_Implementation() override;
	virtual int32 GetSingleSelectionIndex_Implementation() override;
	virtual void ClearSelectedValues_Implementation() override;
	virtual void SetSingleSelectionByIndex_Implementation(int32 Index, bool bEmitSelectionEvent) override;
	virtual void SetSingleSelectionByValue_Implementation(UObject* Value, bool bEmitSelectionEvent) override;
	virtual void AddSelectionChangedHandler_Implementation(const FModioOnObjectSelectionChanged& Handler) override;
	virtual void RemoveSelectionChangedHandler_Implementation(const FModioOnObjectSelectionChanged& Handler) override;
	virtual void SetSelectedStateForIndex_Implementation(int32 Index, bool bNewSelectionState,
														 bool bEmitSelectionEvent) override;
	virtual void SetSelectedStateForValue_Implementation(UObject* Value, bool bNewSelectionState,
														 bool bEmitSelectionEvent) override;
	virtual TArray<UObject*> GetSelectedValues_Implementation() override;
	virtual int32 GetLastSelectionIndex_Implementation() override;
	virtual void SetMultiSelectionAllowed_Implementation(bool bMultiSelectionAllowed) override;
	virtual bool GetMultiSelectionAllowed_Implementation() override;
	virtual void SetListEntryWidgetClass_Implementation(TSubclassOf<UWidget> InNewEntryClass) override;
	virtual int32 GetIndexForValue_Implementation(UObject* Value) const override;
	virtual UUserWidget* GetWidgetForValue_Implementation(UObject* Value) const override;
	//~ End IModioUIObjectSelector Interface

	//~ Begin IModioScrollableWidget Interface
	virtual void ScrollToTop_Implementation() override;
	virtual void ScrollToBottom_Implementation() override;
	virtual void SetScrollOffset_Implementation(float Offset) override;
	virtual float GetScrollOffset_Implementation() const override;
	virtual void AddScrollableOffsetChangedHandler_Implementation(
		const FModioScrollableOffsetChanged& Handler) override;
	virtual void RemoveScrollableOffsetChangedHandler_Implementation(
		const FModioScrollableOffsetChanged& Handler) override;
	//~ End IModioScrollableWidget Interface

	void NotifySelectionChanged(UObject* SelectedItem);

	UFUNCTION(BlueprintNativeEvent, Category = "mod.io|UI|Events|Session List",
			  meta = (BlueprintProtected))
	void OnSessionItemClicked(UObject* ClickContext);
	virtual void OnSessionItemClicked_Implementation(UObject* ClickContext);

	/**
	 * @brief Passes `this` as ScrollableContext
	 * @default_component_event FModioScrollableOffsetChanged
	 */
	UPROPERTY()
	FModioScrollableOffsetChangedMulticast OnScroll;

	UPROPERTY()
	FModioOnObjectSelectionChangedMulticast OnSelectedValueChanged;

	UPROPERTY()
	FModioClickableOnClickedMulticast OnSessionClicked;

	TWeakObjectPtr<UObject> PreviouslySelectedWidget;

	FModioStackedBool EmitSelectionEvents {true};

	int32 LastSelectedIndex = INDEX_NONE;

	MODIO_WIDGET_PALETTE_OVERRIDE();
};
