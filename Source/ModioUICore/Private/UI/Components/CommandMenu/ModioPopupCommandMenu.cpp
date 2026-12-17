/*
 *  Copyright (C) 2024 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io UE Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue/blob/main/LICENSE>)
 *
 */

#include "UI/Components/CommandMenu/ModioPopupCommandMenu.h"

#include "UI/Components/ComponentHelpers.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(ModioPopupCommandMenu)

void UModioPopupCommandMenu::ConstructCommandMenuWidget_Implementation() {}

TScriptInterface<IModioUICommandMenu> UModioPopupCommandMenu::GetCommandMenuWidget_Implementation() const
{
	return nullptr;
}

void UModioPopupCommandMenu::NativeSetDataSource(UObject* InDataSource)
{
	Super::NativeSetDataSource(InDataSource);
	if (UWidget* CommandMenuWidget = ModioUI::GetInterfaceWidgetChecked(GetCommandMenuWidget()))
	{
		IModioUIDataSourceWidget::Execute_SetDataSource(CommandMenuWidget, InDataSource);
	}
}

void UModioPopupCommandMenu::NativePreConstruct()
{
	Super::NativePreConstruct();
	ConstructCommandMenuWidget();

	if (TScriptInterface<IModioUICommandMenu> CommandMenuInterface = GetCommandMenuWidget())
	{
		FModioCommandSelected Handler;
		Handler.BindDynamic(this, &UModioPopupCommandMenu::OnCommandSelected);
		IModioUICommandMenu::Execute_AddCommandSelectedHandler(CommandMenuInterface.GetObject(), Handler);
	}
}

void UModioPopupCommandMenu::RebuildCommandList_Implementation()
{
	if (UWidget* CommandMenuWidget = ModioUI::GetInterfaceWidgetChecked(GetCommandMenuWidget()))
	{
		IModioUICommandMenu::Execute_RebuildCommandList(CommandMenuWidget);
	}
}

void UModioPopupCommandMenu::RemoveCommandListBuilder_Implementation(const FModioCommandListBuilder& Builder)
{
	if (UWidget* CommandMenuWidget = ModioUI::GetInterfaceWidgetChecked(GetCommandMenuWidget()))
	{
		IModioUICommandMenu::Execute_RemoveCommandListBuilder(CommandMenuWidget, Builder);
	}
}

void UModioPopupCommandMenu::AddCommandListBuilder_Implementation(const FModioCommandListBuilder& Builder)
{
	if (UWidget* CommandMenuWidget = ModioUI::GetInterfaceWidgetChecked(GetCommandMenuWidget()))
	{
		IModioUICommandMenu::Execute_AddCommandListBuilder(CommandMenuWidget, Builder);
	}
}

void UModioPopupCommandMenu::AddCommandSelectedHandler_Implementation(const FModioCommandSelected& Handler)
{
	if (UWidget* CommandMenuWidget = ModioUI::GetInterfaceWidgetChecked(GetCommandMenuWidget()))
	{
		IModioUICommandMenu::Execute_AddCommandSelectedHandler(CommandMenuWidget, Handler);
	}
}

void UModioPopupCommandMenu::RemoveCommandSelectedHandler_Implementation(const FModioCommandSelected& Handler)
{
	if (UWidget* CommandMenuWidget = ModioUI::GetInterfaceWidgetChecked(GetCommandMenuWidget()))
	{
		IModioUICommandMenu::Execute_RemoveCommandSelectedHandler(CommandMenuWidget, Handler);
	}
}

void UModioPopupCommandMenu::OnCommandSelected_Implementation(UObject* SelectedCommandObject) 
{
	if (bCloseOnCommandSelected)
	{
		IModioActivatableWidget::Execute_Deactivate(this);
	}
}
