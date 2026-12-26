// Copyright 2026 TuStation
// SPDX-License-Identifier: GPL-2.0-or-later

#include <hal.h>

#ifdef TUSTATION_DISABLE_SWD
void board_init(void) {
    /* Release PA13 and PA14 for GPIO use before matrix initialization. */
    AFIO->MAPR = (AFIO->MAPR & ~AFIO_MAPR_SWJ_CFG) | AFIO_MAPR_SWJ_CFG_DISABLE;
}
#endif
