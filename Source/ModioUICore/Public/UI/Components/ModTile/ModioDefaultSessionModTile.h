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
#include "UI/Components/ModTile/ModioDefaultModTile.h"
#include "UI/EventHandlers/IModioUIModSessionInstallQueueStateChangedReceiver.h"
#include "UI/EventHandlers/IModioUIModManagementEventReceiver.h"

#include "ModioDefaultSessionModTile.generated.h"

class IModioUIHasTextWidget;
class IModioUIImageDisplayWidget;
enum class EModioModState : uint8;

UCLASS()
class MODIOUICORE_API UModioDefaultSessionModTile : public UModioDefaultModTile,
													public IModioUIModSessionInstallQueueStateChangedReceiver,
													public IModioUIModManagementEventReceiver
{
	GENERATED_BODY()
	
protected:

	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	virtual void NativeSetDataSource(UObject* InDataSource) override;

	virtual void PopulateExtraOptionsCommands_Implementation(TArray<UObject*>& Commands, UObject* Context) override;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "mod.io|UI|Session Mod Tile", meta = (BlueprintProtected))
	FText ModQueuedForSubscribeText;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "mod.io|UI|Session Mod Tile", meta = (BlueprintProtected))
	FText ModQueuedForInstallTempText;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "mod.io|UI|Session Mod Tile", meta = (BlueprintProtected))
	FText ModErrorSubscribeText;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "mod.io|UI|Session Mod Tile", meta = (BlueprintProtected))
	FText ModErrorInstallTempText;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "mod.io|UI|Session Mod Tile", meta = (BlueprintProtected))
	FText ModMustBePurchasedText;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "mod.io|UI|Session Mod Tile", meta = (BlueprintProtected))
	TMap<EModioModState, FText> ModSubscribeProgressTexts;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "mod.io|UI|Session Mod Tile", meta = (BlueprintProtected))
	TMap<EModioModState, FText> ModInstallTempProgressTexts;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "mod.io|UI|Session Mod Tile", meta = (BlueprintProtected))
	FSlateBrush ModQueuedForSubscribeBrush;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "mod.io|UI|Session Mod Tile", meta = (BlueprintProtected))
	FSlateBrush ModQueuedForInstallTempBrush;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "mod.io|UI|Session Mod Tile", meta = (BlueprintProtected))
	FSlateBrush ModErrorSubscribeBrush;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "mod.io|UI|Session Mod Tile", meta = (BlueprintProtected))
	FSlateBrush ModErrorInstallTempBrush;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "mod.io|UI|Session Mod Tile", meta = (BlueprintProtected))
	TMap<EModioModState, FSlateBrush> ModSubscribeProgressBrushes;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "mod.io|UI|Session Mod Tile", meta = (BlueprintProtected))
	TMap<EModioModState, FSlateBrush> ModInstallTempProgressBrushes;

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod Tile|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIHasTextWidget> GetModInstallQueueStateTextWidgetInterface();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod Tile|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIImageDisplayWidget> GetModInstallQueueStateImageWidgetInterface();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod Tile|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIHasTextWidget> GetModInstallErrorTextWidgetInterface();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod Tile|Session Mod State",
			  meta = (BlueprintProtected))
	void GetModState(bool& bQueuedSubscribe, bool& bQueuedInstallTemp, bool& bHasModState,
					 EModioModState& ModState);

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod Tile|Session Mod State",
			  meta = (BlueprintProtected))
	void UpdateModInstallState();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod Tile|Session Mod State",
			  meta = (BlueprintProtected))
	void SetErrorText(const FText& ErrorText);

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod Tile|Session Mod State",
			  meta = (BlueprintProtected))
	FText GetErrorText();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod Tile|Appearance",
			  meta = (BlueprintProtected))
	void SetCommandMenuButtonVisible(bool bVisible);

	virtual TScriptInterface<IModioUIHasTextWidget> GetModInstallQueueStateTextWidgetInterface_Implementation();
	virtual TScriptInterface<IModioUIImageDisplayWidget> GetModInstallQueueStateImageWidgetInterface_Implementation();
	virtual TScriptInterface<IModioUIHasTextWidget> GetModInstallErrorTextWidgetInterface_Implementation();
	virtual void GetModState_Implementation(bool& bQueuedSubscribe, bool& bQueuedInstallTemp, bool& bHasModState,
											EModioModState& ModState);
	virtual void UpdateModInstallState_Implementation();
	virtual void SetErrorText_Implementation(const FText& ErrorText);
	virtual FText GetErrorText_Implementation();
	virtual void SetCommandMenuButtonVisible_Implementation(bool bVisible);

	virtual void NativeOnModSessionInstallQueueStateChanged(FModioModID ModID) override;
	virtual void NativeOnModManagementEvent(FModioModManagementEvent Event) override;
};
