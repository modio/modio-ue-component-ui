/*
 *  Copyright (C) 2024 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io UE Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue/blob/main/LICENSE>)
 *
 */

#include "UI/Templates/Default/ModioModBrowser.h"

#include "ModioSubsystem.h"
#include "ModioUISubsystem.h"
#include "Framework/Application/SlateApplication.h"
#include "Internationalization/StringTableRegistry.h"
#include "UI/Components/ComponentHelpers.h"
#include "UI/Interfaces/IModioToggleableWidget.h"
#include "UI/Interfaces/IModioModCollectionInfoUIDetails.h"
#include "UI/Interfaces/IModioUIModCollectionListViewInterface.h"
#include "UI/Templates/Default/Commands/ModioUISortModsCommand.h"
#include "UI/Templates/Default/Dialogs/ModioModDetailsDialog.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(ModioModBrowser)

namespace ModioModBrowserSort
{
	FModioSortOption MakeSortOption(const TCHAR* Key, EModioSortFieldType SortField)
	{
		FModioSortOption Option;
		Option.DisplayName = FText::FromStringTable(
			TEXT("/ModioComponentUI/UI/Data/ST_ModioModBrowserDefaultText.ST_ModioModBrowserDefaultText"), Key);
		Option.SortField = SortField;
		Option.Direction = EModioSortDirection::Descending;
		return Option;
	}
} // namespace ModioModBrowserSort

UModioModBrowser::UModioModBrowser(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	using namespace ModioModBrowserSort;
	SortOptions = {MakeSortOption(TEXT("SortTrending"), EModioSortFieldType::DownloadsToday),
				   MakeSortOption(TEXT("SortPopular"), EModioSortFieldType::DownloadsTotal),
				   MakeSortOption(TEXT("SortRecent"), EModioSortFieldType::DateMarkedLive),
				   MakeSortOption(TEXT("SortLastUpdated"), EModioSortFieldType::DateUpdated),
				   MakeSortOption(TEXT("SortSubscriptions"), EModioSortFieldType::SubscriberCount)};
}

void UModioModBrowser::NativePreConstruct()
{
	Super::NativePreConstruct();

	if (UWidget* MenuWidget = ModioUI::GetInterfaceWidgetChecked(GetSortMenuWidget()))
	{
		FModioCommandListBuilder SortCommandBuilderDelegate;
		SortCommandBuilderDelegate.BindUFunction(
			this, GET_FUNCTION_NAME_CHECKED_TwoParams(UModioModBrowser, PopulateSortCommands, TArray<UObject*>&,
													  UObject*));
		IModioUICommandMenu::Execute_AddCommandListBuilder(MenuWidget, SortCommandBuilderDelegate);
	}
	UpdateSortButtonLabel();

	IModioUIModInfoReceiver::Register<UModioModBrowser>(EModioUIModInfoEventType::ListAllMods);
	IModioUIModCollectionInfoReceiver::Register<UModioModBrowser>(
		EModioUIModCollectionInfoEventType::ListAllModCollections);
	IModioUIDialogDisplayEventReceiver::Register<UModioModBrowser>();
	IModioUIWalletBalanceUpdatedEventReceiver::Register<UModioModBrowser>();
	IModioUISubscriptionsChangedReceiver::Register<UModioModBrowser>();
	IModioUIModCollectionInfoReceiver::Register<UModioModBrowser>(
		EModioUIModCollectionInfoEventType::ListAllModCollections);
	IModioUITokenPackReceiver::Register<UModioModBrowser>(EModioUITokenPackEventType::ListAllTokenPacks);
}

void UModioModBrowser::NativeConstruct()
{
	Super::NativeConstruct();

	FSlateApplication::Get().OnFocusChanging().AddUObject(this, &UModioModBrowser::HandleFocusChanging);

	UModioUISubsystem* UISubsystem = GEngine->GetEngineSubsystem<UModioUISubsystem>();
	if (UISubsystem)
	{
		// Tag displays use the tag options to leave out hidden tags
		UISubsystem->GetTagOptionsListAsync();
	}
	if (UISubsystem && UISubsystem->IsUGCFeatureEnabled(EModioUIFeatureFlags::Monetization))
	{
		UISubsystem->RequestListAllTokenPacks();
		if (UISubsystem->IsUGCFeatureEnabled(EModioUIFeatureFlags::FiatMonetization))
		{
			UISubsystem->NotifyPlatformStoreBrowsing(true);
		}
	}
}

void UModioModBrowser::NativeDestruct()
{
	UModioUISubsystem* UISubsystem = GEngine->GetEngineSubsystem<UModioUISubsystem>();
	if (UISubsystem && UISubsystem->IsUGCFeatureEnabled(EModioUIFeatureFlags::FiatMonetization)) 
	{
		UISubsystem->NotifyPlatformStoreBrowsing(false);
	}

	SetWalletStoreBrowsing(false);

	FSlateApplication::Get().OnFocusChanging().RemoveAll(this);

	Super::NativeDestruct();
}

void UModioModBrowser::SetCurrentView(EModioModBrowserState NewView)
{
	const bool bWasWalletView = CurrentView == EModioModBrowserState::WalletView;
	CurrentView = NewView;
	const bool bIsWalletView = CurrentView == EModioModBrowserState::WalletView;

	if (bWasWalletView == bIsWalletView)
	{
		return;
	}

	// The wallet view lists platform store products, so the platform must know the user is browsing them (e.g. PS5
	// requires the PlayStation Store icon to be shown during in-game browsing)
	SetWalletStoreBrowsing(bIsWalletView);

	if (bIsWalletView)
	{
		ShowStoreEmptyIfNeeded();
	}
}

void UModioModBrowser::NativeOnListAllTokenPacksRequestCompleted(FModioErrorCode ErrorCode,
																 TOptional<FModioTokenPackList> List)
{
	IModioUITokenPackReceiver::NativeOnListAllTokenPacksRequestCompleted(ErrorCode, List);

	bTokenPacksAvailable = !ErrorCode && List.IsSet() && List->GetRawList().Num() > 0;

	if (CurrentView == EModioModBrowserState::WalletView)
	{
		ShowStoreEmptyIfNeeded();
	}
}

void UModioModBrowser::SetWalletStoreBrowsing(bool bBrowsing)
{
	if (bNotifiedWalletStoreBrowsing == bBrowsing)
	{
		return;
	}

	UModioUISubsystem* UISubsystem = GEngine->GetEngineSubsystem<UModioUISubsystem>();
	if (!UISubsystem || !UISubsystem->IsUGCFeatureEnabled(EModioUIFeatureFlags::Monetization))
	{
		return;
	}

	bNotifiedWalletStoreBrowsing = bBrowsing;
	UISubsystem->NotifyPlatformStoreBrowsing(bBrowsing);
}

void UModioModBrowser::ShowStoreEmptyIfNeeded()
{
	if (!bTokenPacksAvailable.IsSet() || bTokenPacksAvailable.GetValue())
	{
		return;
	}

	UModioUISubsystem* UISubsystem = GEngine->GetEngineSubsystem<UModioUISubsystem>();
	if (!UISubsystem || !UISubsystem->IsUGCFeatureEnabled(EModioUIFeatureFlags::Monetization))
	{
		return;
	}

	// Only leave the wallet view on platforms that have an empty store message (e.g. PS5 R5051), so the user knows
	// why. Other platforms keep showing the empty wallet view as before.
	if (UISubsystem->RequestShowPlatformStoreEmptyMessage())
	{
		OnPlatformStoreEmpty();
	}
}

void UModioModBrowser::HandleFocusChanging(const FFocusEvent& FocusEvent, const FWeakWidgetPath& FromWidgetPath,
	const TSharedPtr<SWidget>& FromWidget, const FWidgetPath& ToWidgetPath,
	const TSharedPtr<SWidget>& ToWidget)
{
	if (FocusEvent.GetCause() != EFocusCause::Navigation)
	{
		return;
	}

	const TSharedPtr<SWidget> BrowserWidget = GetCachedWidget();
	if (BrowserWidget.IsValid() && ToWidgetPath.ContainsWidget(BrowserWidget.Get()))
	{
		OnNavigationFocusChanged();
	}

	UModioUISubsystem* ModioUISubsystem = GEngine->GetEngineSubsystem<UModioUISubsystem>();
	if (!ModioUISubsystem)
	{
		return;
	}

	ModioUISubsystem->NotifyInputModeChange(EModioUIInputMode::Navigation);
}

void UModioModBrowser::NativeOnListAllModsRequestCompleted(FString RequestIdentifier, FModioErrorCode ErrorCode,
														   TOptional<FModioModInfoList> List)
{
	IModioUIModInfoReceiver::NativeOnListAllModsRequestCompleted(RequestIdentifier, ErrorCode, List);

	if (CurrentView == EModioModBrowserState::LibraryView)
	{
		UE_LOG(ModioUICore, Verbose,
			   TEXT("Library view, used to display local mods, is not expected to be"
					" populated by the ListAllMods request. Ignoring."));
		return;
	}

	if (ErrorCode || !List.IsSet())
	{
		return;
	}
	if (ModioUI::GetInterfaceWidgetChecked(GetModTileViewWidget()))
	{
		IModioUIModListViewInterface::Execute_SetModsFromModInfoList(GetModTileViewWidget().GetObject(),
																	 List.GetValue(), false);
	}
}

void UModioModBrowser::NativeOnListModCollectionsRequestCompleted(FString RequestIdentifier, FModioErrorCode ErrorCode,
																  TOptional<FModioModCollectionInfoList> List)
{
	IModioUIModCollectionInfoReceiver::NativeOnListModCollectionsRequestCompleted(RequestIdentifier, ErrorCode, List);

	if (CurrentView == EModioModBrowserState::LibraryView)
	{
		UE_LOG(ModioUICore, Verbose,
			   TEXT("Library view, used to display local mods, is not expected to be"
					" populated by the ListModCollections request. Ignoring."));
		return;
	}

	if (ErrorCode || !List.IsSet())
	{
		return;
	}
	if (ModioUI::GetInterfaceWidgetChecked(GetModCollectionTileViewWidget()))
	{
		IModioUIModCollectionListViewInterface::Execute_SetModCollectionFromModCollectionInfoList(
			GetModCollectionTileViewWidget().GetObject(), List.GetValue(), false);
	}
}

void UModioModBrowser::NativeOnDialogDisplayEvent(EModioUIDialogType DialogRequested, UObject* InDataSource)
{
	IModioUIDialogDisplayEventReceiver::NativeOnDialogDisplayEvent(DialogRequested, InDataSource);
}

void UModioModBrowser::NativeOnWalletBalanceUpdated(uint64 NewBalance)
{
	IModioUIWalletBalanceUpdatedEventReceiver::NativeOnWalletBalanceUpdated(NewBalance);
}

void UModioModBrowser::NativeOnSubscriptionsChanged(FModioModID ModID, bool bNewSubscriptionState)
{
	IModioUISubscriptionsChangedReceiver::NativeOnSubscriptionsChanged(ModID, bNewSubscriptionState);
}

void UModioModBrowser::InitializeTagData(UObject* InTagData)
{
	if (!InTagData || !(InTagData->GetClass()->ImplementsInterface(UModioUIModTagSelector::StaticClass())) ||
		!(InTagData->GetClass()->ImplementsInterface(UModioUIDataSourceWidget::StaticClass())))
	{
		checkf(false, TEXT("UObject passed to InitializeTagData should implement both IUModioUIModTagSelector and "
						   "IModioUIDataSourceWidget interfaces"));
		return;
	}
	if (!StoredTagData)
	{
		StoredTagData = InTagData;

		if (GetFilterButtonWidget().GetObject() && GetFilterButtonWidget().GetObject()->GetClass()->ImplementsInterface(
													   UModioUIDataSourceWidget::StaticClass()))
		{
			Execute_SetDataSource(GetFilterButtonWidget().GetObject(), StoredTagData);
		}
	}
}

void UModioModBrowser::InitializeLibraryTagData(UObject* InTagData)
{
	if (!InTagData || !(InTagData->GetClass()->ImplementsInterface(UModioUIModTagSelector::StaticClass())) ||
		!(InTagData->GetClass()->ImplementsInterface(UModioUIDataSourceWidget::StaticClass())))
	{
		checkf(false, TEXT("UObject passed to InitializeTagData should implement both IUModioUIModTagSelector and "
						   "IModioUIDataSourceWidget interfaces"));
		return;
	}
	if (!StoredLibraryTagData)
	{
		StoredLibraryTagData = InTagData;

		if (GetFilterButtonWidget().GetObject() && GetFilterButtonWidget().GetObject()->GetClass()->ImplementsInterface(
													   UModioUIDataSourceWidget::StaticClass()))
		{
			Execute_SetDataSource(GetFilterButtonWidget().GetObject(), StoredLibraryTagData);
		}
	}
}

void UModioModBrowser::InitializeCollectionTagData(UObject* InTagData)
{
	if (!InTagData || !(InTagData->GetClass()->ImplementsInterface(UModioUIModTagSelector::StaticClass())) ||
		!(InTagData->GetClass()->ImplementsInterface(UModioUIDataSourceWidget::StaticClass())))
	{
		checkf(false,
			   TEXT("UObject passed to InitializeCollectionTagData should implement both IUModioUIModTagSelector and "
					"IModioUIDataSourceWidget interfaces"));
		return;
	}
	if (!StoredCollectionTagData)
	{
		StoredCollectionTagData = InTagData;

		if (GetFilterButtonWidget().GetObject() && GetFilterButtonWidget().GetObject()->GetClass()->ImplementsInterface(
													   UModioUIDataSourceWidget::StaticClass()))
		{
			Execute_SetDataSource(GetFilterButtonWidget().GetObject(), StoredCollectionTagData);
		}
	}
}

TArray<FModioModInfo> UModioModBrowser::SearchLibraryWithStoredParams() const
{
	if (UModioUISubsystem* UISubsystem = GEngine->GetEngineSubsystem<UModioUISubsystem>())
	{
		if (!UISubsystem->IsUGCFeatureEnabled(EModioUIFeatureFlags::Monetization))
		{
			return SearchSubscriptionsAndInstallsWithStoredParams();
		}
	}
	TArray<FModioModInfo> SearchResults;
	if (UModioSubsystem* Subsystem = GEngine->GetEngineSubsystem<UModioSubsystem>())
	{
		// Library View includes user subscriptions, system installations, and user purchases
		TMap<FModioModID, FModioModInfo> LibraryMods;
		TMap<FModioModID, FModioModCollectionEntry> SubscriptionsAndInstalls = Subsystem->QueryUserSubscriptions();
		SubscriptionsAndInstalls.Append(Subsystem->QuerySystemInstallations());
		for (auto& Entry : SubscriptionsAndInstalls)
		{
			LibraryMods.Add(Entry.Key, Entry.Value.GetModProfile());
		}
		LibraryMods.Append(Subsystem->QueryUserPurchasedMods());
		// Filter by stored search string and selected tags (if applicable)
		for (auto& Mod : LibraryMods)
		{
			if (!StoredSearchString.IsEmpty())
			{
				if (Mod.Value.ProfileName.Contains(StoredSearchString))
				{
					SearchResults.Add(Mod.Value);
				}
			}
			else
			{
				SearchResults.Add(Mod.Value);
			}
		}
		return FilterModArrayByTags(SearchResults, StoredLibraryTagData);
	}
	return SearchResults;
}

TArray<FModioModInfo> UModioModBrowser::SearchSubscriptionsAndInstallsWithStoredParams() const
{
	TArray<FModioModInfo> SearchResults;
	if (UModioSubsystem* Subsystem = GEngine->GetEngineSubsystem<UModioSubsystem>())
	{
		TMap<FModioModID, FModioModCollectionEntry> SubscriptionsAndInstalls = Subsystem->QueryUserSubscriptions();
		SubscriptionsAndInstalls.Append(Subsystem->QuerySystemInstallations());

		for (auto& Mod : SubscriptionsAndInstalls)
		{
			if (!StoredSearchString.IsEmpty())
			{
				if (Mod.Value.GetModProfile().ProfileName.Contains(StoredSearchString))
				{
					SearchResults.Add(Mod.Value.GetModProfile());
				}
			}
			else
			{
				SearchResults.Add(Mod.Value.GetModProfile());
			}
		}
		return FilterModArrayByTags(SearchResults, StoredLibraryTagData);
	}
	return SearchResults;
}

TArray<FModioModInfo> UModioModBrowser::SearchPurchasesWithStoredParams() const
{
	TArray<FModioModInfo> SearchResults;
	if (UModioUISubsystem* UISubsystem = GEngine->GetEngineSubsystem<UModioUISubsystem>())
	{
		if (!UISubsystem->IsUGCFeatureEnabled(EModioUIFeatureFlags::Monetization))
		{
			return SearchResults;
		}
	}
	if (UModioSubsystem* Subsystem = GEngine->GetEngineSubsystem<UModioSubsystem>())
	{
		for (auto& Mod : Subsystem->QueryUserPurchasedMods())
		{
			if (!StoredSearchString.IsEmpty())
			{
				if (Mod.Value.ProfileName.Contains(StoredSearchString))
				{
					SearchResults.Add(Mod.Value);
				}
			}
			else
			{
				SearchResults.Add(Mod.Value);
			}
		}
		return FilterModArrayByTags(SearchResults, StoredLibraryTagData);
	}
	return SearchResults;
}

TArray<FModioModInfo> UModioModBrowser::FilterModArrayByTags(const TArray<FModioModInfo>& ModArray,
															 const TObjectPtr<UObject>& Tags) const
{
	if (Tags && Tags->GetClass()->ImplementsInterface(UModioUIModTagSelector::StaticClass()))
	{
		TArray<FString> SelectedTags = Execute_GetSelectedTags(Tags);

		// Early out if there are no selected tags to filter on
		if (SelectedTags.IsEmpty())
		{
			return ModArray;
		}

		TArray<FModioModInfo> ModListByTag;
		for (const FModioModInfo& Mod : ModArray)
		{
			// All selected tags must be present for the mod to be included
			bool bAllTagsMatch = true;
			for (FString& SelectedTag : SelectedTags)
			{
				if (!ModIncludesTag(Mod, SelectedTag))
				{
					bAllTagsMatch = false;
					break;
				}
			}
			if (bAllTagsMatch)
			{
				ModListByTag.Add(Mod);
			}
		}
		return ModListByTag;
	}
	return ModArray;
}

bool UModioModBrowser::ModIncludesTag(const FModioModInfo& Mod, const FString& Tag)
{
	for (const FModioModTag& ModTag : Mod.Tags)
	{
		if (ModTag.Tag == Tag)
		{
			return true;
		}
	}
	return false;
}

bool UModioModBrowser::DoFilterParamsIncludeUserId(const FModioFilterParams& Params)
{
	return !Params.AuthorUserIds.IsEmpty();
}

void UModioModBrowser::DecrementPresetFilterSelection()
{
	if (ModioUI::GetInterfaceWidgetChecked(GetPresetFilterSelectorWidget()))
	{
		int32 CurrentSelection =
			IModioUIObjectSelector::Execute_GetSingleSelectionIndex(GetPresetFilterSelectorWidget().GetObject());

		if (CurrentSelection > 0)
		{
			IModioUIObjectSelector::Execute_SetSingleSelectionByIndex(GetPresetFilterSelectorWidget().GetObject(),
																	  CurrentSelection - 1, true);
		}
	}
}

void UModioModBrowser::IncrementPresetFilterSelection()
{
	if (ModioUI::GetInterfaceWidgetChecked(GetPresetFilterSelectorWidget()))
	{
		int32 CurrentSelection =
			IModioUIObjectSelector::Execute_GetSingleSelectionIndex(GetPresetFilterSelectorWidget().GetObject());

		if (CurrentSelection <
			IModioUIObjectSelector::Execute_GetNumEntries(GetPresetFilterSelectorWidget().GetObject()) - 1)
		{
			IModioUIObjectSelector::Execute_SetSingleSelectionByIndex(GetPresetFilterSelectorWidget().GetObject(),
																	  CurrentSelection + 1, true);
		}
	}
}

TScriptInterface<IModioUIImageDisplayWidget> UModioModBrowser::GetViewDescriptionImageWidget_Implementation() const
{
	return nullptr;
}

TScriptInterface<IModioUIHasTextWidget> UModioModBrowser::GetViewDescriptionTextWidget_Implementation() const
{
	return nullptr;
}

TScriptInterface<IModioUIClickableWidget> UModioModBrowser::GetLibraryViewButtonWidget_Implementation() const
{
	return nullptr;
}

TScriptInterface<IModioUIClickableWidget> UModioModBrowser::GetModCollectionsViewButtonWidget_Implementation() const
{
	return nullptr;
}

TScriptInterface<IModioUIObjectSelector> UModioModBrowser::GetPresetFilterSelectorWidget_Implementation() const
{
	return nullptr;
}

TScriptInterface<IModioUIClickableWidget> UModioModBrowser::GetSearchButtonWidget_Implementation() const
{
	return nullptr;
}

TScriptInterface<IModioUIStringInputWidget> UModioModBrowser::GetSearchEditableTextBoxWidget_Implementation() const
{
	return nullptr;
}

TScriptInterface<IModioUIClickableWidget> UModioModBrowser::GetFilterButtonWidget_Implementation() const
{
	return nullptr;
}

TScriptInterface<IModioUIClickableWidget> UModioModBrowser::GetWalletButtonWidget_Implementation() const
{
	return nullptr;
}

TScriptInterface<IModioUIModListViewInterface> UModioModBrowser::GetModTileViewWidget_Implementation() const
{
	return nullptr;
}

TScriptInterface<IModioUIModCollectionListViewInterface> UModioModBrowser::
	GetModCollectionTileViewWidget_Implementation() const
{
	return nullptr;
}

TScriptInterface<IModioUIHasTextWidget> UModioModBrowser::GetSearchTextWidget_Implementation() const
{
	return nullptr;
}

TScriptInterface<IModioUIClickableWidget> UModioModBrowser::GetClearSearchButtonWidget_Implementation() const
{
	return nullptr;
}

TScriptInterface<IModioUIClickableWidget> UModioModBrowser::GetTabLeftButtonWidget_Implementation() const
{
	return nullptr;
}

TScriptInterface<IModioUIClickableWidget> UModioModBrowser::GetTabRightButtonWidget_Implementation() const
{
	return nullptr;
}

TScriptInterface<IModioUIClickableWidget> UModioModBrowser::GetCloseBrowserButtonWidget_Implementation() const
{
	return nullptr;
}

FReply UModioModBrowser::NativeOnMouseMove(const FGeometry& InGeometry,
	const FPointerEvent& InMouseEvent)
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

TScriptInterface<IModioUICommandMenu> UModioModBrowser::GetSortMenuWidget_Implementation() const
{
	return SortMenu.Get();
}

TScriptInterface<IModioUIHasTextWidget> UModioModBrowser::GetSortButtonLabelWidget_Implementation() const
{
	UWidget* SortButtonWidget = GetWidgetFromName(TEXT("SortButton"));
	if (SortButtonWidget && SortButtonWidget->GetClass()->ImplementsInterface(UModioUIHasTextWidget::StaticClass()))
	{
		return SortButtonWidget;
	}
	return nullptr;
}

void UModioModBrowser::UpdateSortButtonLabel()
{
	if (!SortOptions.IsValidIndex(SelectedSortOptionIndex))
	{
		return;
	}
	if (UWidget* LabelWidget = ModioUI::GetInterfaceWidgetChecked(GetSortButtonLabelWidget()))
	{
		IModioUIHasTextWidget::Execute_SetWidgetText(LabelWidget, SortOptions[SelectedSortOptionIndex].DisplayName);
	}
}

void UModioModBrowser::OpenSortMenu()
{
	if (UWidget* MenuWidget = ModioUI::GetInterfaceWidgetChecked(GetSortMenuWidget()))
	{
		IModioUICommandMenu::Execute_RebuildCommandList(MenuWidget);
		if (MenuWidget->GetClass()->ImplementsInterface(UModioToggleableWidget::StaticClass()))
		{
			IModioToggleableWidget::Execute_Open(MenuWidget, false, true);
		}
	}
}

void UModioModBrowser::SelectSortOption(int32 Index)
{
	if (!SortOptions.IsValidIndex(Index))
	{
		return;
	}

	if (UWidget* MenuWidget = ModioUI::GetInterfaceWidgetChecked(GetSortMenuWidget()))
	{
		if (MenuWidget->GetClass()->ImplementsInterface(UModioToggleableWidget::StaticClass()))
		{
			IModioToggleableWidget::Execute_Close(MenuWidget);
		}
	}

	SelectedSortOptionIndex = Index;
	UpdateSortButtonLabel();
	OnSortOptionChanged();
}

FModioFilterParams UModioModBrowser::ApplySelectedSort(const FModioFilterParams& Params) const
{
	FModioFilterParams SortedParams = Params;
	if (SortOptions.IsValidIndex(SelectedSortOptionIndex))
	{
		const FModioSortOption& Option = SortOptions[SelectedSortOptionIndex];
		SortedParams.SortBy(Option.SortField, Option.Direction);
	}
	return SortedParams;
}

void UModioModBrowser::PopulateSortCommands(TArray<UObject*>& Commands, UObject* Context)
{
	for (int32 Index = 0; Index < SortOptions.Num(); ++Index)
	{
		UModioUISortModsCommand* SortCommand = NewObject<UModioUISortModsCommand>();
		IModioUICommandObject::Execute_SetDataSource(SortCommand, this);
		SortCommand->SetSortOption(Index, SortOptions[Index].DisplayName);
		Commands.Add(SortCommand);
	}
}
