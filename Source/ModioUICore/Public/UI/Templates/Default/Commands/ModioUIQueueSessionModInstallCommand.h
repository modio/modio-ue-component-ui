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
#include "ModioUISubsystem.h"
#include "ModioSubsystem.h"
#include "UI/Interfaces/IModioModInfoUIDetails.h"
#include "UI/Interfaces/IModioUICommandMenu.h"
#include "UObject/NoExportTypes.h"

#include "ModioUIQueueSessionModInstallCommand.generated.h"

/**
 *
 */
UCLASS()
class MODIOUICORE_API UModioUIQueueSessionModInstallCommand : public UObject, public IModioUICommandObject
{
	GENERATED_BODY()
protected:
	static inline const FString CommandIDSubscribe {TEXT("QueueSubscribe")};

public:

	UPROPERTY(Transient, BlueprintReadWrite, Category = "mod.io|UI|Commands|Queue Install",
			  meta = (BlueprintProtected))
	bool bInstallToTempModSet = false;

protected:

	UPROPERTY(Transient, BlueprintReadOnly, Category = "mod.io|UI|Commands|Queue Install",
			  meta = (BlueprintProtected))
	TObjectPtr<UObject> DataSource;

	virtual void SetDataSource_Implementation(UObject* InDataSource) override
	{
		DataSource = InDataSource;
	}

	virtual FText GetCommandDisplayString_Implementation() override
	{
		bool bUnused;
		return UModioUICommandLibrary::GetCommandText(
			CommandIDSubscribe,
			bInstallToTempModSet ? "QueueInstallTempAction" : "QueueSubscribeAction", bUnused);
	}

	virtual FSlateBrush GetCommandBrush_Implementation() override
	{
		bool bUnused;
		return UModioUICommandLibrary::GetCommandBrush(
			CommandIDSubscribe,
			bInstallToTempModSet ? "QueueInstallTempAction" : "QueueSubscribeAction", bUnused);
	}

	virtual void Execute_Implementation(UObject* Context) override
	{
		if (!DataSource || !DataSource->GetClass()->ImplementsInterface(UModioModInfoUIDetails::StaticClass()))
		{
			return;
		}

		if (UModioUISubsystem* UISubsystem = GEngine->GetEngineSubsystem<UModioUISubsystem>())
		{
			UISubsystem->QueueSessionModInstall(IModioModInfoUIDetails::Execute_GetModID(DataSource), !bInstallToTempModSet);
		}
	}

	virtual bool CanExecute_Implementation(UObject* Context) override
	{
		return !IsModInstalledOrInstalling();
	}

	bool IsModInstalledOrInstalling() const
	{
		if (!DataSource || !DataSource->GetClass()->ImplementsInterface(UModioModInfoUIDetails::StaticClass()))
		{
			return false;
		}

		if (UModioSubsystem* Subsystem = GEngine->GetEngineSubsystem<UModioSubsystem>()) 
		{
			FModioModID ModID = IModioModInfoUIDetails::Execute_GetModID(DataSource);

			if (FModioModCollectionEntry* Entry = Subsystem->QueryUserInstallations(false).Find(ModID))
			{
				if (Entry->GetModState() != EModioModState::UninstallPending)
				{
					return true;
				}
			}

			if (FModioModCollectionEntry* Entry = Subsystem->QueryTempModSet().Find(ModID))
			{
				if (Entry->GetModState() != EModioModState::UninstallPending)
				{
					return true;
				}
			}
		}
		return false;
	}
};
