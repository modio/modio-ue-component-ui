/*
 *  Copyright (C) 2026 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io UE Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue/blob/main/LICENSE>)
 *
 */

#include "UI/EventHandlers/IModioUIModSessionInstallQueueStateChangedReceiver.h"

void IModioUIModSessionInstallQueueStateChangedReceiver::ModSessionInstallQueueStateChangedHandler(FModioModID ModID)
{
	bRoutedModSessionInstallQueueChanged = false;
	TRACE_CPUPROFILER_EVENT_SCOPE_TEXT(
		*(Cast<UObject>(this)->GetFName().ToString().Append("_ModSessionInstallQueueStateChangedHandler")));
	NativeOnModSessionInstallQueueStateChanged(ModID);
	checkf(bRoutedModSessionInstallQueueChanged,
		   TEXT("Please call IModioUIModSessionInstallQueueStateChangedReceiver::NativeOnModSessionInstallQueueStateChanged in your derived "
				"implementation in order to route notifications to blueprint."));
}

void IModioUIModSessionInstallQueueStateChangedReceiver::ModSessionInstallQueueStateChangedHandlerK2Helper(
	FModioModID ModID, TWeakObjectPtr<UObject> ImplementingObject)
{
	if (ImplementingObject.IsValid())
	{
		// Will return nullptr if the object does not implement the interface through C++
		void* RawInterfacePtr =
			ImplementingObject->GetNativeInterfaceAddress(UModioUIModSessionInstallQueueStateChangedReceiver::StaticClass());
		if (RawInterfacePtr != nullptr)
		{
			IModioUIModSessionInstallQueueStateChangedReceiver* ConcretePtr =
				static_cast<IModioUIModSessionInstallQueueStateChangedReceiver*>(RawInterfacePtr);
			// Invoke the C++ implementation, this will bubble up to blueprint if need be
			ConcretePtr->ModSessionInstallQueueStateChangedHandler(ModID);
		}
		else
		{
			// the interface wasn't implemented in C++ anywhere so go straight to blueprint, this will silently and
			// safely fail if the implementing class doesn't implement the interface
			Execute_OnModSessionInstallQueueStateChanged(ImplementingObject.Get(), ModID);
		}
	}
}

void IModioUIModSessionInstallQueueStateChangedReceiver::NativeOnModSessionInstallQueueStateChanged(FModioModID ModID)
{
	bRoutedModSessionInstallQueueChanged = true;
	Execute_OnModSessionInstallQueueStateChanged(Cast<UObject>(this), ModID);
}

void UModioUIModSessionInstallQueueStateChangedReceiverLibrary::RegisterModSessionInstallQueueStateChangedReceiver(
	UObject* ObjectToRegister)
{
	if (ObjectToRegister && ObjectToRegister->Implements<UModioUIModSessionInstallQueueStateChangedReceiver>())
	{
		IModioUIModSessionInstallQueueStateChangedReceiver::RegisterFromK2(ObjectToRegister);
	}
}

void UModioUIModSessionInstallQueueStateChangedReceiverLibrary::DeregisterModSessionInstallQueueStateChangedReceiver(
	UObject* ObjectToDeregister)
{
	if (ObjectToDeregister && ObjectToDeregister->Implements<UModioUIModSessionInstallQueueStateChangedReceiver>())
	{
		IModioUIModSessionInstallQueueStateChangedReceiver::DeregisterFromK2(ObjectToDeregister);
	}
}
