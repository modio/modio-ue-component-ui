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

#include "Core/ModioModInfoUI.h"

#include "ModioSessionModInfoUI.generated.h"

/**
 * @brief Extension on UModioModInfoUI for showing mod info related to an online session
 */
UCLASS(BlueprintType, Category = "mod.io|UI|ModioSessionModInfoUI")
class MODIOUICORE_API UModioSessionModInfoUI : public UModioModInfoUI
{
	GENERATED_BODY()
public:
};
