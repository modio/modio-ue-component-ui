/*
 *  Copyright (C) 2026 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io UE Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue/blob/main/LICENSE>)
 *
 */

#include "UI/Components/ModTile/ModioDefaultSessionModTile.h"

#include "ModioSubsystem.h"
#include "ModioUISubsystem.h"
#include "UI/Interfaces/IModioUICommandMenu.h"
#include "UI/Interfaces/IModioUIHasTextWidget.h"
#include "UI/Interfaces/IModioUIImageDisplayWidget.h"
#include "UI/Templates/Default/Commands/ModioUIQueueSessionModInstallCommand.h"
#include "UI/Templates/Default/Commands/ModioUIReportModCommand.h"


void UModioDefaultSessionModTile::NativeConstruct()
{
	Super::NativeConstruct();
	IModioUIModManagementEventReceiver::Register<UModioDefaultSessionModTile>();
	IModioUIModSessionInstallQueueStateChangedReceiver::Register<UModioDefaultSessionModTile>();
}

void UModioDefaultSessionModTile::NativeDestruct()
{
	Super::NativeDestruct();
	IModioUIModManagementEventReceiver::Deregister<UModioDefaultSessionModTile>();
	IModioUIModSessionInstallQueueStateChangedReceiver::Deregister<UModioDefaultSessionModTile>();
}

void UModioDefaultSessionModTile::NativeSetDataSource(UObject* InDataSource)
{
	Super::NativeSetDataSource(InDataSource);

	if (!InDataSource || !InDataSource->GetClass()->ImplementsInterface(UModioModInfoUIDetails::StaticClass()))
	{
		return;
	}

	UModioUISubsystem* UISubsystem = GEngine->GetEngineSubsystem<UModioUISubsystem>();
	if (!UISubsystem)
	{
		return;
	}

	UModioSubsystem* ModioSubsystem = GEngine->GetEngineSubsystem<UModioSubsystem>();
	if (!ModioSubsystem)
	{
		return;
	}

	FModioModID ModID = IModioModInfoUIDetails::Execute_GetModID(InDataSource);

	SetErrorText(FText::GetEmpty());

	// This mod might not be free so check if we own it before enabling the tile
	TMap<FModioModID, FModioModInfo> UserPurchases = ModioSubsystem->QueryUserPurchasedMods();
	if (!UserPurchases.Contains(ModID))
	{
		// Not enabled while we check if this mod is free
		SetIsEnabled(false);
		ModioSubsystem->GetModInfoAsync(
			ModID, FOnGetModInfoDelegateFast::CreateWeakLambda(
					   this, [this, ModioSubsystem](FModioErrorCode ErrorCode, TOptional<FModioModInfo> ModInfo) {
						   SetIsEnabled(true);
						   if (ErrorCode)
						   {
							   SetErrorText(FText::FromString(ErrorCode.GetErrorMessage()));
							   UpdateModInstallState();
							   return;
						   }

						   if (!ModInfo.IsSet())
						   {
							   SetErrorText(FText::FromString(TEXT("Unknown Error")));
							   UpdateModInstallState();
							   return;
						   }

						   if (ModInfo->Price == FModioUnsigned64(0))
						   {
							   // Free
							   return;
						   }

						   // Not free and not owned
						   SetErrorText(ModMustBePurchasedText);
						   UpdateModInstallState();
					   }));
	}

	bool bQueuedSubscribe, bQueuedInstallTemp, bHasModState;
	EModioModState ModState;
	GetModState(bQueuedSubscribe, bQueuedInstallTemp, bHasModState, ModState);

	if (!bHasModState && !bQueuedSubscribe && !bQueuedInstallTemp)
	{
		// By default install to the temp set
		UISubsystem->QueueSessionModInstall(ModID, false);
	}

	UpdateModInstallState();
}

void UModioDefaultSessionModTile::PopulateExtraOptionsCommands_Implementation(TArray<UObject*>& Commands,
																			  UObject* Context)
{
	if (!Context || !Context->GetClass()->ImplementsInterface(UModioUIDataSourceWidget::StaticClass()))
	{
		return;
	}

	UObject* CommandContextDataSource = IModioUIDataSourceWidget::Execute_GetDataSource(Context);
	if (!CommandContextDataSource ||
		!CommandContextDataSource->GetClass()->ImplementsInterface(UModioModInfoUIDetails::StaticClass()))
	{
		return;
	}

	// Queue Session Mod Temp Install
	// Always shown
	UModioUIQueueSessionModInstallCommand* InstallTempCommand = NewObject<UModioUIQueueSessionModInstallCommand>();
	InstallTempCommand->bInstallToTempModSet = true;
	IModioUICommandObject::Execute_SetDataSource(InstallTempCommand, CommandContextDataSource);
	Commands.Add(InstallTempCommand);

	// Queue Session Mod Subscribe
	// Always shown
	UModioUIQueueSessionModInstallCommand* SubscribeCommand = NewObject<UModioUIQueueSessionModInstallCommand>();
	SubscribeCommand->bInstallToTempModSet = false;
	IModioUICommandObject::Execute_SetDataSource(SubscribeCommand, CommandContextDataSource);
	Commands.Add(SubscribeCommand);
}

TScriptInterface<IModioUIHasTextWidget> UModioDefaultSessionModTile::
	GetModInstallQueueStateTextWidgetInterface_Implementation()
{
	// Implemented in blueprint
	return nullptr;
}

TScriptInterface<IModioUIImageDisplayWidget> UModioDefaultSessionModTile::
	GetModInstallQueueStateImageWidgetInterface_Implementation()
{
	// Implemented in blueprint
	return nullptr;
}

TScriptInterface<IModioUIHasTextWidget> UModioDefaultSessionModTile::
	GetModInstallErrorTextWidgetInterface_Implementation()
{
	// Implemented in blueprint
	return nullptr;
}

void UModioDefaultSessionModTile::GetModState_Implementation(bool& bQueuedSubscribe, bool& bQueuedInstallTemp,
															 bool& bHasModState,
															 EModioModState& ModState)
{
	bQueuedSubscribe = false;
	bQueuedInstallTemp = false;
	bHasModState = false;
	ModState = EModioModState::Installed;

	UObject* ModDataSource = IModioUIDataSourceWidget::Execute_GetDataSource(this);
	if (!ensure(ModDataSource))
	{
		return;
	}

	UModioUISubsystem* UISubsystem = GEngine->GetEngineSubsystem<UModioUISubsystem>();
	if (!ensure(UISubsystem))
	{
		return;
	}

	UModioSubsystem* ModioSubsystem = GEngine->GetEngineSubsystem<UModioSubsystem>();
	if (!ensure(ModioSubsystem))
	{
		return;
	}

	const FModioModID ModID = IModioModInfoUIDetails::Execute_GetModID(ModDataSource);

	bQueuedSubscribe = UISubsystem->IsModQueuedForSessionSubscribe(ModID);
	bQueuedInstallTemp = UISubsystem->IsModQueuedForSessionTempInstall(ModID);

	TMap<FModioModID, FModioModCollectionEntry> UserInstallations = ModioSubsystem->QueryUserInstallations(false);
	TMap<FModioModID, FModioModCollectionEntry> TempInstallations = ModioSubsystem->QueryTempModSet();
	if (FModioModCollectionEntry* Entry = UserInstallations.Find(ModID))
	{
		ModState = Entry->GetModState();
		bHasModState = true;
		bQueuedSubscribe = true;
	}
	else if (FModioModCollectionEntry* TempEntry = TempInstallations.Find(ModID))
	{
		ModState = TempEntry->GetModState();
		bHasModState = true;
		bQueuedInstallTemp = true;
	}
}

void UModioDefaultSessionModTile::UpdateModInstallState_Implementation()
{
	bool bQueuedSubscribe, bQueuedInstallTemp, bHasModState;
	EModioModState ModState;
	GetModState(bQueuedSubscribe, bQueuedInstallTemp, bHasModState, ModState);

	FText NewText = FText::FromString(TEXT("Invalid State"));
	FSlateBrush NewBrush;
	ON_SCOPE_EXIT
	{
		if (TScriptInterface<IModioUIHasTextWidget> TextWidgetInterface = GetModInstallQueueStateTextWidgetInterface())
		{
			IModioUIHasTextWidget::Execute_SetWidgetText(TextWidgetInterface.GetObject(), NewText);
		}

		if (TScriptInterface<IModioUIImageDisplayWidget> ImageWidgetInterface =
				GetModInstallQueueStateImageWidgetInterface())
		{
			IModioUIImageDisplayWidget::Execute_SetBrushDirectly(ImageWidgetInterface.GetObject(), NewBrush);
		}

		bool bCanChangeOption = !bHasModState;
		if (UModioUISubsystem* ModioUISubsystem = GEngine->GetEngineSubsystem<UModioUISubsystem>())
		{
			bCanChangeOption &= !ModioUISubsystem->GetIsInstallingSessionQueuedMods();
		}
		SetCommandMenuButtonVisible(bCanChangeOption);	
	};

	bool bHasError = !GetErrorText().IsEmptyOrWhitespace();
	if (bHasError)
	{
		if (bQueuedInstallTemp)
		{
			NewText = ModErrorInstallTempText;
			NewBrush = ModErrorInstallTempBrush;
		}
		else
		{
			NewText = ModErrorSubscribeText;
			NewBrush = ModErrorSubscribeBrush;
		}
		return;
	}

	if (bHasModState)
	{		
		if (bQueuedInstallTemp)
		{
			NewText = ModInstallTempProgressTexts.Contains(ModState)
						  ? ModInstallTempProgressTexts[ModState]
						  : FText::FromString(TEXT("Unknown Install Temp State"));
			NewBrush = ModInstallTempProgressBrushes.Contains(ModState) ? ModInstallTempProgressBrushes[ModState]
																		: FSlateBrush();
		}
		else
		{
			NewText = ModSubscribeProgressTexts.Contains(ModState) ? ModSubscribeProgressTexts[ModState]
																   : FText::FromString(TEXT("Unknown Subscribe State"));
			NewBrush =
				ModSubscribeProgressBrushes.Contains(ModState) ? ModSubscribeProgressBrushes[ModState] : FSlateBrush();
		}
	}
	else
	{
		if (bQueuedSubscribe)
		{
			NewText = ModQueuedForSubscribeText;
			NewBrush = ModQueuedForSubscribeBrush;
		}
		else if (bQueuedInstallTemp)
		{
			NewText = ModQueuedForInstallTempText;
			NewBrush = ModQueuedForInstallTempBrush;
		}
	}
}

void UModioDefaultSessionModTile::NativeOnModSessionInstallQueueStateChanged(FModioModID ModID)
{
	IModioUIModSessionInstallQueueStateChangedReceiver::NativeOnModSessionInstallQueueStateChanged(ModID);

	UpdateModInstallState();
}

void UModioDefaultSessionModTile::SetCommandMenuButtonVisible_Implementation(bool bVisible)
{
	// Implemented in blueprint
}

void UModioDefaultSessionModTile::NativeOnModManagementEvent(FModioModManagementEvent Event)
{
	IModioUIModManagementEventReceiver::NativeOnModManagementEvent(Event);

	ON_SCOPE_EXIT
	{
		UpdateModInstallState();
	};

	UObject* ModDataSource = IModioUIDataSourceWidget::Execute_GetDataSource(this);
	if (!ModDataSource || !ModDataSource->GetClass()->ImplementsInterface(UModioModInfoUIDetails::StaticClass()))
	{
		return;
	}

	const FModioModID ModID = IModioModInfoUIDetails::Execute_GetModID(ModDataSource);
	if (ModID != Event.ID)
	{
		return;
	}

	if (Event.Status)
	{
		SetErrorText(FText::FromString(Event.Status.GetErrorMessage()));
	}
}

void UModioDefaultSessionModTile::SetErrorText_Implementation(const FText& ErrorText)
{
	if (TScriptInterface<IModioUIHasTextWidget> ErrorTextWidgetInterface = GetModInstallErrorTextWidgetInterface())
	{
		IModioUIHasTextWidget::Execute_SetWidgetText(ErrorTextWidgetInterface.GetObject(), ErrorText);

		if (UWidget* ErrorTextWidget = Cast<UWidget>(ErrorTextWidgetInterface.GetObject()))
		{
			ErrorTextWidget->SetVisibility(ErrorText.IsEmptyOrWhitespace() ? ESlateVisibility::Collapsed : ESlateVisibility::SelfHitTestInvisible);
		}
	}
}

FText UModioDefaultSessionModTile::GetErrorText_Implementation()
{
	if (TScriptInterface<IModioUIHasTextWidget> ErrorTextWidgetInterface = GetModInstallErrorTextWidgetInterface())
	{
		return IModioUIHasTextWidget::Execute_GetWidgetText(ErrorTextWidgetInterface.GetObject());
	}

	return FText::GetEmpty();
}
