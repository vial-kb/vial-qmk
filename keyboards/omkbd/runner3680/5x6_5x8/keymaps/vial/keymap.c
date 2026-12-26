/* Copyright 2021 omkbd
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include QMK_KEYBOARD_H

enum layer_number {
    _QWERTY = 0,
    _ADJUST
};

// Fillers to make layering more clear
#define EISU LALT(KC_GRV)
#define ADJUST MO(_ADJUST)

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

    /* QWERTY
     * ,-----------------------------------------.      ,--------------------------------------------------------.
     * |   `  |   1  |   2  |   3  |   4  |   5  |      |   6  |   7  |   8  |   9  |   0  |   -  |   =  | Bksp |
     * |------+------+------+------+------+------|      |------+------+------+------+------+------+------+------|
     * | Tab  |   Q  |   W  |   E  |   R  |   T  |      |   Y  |   U  |   I  |   O  |   P  |   [  |   ]  |   \  |
     * |------+------+------+------+------+------|      |------+------+------+------+------+------+------+------|
     * | Ctrl |   A  |   S  |   D  |   F  |   G  |      |   H  |   J  |   K  |   L  |   ;  |   "  | Enter| Enter|
     * |------+------+------+------+------+------|      |------+------+------+------+------+------+------+------|
     * | Shift|   Z  |   X  |   C  |   V  |   B  |      |   N  |   M  |   ,  |   .  |   /  | Shift|  Up  | Shift|
     * |------+------+------+------+------+------|      |------+------+------+------+------+------+------+------|
     * | Ctrl | GUI  | Alt  | EISU | Space| Space|      | Space| Space| Alt  |Adjust| Ctrl | Left | Down | Right|
     * `-----------------------------------------'      `-------------------------------------------------------'
     */
  [_QWERTY] = LAYOUT(
      KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,       KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_MINS, KC_EQL,  KC_BSPC,
      KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,       KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_LBRC, KC_RBRC, KC_BSLS,
      KC_LCTL, KC_A,    KC_S,    KC_D,    KC_F,    KC_G,       KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT, KC_ENT,  KC_ENT,
      KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,       KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_RSFT, KC_UP,   KC_RSFT,
      KC_LCTL, KC_LGUI, KC_LALT, ADJUST,  KC_SPC,  KC_SPC,     KC_SPC,  KC_SPC,  KC_RALT, ADJUST,  KC_RCTL, KC_LEFT, KC_DOWN, KC_RGHT
      ),

    /* Adjust
     * ,-----------------------------------------.      ,--------------------------------------------------------.
     * |  ESC |   F1 |   F2 |   F3 |   F4 |   F5 |      |   F6 |   F7 |   F8 |   F9 |  F10 |  F11 |  F12 |      |
     * |------+------+------+------+------+------|      |------+------+------+------+------+------+------+------|
     * |      |      |      |      |      |      |      |      |      |      |      |      |      |      |      |
     * |------+------+------+------+------+------|      |------+------+------+------+------+------+------+------|
     * |      |  TOG |  HUI |  SAI |  VAI |      |      |      |      |      |      |      |      |      |      |
     * |------+------+------+------+------+------|      |------+------+------+------+------+------+------+------|
     * |      |  MOD |  HUD |  SAD |  VAD |      |      |      |      |      |      |      |      |      |      |
     * |------+------+------+------+------+------|      |------+------+------+------+------+------+------+------|
     * |      |      |      |      |      |      |      |      |      |      |      |      |      |      |      |
     * `-----------------------------------------'      `-------------------------------------------------------'
     */
  [_ADJUST] =  LAYOUT(
      KC_ESC,  KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,      KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,  _______,
      _______, _______, _______, _______, _______, _______,    _______, _______, _______, _______, _______, _______, _______, _______,
      _______, RGB_TOG, RGB_HUI, RGB_SAI, RGB_VAI, _______,    _______, _______, _______, _______, _______, _______, _______, _______,
      _______, RGB_MOD, RGB_HUD, RGB_SAD, RGB_VAD, _______,    _______, _______, _______, _______, _______, _______, _______, _______,
      _______, _______, _______, _______, _______, _______,    _______, _______, _______, _______, _______, _______, _______, _______
      )
};

#include "usb_util.h"

/*
 * Left half is always master, based on EEPROM handedness (EE_HANDS in config.h).
 * QMK's default picks the master by waiting up to 2s for a host to enumerate USB
 * (SPLIT_USB_DETECT, no VBUS pin on this board). If the keyboard powers up while
 * the host is off, both halves become slaves, USB gets switched off, and the
 * keyboard stays dead after the host boots until it is replugged.
 * USB must always be plugged into the left half.
 */
bool is_keyboard_left_impl(void);
bool is_keyboard_master_impl(void) {
    bool is_master = is_keyboard_left_impl();
    if (!is_master) {
        usb_disconnect();
    }
    return is_master;
}

#ifdef RGBLIGHT_TIMEOUT
#include "transactions.h"

/*
 * RGB off when idle or when no host is around. Only the master keeps time; when it
 * turns off with rgblight_suspend(), QMK's normal rgblight split sync turns the
 * slave off too.
 *
 * Master turns off when:
 *  - no keypress for RGBLIGHT_TIMEOUT (counted from the later of last keypress
 *    and host connecting, so lights come on for a while when the host boots)
 *  - USB not connected to a host for RGB_HOST_AWAY_TIMEOUT (plugged in while
 *    host is off)
 * When the host suspends/shuts down with USB still powered, QMK's USB suspend
 * loop turns the master's LEDs off but stops all split sync. So the master also
 * sends a heartbeat with its rgblight on/off state; if the slave hears nothing
 * for RGB_HEARTBEAT_TIMEOUT it turns off, and copies the master's state when
 * heartbeats return.
 */
#define RGB_HEARTBEAT_INTERVAL 250  // ms between master heartbeats
#define RGB_HEARTBEAT_TIMEOUT 1000  // ms of silence before the slave goes dark
#define RGB_HOST_AWAY_TIMEOUT 2000  // ms without a USB host before the master goes dark

static bool             is_rgb_off       = false; // master: we turned RGB off (idle or no host)
static uint32_t         usb_last_active  = 0;     // master: last time USB was connected to a host
static uint32_t         usb_active_since = 0;     // master: when the host last (re)appeared
static uint32_t         last_heartbeat   = 0;     // master: last sent / slave: last received
static bool             slave_dark       = false; // slave: turned off because master went silent
static volatile bool    heartbeat_seen   = false; // slave: set by the serial thread
static volatile uint8_t master_rgb_on    = 1;     // slave: master's rgblight state from last heartbeat

static void rgb_heartbeat_slave_handler(uint8_t in_len, const void *in_data, uint8_t out_len, void *out_data) {
    // runs in the split serial thread; just record it, LEDs are driven from the main loop
    master_rgb_on  = *(const uint8_t *)in_data;
    heartbeat_seen = true;
}

void keyboard_post_init_user(void) {
    transaction_register_rpc(RPC_ID_USER_RGB_HEARTBEAT, rgb_heartbeat_slave_handler);
    // give the master / the host a full timeout to show up after boot
    last_heartbeat   = timer_read32();
    usb_last_active  = timer_read32();
    usb_active_since = timer_read32();
}

static void slave_rgb_task(void) {
    if (heartbeat_seen) {
        heartbeat_seen = false;
        last_heartbeat = timer_read32();
        if (slave_dark) {
            slave_dark = false;
            if (master_rgb_on) rgblight_enable_noeeprom();
        }
    } else if (!slave_dark && timer_elapsed32(last_heartbeat) > RGB_HEARTBEAT_TIMEOUT) {
        slave_dark = true;
        rgblight_disable_noeeprom();
    }
}

static void master_rgb_task(void) {
    if (timer_elapsed32(last_heartbeat) > RGB_HEARTBEAT_INTERVAL) {
        uint8_t on = rgblight_is_enabled();
        transaction_rpc_send(RPC_ID_USER_RGB_HEARTBEAT, sizeof(on), &on);
        last_heartbeat = timer_read32();
    }

    if (usb_connected_state()) {
        if (timer_elapsed32(usb_last_active) > RGB_HOST_AWAY_TIMEOUT) {
            usb_active_since = timer_read32(); // host just came (back)
        }
        usb_last_active = timer_read32();
    }
    bool     host_away = timer_elapsed32(usb_last_active) > RGB_HOST_AWAY_TIMEOUT;
    // master sees both halves' keys, so this covers the whole keyboard
    uint32_t idle      = MIN(last_input_activity_elapsed(), timer_elapsed32(usb_active_since));
    bool     want_off  = host_away || idle > RGBLIGHT_TIMEOUT;

    if (want_off && !is_rgb_off) {
        is_rgb_off = true;
        rgblight_suspend();
    } else if (!want_off && is_rgb_off) {
        is_rgb_off = false;
        rgblight_wakeup();
    }
}

void housekeeping_task_user(void) {
    if (is_keyboard_master()) {
        master_rgb_task();
    } else {
        slave_rgb_task();
    }
}
#endif
