/*
 *  Copyright (C) 2026 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io UE Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue/blob/main/LICENSE>)
 *
 */

#include "UI/Interfaces/IModioUISessionManagementProvider.h"
#include "ModioSubsystem.h"
#include "ModioUISubsystem.h"
#include "ModioMultiplayerSubsystem.h"
#include "ModioUICore.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(IModioUISessionManagementProvider)

TArray<FSessionModInfo> IModioUISessionManagementProvider::GetModsFromSessionResult_Implementation(
	const FBlueprintSessionResult& SessionResult)
{
	TArray<FSessionModInfo> Result;

	int32 NumMods = 0;
	SessionResult.OnlineResult.Session.SessionSettings.Get(FName("NumMods"), NumMods);

	Result.Reserve(NumMods);
	for (int i = 0; i < NumMods; ++i)
	{
		FSessionModInfo Info;
		FName IdKey = FName(*FString::Printf(TEXT("ModId_[%d]"), i));
		FName NameKey = FName(*FString::Printf(TEXT("ModName_[%d]"), i));

		FString IDString;
		if (!SessionResult.OnlineResult.Session.SessionSettings.Get(IdKey, IDString))
		{
			UE_LOG(ModioUICore, Warning, TEXT("Online Session Settings did not contain key (%s)"), *IdKey.ToString());
			continue;
		}

		if (!IDString.IsNumeric())
		{
			UE_LOG(ModioUICore, Warning, TEXT("Online Session Settings mod key (%s) value (%s) is not numeric!"),
				   *IdKey.ToString(), *IDString);
			continue;
		}

		FString ModNameString;
		if (!SessionResult.OnlineResult.Session.SessionSettings.Get(NameKey, ModNameString))
		{
			UE_LOG(ModioUICore, Warning, TEXT("Online Session Settings did not contain key (%s)"), *NameKey.ToString());
			continue;
		}
		Result.Add(FSessionModInfo(ModNameString, FModioModID(FCString::Atoi64(*IDString))));
	}

	return Result;
}

void IModioUISessionManagementProvider::AddModsToSessionSettings_Implementation(
	FBlueprintOnlineSessionSettings& SessionSettings)
{
#if UE_SERVER
	TMap<FModioModID, FModioModCollectionEntry> InstalledMods =
		GEngine->GetEngineSubsystem<UModioSubsystem>()->QuerySystemInstallations();

	// We also want to add any registered client mods to the list here.
	TSet<FModioModID> RegisteredClientMods =
		GEngine->GetEngineSubsystem<UModioMultiplayerSubsystem>()->GetRegisteredClientMods();

	int32 ModCount = InstalledMods.Num() + RegisteredClientMods.Num();
#else
	TMap<FModioModID, FModioModCollectionEntry> InstalledMods =
		GEngine->GetEngineSubsystem<UModioSubsystem>()->QueryUserInstallations(false);

	int32 ModCount = InstalledMods.Num();
#endif

	// Session settings only support very basic types, so we send the data as two arrays (Id + Name).
	// You only need the ModId, but we send the ModName for ease of displaying the name to the client.

	SessionSettings.OnlineSessionSettings.Set(FName("NumMods"), ModCount,
											  EOnlineDataAdvertisementType::ViaOnlineService);
	int i = 0;
	for (auto& Mod : InstalledMods)
	{
		FName IdKey = FName(*FString::Printf(TEXT("ModId_[%d]"), i));
		SessionSettings.OnlineSessionSettings.Set(IdKey, Mod.Value.GetID().ToString(),
												  EOnlineDataAdvertisementType::ViaOnlineService);
		FName NameKey = FName(*FString::Printf(TEXT("ModName_[%d]"), i++));
		SessionSettings.OnlineSessionSettings.Set(NameKey, Mod.Value.GetModProfile().ProfileName,
												  EOnlineDataAdvertisementType::ViaOnlineService);
	}

#if UE_SERVER

	for (const FModioModID& Mod : RegisteredClientMods)
	{
		FName IdKey = FName(*FString::Printf(TEXT("ModId_[%d]"), i));
		SessionSettings.OnlineSessionSettings.Set(IdKey, Mod.ToString(),
												  EOnlineDataAdvertisementType::ViaOnlineService);
		FName NameKey = FName(*FString::Printf(TEXT("ModName_[%d]"), i++));
		SessionSettings.OnlineSessionSettings.Set(NameKey, FString("Unknown for now"),
												  EOnlineDataAdvertisementType::ViaOnlineService);
	}
#endif
}