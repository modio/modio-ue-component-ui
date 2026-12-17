/*
 *  Copyright (C) 2026 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io UE Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue/blob/main/LICENSE>)
 *
 */

#include "UI/Templates/Default/Dialogs/ModioSessionModListDialog.h"
#include "Core/ModioSessionModInfoUI.h"
#include "Libraries/ModioSDKLibrary.h"
#include "Misc/Optional.h"
#include "ModioSubsystem.h"
#include "ModioUISubsystem.h"
#include "Types/ModioModInfoList.h"
#include "UI/Interfaces/IModioSessionInfoUIDetails.h"
#include "UI/Interfaces/IModioUIClickableWidget.h"
#include "UI/Interfaces/IModioUIHasTextWidget.h"
#include "UI/Interfaces/IModioUIModListViewInterface.h"
#include "UI/Interfaces/IModioUIImageDisplayWidget.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(ModioSessionModListDialog)

void UModioSessionModListDialog::NativeConstruct()
{
	Super::NativeConstruct();

	IModioUIModManagementEventReceiver::Register<UModioSessionModListDialog>();

	if (TScriptInterface<IModioUIClickableWidget> CloseButtonClickableInterface = GetCloseButtonClickableInterface())
	{
		FModioClickableOnClicked OnClicked;
		OnClicked.BindDynamic(this, &UModioSessionModListDialog::OnCloseButtonClicked);
		IModioUIClickableWidget::Execute_AddClickedHandler(CloseButtonClickableInterface.GetObject(),
														   MoveTemp(OnClicked));
	}

	if (TScriptInterface<IModioUIClickableWidget> InstallButtonClickableInterface =
			GetInstallButtonClickableInterface())
	{
		FModioClickableOnClicked OnClicked;
		OnClicked.BindDynamic(this, &UModioSessionModListDialog::OnInstallButtonClicked);
		IModioUIClickableWidget::Execute_AddClickedHandler(InstallButtonClickableInterface.GetObject(),
														   MoveTemp(OnClicked));
	}

	if (TScriptInterface<IModioUIClickableWidget> JoinButtonClickableInterface = GetJoinButtonClickableInterface())
	{
		FModioClickableOnClicked OnClicked;
		OnClicked.BindDynamic(this, &UModioSessionModListDialog::OnJoinButtonClicked);
		IModioUIClickableWidget::Execute_AddClickedHandler(JoinButtonClickableInterface.GetObject(),
														   MoveTemp(OnClicked));
	}

	RefreshAppearance();
}

void UModioSessionModListDialog::NativeDestruct()
{
	Super::NativeDestruct();

	IModioUIModManagementEventReceiver::Deregister<UModioSessionModListDialog>();

	OnClose();
}

void UModioSessionModListDialog::NativeDeactivate()
{
	Super::NativeDeactivate();

	OnClose();
}

void UModioSessionModListDialog::OnClose_Implementation()
{
	UModioUISubsystem* ModioUISubsystem = GEngine->GetEngineSubsystem<UModioUISubsystem>();
	UModioSubsystem* ModioSubsystem = GEngine->GetEngineSubsystem<UModioSubsystem>();
	if (!ModioSubsystem || !ModioUISubsystem)
	{
		return;
	}

	bInstallRequested = false;
	SetError(false);

	// Closing the window we should cancel any pending installations that haven't completed
	// yet
	TArray<FModioModID> PendingMods = GetPendingMods();
	for (const FModioModID& PendingMod : PendingMods)
	{
		if (ModioUISubsystem->IsModQueuedForSessionSubscribe(PendingMod))
		{
			ModioSubsystem->UnsubscribeFromModAsync(PendingMod, FOnErrorOnlyDelegateFast());
			continue;
		}
		ModioSubsystem->RemoveFromTempModSet({PendingMod});
	}

	ModioUISubsystem->ClearQueuedSessionModInstalls();
}

void UModioSessionModListDialog::NativeSetDataSource(UObject* InDataSource)
{
	Super::NativeSetDataSource(InDataSource);

	TScriptInterface<IModioSessionInfoUIDetails> SessionInfoUIDetailsInterface = InDataSource;
	OnSessionInfoUpdated(SessionInfoUIDetailsInterface);
}

void UModioSessionModListDialog::ShowInstallButton_Implementation()
{
	if (UWidget* JoinButton = Cast<UWidget>(GetJoinButtonClickableInterface().GetObject()))
	{
		JoinButton->SetVisibility(ESlateVisibility::Collapsed);
	}
	if (UWidget* InstallButton = Cast<UWidget>(GetInstallButtonClickableInterface().GetObject()))
	{
		InstallButton->SetVisibility(ESlateVisibility::Visible);
	}
}

void UModioSessionModListDialog::ShowJoinButton_Implementation()
{
	if (UWidget* JoinButton = Cast<UWidget>(GetJoinButtonClickableInterface().GetObject()))
	{
		JoinButton->SetVisibility(ESlateVisibility::Visible);
	}
	if (UWidget* InstallButton = Cast<UWidget>(GetInstallButtonClickableInterface().GetObject()))
	{
		InstallButton->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void UModioSessionModListDialog::SetJoinButtonEnabled_Implementation(bool bEnabled)
{
	if (UWidget* JoinButton = Cast<UWidget>(GetJoinButtonClickableInterface().GetObject()))
	{
		JoinButton->SetIsEnabled(bEnabled);
	}
}

void UModioSessionModListDialog::SetInstallButtonEnabled_Implementation(bool bEnabled)
{
	if (UWidget* InstallButton = Cast<UWidget>(GetInstallButtonClickableInterface().GetObject()))
	{
		InstallButton->SetIsEnabled(bEnabled);
	}
}

void UModioSessionModListDialog::RefreshAppearance_Implementation()
{
	const int32 PendingModsCount = GetPendingMods().Num();

	if (TScriptInterface<IModioUIHasTextWidget> PendingModsTextWidgetInterface =
			GetPendingModsCountTextWidgetInterface())
	{
		IModioUIHasTextWidget::Execute_SetWidgetText(
			PendingModsTextWidgetInterface.GetObject(),
			FText::FromString(FString::Printf(TEXT("%d"), PendingModsCount)));
	}

	const bool bAwaitingInstall = IsAnyModAwaitingInstall();
	if (PendingModsCount > 0 || bAwaitingInstall || bHasError)
	{
		ShowInstallButton();
		SetInstallButtonEnabled(!bInstallRequested && !bHasError && !bAwaitingModList);
	}
	else
	{
		ShowJoinButton();
	}
}

bool UModioSessionModListDialog::IsAnyModAwaitingInstall_Implementation()
{
	UModioUISubsystem* ModioUISubsystem = GEngine->GetEngineSubsystem<UModioUISubsystem>();
	if (!ModioUISubsystem)
	{
		return false;
	}

	UModioSubsystem* ModioSubsystem = GEngine->GetEngineSubsystem<UModioSubsystem>();
	if (!ModioSubsystem)
	{
		return false;
	}

	TScriptInterface<IModioSessionInfoUIDetails> SessionInfoUIDetailsInterface = DataSource;
	if (!SessionInfoUIDetailsInterface)
	{
		return false;
	}

	FBlueprintSessionResult SessionResult = IModioSessionInfoUIDetails::Execute_GetSessionResult(DataSource);

	TArray<FModioModID> QueuedMods = GetModIDsFromSessionResult(SessionResult);

	TMap<FModioModID, FModioModCollectionEntry> UserInstallations = ModioSubsystem->QueryUserInstallations(false);
	TMap<FModioModID, FModioModCollectionEntry> TempInstallations = ModioSubsystem->QueryTempModSet();

	for (const auto& [ModId, Entry] : UserInstallations)
	{
		if (!QueuedMods.Contains(ModId))
		{
			continue;
		}
		if (Entry.GetModState() != EModioModState::Installed)
		{
			return true;
		}
	}

	for (const auto& [ModId, Entry] : TempInstallations)
	{
		if (!QueuedMods.Contains(ModId))
		{
			continue;
		}
		if (Entry.GetModState() != EModioModState::Installed)
		{
			return true;
		}
	}

	return false;
}

TArray<FModioModID> UModioSessionModListDialog::GetPendingMods_Implementation()
{
	UModioUISubsystem* ModioUISubsystem = GEngine->GetEngineSubsystem<UModioUISubsystem>();
	if (!ModioUISubsystem)
	{
		return {};
	}

	UModioSubsystem* ModioSubsystem = GEngine->GetEngineSubsystem<UModioSubsystem>();
	if (!ModioSubsystem)
	{
		return {};
	}

	TScriptInterface<IModioSessionInfoUIDetails> SessionInfoUIDetailsInterface = DataSource;
	if (!SessionInfoUIDetailsInterface)
	{
		return {};
	}

	FBlueprintSessionResult SessionResult =
		IModioSessionInfoUIDetails::Execute_GetSessionResult(DataSource);

	TArray<FModioModID> QueuedMods = GetModIDsFromSessionResult(SessionResult);

	TMap<FModioModID, FModioModCollectionEntry> UserInstallations = ModioSubsystem->QueryUserInstallations(false);
	TMap<FModioModID, FModioModCollectionEntry> TempInstallations = ModioSubsystem->QueryTempModSet();

	// Remove all mods that are installed
	QueuedMods.RemoveAllSwap([&](const FModioModID& ModID) -> bool {
			if (FModioModCollectionEntry* UserInstallation = UserInstallations.Find(ModID))
			{
				if (UserInstallation->GetModState() == EModioModState::Installed)
				{
					return true;
				}
			}
			if (FModioModCollectionEntry* TempInstallation = TempInstallations.Find(ModID))
			{
				if (TempInstallation->GetModState() == EModioModState::Installed)
				{
					return true;
				}
			}
			return false;
	}, EAllowShrinking::Yes);

	return QueuedMods;
}

TScriptInterface<IModioUIClickableWidget> UModioSessionModListDialog::GetCloseButtonClickableInterface_Implementation()
{
	// Implemented in blueprint
	return nullptr;
}

TScriptInterface<IModioUIClickableWidget> UModioSessionModListDialog::GetInstallButtonClickableInterface_Implementation()
{
	// Implemented in blueprint
	return nullptr;
}

TScriptInterface<IModioUIClickableWidget> UModioSessionModListDialog::GetJoinButtonClickableInterface_Implementation()
{
	// Implemented in blueprint
	return nullptr;
}

TScriptInterface<IModioUIDataSourceWidget> UModioSessionModListDialog::
	GetSessionInfoDataSourceInterface_Implementation()
{
	// Implemented in blueprint
	return nullptr;
}

TScriptInterface<IModioUIHasTextWidget> UModioSessionModListDialog::GetSessionNameTextWidgetInterface_Implementation()
{
	// Implemented in blueprint
	return nullptr;
}

TScriptInterface<IModioUIHasTextWidget> UModioSessionModListDialog::GetSessionDescriptionTextWidgetInterface_Implementation()
{
	// Implemented in blueprint
	return nullptr;
}

TScriptInterface<IModioUIHasTextWidget> UModioSessionModListDialog::
	GetPendingModsCountTextWidgetInterface_Implementation()
{
	// Implemented in blueprint
	return nullptr;
}

TScriptInterface<IModioUIModListViewInterface> UModioSessionModListDialog::
	GetModListViewWidgetInterface_Implementation()
{
	// Implemented in blueprint
	return nullptr;
}

void UModioSessionModListDialog::OnCloseButtonClicked_Implementation(UObject* ClickContext)
{
	DeactivateWidget();
}

void UModioSessionModListDialog::OnInstallButtonClicked_Implementation(UObject* ClickContext)
{
	UModioUISubsystem* ModioUISubsystem = GEngine->GetEngineSubsystem<UModioUISubsystem>();
	if (!ensure(ModioUISubsystem))
	{
		UE_LOG(ModioUICore, Error,
			   TEXT("UModioSessionModListDialog::UpdateModList_Implementation: Invalid ModioUISubsystem"));
		return;
	}
	bInstallRequested = true;

	ModioUISubsystem->StartInstallingSessionQueuedMods();

	RefreshAppearance();
}

void UModioSessionModListDialog::OnJoinButtonClicked_Implementation(UObject* ClickContext)
{
	UModioUISubsystem* ModioUISubsystem = GEngine->GetEngineSubsystem<UModioUISubsystem>();
	if (!ensure(ModioUISubsystem))
	{
		UE_LOG(ModioUICore, Error,
			   TEXT("UModioSessionModListDialog::OnJoinButtonClicked_Implementation: Invalid ModioUISubsystem"));
		return;
	}

	TScriptInterface<IModioUISessionManagementProvider> SessionManagementProvider =
		ModioUISubsystem->GetSessionManagementProvider();
	if (!ensure(SessionManagementProvider))
	{
		UE_LOG(ModioUICore, Error,
			   TEXT("UModioSessionModListDialog::OnJoinButtonClicked_Implementation: Invalid "
					"SessionManagementProvider"));
		return;
	}	

	TScriptInterface<IModioSessionInfoUIDetails> SessionInfoUIDetailsInterface = DataSource;
	if (!ensure(SessionInfoUIDetailsInterface))
	{
		UE_LOG(ModioUICore, Error,
			   TEXT("UModioSessionModListDialog::OnJoinButtonClicked_Implementation: Invalid "
					"IModioSessionInfoUIDetails Datasource"));
		return;
	}

	FBlueprintSessionResult SessionResult =
		IModioSessionInfoUIDetails::Execute_GetSessionResult(SessionInfoUIDetailsInterface.GetObject());

	// Disable input while joining
	SetIsEnabled(false);

	FOnJoinSessionCompleteModioDelegate OnJoinSessionComplete;
	OnJoinSessionComplete.BindDynamic(this, &UModioSessionModListDialog::OnJoinSessionComplete);
	IModioUISessionManagementProvider::Execute_JoinSession(SessionManagementProvider.GetObject(), NAME_None,
														   SessionResult, OnJoinSessionComplete);
}

void UModioSessionModListDialog::OnJoinSessionComplete_Implementation(const FName& SessionName, bool bSuccessful) 
{
	SetIsEnabled(true);

	if (!bSuccessful)
	{
		OnJoinSessionFailed(SessionName);
		return;
	}

		UModioUISubsystem* ModioUISubsystem = GEngine->GetEngineSubsystem<UModioUISubsystem>();
	if (!ensure(ModioUISubsystem))
	{
		UE_LOG(ModioUICore, Error,
			   TEXT("UModioSessionModListDialog::OnJoinSessionComplete_Implementation: Invalid ModioUISubsystem"));
		return;
	}

	TScriptInterface<IModioUISessionManagementProvider> SessionManagementProvider =
		ModioUISubsystem->GetSessionManagementProvider();
	if (!ensure(SessionManagementProvider))
	{
		UE_LOG(ModioUICore, Error,
			   TEXT("UModioSessionModListDialog::OnJoinSessionComplete_Implementation: Invalid "
					"SessionManagementProvider"));
		return;
	}

	TScriptInterface<IModioSessionInfoUIDetails> SessionInfoUIDetailsInterface = DataSource;
	if (!ensure(SessionInfoUIDetailsInterface))
	{
		UE_LOG(ModioUICore, Error,
			   TEXT("UModioSessionModListDialog::OnJoinSessionComplete_Implementation: Invalid "
					"IModioSessionInfoUIDetails Datasource"));
		return;
	}

	FBlueprintSessionResult SessionResult =
		IModioSessionInfoUIDetails::Execute_GetSessionResult(SessionInfoUIDetailsInterface.GetObject());

	bool bTravelled = IModioUISessionManagementProvider::Execute_TryTravelToCurrentSession(SessionManagementProvider.GetObject(), SessionResult);
	if (!bTravelled)
	{
		OnTravelToSessionFailed();
		return;
	}
}

void UModioSessionModListDialog::OnJoinSessionFailed_Implementation(const FName& SessionName)
{
	UE_LOG(ModioUICore, Error,
		   TEXT("UModioSessionModListDialog::OnJoinSessionFailed_Implementation: Failed to join session %s"), *SessionName.ToString());
}

void UModioSessionModListDialog::OnTravelToSessionFailed_Implementation()
{
	UE_LOG(ModioUICore, Error,
		   TEXT("UModioSessionModListDialog::OnTravelToSessionFailed_Implementation: Failed to travel to session"));
}

void UModioSessionModListDialog::OnSessionInfoUpdated_Implementation(
	const TScriptInterface<IModioSessionInfoUIDetails>& SessionInfoDetailsInterface)
{
	if (!ensure(SessionInfoDetailsInterface))
	{
		UE_LOG(ModioUICore, Error,
			   TEXT("UModioSessionModListDialog::OnSessionInfoUpdated_Implementation: Invalid "
					"SessionInfoDetailsInterface"));
		return;
	}

	ShowInstallInfoBar(false);

	if (TScriptInterface<IModioUIDataSourceWidget> SessionInfoDataSourceInterface = GetSessionInfoDataSourceInterface())
	{
		IModioUIDataSourceWidget::Execute_SetDataSource(SessionInfoDataSourceInterface.GetObject(),
														SessionInfoDetailsInterface.GetObject());
	}

	if (TScriptInterface<IModioUIHasTextWidget> SessionNameTextWidgetInterface = GetSessionNameTextWidgetInterface())
	{
		FText SessionName = IModioSessionInfoUIDetails::Execute_GetSessionInfoValue(
			SessionInfoDetailsInterface.GetObject(), FName("GameName"));
		if (SessionName.IsEmpty())
		{
			SessionName = FText::FromString(TEXT("Unnamed Server"));
		}
		IModioUIHasTextWidget::Execute_SetWidgetText(SessionNameTextWidgetInterface.GetObject(), SessionName);
	}

	if (TScriptInterface<IModioUIHasTextWidget> SessionDescriptionTextWidgetInterface =
			GetSessionDescriptionTextWidgetInterface())
	{
		FText SessionDescription = IModioSessionInfoUIDetails::Execute_GetSessionInfoValue(
			SessionInfoDetailsInterface.GetObject(), FName("Description"));
		IModioUIHasTextWidget::Execute_SetWidgetText(SessionDescriptionTextWidgetInterface.GetObject(),
													 SessionDescription);
	}

	UpdateModList(SessionInfoDetailsInterface);
}

TArray<FModioModID> UModioSessionModListDialog::GetModIDsFromSessionResult(
	const FBlueprintSessionResult& SessionResult)
{
	TArray<FModioModID> Result;

	UModioUISubsystem* ModioUISubsystem = GEngine->GetEngineSubsystem<UModioUISubsystem>();
	if (!ensure(ModioUISubsystem))
	{
		UE_LOG(ModioUICore, Error,
			   TEXT("UModioSessionModListDialog::GetModIDsFromSessionResult: Invalid ModioUISubsystem"));
		return Result;
	}

	TScriptInterface<IModioUISessionManagementProvider> SessionManagementProvider =
		ModioUISubsystem->GetSessionManagementProvider();

	if (!ensure(SessionManagementProvider))
	{
		UE_LOG(ModioUICore, Error,
			   TEXT("UModioSessionModListDialog::GetModIDsFromSessionResult: Invalid SessionManagementProvider"));
		return Result;
	}

	for (const FSessionModInfo& SessionModInfo : IModioUISessionManagementProvider::Execute_GetModsFromSessionResult(
			 SessionManagementProvider.GetObject(), SessionResult))
	{
		if (!SessionModInfo.ModId.IsValid())
		{
			continue;
		}

		Result.Add(SessionModInfo.ModId);
	}

	return Result;
}

void UModioSessionModListDialog::UpdateModList_Implementation(
	const TScriptInterface<IModioSessionInfoUIDetails>& SessionInfoDetailsInterface)
{
	if (!ensure(SessionInfoDetailsInterface))
	{
		UE_LOG(ModioUICore, Error,
			   TEXT("UModioSessionModListDialog::UpdateModList_Implementation: Invalid "
					"SessionInfoDetailsInterface"));
		return;
	}	

	UModioSubsystem* ModioSubsystem = GEngine->GetEngineSubsystem<UModioSubsystem>();
	if (!ensure(ModioSubsystem))
	{
		UE_LOG(ModioUICore, Error,
			   TEXT("UModioSessionModListDialog::UpdateModList_Implementation: Invalid ModioSubsystem"));
		return;
	}

	TScriptInterface<IModioUIModListViewInterface> ModListViewInterface = GetModListViewWidgetInterface();
	if (ModListViewInterface)
	{
		IModioUIModListViewInterface::Execute_SetModsFromModInfoList(ModListViewInterface.GetObject(),
																	 {}, false);
	}

	FBlueprintSessionResult SessionResult =
		IModioSessionInfoUIDetails::Execute_GetSessionResult(SessionInfoDetailsInterface.GetObject());

	TArray<FModioModID> ModIDs = GetModIDsFromSessionResult(SessionResult);

	if (ModIDs.IsEmpty())
	{
		// Nothing to request
		bAwaitingModList = false;
		SetLoadingIconEnabled(false);
		SetNoUGCLabelEnabled(true);
		RefreshAppearance();
		return;
	}

	bAwaitingModList = true;
	SetLoadingIconEnabled(true);
	SetNoUGCLabelEnabled(false);

	FModioFilterParams ModsFilter = FModioFilterParams().MatchingIDs(ModIDs).RevenueType(EModioRevenueFilterType::FreeAndPaid);

	FOnListAllModsDelegateFast OnModsListed = FOnListAllModsDelegateFast::CreateWeakLambda(
		this, [this](FModioErrorCode Error, TOptional<FModioModInfoList> ModInfoList) {
			bAwaitingModList = false;
			SetLoadingIconEnabled(false);
			if (Error)
			{
				UE_LOG(ModioUICore, Error, TEXT("UModioSessionModListDialog::UpdateModList_Implementation: Error requesting mods: %s"), *Error.GetErrorMessage());
				return;
			}

			OnModsLoaded(ModInfoList.GetValue().GetRawList());
		});
	ModioSubsystem->ListAllModsAsync(ModsFilter, OnModsListed);
	RefreshAppearance();
}

void UModioSessionModListDialog::OnModsLoaded_Implementation(const TArray<FModioModInfo>& Mods)
{
	if (TScriptInterface<IModioUIModListViewInterface> ModListViewInterface = GetModListViewWidgetInterface())
	{
		TArray<UObject*> WrappedModList;
		Algo::Transform(Mods, WrappedModList, [](const FModioModInfo& In) {
			UModioSessionModInfoUI* WrappedMod = NewObject<UModioSessionModInfoUI>();
			WrappedMod->Underlying = In;
			return WrappedMod;
		});
		ModListViewInterface->NativeSetListItems(WrappedModList, false);
	}

	const TArray<FModioModID> PendingMods = GetPendingMods();

	if (TScriptInterface<IModioUIHasTextWidget> TotalInstallSizeTextWidgetInterface = GetTotalInstallSizeTextWidgetInterface())
	{
		FModioUnsigned64 TotalModSize = FModioUnsigned64(0);
		for (const FModioModInfo& Mod : Mods)
		{
			if (!PendingMods.Contains(Mod.ModId))
			{
				continue;
			}
			TotalModSize += Mod.FileInfo.FilesizeUncompressed;
		}

		IModioUIHasTextWidget::Execute_SetWidgetText(TotalInstallSizeTextWidgetInterface.GetObject(), UModioSDKLibrary::Filesize_ToString_Unsigned64(TotalModSize));
	}

	if (TScriptInterface<IModioUIHasTextWidget> UGCAlreadyInstalledTextWidgetInterface =
			GetUGCAlreadyInstalledTextWidgetInterface())
	{
		int32 AlreadyInstalled = 0;
		for (const FModioModInfo& Mod : Mods)
		{
			if (!PendingMods.Contains(Mod.ModId))
			{
				AlreadyInstalled++;
			}
		}

		IModioUIHasTextWidget::Execute_SetWidgetText(UGCAlreadyInstalledTextWidgetInterface.GetObject(), FText::AsNumber(AlreadyInstalled));
	}

	if (TScriptInterface<IModioUIHasTextWidget> UGCToInstallTextWidgetInterface = GetUGCToInstallTextWidgetInterface())
	{
		IModioUIHasTextWidget::Execute_SetWidgetText(UGCToInstallTextWidgetInterface.GetObject(),
													 FText::AsNumber(PendingMods.Num()));
	}

	UModioSubsystem* ModioSubsystem = GEngine->GetEngineSubsystem<UModioSubsystem>();
	if (!ensure(ModioSubsystem))
	{
		UE_LOG(ModioUICore, Error,
			   TEXT("UModioSessionModListDialog::OnModsLoaded_Implementation: Invalid ModioSubsystem"));
		return;
	}

	TMap<FModioModID, FModioModInfo> PurchasedMods = ModioSubsystem->QueryUserPurchasedMods();

	// Check if any mods are paid but unbought
	for (const FModioModInfo& Mod : Mods)
	{
		if (Mod.Price == FModioUnsigned64(0))
		{
			continue;
		}
		if (PurchasedMods.Contains(Mod.ModId))
		{
			continue;
		}

		UE_LOG(ModioUICore, Warning,
			   TEXT("UModioSessionModListDialog::OnModsLoaded_Implementation: Mod %s must be purchased"),
			   *Mod.ModId.ToString());
		SetError(true);
		break;
	}

	RefreshAppearance();
	ShowInstallInfoBar(true);
}

void UModioSessionModListDialog::SetLoadingIconEnabled_Implementation(bool bEnabled)
{
	if (UWidget* LoadingIconWidget = GetLoadingIconWidget())
	{
		LoadingIconWidget->SetVisibility(bEnabled ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
	}
}

UWidget* UModioSessionModListDialog::GetLoadingIconWidget_Implementation()
{
	// Implemented in blueprint
	return nullptr;
}

void UModioSessionModListDialog::SetNoUGCLabelEnabled_Implementation(bool bEnabled)
{
	if (UWidget* NoUGCLabelWidget = GetNoUGCLabelWidget())
	{
		NoUGCLabelWidget->SetVisibility(bEnabled ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
	}
}

UWidget* UModioSessionModListDialog::GetNoUGCLabelWidget_Implementation()
{
	// Implemented in blueprint
	return nullptr;
}

void UModioSessionModListDialog::NativeOnModManagementEvent(FModioModManagementEvent Event)
{
	IModioUIModManagementEventReceiver::NativeOnModManagementEvent(Event);

	if (Event.Status)
	{
		SetError(true);
	}

	RefreshAppearance();
}

TScriptInterface<IModioUIHasTextWidget> UModioSessionModListDialog::
	GetTotalInstallSizeTextWidgetInterface_Implementation()
{
	// Implemented in blueprint
	return nullptr;
}

TScriptInterface<IModioUIHasTextWidget> UModioSessionModListDialog::GetUGCToInstallTextWidgetInterface_Implementation()
{
	// Implemented in blueprint
	return nullptr;
}

TScriptInterface<IModioUIHasTextWidget> UModioSessionModListDialog::
	GetUGCAlreadyInstalledTextWidgetInterface_Implementation()
{
	// Implemented in blueprint
	return nullptr;
}
TScriptInterface<IModioUIImageDisplayWidget> UModioSessionModListDialog::
	GetInstallButtonIconImageWidgetInterface_Implementation()
{
	// Implemented in blueprint
	return nullptr;
}

void UModioSessionModListDialog::ShowInstallInfoBar_Implementation(bool bShow)
{
	// Implemented in blueprint
}

void UModioSessionModListDialog::SetError_Implementation(bool bInHasError)
{
	bHasError = bInHasError;

	if (TScriptInterface<IModioUIImageDisplayWidget> ErrorImageIcon = GetInstallButtonIconImageWidgetInterface())
	{
		IModioUIImageDisplayWidget::Execute_SetBrushDirectly(ErrorImageIcon.GetObject(),
															 bHasError ? InstallIconErrorBrush : InstallIconBrush);
	}
}
