// Copyright 2023 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "analog.h"
#include "print.h"

#define _CENTER 512
#define _DEAD 20
#define _SHIFT 15 // last 15 steps upwards

#define _DOWN_TRESHOLD (_CENTER + _DEAD)
#define _UP_TRESHOLD (_CENTER - _DEAD)

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT_ortho_6x6(
        KC_ESC, KC_GRV,  KC_TAB, KC_LSFT, KC_LCTL, KC_I,
        KC_4,   KC_1,    KC_Q,   KC_A,    KC_Z,    KC_M,
        KC_R,   KC_2,    KC_W,   KC_S,    KC_X,    MO(1),
        KC_F,   KC_3,    KC_E,   KC_D,    KC_C,    KC_SPACE,

        KC_LEFT_BRACKET, KC_EQUAL, KC_RIGHT_BRACKET, _______, KC_MINUS,

        KC_UP, KC_RIGHT, KC_DOWN, KC_LEFT
    ),
    [1] = LAYOUT_ortho_6x6(
        _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______,
        TG(2),   _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, 
        _______, _______, _______, _______
    ),
    [2] = LAYOUT_ortho_6x6(
        _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, 
        KC_L,    KC_SCLN, KC_DOT,  KC_COMM
    )
};

//------------------------ JOYSTICK VARIABLES - START
bool useJoystick = true;
const bool swapXAxis = true;

const int x_thrs = 150;
const int y_thrs = 150;

int16_t x_startAnalogValue = 0;
int16_t y_startAnalogValue = 0;
int16_t x_analogValue      = 0;
int16_t y_analogValue      = 0;
int16_t x_diff             = 0;
int16_t y_diff             = 0;
int16_t logCount = 0;

struct joy_keys {
    keypos_t pos;
    uint16_t key;
    bool     pressed;
};

struct joy_keys JoyKeyArr[4];

uint8_t last_layer = 0;
const uint16_t UP_INDEX = 0;
const uint16_t RIGHT_INDEX = 1;
const uint16_t DOWN_INDEX = 2;
const uint16_t LEFT_INDEX = 3;

bool left_right_or_up_down = false;

pin_t y_pin = F6;
pin_t x_pin = F7;
bool x_swap = true;
bool y_swap = false;

//------------------------ JOYSTICK VARIABLES - END

void defineJoyKey(uint16_t index, uint16_t col, uint16_t row, bool pressed) {
    JoyKeyArr[index].pos.col = col;
    JoyKeyArr[index].pos.row = row;
    JoyKeyArr[index].key = layer_switch_get_action(JoyKeyArr[index].pos).code;
    JoyKeyArr[index].pressed = pressed;
}

void keyboard_post_init_user(void) {
    // analog.c ----------- JOYSTICK INIT
    //setPinInput(x_pin);
    //setPinInput(y_pin);
    
    for (int i = 0; i < 4; i++) {
        defineJoyKey(i, i, 5, false);
    }

    #ifdef CONSOLE_ENABLE
    debug_enable = true;
    #endif 

    y_startAnalogValue = analogReadPin(y_pin);
    x_startAnalogValue = analogReadPin(x_pin);
}

void updateKeys(uint16_t index) {
    unregister_code(JoyKeyArr[index].key);
    JoyKeyArr[index].key = layer_switch_get_action(JoyKeyArr[index].pos).code;
    JoyKeyArr[index].pressed = false;
}

void set_pos_btn(int16_t diff, int16_t thrs, uint16_t index) {
    if (diff > thrs && !JoyKeyArr[index].pressed) {
        register_code(JoyKeyArr[index].key);
        JoyKeyArr[index].pressed = true;
    } else if (diff <= thrs && JoyKeyArr[index].pressed) {
        unregister_code(JoyKeyArr[index].key);
        JoyKeyArr[index].pressed = false;
    }
}

void set_neg_btn(int16_t diff, int16_t thrs, uint16_t index) {
    if (diff < -thrs && !JoyKeyArr[index].pressed) {
        register_code(JoyKeyArr[index].key);
        JoyKeyArr[index].pressed = true;
    } else if (diff >= -thrs && JoyKeyArr[index].pressed) {
        unregister_code(JoyKeyArr[index].key);
        JoyKeyArr[index].pressed = false;
    }
}

void set_y(void) {
    y_analogValue = analogReadPin(y_pin);
    if(y_swap) {
        y_diff = y_analogValue - y_startAnalogValue;
    } else {
        y_diff = y_startAnalogValue - y_analogValue;
    }
    set_pos_btn(y_diff, y_thrs, RIGHT_INDEX);
    set_neg_btn(y_diff, y_thrs, LEFT_INDEX);
}
void set_x(void) {
    x_analogValue = analogReadPin(x_pin);
    if(x_swap) {
        x_diff = x_startAnalogValue - x_analogValue;
    } else{
        x_diff = x_analogValue - x_startAnalogValue;
    }
    set_pos_btn(x_diff, x_thrs, UP_INDEX);
    set_neg_btn(x_diff, x_thrs, DOWN_INDEX);
}

void housekeeping_task_user(void) {
    logCount += 1;
    uint8_t current_layer = get_highest_layer(layer_state);
    if(current_layer != last_layer) {
        for (int i = 0; i < 4; i++) {
            updateKeys(i);
        }
        last_layer = current_layer;
    }
    if (useJoystick) {
        left_right_or_up_down = !left_right_or_up_down; // ONLY CHECKING ONCE EVERY OTHER LOOP UP-DOWN OR LEFT-RIGHT

        if (left_right_or_up_down) {
            set_y();
        } else {
            set_x();
        }
    } else {
        for (int i = 0; i < 4; i++) {
            if (JoyKeyArr[i].pressed) {
                unregister_code(JoyKeyArr[i].key);
                JoyKeyArr[i].pressed = false;
            }
        }
    }
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    #ifdef CONSOLE_ENABLE
    if (keycode != 1) {

        uprintf("useJoystick: %d\n", keycode);
    }
    #endif 
    return true;
}