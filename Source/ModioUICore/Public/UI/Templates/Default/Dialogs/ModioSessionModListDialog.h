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
#include "UI/EventHandlers/IModioUIModManagementEventReceiver.h"

#include "ModioSessionModListDialog.generated.h"

class IModioUIClickableWidget;
class IModioUIHasTextWidget;
class IModioUIModListViewInterface;
class IModioSessionInfoUIDetails;
class IModioUIImageDisplayWidget;

UCLASS()
class MODIOUICORE_API UModioSessionModListDialog : public UModioUIComponentBase,
												   public IModioUIModManagementEventReceiver
{
	GENERATED_BODY()

public:
	//~ Begin UUserWidget Interface
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	//~ End UUserWidget Interface
	
	//~ Begin IModioActivatableWidget Interface
	virtual void NativeDeactivate() override;
	//~ End IModioActivatableWidget Interface

	//~ Begin IModioUIDataSourceWidget Interface
	virtual void NativeSetDataSource(UObject* InDataSource) override;
	//~ End IModioUIDataSourceWidget Interface

	//~ Begin IModioUIModManagementEventReceiver Interface
	virtual void NativeOnModManagementEvent(FModioModManagementEvent Event) override;
	//~ End IModioUIModManagementEventReceiver Interface

protected:
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod List Dialog|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIClickableWidget> GetCloseButtonClickableInterface();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod List Dialog|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIClickableWidget> GetInstallButtonClickableInterface();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod List Dialog|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIClickableWidget> GetJoinButtonClickableInterface();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod List Dialog|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIDataSourceWidget> GetSessionInfoDataSourceInterface();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod List Dialog|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIHasTextWidget> GetSessionNameTextWidgetInterface();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod List Dialog|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIHasTextWidget> GetSessionDescriptionTextWidgetInterface();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod List Dialog|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIHasTextWidget> GetPendingModsCountTextWidgetInterface();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod List Dialog|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIHasTextWidget> GetTotalInstallSizeTextWidgetInterface();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod List Dialog|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIHasTextWidget> GetUGCToInstallTextWidgetInterface();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod List Dialog|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIHasTextWidget> GetUGCAlreadyInstalledTextWidgetInterface();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod List Dialog|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIModListViewInterface> GetModListViewWidgetInterface();
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod List Dialog||Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIImageDisplayWidget> GetInstallButtonIconImageWidgetInterface();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod List Dialog|Widget Getters",
			  meta = (BlueprintProtected))
	UWidget* GetLoadingIconWidget();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod List Dialog|Widget Getters",
			  meta = (BlueprintProtected))
	UWidget* GetNoUGCLabelWidget();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod List Dialog|Events",
			  meta = (BlueprintProtected))
	void OnCloseButtonClicked(UObject* ClickContext);

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod List Dialog|Events",
			  meta = (BlueprintProtected))
	void OnInstallButtonClicked(UObject* ClickContext);

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod List Dialog|Events",
			  meta = (BlueprintProtected))
	void OnJoinButtonClicked(UObject* ClickContext);

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod List Dialog|Sessions",
			  meta = (BlueprintProtected))
	void OnSessionInfoUpdated(const TScriptInterface<IModioSessionInfoUIDetails>& SessionInfoDetailsInterface);

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod List Dialog|Appearance",
			  meta = (BlueprintProtected))
	void UpdateModList(const TScriptInterface<IModioSessionInfoUIDetails>& SessionInfoDetailsInterface);
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod List Dialog|Appearance",
			  meta = (BlueprintProtected))
	void SetLoadingIconEnabled(bool bEnabled);
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod List Dialog|Appearance",
			  meta = (BlueprintProtected))
	void SetNoUGCLabelEnabled(bool bEnabled);
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod List Dialog|Appearance",
			  meta = (BlueprintProtected))
	void ShowInstallButton();
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod List Dialog|Appearance",
			  meta = (BlueprintProtected))
	void ShowJoinButton();
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod List Dialog|Appearance",
			  meta = (BlueprintProtected))
	void SetInstallButtonEnabled(bool bEnabled);
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod List Dialog|Appearance",
			  meta = (BlueprintProtected))
	void SetJoinButtonEnabled(bool bEnabled);
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod List Dialog|Appearance",
			  meta = (BlueprintProtected))
	void RefreshAppearance();
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod List Dialog|Mods",
			  meta = (BlueprintProtected))
	TArray<FModioModID> GetPendingMods();
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod List Dialog|Mods",
			  meta = (BlueprintProtected))
	bool IsAnyModAwaitingInstall();
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod List Dialog|Mods",
			  meta = (BlueprintProtected))
	void OnModsLoaded(const TArray<FModioModInfo>& Mods);
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod List Dialog|Mods",
			  meta = (BlueprintProtected))
	void ShowInstallInfoBar(bool bShow);

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod List Dialog|Mods",
			  meta = (BlueprintProtected))
	void OnClose();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod List Dialog|Mods",
			  meta = (BlueprintProtected))
	void SetError(bool bInHasError);

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod List Dialog|Events",
			  meta = (BlueprintProtected))
	void OnJoinSessionComplete(const FName& SessionName, bool bSuccessful);

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod List Dialog|Events",
			  meta = (BlueprintProtected))
	void OnJoinSessionFailed(const FName& SessionName);
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Mod List Dialog|Events",
			  meta = (BlueprintProtected))
	void OnTravelToSessionFailed();

	virtual TScriptInterface<IModioUIClickableWidget> GetCloseButtonClickableInterface_Implementation();
	virtual TScriptInterface<IModioUIClickableWidget> GetInstallButtonClickableInterface_Implementation();
	virtual TScriptInterface<IModioUIClickableWidget> GetJoinButtonClickableInterface_Implementation();
	virtual TScriptInterface<IModioUIDataSourceWidget> GetSessionInfoDataSourceInterface_Implementation();
	virtual TScriptInterface<IModioUIHasTextWidget> GetSessionNameTextWidgetInterface_Implementation();
	virtual TScriptInterface<IModioUIHasTextWidget> GetSessionDescriptionTextWidgetInterface_Implementation();
	virtual TScriptInterface<IModioUIHasTextWidget> GetPendingModsCountTextWidgetInterface_Implementation();
	virtual TScriptInterface<IModioUIModListViewInterface> GetModListViewWidgetInterface_Implementation();
	virtual TScriptInterface<IModioUIHasTextWidget> GetTotalInstallSizeTextWidgetInterface_Implementation();
	virtual TScriptInterface<IModioUIHasTextWidget> GetUGCToInstallTextWidgetInterface_Implementation();
	virtual TScriptInterface<IModioUIHasTextWidget> GetUGCAlreadyInstalledTextWidgetInterface_Implementation();
	virtual TScriptInterface<IModioUIImageDisplayWidget> GetInstallButtonIconImageWidgetInterface_Implementation();
	virtual UWidget* GetLoadingIconWidget_Implementation();
	virtual UWidget* GetNoUGCLabelWidget_Implementation();

	virtual void OnCloseButtonClicked_Implementation(UObject* ClickContext);
	virtual void OnInstallButtonClicked_Implementation(UObject* ClickContext);
	virtual void OnJoinButtonClicked_Implementation(UObject* ClickContext);
	virtual void OnSessionInfoUpdated_Implementation(
		const TScriptInterface<IModioSessionInfoUIDetails>& SessionInfoDetailsInterface);
	virtual void UpdateModList_Implementation(
		const TScriptInterface<IModioSessionInfoUIDetails>& SessionInfoDetailsInterface);
	virtual void SetLoadingIconEnabled_Implementation(bool bEnabled);
	virtual void SetNoUGCLabelEnabled_Implementation(bool bEnabled);
	virtual void ShowInstallButton_Implementation();
	virtual void ShowJoinButton_Implementation();
	virtual void SetInstallButtonEnabled_Implementation(bool bEnabled);
	virtual void SetJoinButtonEnabled_Implementation(bool bEnabled);
	virtual void RefreshAppearance_Implementation();
	virtual TArray<FModioModID> GetPendingMods_Implementation();
	virtual bool IsAnyModAwaitingInstall_Implementation();
	virtual void OnModsLoaded_Implementation(const TArray<FModioModInfo>& Mods);
	virtual void ShowInstallInfoBar_Implementation(bool bShow);
	virtual void OnClose_Implementation();
	virtual void SetError_Implementation(bool bInHasError);
	virtual void OnJoinSessionComplete_Implementation(const FName& SessionName, bool bSuccessful);
	virtual void OnJoinSessionFailed_Implementation(const FName& SessionName);
	virtual void OnTravelToSessionFailed_Implementation();

	UFUNCTION(BlueprintCallable, Category = "mod.io|UI|Session Mod List Dialog|Mods")
	static TArray<FModioModID> GetModIDsFromSessionResult(const FBlueprintSessionResult& SessionResult);

	UPROPERTY(BlueprintReadWrite, Category = "mod.io|UI|Session Mod List Dialog|Mods", meta = (BlueprintProtected))
	bool bInstallRequested = false;

	UPROPERTY(BlueprintReadWrite, Category = "mod.io|UI|Session Mod List Dialog|Mods", meta = (BlueprintProtected))
	bool bHasError = false;

	UPROPERTY(BlueprintReadWrite, Category = "mod.io|UI|Session Mod List Dialog|Mods", meta = (BlueprintProtected))
	bool bAwaitingModList = false;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "mod.io|UI|Session Mod List Dialog", meta = (BlueprintProtected))
	FSlateBrush InstallIconBrush;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "mod.io|UI|Session Mod List Dialog", meta = (BlueprintProtected))
	FSlateBrush InstallIconErrorBrush;
};