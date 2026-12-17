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
#include "UI/Interfaces/IModioUIClickableWidget.h"
#include "UI/Interfaces/IModioUISessionManagementProvider.h"
#include "ModioSessionBrowser.generated.h"

class IModioUIClickableWidget;
class IModioUISessionListViewInterface;
class IModioUIObjectSelector;
class IModioUIStringInputWidget;

UCLASS()
class MODIOUICORE_API UModioSessionBrowser : public UModioUIComponentBase
{
	GENERATED_BODY()

public:

	//~ Begin UUserWidget Interface
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	//~ End UUserWidget Interface

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Browser|Sessions")
	void Refresh();

protected:

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Browser|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIClickableWidget> GetCloseButtonClickableInterface();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Browser|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIClickableWidget> GetCreateSessionButtonClickableInterface();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Browser|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIClickableWidget> GetJoinSessionButtonClickableInterface();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Browser|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIClickableWidget> GetRefreshSessionsButtonClickableInterface();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Browser|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUISessionListViewInterface> GetSessionListViewInterface();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Browser|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIObjectSelector> GetSessionListSelectorInterface();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Browser|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIDataSourceWidget> GetSessionInfoDataSourceInterface();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Browser|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIDataSourceWidget> GetSessionUGCListDataSourceInterface();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Browser|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIStringInputWidget> GetSessionNameStringInputInterface();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Browser|Widget Getters",
			  meta = (BlueprintProtected))
	UWidget* GetLoadingIconWidget();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Browser|Widget Getters",
			  meta = (BlueprintProtected))
	UWidget* GetNoResultsFoundLabelWidget();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Browser|Widget Getters",
			  meta = (BlueprintProtected))
	void OnCloseButtonClicked(UObject* ClickContext);

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Browser|Widget Getters",
			  meta = (BlueprintProtected))
	void OnRefreshButtonClicked(UObject* ClickContext);

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Browser|Widget Getters",
			  meta = (BlueprintProtected))
	void OnJoinSessionButtonClicked(UObject* ClickContext);

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Browser|Widget Getters",
			  meta = (BlueprintProtected))
	void OnSessionClicked(UObject* ClickContext);

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Browser|Widget Getters",
			  meta = (BlueprintProtected))
	void OnCreateSessionButtonClicked(UObject* ClickContext);
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Browser|Events",
			  meta = (BlueprintProtected))
	void OnFindSessions(const TArray<FBlueprintSessionResult>& SessionResults, bool bSuccessful);
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Browser|Events",
			  meta = (BlueprintProtected))
	void OnJoinSession(const FName& SessionName, bool bSuccessful);
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Browser|Events",
			  meta = (BlueprintProtected))
	void OnCreateSession(const FName& SessionName, bool bSuccessful);
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Browser|Events",
			  meta = (BlueprintProtected))
	void OnSessionSelectionChanged(UObject* SelectedObject);
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Browser|Events",
			  meta = (BlueprintProtected))
	void ShowPreSessionJoinDialog(UObject* SessionDataSource);
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Browser|Events",
			  meta = (BlueprintProtected))
	void SetJoinButtonEnabled(bool bEnabled);
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Browser|Events",
			  meta = (BlueprintProtected))
	void SetRefreshButtonEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Browser|Events",
			  meta = (BlueprintProtected))
	void SetLoadingIconEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Session Browser|Events",
			  meta = (BlueprintProtected))
	void SetNoResultsFoundLabelEnabled(bool bEnabled);

	virtual TScriptInterface<IModioUIClickableWidget> GetCloseButtonClickableInterface_Implementation();
	virtual TScriptInterface<IModioUIClickableWidget> GetCreateSessionButtonClickableInterface_Implementation();
	virtual TScriptInterface<IModioUIClickableWidget> GetJoinSessionButtonClickableInterface_Implementation();
	virtual TScriptInterface<IModioUIClickableWidget> GetRefreshSessionsButtonClickableInterface_Implementation();
	virtual TScriptInterface<IModioUISessionListViewInterface> GetSessionListViewInterface_Implementation();
	virtual TScriptInterface<IModioUIObjectSelector> GetSessionListSelectorInterface_Implementation();
	virtual TScriptInterface<IModioUIDataSourceWidget> GetSessionInfoDataSourceInterface_Implementation();
	virtual TScriptInterface<IModioUIDataSourceWidget> GetSessionUGCListDataSourceInterface_Implementation();
	virtual TScriptInterface<IModioUIStringInputWidget> GetSessionNameStringInputInterface_Implementation();
	virtual UWidget* GetLoadingIconWidget_Implementation();
	virtual UWidget* GetNoResultsFoundLabelWidget_Implementation();

	virtual void OnCloseButtonClicked_Implementation(UObject* ClickContext);
	virtual void OnRefreshButtonClicked_Implementation(UObject* ClickContext);
	virtual void OnJoinSessionButtonClicked_Implementation(UObject* ClickContext);
	virtual void OnSessionClicked_Implementation(UObject* ClickContext);
	virtual void OnCreateSessionButtonClicked_Implementation(UObject* ClickContext);
	virtual void OnSessionSelectionChanged_Implementation(UObject* SelectedObject);
	virtual void ShowPreSessionJoinDialog_Implementation(UObject* SessionDataSource);
	virtual void SetJoinButtonEnabled_Implementation(bool bEnabled);
	virtual void SetRefreshButtonEnabled_Implementation(bool bEnabled);
	virtual void SetLoadingIconEnabled_Implementation(bool bEnabled);
	virtual void SetNoResultsFoundLabelEnabled_Implementation(bool bEnabled);

	virtual void Refresh_Implementation();

	virtual void OnFindSessions_Implementation(const TArray<FBlueprintSessionResult>& SessionResults, bool bSuccessful);
	virtual void OnJoinSession_Implementation(const FName& SessionName, bool bSuccessful);
	virtual void OnCreateSession_Implementation(const FName& SessionName, bool bSuccessful);

	void HandleFocusChanging(const FFocusEvent& FocusEvent, const FWeakWidgetPath& FromWidgetPath,
							 const TSharedPtr<SWidget>& FromWidget, const FWidgetPath& ToWidgetPath,
							 const TSharedPtr<SWidget>& ToWidget);

	virtual FReply NativeOnMouseMove(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	UFUNCTION(BlueprintImplementableEvent, Category = "mod.io|UI|Session Browser|Events",
			  meta = (BlueprintProtected))
	void OnNavigationFocusChanged();

	UPROPERTY(BlueprintReadOnly, Category = "mod.io|UI|Session Browser|Sessions",
			  meta = (BlueprintProtected))
	TObjectPtr<UObject> LastSelectedSessionDataSource = nullptr;

	UPROPERTY(BlueprintReadOnly, Category = "mod.io|UI|Session Browser|Sessions",
			  meta = (BlueprintProtected))
	TObjectPtr<UObject> LastClickedSession = nullptr;

	UPROPERTY(BlueprintReadOnly, Category = "mod.io|UI|Session Browser|Sessions",
			  meta = (BlueprintProtected))
	double LastClickedSessionTime = -1.0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "mod.io|UI|Session Browser|Sessions",
			  meta = (BlueprintProtected))
	float SessionDoubleClickTime = 0.25f;

	UPROPERTY(BlueprintReadOnly, Category = "mod.io|UI|Session Browser|Sessions",
			  meta = (BlueprintProtected))
	bool bInitializing = false;
};
