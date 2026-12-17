/*
 *  Copyright (C) 2026 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io UE Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue/blob/main/LICENSE>)
 *
 */

#include "UI/Templates/Default/Dialogs/ModioModContextualMenuDialog.h"

#include "ModioSubsystem.h"
#include "ModioUISubsystem.h"
#include "UI/Components/ComponentHelpers.h"
#include "UI/Interfaces/IModioModCollectionInfoUIDetails.h"
#include "UI/Interfaces/IModioModInfoUIDetails.h"
#include "UI/Templates/Default/Commands/ModioUIDisplayFilteredModCollectionsCommand.h"
#include "UI/Templates/Default/Commands/ModioUIDisplayFilteredModsCommand.h"
#include "UI/Templates/Default/Commands/ModioUIManageModSubscriptionCommand.h"
#include "UI/Templates/Default/Commands/ModioUIPrioritizeModCommand.h"
#include "UI/Templates/Default/Commands/ModioUIReportModCommand.h"
#include "UI/Templates/Default/Commands/ModioUIToggleModEnabledCommand.h"
#include "UI/Templates/Default/Commands/ModioUIViewModCollectionCommand.h"
#include "UI/Templates/Default/Commands/ModioUIViewModCommand.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(ModioModContextualMenuDialog)

void UModioModContextualMenuDialog::NativePreConstruct()
{
	Super::NativePreConstruct();

	IModioUISubscriptionsChangedReceiver::Register<UModioModContextualMenuDialog>();
	IModioUIModEnabledStateChangedReceiver::Register<UModioModContextualMenuDialog>();
	IModioUICollectionFollowStateChangedReceiver::Register<UModioModContextualMenuDialog>();

	if (UWidget* MenuWidget = ModioUI::GetInterfaceWidgetChecked(GetCommandMenuWidget()))
	{
		FModioCommandListBuilder CommandBuilderDelegate;
		CommandBuilderDelegate.BindUFunction(
			this, GET_FUNCTION_NAME_CHECKED_TwoParams(UModioModContextualMenuDialog, PopulateExtraOptionsCommands,
			                                          TArray<UObject*>&, UObject*));
		IModioUICommandMenu::Execute_AddCommandListBuilder(MenuWidget, CommandBuilderDelegate);
	}

	#if WITH_EDITORONLY_DATA
	if (IsDesignTime())
	{
		NativeSetDataSource(EditorDataSource);
	}
	#endif
}

void UModioModContextualMenuDialog::NativeSetDataSource(UObject* InDataSource)
{
	Super::NativeSetDataSource(InDataSource);
	DataSource = InDataSource;

	if (ModioUI::GetInterfaceWidgetAsDataSourceWidget(GetCommandMenuWidget()))
	{
		if (UWidget* MenuWidget = ModioUI::GetInterfaceWidgetChecked(GetCommandMenuWidget()))
		{
			IModioUIDataSourceWidget::Execute_SetDataSource(MenuWidget, InDataSource);
			IModioUICommandMenu::Execute_RebuildCommandList(MenuWidget);
		}
	}
}

void UModioModContextualMenuDialog::RebuildCommands()
{
	if (UWidget* MenuWidget = ModioUI::GetInterfaceWidgetChecked(GetCommandMenuWidget()))
	{
		IModioUICommandMenu::Execute_RebuildCommandList(MenuWidget);
	}
}

void UModioModContextualMenuDialog::NativeOnSubscriptionsChanged(FModioModID ModID, bool bNewSubscriptionState)
{
	// Route the event to BP
	IModioUISubscriptionsChangedReceiver::NativeOnSubscriptionsChanged(ModID, bNewSubscriptionState);

	RebuildCommands();
}

void UModioModContextualMenuDialog::NativeModEnabledStateChanged(FModioModID ModID, bool bNewEnabledState)
{
	// Route the event to BP
	IModioUIModEnabledStateChangedReceiver::NativeModEnabledStateChanged(ModID, bNewEnabledState);

	RebuildCommands();
}

void UModioModContextualMenuDialog::NativeOnCollectionFollowStateChanged(FModioModCollectionID ModCollectionID,
                                                                         bool bNewFollowState)
{
	// Route the event to BP
	IModioUICollectionFollowStateChangedReceiver::NativeOnCollectionFollowStateChanged(ModCollectionID,
		bNewFollowState);

	RebuildCommands();
}

void UModioModContextualMenuDialog::PopulateExtraOptionsCommands_Implementation(TArray<UObject*>& Commands,
	UObject* Context)
{
	if (!Context || !Context->GetClass()->ImplementsInterface(UModioUIDataSourceWidget::StaticClass()))
	{
		return;
	}

	UObject* CommandContextDataSource = IModioUIDataSourceWidget::Execute_GetDataSource(Context);
	if (!CommandContextDataSource)
	{
		return;
	}

	if (CommandContextDataSource->GetClass()->ImplementsInterface(UModioModInfoUIDetails::StaticClass()))
	{
		PopulateModCommands(Commands, CommandContextDataSource);
	}
	else if (CommandContextDataSource->GetClass()->ImplementsInterface(UModioModCollectionInfoUIDetails::StaticClass()))
	{
		PopulateModCollectionCommands(Commands, CommandContextDataSource);
	}
}

void UModioModContextualMenuDialog::PopulateModCommands(TArray<UObject*>& Commands, UObject* CommandContextDataSource)
{
	// Kept same as UModioDefaultModTile::PopulateExtraOptionsCommands
	// View Mod
	// Always shown
	UModioUIViewModCommand* ViewCommand = NewObject<UModioUIViewModCommand>();
	IModioUICommandObject::Execute_SetDataSource(ViewCommand, CommandContextDataSource);
	Commands.Add(ViewCommand);

	FModioModInfo ModInfo = IModioModInfoUIDetails::Execute_GetFullModInfo(CommandContextDataSource);
	if (UModioSubsystem* ModioSubsystem = GEngine->GetEngineSubsystem<UModioSubsystem>())
	{
		// Enable/Disable Mod
		// Only included if enable/disable feature is configured and user is subscribed
		if (UModioUISubsystem* UISubsystem = GEngine->GetEngineSubsystem<UModioUISubsystem>())
		{
			if (UISubsystem->IsUGCFeatureEnabled(EModioUIFeatureFlags::ModEnableDisable))
			{
				if (ModioSubsystem->QueryUserInstallations(true).Contains(ModInfo.ModId))
				{
					UModioUIToggleModEnabledCommand* ToggleCommand = NewObject<UModioUIToggleModEnabledCommand>();
					IModioUICommandObject::Execute_SetDataSource(ToggleCommand, CommandContextDataSource);
					Commands.Add(ToggleCommand);
				}
			}
		}
		// Prioritize mod
		// Only available if mod is subscribed and pending install or update
		TMap<FModioModID, FModioModCollectionEntry> UserSubscriptions = ModioSubsystem->QueryUserSubscriptions();
		if (UserSubscriptions.Contains(ModInfo.ModId))
		{
			if (UserSubscriptions[ModInfo.ModId].GetModState() == EModioModState::InstallationPending ||
			    UserSubscriptions[ModInfo.ModId].GetModState() == EModioModState::UpdatePending)
			{
				UModioUIPrioritizeModCommand* PrioritizeCommand = NewObject<UModioUIPrioritizeModCommand>();
				IModioUICommandObject::Execute_SetDataSource(PrioritizeCommand, CommandContextDataSource);
				Commands.Add(PrioritizeCommand);
			}
		}
	}
	// Subscribe/Unsubscribe
	// Available for purchased mods or if monetization is disabled
	{
		UModioSubsystem* Subsystem = GEngine->GetEngineSubsystem<UModioSubsystem>();
		if (Subsystem && (ModInfo.Price == 0 || Subsystem->QueryUserPurchasedMods().Contains(ModInfo.ModId)))
		{
			UModioUIManageModSubscriptionCommand* ManageSubCommand = NewObject<UModioUIManageModSubscriptionCommand>();
			IModioUICommandObject::Execute_SetDataSource(ManageSubCommand, CommandContextDataSource);
			Commands.Add(ManageSubCommand);
		}
	}
	// More from this creator
	// Always shown
	UModioUIDisplayFilteredModsCommand* DisplayMoreCommand = NewObject<UModioUIDisplayFilteredModsCommand>();
	IModioUICommandObject::Execute_SetDataSource(DisplayMoreCommand, CommandContextDataSource);
	FModioFilterParams CommandParams;
	CommandParams.MatchingAuthor(ModInfo.ProfileSubmittedBy.UserId);
	if (UModioUISubsystem* UISubsystem = GEngine->GetEngineSubsystem<UModioUISubsystem>())
	{
		if (UISubsystem->IsUGCFeatureEnabled(EModioUIFeatureFlags::Monetization))
		{
			CommandParams.RevenueType(EModioRevenueFilterType::FreeAndPaid);
		}
	}
	DisplayMoreCommand->SetFilterParams(CommandParams);
	DisplayMoreCommand->SetDisplayStringKey("MoreFromCreator");
	Commands.Add(DisplayMoreCommand);
	// Report Mod
	// Always shown
	UModioUIReportModCommand* ReportCommand = NewObject<UModioUIReportModCommand>();
	IModioUICommandObject::Execute_SetDataSource(ReportCommand, CommandContextDataSource);
	Commands.Add(ReportCommand);
}

void UModioModContextualMenuDialog::PopulateModCollectionCommands(TArray<UObject*>& Commands,
                                                                  UObject* CommandContextDataSource)
{
	// Kept same as UModioDefaultModCollectionTile::PopulateExtraOptionsCommands
	FModioModCollectionInfo ModCollectionInfo =
		IModioModCollectionInfoUIDetails::Execute_GetFullModCollectionInfo(CommandContextDataSource);

	// View Collection
	UModioUIViewModCollectionCommand* ViewCommand = NewObject<UModioUIViewModCollectionCommand>();
	IModioUICommandObject::Execute_SetDataSource(ViewCommand, CommandContextDataSource);
	Commands.Add(ViewCommand);

	// Follow / Unfollow Collection
	// Awaiting backend changes

	// More from curator
	UModioUIDisplayFilteredModCollectionsCommand* MoreFromCuratorCommand =
		NewObject<UModioUIDisplayFilteredModCollectionsCommand>();
	IModioUICommandObject::Execute_SetDataSource(MoreFromCuratorCommand, CommandContextDataSource);
	MoreFromCuratorCommand->SetFilterParams(
		FModioFilterParams().MatchingAuthor(ModCollectionInfo.ProfileSubmittedBy.UserId));
	MoreFromCuratorCommand->SetDisplayStringKey("MoreFromCurator");
	Commands.Add(MoreFromCuratorCommand);

	// Report Collection
	// Awaiting implementation in native SDK
}

TScriptInterface<IModioUICommandMenu> UModioModContextualMenuDialog::GetCommandMenuWidget_Implementation() const
{
	return nullptr;
}

TScriptInterface<IModioUIClickableWidget> UModioModContextualMenuDialog::GetCloseButtonWidget_Implementation() const
{
	return nullptr;
}