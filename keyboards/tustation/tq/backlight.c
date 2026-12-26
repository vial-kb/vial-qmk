// Copyright 2026 TuStation
// SPDX-License-Identifier: GPL-2.0-or-later

#include "quantum.h"
#include <hal.h>

#define TUSTATION_BACKLIGHT_PWM_DRIVER    PWMD3
#define TUSTATION_INDICATOR_PWM_DRIVER    PWMD4
#define TUSTATION_BACKLIGHT_PWM_FREQUENCY STM32_TIMCLK1
#define TUSTATION_BACKLIGHT_PWM_PERIOD    (TUSTATION_BACKLIGHT_PWM_FREQUENCY / 25000U)

#define TUSTATION_BACKLIGHT_PWM_CH1_PIN   B4
#define TUSTATION_BACKLIGHT_PWM_CH2_PIN   B5
/* TIM4 CH1–CH4 in default pin order. */
static const pin_t indicator_pins[] = {B6, B7, B8, B9};

static const PWMConfig main_backlight_pwm = {
    .frequency = TUSTATION_BACKLIGHT_PWM_FREQUENCY,
    .period    = TUSTATION_BACKLIGHT_PWM_PERIOD,
    .channels  = {
        [0] = {.mode = PWM_OUTPUT_ACTIVE_HIGH},
        [1] = {.mode = PWM_OUTPUT_ACTIVE_LOW},
    },
};

static const PWMConfig indicator_pwm = {
    .frequency = TUSTATION_BACKLIGHT_PWM_FREQUENCY,
    .period    = TUSTATION_BACKLIGHT_PWM_PERIOD,
    .channels  = {
        [0] = {.mode = PWM_OUTPUT_ACTIVE_LOW},
        [1] = {.mode = PWM_OUTPUT_ACTIVE_LOW},
        [2] = {.mode = PWM_OUTPUT_ACTIVE_LOW},
        [3] = {.mode = PWM_OUTPUT_ACTIVE_LOW},
    },
};

/* Call with the ChibiOS system lock held. */
static void set_backlight_width(pwmcnt_t width) {
    pwmEnableChannelI(&TUSTATION_BACKLIGHT_PWM_DRIVER, 0, width);
#if !TUSTATION_USE_CAPS_LOCK_LED
    pwmEnableChannelI(&TUSTATION_BACKLIGHT_PWM_DRIVER, 1, width);
#endif
    for (pwmchannel_t channel = 0; channel < ARRAY_SIZE(indicator_pins); ++channel) {
        pwmEnableChannelI(&TUSTATION_INDICATOR_PWM_DRIVER, channel, width);
    }
}

#if TUSTATION_USE_CAPS_LOCK_LED
void led_update_ports(led_t led_state) {
    chSysLock();
    if (TUSTATION_BACKLIGHT_PWM_DRIVER.state == PWM_READY) {
        pwmEnableChannelI(&TUSTATION_BACKLIGHT_PWM_DRIVER, 1, led_state.caps_lock ? TUSTATION_BACKLIGHT_PWM_PERIOD : 0);
    }
    chSysUnlock();
}
#endif

static virtual_timer_t breathing_timer;
static uint8_t        breathing_phase;
static pwmcnt_t       backlight_width;

static void breathing_callback(virtual_timer_t *timer, void *arg) {
    (void)timer;
    (void)arg;

    chSysLockFromISR();
    const uint8_t  phase = breathing_phase++ % 128U;
    const uint16_t scale = phase < 64U ? phase : 128U - phase;
    set_backlight_width((uint32_t)backlight_width * scale / 64U);
    chSysUnlockFromISR();
}

static void start_breathing_i(void) {
    if (chVTIsArmedI(&breathing_timer)) {
        return;
    }

    const uint32_t interval = (uint32_t)get_breathing_period() * 1000U / 128U;
    breathing_phase         = 0;
    set_backlight_width(0);
    chVTSetContinuousI(&breathing_timer, TIME_MS2I(interval), breathing_callback, NULL);
}

static void remap_pwm_pins(void) {
    /* Route TIM3 CH1/CH2 to PB4/PB5 and keep TIM4 CH1–CH4 on PB6–PB9. */
    /* SWJ_CFG is write-only, so include the configured mode in the remap. */
    uint32_t mapr = AFIO->MAPR & ~(AFIO_MAPR_TIM3_REMAP | AFIO_MAPR_TIM4_REMAP | AFIO_MAPR_SWJ_CFG);
    mapr |= AFIO_MAPR_TIM3_REMAP_PARTIALREMAP;
#ifdef TUSTATION_DISABLE_SWD
    mapr |= AFIO_MAPR_SWJ_CFG_DISABLE;
#else
    mapr |= AFIO_MAPR_SWJ_CFG_JTAGDISABLE;
#endif
    AFIO->MAPR = mapr;
}

void backlight_init_ports(void) {
    remap_pwm_pins();

    pwmStart(&TUSTATION_BACKLIGHT_PWM_DRIVER, &main_backlight_pwm);
    pwmStart(&TUSTATION_INDICATOR_PWM_DRIVER, &indicator_pwm);

    chSysLock();
    set_backlight_width(0);
#if TUSTATION_USE_CAPS_LOCK_LED
    pwmEnableChannelI(&TUSTATION_BACKLIGHT_PWM_DRIVER, 1, 0);
#endif
    chSysUnlock();

    palSetLineMode(TUSTATION_BACKLIGHT_PWM_CH1_PIN, PAL_MODE_ALTERNATE_PUSHPULL);
    palSetLineMode(TUSTATION_BACKLIGHT_PWM_CH2_PIN, PAL_MODE_ALTERNATE_PUSHPULL);
    for (size_t index = 0; index < ARRAY_SIZE(indicator_pins); ++index) {
        palSetLineMode(indicator_pins[index], PAL_MODE_ALTERNATE_PUSHPULL);
    }

    chVTObjectInit(&breathing_timer);
}

void backlight_set(uint8_t level) {
    if (level > BACKLIGHT_LEVELS) {
        level = BACKLIGHT_LEVELS;
    }
    const pwmcnt_t width = TUSTATION_BACKLIGHT_PWM_PERIOD * level / BACKLIGHT_LEVELS;

    chSysLock();
    backlight_width = width;
    if (width != 0 && is_backlight_breathing()) {
        start_breathing_i();
    } else {
        chVTResetI(&breathing_timer);
        set_backlight_width(width);
    }
    chSysUnlock();
}

bool is_breathing(void) {
    return chVTIsArmed(&breathing_timer);
}

void breathing_enable(void) {
    chSysLock();
    if (backlight_width != 0) {
        start_breathing_i();
    }
    chSysUnlock();
}

void breathing_disable(void) {
    chSysLock();
    chVTResetI(&breathing_timer);
    set_backlight_width(backlight_width);
    chSysUnlock();
}
