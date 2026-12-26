// Copyright 2026 Tustation
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include_next <board.h>

// ChibiOS uses the xE device definition for STM32F103 high-density parts.
#undef STM32F103xB
#define STM32F103xE
