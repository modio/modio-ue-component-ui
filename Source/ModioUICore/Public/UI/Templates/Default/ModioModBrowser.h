/*
 *  Copyright (C) 2024-2025 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io UE Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue/blob/main/LICENSE>)
 *
 */

#pragma once

#include "CoreMinimal.h"
#include "Types/ModioFilterParams.h"
#include "UI/Components/ModioUIComponentBase.h"
#include "UI/EventHandlers/IModioUIDialogDisplayEventReceiver.h"
#include "UI/EventHandlers/IModioUIModCollectionInfoReceiver.h"
#include "UI/EventHandlers/IModioUIModInfoReceiver.h"
#include "UI/EventHandlers/IModioUISubscriptionsChangedReceiver.h"
#include "UI/EventHandlers/IModioUITokenPackReceiver.h"
#include "UI/EventHandlers/IModioUIWalletBalanceUpdatedEventReceiver.h"
#include "UI/Interfaces/IModioUIClickableWidget.h"
#include "UI/Interfaces/IModioUICommandMenu.h"
#include "UI/Interfaces/IModioUIHasTextWidget.h"
#include "UI/Interfaces/IModioUIImageDisplayWidget.h"
#include "UI/Interfaces/IModioUIModCollectionListViewInterface.h"
#include "UI/Interfaces/IModioUIModListViewInterface.h"
#include "UI/Interfaces/IModioUIModTagSelector.h"
#include "UI/Interfaces/IModioUIObjectSelector.h"
#include "UI/Interfaces/IModioUIStringInputWidget.h"

#include "ModioModBrowser.generated.h"

UENUM(BlueprintType)
enum class EModioModBrowserState : uint8
{
	FeaturedView,
	ModsView,
	CollectionsView,
	LibraryView,
	WalletView
};

/**
 * A sort option that can be selected from the mod browser's sort menu
 */
USTRUCT(BlueprintType)
struct MODIOUICORE_API FModioSortOption
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "mod.io|UI|Mod Browser|Sort")
	FText DisplayName;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "mod.io|UI|Mod Browser|Sort")
	EModioSortFieldType SortField = EModioSortFieldType::DownloadsToday;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "mod.io|UI|Mod Browser|Sort")
	EModioSortDirection Direction = EModioSortDirection::Descending;
};

/**
 *
 */
UCLASS()
class MODIOUICORE_API UModioModBrowser : public UModioUIComponentBase,
										 public IModioUIModInfoReceiver,
										 public IModioUIModCollectionInfoReceiver,
										 public IModioUIDialogDisplayEventReceiver,
										 public IModioUIModTagSelector,
										 public IModioUIWalletBalanceUpdatedEventReceiver,
										 public IModioUISubscriptionsChangedReceiver,
										 public IModioUITokenPackReceiver
{
	GENERATED_BODY()

public:
	UModioModBrowser(const FObjectInitializer& ObjectInitializer);

	// Selects the sort option at Index, closes the sort menu and notifies Blueprint via OnSortOptionChanged
	void SelectSortOption(int32 Index);

protected:
	//~ Begin UUserWidget Interface
	virtual void NativePreConstruct() override;
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	//~ End UUserWidget Interface

	//~ Begin IModioUIModInfoReceiver Interface
	virtual void NativeOnListAllModsRequestCompleted(FString RequestIdentifier, FModioErrorCode ErrorCode,
													 TOptional<FModioModInfoList> List) override;
	//~ End IModioUIModInfoReceiver Interface

	//~ Begin IModioUIModCollectionInfoReceiver Interface
	virtual void NativeOnListModCollectionsRequestCompleted(FString RequestIdentifier, FModioErrorCode ErrorCode,
															TOptional<FModioModCollectionInfoList> List) override;
	//~ End IModioUIModCollectionInfoReceiver Interface

	//~ Begin IModioUIDialogDisplayEventReceiver Interface
	virtual void NativeOnDialogDisplayEvent(EModioUIDialogType DialogRequested, UObject* InDataSource) override;
	//~ End IModioUIDialogDisplayEventReceiver Interface

	//~ Begin IModioUIWalletBalanceUpdatedEventReceiver Interface
	virtual void NativeOnWalletBalanceUpdated(uint64 NewBalance) override;
	//~ End IModioUIWalletBalanceUpdatedEventReceiver Interface

	//~ Begin IModioUISubscriptionsChangedReceiver Interface
	virtual void NativeOnSubscriptionsChanged(FModioModID ModID, bool bNewSubscriptionState) override;
	//~ End IModioUISubscriptionsChangedReceiver Interface

	// Select preset filtered searches (Recent, Trending)
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Mod Browser|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIObjectSelector> GetPresetFilterSelectorWidget() const;
	// Select Library (user collection) View
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Mod Browser|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIClickableWidget> GetLibraryViewButtonWidget() const;
	// Select Library (user collection) View
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Mod Browser|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIClickableWidget> GetModCollectionsViewButtonWidget() const;

	UPROPERTY(BlueprintReadWrite, BlueprintSetter = SetCurrentView, EditAnywhere,
			  Category = "mod.io|UI|Mod Browser|State", meta = (BlueprintProtected))
	EModioModBrowserState CurrentView = EModioModBrowserState::FeaturedView;

	UFUNCTION(BlueprintSetter)
	void SetCurrentView(EModioModBrowserState NewView);

	//~ Begin IModioUITokenPackReceiver Interface
	virtual void NativeOnListAllTokenPacksRequestCompleted(FModioErrorCode ErrorCode,
														   TOptional<FModioTokenPackList> List) override;
	//~ End IModioUITokenPackReceiver Interface

	/**
	 * Called when the wallet view is shown but the platform store has no products available, after the platform's
	 * empty store message has been shown. Implement this to take the user out of the wallet view.
	 */
	UFUNCTION(BlueprintImplementableEvent, Category = "mod.io|UI|Mod Browser|Wallet", meta = (BlueprintProtected))
	void OnPlatformStoreEmpty();

	void SetWalletStoreBrowsing(bool bBrowsing);
	void ShowStoreEmptyIfNeeded();

	// Whether this widget currently holds a platform store browsing notification for the wallet view
	bool bNotifiedWalletStoreBrowsing = false;

	// Whether the last token pack request returned any products, unset until a request completes
	TOptional<bool> bTokenPacksAvailable;

	// Tab left and right across header buttons
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Mod Browser|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIClickableWidget> GetTabLeftButtonWidget() const;
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Mod Browser|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIClickableWidget> GetTabRightButtonWidget() const;

	UFUNCTION(BlueprintCallable, Category = "mod.io|UI|Mod Browser|Search and Filters", meta = (BlueprintProtected))
	void DecrementPresetFilterSelection();
	UFUNCTION(BlueprintCallable, Category = "mod.io|UI|Mod Browser|Search and Filters", meta = (BlueprintProtected))
	void IncrementPresetFilterSelection();

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Mod Browser|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIImageDisplayWidget> GetViewDescriptionImageWidget() const;
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Mod Browser|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIHasTextWidget> GetViewDescriptionTextWidget() const;

	// Expand search box and execute searching by string
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Mod Browser|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIClickableWidget> GetSearchButtonWidget() const;
	// String search input
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Mod Browser|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIStringInputWidget> GetSearchEditableTextBoxWidget() const;
	// Displayed after a string search has completed
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Mod Browser|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIHasTextWidget> GetSearchTextWidget() const;
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Mod Browser|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIClickableWidget> GetClearSearchButtonWidget() const;
	UPROPERTY(BlueprintReadWrite, Category = "mod.io|UI|Mod Browser|Search and Filters", Transient,
			  meta = (BlueprintProtected))
	FString StoredSearchString;

	// Display panel with tag categories to filter on
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Mod Browser|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIClickableWidget> GetFilterButtonWidget() const;
	// Store filter tags between pushing and popping of filter widget
	UPROPERTY(BlueprintReadOnly, Category = "mod.io|UI|Mod Browser|Search and Filters", Transient,
			  meta = (BlueprintProtected))
	TObjectPtr<UObject> StoredTagData;
	UPROPERTY(BlueprintReadOnly, Category = "mod.io|UI|Mod Browser|Search and Filters", Transient,
			  meta = (BlueprintProtected))
	TObjectPtr<UObject> StoredLibraryTagData;
	UPROPERTY(BlueprintReadOnly, Category = "mod.io|UI|Mod Browser|Search and Filters", Transient,
			  meta = (BlueprintProtected))
	TObjectPtr<UObject> StoredCollectionTagData;

	UFUNCTION(BlueprintCallable, Category = "mod.io|UI|Mod Browser|Search and Filters", meta = (BlueprintProtected))
	void InitializeTagData(UObject* InTagData);
	UFUNCTION(BlueprintCallable, Category = "mod.io|UI|Mod Browser|Search and Filters", meta = (BlueprintProtected))
	void InitializeLibraryTagData(UObject* InTagData);
	UFUNCTION(BlueprintCallable, Category = "mod.io|UI|Mod Browser|Search and Filters", meta = (BlueprintProtected))
	void InitializeCollectionTagData(UObject* InTagData);

	// Searching in Library View
	UFUNCTION(BlueprintCallable, Category = "mod.io|UI|Mod Browser|Search and Filters", meta = (BlueprintProtected))
	TArray<FModioModInfo> SearchLibraryWithStoredParams() const;
	UFUNCTION(BlueprintCallable, Category = "mod.io|UI|Mod Browser|Search and Filters", meta = (BlueprintProtected))
	TArray<FModioModInfo> SearchSubscriptionsAndInstallsWithStoredParams() const;
	UFUNCTION(BlueprintCallable, Category = "mod.io|UI|Mod Browser|Search and Filters", meta = (BlueprintProtected))
	TArray<FModioModInfo> SearchPurchasesWithStoredParams() const;
	TArray<FModioModInfo> FilterModArrayByTags(const TArray<FModioModInfo>& ModArray,
											   const TObjectPtr<UObject>& Tags) const;
	static bool ModIncludesTag(const FModioModInfo& Mod, const FString& Tag);
	UFUNCTION(BlueprintCallable, Category = "mod.io|UI|Mod Browser|Search and Filters", meta = (BlueprintProtected))
	static bool DoFilterParamsIncludeUserId(const FModioFilterParams& Params);

	// A placeholder button for future monetization features. Currently just displays user balance.
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Mod Browser|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIClickableWidget> GetWalletButtonWidget() const;

	// Grid of ModTiles. Updates based on search and filters
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Mod Browser|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIModListViewInterface> GetModTileViewWidget() const;

	// Grid of ModCollectionTiles. Updates based on search and filters
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Mod Browser|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIModCollectionListViewInterface> GetModCollectionTileViewWidget() const;

	// Close mod browser
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Mod Browser|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIClickableWidget> GetCloseBrowserButtonWidget() const;

	void HandleFocusChanging(const FFocusEvent& FocusEvent, const FWeakWidgetPath& FromWidgetPath,
							 const TSharedPtr<SWidget>& FromWidget, const FWidgetPath& ToWidgetPath,
							 const TSharedPtr<SWidget>& ToWidget);

	UFUNCTION(BlueprintImplementableEvent, Category = "mod.io|UI|Mod Browser|Widget Getters",
			  meta = (BlueprintProtected))
	void OnNavigationFocusChanged();

	virtual FReply NativeOnMouseMove(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	// Sort options listed in the sort menu. The first option is selected by default
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "mod.io|UI|Mod Browser|Sort", meta = (BlueprintProtected))
	TArray<FModioSortOption> SortOptions;

	UPROPERTY(BlueprintReadOnly, Category = "mod.io|UI|Mod Browser|Sort", Transient, meta = (BlueprintProtected))
	int32 SelectedSortOptionIndex = 0;

	// Popup menu listing the sort options, opened by OpenSortMenu
	UPROPERTY(BlueprintReadOnly, Category = "mod.io|UI|Mod Browser|Sort",
			  meta = (BindWidgetOptional, BlueprintProtected))
	TObjectPtr<UWidget> SortMenu;

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Mod Browser|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUICommandMenu> GetSortMenuWidget() const;

	// Widget whose label shows the selected sort option. The default implementation uses the widget named SortButton
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "mod.io|UI|Mod Browser|Widget Getters",
			  meta = (BlueprintProtected))
	TScriptInterface<IModioUIHasTextWidget> GetSortButtonLabelWidget() const;

	// Sets the sort button's label to the selected sort option's display name
	void UpdateSortButtonLabel();

	// Rebuilds and opens the sort menu
	UFUNCTION(BlueprintCallable, Category = "mod.io|UI|Mod Browser|Sort", meta = (BlueprintProtected))
	void OpenSortMenu();

	// Returns a copy of Params sorted by the currently selected sort option
	UFUNCTION(BlueprintPure, Category = "mod.io|UI|Mod Browser|Sort", meta = (BlueprintProtected))
	FModioFilterParams ApplySelectedSort(const FModioFilterParams& Params) const;

	// Called after the user selects a sort option. Implement this to re-run the search with ApplySelectedSort
	UFUNCTION(BlueprintImplementableEvent, Category = "mod.io|UI|Mod Browser|Sort", meta = (BlueprintProtected))
	void OnSortOptionChanged();

	UFUNCTION()
	void PopulateSortCommands(TArray<UObject*>& Commands, UObject* Context);
};