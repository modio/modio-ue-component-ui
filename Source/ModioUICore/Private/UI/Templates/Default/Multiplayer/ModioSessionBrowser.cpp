/*
 *  Copyright (C) 2026 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io UE Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue/blob/main/LICENSE>)
 *
 */

#include "UI/Templates/Default/Multiplayer/ModioSessionBrowser.h"
#include "Framework/Application/SlateApplication.h"
#include "ModioUISubsystem.h"
#include "UI/Interfaces/IModioUIClickableWidget.h"
#include "UI/Interfaces/IModioUISessionListViewInterface.h"
#include "UI/Interfaces/IModioUIStringInputWidget.h"
#include "UI/Interfaces/IModioUIObjectSelector.h"

void UModioSessionBrowser::NativeConstruct()
{
	Super::NativeConstruct();

	FSlateApplication::Get().OnFocusChanging().AddUObject(this, &UModioSessionBrowser::HandleFocusChanging);

	UModioUISubsystem* UISubsystem = GEngine->GetEngineSubsystem<UModioUISubsystem>();
	if (UISubsystem)
	{
		UISubsystem->DisableModManagement();
		UISubsystem->EnableModManagement();
	}

	UModioSubsystem* ModioSubsystem = GEngine->GetEngineSubsystem<UModioSubsystem>();
	if (ModioSubsystem)
	{
		ModioSubsystem->FetchUserPurchasesAsync(
			FOnFetchUserPurchasesDelegateFast::CreateWeakLambda(this, [this](FModioErrorCode ErrorCode) {
				if (ErrorCode)
				{
					UE_LOG(ModioUICore, Error, TEXT("Failed to fetch user purchases: %s"),
						   *ErrorCode.GetErrorMessage());
				}
				bInitializing = false;
				Refresh();
			}));
	}

	if (TScriptInterface<IModioUIClickableWidget> CloseButtonClickableInterface = GetCloseButtonClickableInterface())
	{
		FModioClickableOnClicked OnClicked;
		OnClicked.BindDynamic(this, &UModioSessionBrowser::OnCloseButtonClicked);
		IModioUIClickableWidget::Execute_AddClickedHandler(CloseButtonClickableInterface.GetObject(), MoveTemp(OnClicked));
	}

	if (TScriptInterface<IModioUIClickableWidget> RefreshSessionsButtonClickableInterface =
			GetRefreshSessionsButtonClickableInterface())
	{
		FModioClickableOnClicked OnClicked;
		OnClicked.BindDynamic(this, &UModioSessionBrowser::OnRefreshButtonClicked);
		IModioUIClickableWidget::Execute_AddClickedHandler(RefreshSessionsButtonClickableInterface.GetObject(),
														   MoveTemp(OnClicked));
	}

	if (TScriptInterface<IModioUIClickableWidget> JoinSessionButtonClickableInterface =
			GetJoinSessionButtonClickableInterface())
	{
		FModioClickableOnClicked OnClicked;
		OnClicked.BindDynamic(this, &UModioSessionBrowser::OnJoinSessionButtonClicked);
		IModioUIClickableWidget::Execute_AddClickedHandler(JoinSessionButtonClickableInterface.GetObject(),
														   MoveTemp(OnClicked));
	}

	if (TScriptInterface<IModioUIClickableWidget> CreateSessionButtonClickableInterface =
			GetCreateSessionButtonClickableInterface())
	{
		FModioClickableOnClicked OnClicked;
		OnClicked.BindDynamic(this, &UModioSessionBrowser::OnCreateSessionButtonClicked);
		IModioUIClickableWidget::Execute_AddClickedHandler(CreateSessionButtonClickableInterface.GetObject(),
														   MoveTemp(OnClicked));
	}

	if (TScriptInterface<IModioUIObjectSelector> SessionListSelectorInterface = GetSessionListSelectorInterface())
	{
		FModioOnObjectSelectionChanged OnSelectionChanged;
		OnSelectionChanged.BindDynamic(this, &UModioSessionBrowser::OnSessionSelectionChanged);
		IModioUIObjectSelector::Execute_AddSelectionChangedHandler(SessionListSelectorInterface.GetObject(),
																   MoveTemp(OnSelectionChanged));
	}

	if (TScriptInterface<IModioUISessionListViewInterface> SessionListViewInterface = GetSessionListViewInterface())
	{
		FModioClickableOnClicked OnClicked;
		OnClicked.BindDynamic(this, &UModioSessionBrowser::OnSessionClicked);
		IModioUISessionListViewInterface::Execute_AddClickedHandler(SessionListViewInterface.GetObject(),
																	MoveTemp(OnClicked));
	}

	Refresh();
	SetJoinButtonEnabled(LastSelectedSessionDataSource != nullptr);
}

void UModioSessionBrowser::OnSessionClicked_Implementation(UObject* ClickContext)
{
	if (!LastClickedSession || LastClickedSession != ClickContext)
	{
		LastClickedSession = ClickContext;
		LastClickedSessionTime = FPlatformTime::Seconds();
		return;
	}

	if (FPlatformTime::Seconds() - LastClickedSessionTime < SessionDoubleClickTime)
	{
		if (UObject* JoinButton = GetJoinSessionButtonClickableInterface().GetObject())
		{
			// Simulate a click on the join button when the user double clicks on a session
			IModioUIClickableWidget::Execute_SimulateClick(JoinButton, JoinButton);
		}
	}
	else
	{
		LastClickedSessionTime = FPlatformTime::Seconds();
	}
}

void UModioSessionBrowser::OnSessionSelectionChanged_Implementation(UObject* SelectedObject)
{
	if (TScriptInterface<IModioUIDataSourceWidget> SessionInfoDataSourceInterface = GetSessionInfoDataSourceInterface())
	{
		IModioUIDataSourceWidget::Execute_SetDataSource(SessionInfoDataSourceInterface.GetObject(), SelectedObject);
	}
	if (TScriptInterface<IModioUIDataSourceWidget> SessionUGCListDataSourceInterface = GetSessionUGCListDataSourceInterface())
	{
		IModioUIDataSourceWidget::Execute_SetDataSource(SessionUGCListDataSourceInterface.GetObject(), SelectedObject);
	}

	LastSelectedSessionDataSource = SelectedObject;
	SetJoinButtonEnabled(LastSelectedSessionDataSource != nullptr);
}

void UModioSessionBrowser::SetJoinButtonEnabled_Implementation(bool bEnabled)
{
	if (UWidget* ButtonWidget = Cast<UWidget>(GetJoinSessionButtonClickableInterface().GetObject()))
	{
		ButtonWidget->SetIsEnabled(bEnabled);
	}
}

void UModioSessionBrowser::SetRefreshButtonEnabled_Implementation(bool bEnabled)
{
	if (UWidget* ButtonWidget = Cast<UWidget>(GetRefreshSessionsButtonClickableInterface().GetObject()))
	{
		ButtonWidget->SetIsEnabled(bEnabled);
	}
}

void UModioSessionBrowser::SetLoadingIconEnabled_Implementation(bool bEnabled)
{
	if (UWidget* LoadingIconWidget = GetLoadingIconWidget())
	{
		LoadingIconWidget->SetVisibility(bEnabled ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
	}
}

void UModioSessionBrowser::SetNoResultsFoundLabelEnabled_Implementation(bool bEnabled)
{
	if (UWidget* NoResultsFoundLabelWidget = GetNoResultsFoundLabelWidget())
	{
		NoResultsFoundLabelWidget->SetVisibility(bEnabled ? ESlateVisibility::HitTestInvisible
														  : ESlateVisibility::Collapsed);
	}
}

void UModioSessionBrowser::NativeDestruct()
{
	FSlateApplication::Get().OnFocusChanging().RemoveAll(this);

	UModioUISubsystem* UISubsystem = GEngine->GetEngineSubsystem<UModioUISubsystem>();
	if (UISubsystem)
	{
		UISubsystem->DisableModManagement();
	}

	Super::NativeDestruct();
}

void UModioSessionBrowser::OnCloseButtonClicked_Implementation(UObject* ClickContext) 
{
	RemoveFromParent();
}

void UModioSessionBrowser::OnRefreshButtonClicked_Implementation(UObject* ClickContext)
{
	if (UWidget* RefreshButton = Cast<UWidget>(GetRefreshSessionsButtonClickableInterface().GetObject()))
	{
		// Refresh can be caused by a controller contextual binding while focus is on the session list, so if this
		// happens then focus the button.
		UWidget* FocusWidget = RefreshButton;
		if (FocusWidget->GetClass()->ImplementsInterface(UModioFocusableWidget::StaticClass()))
		{
			if (UWidget* NewFocusWidget = IModioFocusableWidget::Execute_GetWidgetToFocus(FocusWidget, EUINavigation::Next))
			{
				FocusWidget = NewFocusWidget;
			}
		}	

		FocusWidget->SetFocus();
	}

	Refresh();
}

void UModioSessionBrowser::ShowPreSessionJoinDialog_Implementation(UObject* SessionDataSource) 
{
	// Implemented in blueprint
}

void UModioSessionBrowser::OnJoinSessionButtonClicked_Implementation(UObject* ClickContext)
{
	ShowPreSessionJoinDialog(LastSelectedSessionDataSource);
}

void UModioSessionBrowser::OnCreateSessionButtonClicked_Implementation(UObject* ClickContext)
{
	UModioUISubsystem* UISubsystem = GEngine->GetEngineSubsystem<UModioUISubsystem>();
	if (!UISubsystem)
	{
		UE_LOG(ModioUICore, Error, TEXT("UModioUISubsystem not found. Cannot refresh Session browser."));
		return;
	}

	TScriptInterface<IModioUISessionManagementProvider> SessionManagementProvider =
		UISubsystem->GetSessionManagementProvider();
	if (!ensure(SessionManagementProvider))
	{
		UE_LOG(ModioUICore, Error,
			   TEXT("SessionManagementProvider not found. Set a valid provider using "
					"UModioUISubsystem::SetSessionManagementProvider."));
		return;
	}

	TScriptInterface<IModioUIStringInputWidget> StringInputWidgetInterface = GetSessionNameStringInputInterface();
	if (!StringInputWidgetInterface)
	{
		UE_LOG(ModioUICore, Error,
			   TEXT("No session name string input widget, cannot create session"));
		return;
	}

	FString SessionName = IModioUIStringInputWidget::Execute_GatherInput(StringInputWidgetInterface.GetObject());
	if (SessionName.IsEmpty())
	{
		UE_LOG(ModioUICore, Error, TEXT("Cannot create session with an empty session name"));
		return;
	}

	FBlueprintOnlineSessionSettings SessionSettings;
	SessionSettings.OnlineSessionSettings.NumPublicConnections = 8;
	SessionSettings.OnlineSessionSettings.bShouldAdvertise = true;
	SessionSettings.OnlineSessionSettings.bIsDedicated = false;
	SessionSettings.OnlineSessionSettings.bAllowInvites = true;
	SessionSettings.OnlineSessionSettings.bUsesPresence = true;
	SessionSettings.OnlineSessionSettings.bAllowJoinViaPresence = true;
	SessionSettings.OnlineSessionSettings.bUseLobbiesIfAvailable = true;

	SessionSettings.OnlineSessionSettings.Set(FName("GameName"), SessionName,
											  EOnlineDataAdvertisementType::ViaOnlineService);

	FOnCreateSessionCompleteModioDelegate OnCreateSessionComplete;
	OnCreateSessionComplete.BindDynamic(this, &UModioSessionBrowser::OnCreateSession);
	IModioUISessionManagementProvider::Execute_CreateSession(SessionManagementProvider.GetObject(), NAME_GameSession,
															 SessionSettings, OnCreateSessionComplete);
}

void UModioSessionBrowser::Refresh_Implementation()
{
	UModioUISubsystem* UISubsystem = GEngine->GetEngineSubsystem<UModioUISubsystem>();
	if (!UISubsystem)
	{
		UE_LOG(ModioUICore, Error, TEXT("UModioUISubsystem not found. Cannot refresh Session browser."));
		return;
	}

	TScriptInterface<IModioUISessionManagementProvider> SessionManagementProvider = UISubsystem->GetSessionManagementProvider();
	if (!ensure(SessionManagementProvider))
	{
		UE_LOG(ModioUICore, Error, TEXT("SessionManagementProvider not found. Set a valid provider using UModioUISubsystem::SetSessionManagementProvider."));
		return;
	}

	TScriptInterface<IModioUISessionListViewInterface> SessionListView = GetSessionListViewInterface();
	if (!SessionListView)
	{
		UE_LOG(ModioUICore, Error, TEXT("SessionListView not found"));
		return;
	}

	SetLoadingIconEnabled(true);
	SetNoResultsFoundLabelEnabled(false);
	SetRefreshButtonEnabled(false);

	IModioUISessionListViewInterface::Execute_SetSessionList(SessionListView.GetObject(), {});

	if (bInitializing)
	{
		return;
	}

	FOnFindSessionsCompleteModioDelegate OnFindSessionsComplete;
	OnFindSessionsComplete.BindDynamic(this, &UModioSessionBrowser::OnFindSessions);
	IModioUISessionManagementProvider::Execute_FindSessions(SessionManagementProvider.GetObject(), OnFindSessionsComplete);
}

void UModioSessionBrowser::OnFindSessions_Implementation(const TArray<FBlueprintSessionResult>& SessionResults,
														bool bSuccessful)
{
	TScriptInterface<IModioUISessionListViewInterface> SessionListView = GetSessionListViewInterface();
	if (!SessionListView)
	{
		UE_LOG(ModioUICore, Error, TEXT("SessionListView not found"));
		return;
	}

	SetLoadingIconEnabled(false);
	SetNoResultsFoundLabelEnabled(SessionResults.IsEmpty());
	SetRefreshButtonEnabled(true);

	IModioUISessionListViewInterface::Execute_SetSessionList(SessionListView.GetObject(), SessionResults);
}

void UModioSessionBrowser::OnJoinSession_Implementation(const FName& SessionName, bool bSuccessful)
{
	UE_LOG(ModioUICore, Log, TEXT("Join Session %s, success %s"), *SessionName.ToString(), (bSuccessful ? TEXT("true") : TEXT("false")));
}

void UModioSessionBrowser::OnCreateSession_Implementation(const FName& SessionName, bool bSuccessful)
{
	UE_LOG(ModioUICore, Log, TEXT("Create Session %s, success %s"), *SessionName.ToString(), (bSuccessful ? TEXT("true") : TEXT("false")));
}

void UModioSessionBrowser::HandleFocusChanging(const FFocusEvent& FocusEvent, const FWeakWidgetPath& FromWidgetPath,
										   const TSharedPtr<SWidget>& FromWidget, const FWidgetPath& ToWidgetPath,
										   const TSharedPtr<SWidget>& ToWidget)
{
	if (FocusEvent.GetCause() != EFocusCause::Navigation)
	{
		return;
	}

	OnNavigationFocusChanged();

	UModioUISubsystem* ModioUISubsystem = GEngine->GetEngineSubsystem<UModioUISubsystem>();
	if (!ModioUISubsystem)
	{
		return;
	}

	ModioUISubsystem->NotifyInputModeChange(EModioUIInputMode::Navigation);
}

FReply UModioSessionBrowser::NativeOnMouseMove(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (InMouseEvent.GetCursorDelta().Length() > 0.1f)
	{
		UModioUISubsystem* ModioUISubsystem = GEngine->GetEngineSubsystem<UModioUISubsystem>();
		if (ModioUISubsystem)
		{
			ModioUISubsystem->NotifyInputModeChange(InMouseEvent.IsTouchEvent() ? EModioUIInputMode::Touch
																				: EModioUIInputMode::Mouse);
		}
	}
	return Super::NativeOnMouseMove(InGeometry, InMouseEvent);
}

TScriptInterface<IModioUIClickableWidget> UModioSessionBrowser::GetCloseButtonClickableInterface_Implementation()
{
	// Implemented in blueprint
	return nullptr;
}

TScriptInterface<IModioUIClickableWidget> UModioSessionBrowser::GetCreateSessionButtonClickableInterface_Implementation()
{
	// Implemented in blueprint
	return nullptr;
}

TScriptInterface<IModioUIClickableWidget> UModioSessionBrowser::GetJoinSessionButtonClickableInterface_Implementation()
{
	// Implemented in blueprint
	return nullptr;
}

TScriptInterface<IModioUIClickableWidget> UModioSessionBrowser::
	GetRefreshSessionsButtonClickableInterface_Implementation()
{
	// Implemented in blueprint
	return nullptr;
}

TScriptInterface<IModioUISessionListViewInterface> UModioSessionBrowser::GetSessionListViewInterface_Implementation()
{
	// Implemented in blueprint
	return nullptr;
}

TScriptInterface<IModioUIObjectSelector> UModioSessionBrowser::GetSessionListSelectorInterface_Implementation()
{
	// Implemented in blueprint
	return nullptr;
}

TScriptInterface<IModioUIDataSourceWidget> UModioSessionBrowser::GetSessionInfoDataSourceInterface_Implementation()
{
	// Implemented in blueprint
	return nullptr;
}

TScriptInterface<IModioUIDataSourceWidget> UModioSessionBrowser::GetSessionUGCListDataSourceInterface_Implementation()
{
	// Implemented in blueprint
	return nullptr;
}

TScriptInterface<IModioUIStringInputWidget> UModioSessionBrowser::GetSessionNameStringInputInterface_Implementation()
{
	// Implemented in blueprint
	return nullptr;
}

UWidget* UModioSessionBrowser::GetLoadingIconWidget_Implementation()
{
	// Implemented in blueprint
	return nullptr;
}

UWidget* UModioSessionBrowser::GetNoResultsFoundLabelWidget_Implementation()
{
	// Implemented in blueprint
	return nullptr;
}