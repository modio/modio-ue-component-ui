/*
 *  Copyright (C) 2025 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io UE Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue/blob/main/LICENSE>)
 *
 */

#pragma once

#include "ModioUISubsystem.h"
#include "Types/ModioCommonTypes.h"
#include "UObject/Interface.h"

#include "Kismet/BlueprintFunctionLibrary.h"
#include "IModioUIModSessionInstallQueueStateChangedReceiver.generated.h"


/**
 * @brief Interface for objects that want to receive events when a mod changes its session install queue state
 */
UINTERFACE(BlueprintType, Category = "mod.io|UI|Event Handlers", Meta = (DocGroup = "Event Handler Interfaces"))
class MODIOUICORE_API UModioUIModSessionInstallQueueStateChangedReceiver : public UInterface
{
	GENERATED_BODY()
};

class MODIOUICORE_API IModioUIModSessionInstallQueueStateChangedReceiver : public IInterface
{
	GENERATED_BODY()

	bool bRoutedModSessionInstallQueueChanged = false;
	void ModSessionInstallQueueStateChangedHandler(FModioModID ModID);

	static void ModSessionInstallQueueStateChangedHandlerK2Helper(FModioModID ModID,
	                                                        TWeakObjectPtr<UObject> ImplementingObject);

	friend class UModioUIModSessionInstallQueueStateChangedReceiverLibrary;

protected:
	inline static TMap<TWeakObjectPtr<>, FDelegateHandle> RegistrationMap;

	template<typename ImplementingClass>
	void Register()
	{
		UModioUISubsystem* Subsystem = GEngine->GetEngineSubsystem<UModioUISubsystem>();
		if (Subsystem)
		{
			Subsystem->RegisterEventHandler<IModioUIModSessionInstallQueueStateChangedReceiver>(
				Subsystem->OnModSessionInstallQueueStateChanged,
				&IModioUIModSessionInstallQueueStateChangedReceiver::ModSessionInstallQueueStateChangedHandler,
				*Cast<ImplementingClass>(this));
		}
	}

	template<typename ImplementingClass>
	void Deregister()
	{
		UModioUISubsystem* Subsystem = GEngine->GetEngineSubsystem<UModioUISubsystem>();
		if (Subsystem)
		{
			Subsystem->DeregisterEventHandler<IModioUIModSessionInstallQueueStateChangedReceiver>(
				Subsystem->OnModSessionInstallQueueStateChanged, *Cast<ImplementingClass>(this));
		}
	}

	static void RegisterFromK2(UObject* ObjectToRegister)
	{
		if (ObjectToRegister)
		{
			UModioUISubsystem* Subsystem = GEngine->GetEngineSubsystem<UModioUISubsystem>();
			if (Subsystem)
			{
				Subsystem->RegisterEventHandlerFromK2(
					Subsystem->OnModSessionInstallQueueStateChanged,
					&IModioUIModSessionInstallQueueStateChangedReceiver::ModSessionInstallQueueStateChangedHandlerK2Helper,
					RegistrationMap,
					TWeakObjectPtr<>(ObjectToRegister));
			}
		}
	}

	static void DeregisterFromK2(UObject* ObjectToDeregister)
	{
		if (ObjectToDeregister)
		{
			UModioUISubsystem* Subsystem = GEngine->GetEngineSubsystem<UModioUISubsystem>();
			if (Subsystem)
			{
				Subsystem->DeregisterEventHandlerFromK2(
					Subsystem->OnModSessionInstallQueueStateChanged,
					&IModioUIModSessionInstallQueueStateChangedReceiver::ModSessionInstallQueueStateChangedHandlerK2Helper,
					RegistrationMap,
					TWeakObjectPtr<>(ObjectToDeregister));
			}
		}
	}

	virtual void NativeOnModSessionInstallQueueStateChanged(FModioModID ModID);

	UFUNCTION(BlueprintImplementableEvent, Category = "mod.io|UI|Events|State Changed",
		meta = (BlueprintProtected))
	void OnModSessionInstallQueueStateChanged(FModioModID ModID);
};

/**
 * 
 */
UCLASS()
class MODIOUICORE_API UModioUIModSessionInstallQueueStateChangedReceiverLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

	/// @brief Registers a UObject as a receiver for mod session install queue state changed UI events provided it implements
	/// UModioUIModSessionInstallQueueStateChangedReceiver
	/// @param ObjectToRegister UObject to register that implements the required interface
	UFUNCTION(BlueprintCallable, Category = "mod.io|UI|Event Handlers")
	static void RegisterModSessionInstallQueueStateChangedReceiver(UObject* ObjectToRegister);

	/// @brief UnRegisters a UObject as a receiver for mod session install queue state changed UI events provided it implements
	/// UModioUIModSessionInstallQueueStateChangedReceiver
	/// @param ObjectToDeregister UObject to deregister that implements the required interface
	UFUNCTION(BlueprintCallable, Category = "mod.io|UI|Event Handlers")
	static void DeregisterModSessionInstallQueueStateChangedReceiver(UObject* ObjectToDeregister);
};