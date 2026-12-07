// Copyright 2023 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "analog.h"

#define _CENTER 512
#define _DEAD 20
#define _SHIFT 15 // last 15 steps upwards

#define _DOWN_TRESHOLD (_CENTER+_DEAD)
#define _UP_TRESHOLD (_CENTER-_DEAD)

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

    [0] = LAYOUT_ortho_6x5(
        KC_ESC,   KC_1,   KC_2,    KC_3,    KC_4, KC_5,
        KC_TAB,   KC_Q,   KC_W,    KC_E,    KC_R, KC_T,
        KC_LSFT,  KC_A,   KC_S,    KC_D,    KC_F, KC_G,
        KC_LCTL,  KC_Z,   KC_X,    KC_C,    KC_V, KC_B,
                          KC_LBRC, KC_RBRC, KC_M, KC_N
    )
};
