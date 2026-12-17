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

#include "CoreMinimal.h"
#include "UI/Components/ModioUIComponentBase.h"
#include "UI/EventHandlers/IModioUICollectionFollowStateChangedReceiver.h"
#include "UI/EventHandlers/IModioUIModEnabledStateChangedReceiver.h"
#include "UI/EventHandlers/IModioUISubscriptionsChangedReceiver.h"
#include "UI/Interfaces/IModioUIClickableWidget.h"
#include "UI/Interfaces/IModioUICommandMenu.h"

#include "ModioModContextualMenuDialog.generated.h"

/**
 * @brief Dialog that displays the command menu for a mod or mod collection tile. Unlike the popup command menu, this is
 * intended to be pushed onto one of the Mod Browser's activatable widget stacks, so that it stays within the browser's
 * layout and participates in Common UI focus and back-handling in the same way the Mod Details dialog does.
 *
 * The data source is the tile's data source (an object implementing either IModioModInfoUIDetails or
 * IModioModCollectionInfoUIDetails), never the tile widget itself, as tiles are recycled list entries.
 */
UCLASS()
class MODIOUICORE_API UModioModContextualMenuDialog
	: public UModioUIComponentBase,
	  public IModioUISubscriptionsChangedReceiver,
	  public IModioUIModEnabledStateChangedReceiver,
	  public IModioUICollectionFollowStateChangedReceiver
{
	GENERATED_BODY()

protected:
	/**
	 * @brief Provides a reference to the internal widget that displays the command menu
	 * @return The widget that displays the command menu
	 * @default_component_widget_getter
	 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Contextual Menu Dialog|Widget Getters",
		meta = (BlueprintProtected))
	TScriptInterface<IModioUICommandMenu> GetCommandMenuWidget() const;

	/**
	 * @brief Provides a reference to the button that dismisses this dialog
	 * @return The close button
	 * @default_component_widget_getter
	 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Contextual Menu Dialog|Widget Getters",
		meta = (BlueprintProtected))
	TScriptInterface<IModioUIClickableWidget> GetCloseButtonWidget() const;

	/**
	 * @brief Builds the command list for the current data source. Branches on whether the data source describes a mod
	 * or a mod collection, so that a single dialog can service both tile types.
	 */
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Contextual Menu Dialog",
		meta = (BlueprintProtected))
	void PopulateExtraOptionsCommands(TArray<UObject*>& Commands, UObject* Context);

	/**
	 * @brief Rebuilds the command list from the current data source, so entries whose text or availability depends on
	 * mod state (subscribe/unsubscribe, enable/disable) reflect the result of the command that was just run
	 */
	UFUNCTION(BlueprintCallable, Category = "mod.io|UI|Contextual Menu Dialog", meta = (BlueprintProtected))
	void RebuildCommands();

	//~ Begin UUserWidget Interface
	virtual void NativePreConstruct() override;
	//~ End UUserWidget Interface

	//~ Begin IModioUIDataSourceWidget Interface
	virtual void NativeSetDataSource(UObject* InDataSource) override;
	//~ End IModioUIDataSourceWidget Interface

	//~ Begin IModioUISubscriptionsChangedReceiver Interface
	virtual void NativeOnSubscriptionsChanged(FModioModID ModID, bool bNewSubscriptionState) override;
	//~ End IModioUISubscriptionsChangedReceiver Interface

	//~ Begin IModioUIModEnabledStateChangedReceiver Interface
	virtual void NativeModEnabledStateChanged(FModioModID ModID, bool bNewEnabledState) override;
	//~ End IModioUIModEnabledStateChangedReceiver Interface

	//~ Begin IModioUICollectionFollowStateChangedReceiver Interface
	virtual void NativeOnCollectionFollowStateChanged(FModioModCollectionID ModCollectionID,
	                                                  bool bNewFollowState) override;
	//~ End IModioUICollectionFollowStateChangedReceiver Interface

	void PopulateModCommands(TArray<UObject*>& Commands, UObject* CommandContextDataSource);
	void PopulateModCollectionCommands(TArray<UObject*>& Commands, UObject* CommandContextDataSource);

	#if WITH_EDITORONLY_DATA
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "mod.io|UI|Contextual Menu Dialog|Data Binding",
		meta = (BlueprintProtected))
	TObjectPtr<UObject> EditorDataSource;
	#endif
};