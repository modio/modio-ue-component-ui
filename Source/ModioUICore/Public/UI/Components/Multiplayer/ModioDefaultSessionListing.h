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

#include "Blueprint/IUserObjectListEntry.h"
#include "CoreMinimal.h"
#include "UI/Components/ModioUIComponentBase.h"
#include "UI/Interfaces/IModioUIClickableWidget.h"
#include "UI/Interfaces/IModioUIHoverableWidget.h"
#include "UI/Interfaces/IModioUISelectableWidget.h"

#include "ModioDefaultSessionListing.generated.h"

class IModioSessionInfoUIDetails;
class IModioUIHasTextWidget;

UCLASS()
class MODIOUICORE_API UModioDefaultSessionListing : public UModioUIComponentBase,
												   public IModioUIClickableWidget,
												   public IModioUISelectableWidget,
												   public IModioUIHoverableWidget,
												   public IUserObjectListEntry
{
	GENERATED_BODY()

public:

	virtual void NativeOnInitialized() override;

	//~ Begin IModioUIDataSourceWidget Interface
	virtual void NativeSetDataSource(UObject* InDataSource) override;
	//~ End IModioUIDataSourceWidget Interface

	//~ Begin IModioUIClickableWidget Interface
	virtual void AddClickedHandler_Implementation(const FModioClickableOnClicked& Handler) override;
	virtual void RemoveClickedHandler_Implementation(const FModioClickableOnClicked& Handler) override;
	virtual void EnableClick_Implementation() override;
	virtual void DisableClick_Implementation() override;
	virtual void SimulateClick_Implementation(UObject* ClickContext) override;
	//~ End IModioUIClickableWidget Interface

	//~ Begin IModioUISelectableWidget Interface
	virtual void AddSelectedStateChangedHandler_Implementation(
		const FModioSelectableOnSelectionChanged& Handler) override;
	virtual void RemoveSelectedStateChangedHandler_Implementation(
		const FModioSelectableOnSelectionChanged& Handler) override;
	virtual void SetSelectable_Implementation(bool bNewSelectableState) override;
	virtual void GetSelectable_Implementation(bool& bIsSelectable) override;
	virtual void SetSelectedState_Implementation(bool bNewSelectedState) override;
	virtual void ToggleSelectedState_Implementation() override;
	virtual void GetSelectedState_Implementation(bool& bCurrentSelectedState) override;
	virtual void SetToggleable_Implementation(bool bNewToggleableState) override;
	virtual void GetToggleable_Implementation(bool& bIsToggleable) override;
	//~ End IModioUISelectableWidget Interface

	//~ Begin IModioUIHoverableWidget Interface
	virtual void AddHoverStateChangedHandler_Implementation(const FModioHoverableOnHoverStateChanged& Handler) override;
	virtual void RemoveHoverStateChangedHandler_Implementation(
		const FModioHoverableOnHoverStateChanged& Handler) override;
	virtual void EnableHoverEvents_Implementation() override;
	virtual void DisableHoverEvents_Implementation() override;
	//~ End IModioUIHoverableWidget Interface
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Events|Session Listing", meta = (BlueprintProtected))
	void NotifyClicked();

	/**
	 * @brief Passes `this` as ClickContext
	 * @default_component_event FModioClickableOnClicked
	 */
	UPROPERTY()
	FModioClickableOnClickedMulticast OnClicked;
	
	/**
	 * @brief Passes `this` as SelectionContext, `bNewSelectedState` is new selection state
	 * @default_component_event FModioSelectableOnSelectionChanged
	 */
	UPROPERTY()
	FModioSelectableOnSelectionChangedMulticast OnSelected;

	/**
	 * @brief Passes `this` as HoverContext, `bHoveredState` is new hover state
	 * @default_component_event FModioHoverableOnHoverStateChanged
	 */
	UPROPERTY()
	FModioHoverableOnHoverStateChangedMulticast OnHoverStateChanged;

protected:
	
	bool bSelected = false;
	bool bSelectable = true;
	bool bToggleable = false;
	bool bEmitClickEvents = true;
	bool bEmitHoverEvents = true;
	
	/**
	 * @brief Handles both getting the selected state from an associated list if there is one, and falls back on the local state variable otherwise
	 */
	UFUNCTION(BlueprintCallable, Category = "mod.io|UI|Session Listing", meta = (BlueprintProtected))
	bool GetSelectedStateEx();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "mod.io|UI|Session Listing", meta = (BlueprintProtected))
	FName SessionNameKey = FName(TEXT("GameName"));

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "mod.io|UI|Session Listing", meta = (BlueprintProtected))
	FName SessionNumModsKey = FName(TEXT("NumMods"));

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "mod.io|UI|Session Listing", meta = (BlueprintProtected))
	FName SessionMapNameKey = FName(TEXT("MapName"));

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "mod.io|UI|Session Listing", meta = (BlueprintProtected))
	FText SessionPlayersCountFormatText = FText::GetEmpty();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "mod.io|UI|Session Listing", meta = (BlueprintProtected))
	FText SessionPingFormatText = FText::GetEmpty();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Listing|Events",
			  meta = (BlueprintProtected))
	void OnSessionInfoUIDetailsUpdated(
		const TScriptInterface<IModioSessionInfoUIDetails>& ModioSessionInfoUIDetailsInterface);

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Listing|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIHasTextWidget> GetSessionNameTextWidgetInterface();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Listing|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIHasTextWidget> GetSessionUGCCountTextWidgetInterface();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Listing|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIHasTextWidget> GetSessionMapNameTextWidgetInterface();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Listing|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIHasTextWidget> GetSessionPlayersCountTextWidgetInterface();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Listing|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIHasTextWidget> GetSessionPingTextWidgetInterface();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Listing|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIClickableWidget> GetOverlayButtonWidgetInterface();

	virtual void OnSessionInfoUIDetailsUpdated_Implementation(
		const TScriptInterface<IModioSessionInfoUIDetails>& ModioSessionInfoUIDetailsInterface);

	virtual TScriptInterface<IModioUIHasTextWidget> GetSessionNameTextWidgetInterface_Implementation()
	{
		return nullptr;
	}

	virtual TScriptInterface<IModioUIHasTextWidget> GetSessionUGCCountTextWidgetInterface_Implementation()
	{
		return nullptr;
	}

	virtual TScriptInterface<IModioUIHasTextWidget> GetSessionMapNameTextWidgetInterface_Implementation()
	{
		return nullptr;
	}

	virtual TScriptInterface<IModioUIHasTextWidget> GetSessionPlayersCountTextWidgetInterface_Implementation()
	{
		return nullptr;
	}

	virtual TScriptInterface<IModioUIHasTextWidget> GetSessionPingTextWidgetInterface_Implementation()
	{
		return nullptr;
	}

	virtual TScriptInterface<IModioUIClickableWidget> GetOverlayButtonWidgetInterface_Implementation()
	{
		return nullptr;
	}

	virtual void NotifyClicked_Implementation();

	UFUNCTION()
	void OnOverlayButtonClicked(UObject* ClickContext);
};
