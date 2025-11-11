#include QMK_KEYBOARD_H


#define _LAYER0 0
#define _LAYER1 1
#define _LAYER2 2
#define _LAYER3 3
#define _LAYER4 4

enum custom_keycodes {
    LAYER0 = SAFE_RANGE,
    LAYER1,
    LAYER2,
    LAYER3,
    LAYER4,
};

enum {
    TD1,
};

// Combo keys
const uint16_t PROGMEM sh_combo1[] = {LT(3, KC_P), KC_DOT, COMBO_END};
const uint16_t PROGMEM sh_combo2[] = {RSFT_T(KC_H), RCTL_T(KC_E), COMBO_END};
const uint16_t PROGMEM sh_combo3[] = {RCTL_T(KC_E), LALT_T(KC_A), COMBO_END};
const uint16_t PROGMEM sh_combo4[] = {MEH_T(KC_Y), RSFT_T(KC_H), COMBO_END};

combo_t key_combos[] = {
  COMBO(sh_combo1, CW_TOGG),
  COMBO(sh_combo2, KC_ENT),
  COMBO(sh_combo3, KC_ESC),
  COMBO(sh_combo4, KC_TAB),
};

  const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

 [_LAYER0] = LAYOUT(KC_Q, KC_J, KC_D, LT(3,KC_F), KC_W, KC_Z, LT(3,KC_P), KC_DOT, KC_COMM, KC_QUOT, LGUI_T(KC_N), LALT_T(KC_R), LCTL_T(KC_T), LSFT_T(KC_S), MEH_T(KC_G), MEH_T(KC_Y), RSFT_T(KC_H), RCTL_T(KC_E), LALT_T(KC_A), RGUI_T(KC_I), KC_X, KC_L, KC_M, KC_C, KC_V, KC_B, KC_K, KC_O, KC_U, KC_SLSH, OSL(2), KC_SPC, KC_BSPC, OSL(4)),

[_LAYER1] = LAYOUT(KC_Q, KC_J, KC_D, KC_F, KC_W, KC_Z, KC_P, KC_NO, KC_NO, TO(0), KC_N, KC_R, KC_T, KC_S, KC_G, KC_Y, KC_H, KC_E, KC_A, KC_I, KC_X, KC_L, KC_M, KC_C, KC_V, KC_B, KC_K, KC_O, KC_U, KC_SLSH, KC_LCTL, KC_SPC, KC_BSPC, KC_LSFT),

[_LAYER2] = LAYOUT(KC_F1, KC_F2, KC_F3, KC_F4, KC_F5, KC_NO, KC_7, KC_8, KC_9, KC_PSCR, LGUI_T(KC_F6), LALT_T(KC_F7), LCTL_T(KC_F8), LSFT_T(KC_F9), KC_F10, KC_NO, RSFT_T(KC_4), RCTL_T(KC_5), LALT_T(KC_6), RGUI_T(KC_0), KC_F11, KC_F12, KC_NO, KC_NO, QK_BOOT, KC_NO, KC_1, KC_2, KC_3, KC_NO, KC_TRNS, KC_NO, KC_BSPC, KC_NO),

[_LAYER3] = LAYOUT(KC_PERC, KC_LT, KC_GT, KC_AT, KC_NO, KC_NO, KC_CIRC, KC_LBRC, KC_RBRC, KC_HASH, KC_EXLM, KC_ASTR, KC_MINS, KC_EQL, KC_AMPR, KC_PIPE, KC_UNDS, KC_LPRN, KC_RPRN, KC_DLR, KC_NO, KC_GRV, KC_PLUS, KC_TILD, KC_NO, KC_NO, KC_BSLS, KC_LCBR, KC_RCBR, KC_NO, KC_NO, KC_SPC, KC_BSPC, KC_NO),

[_LAYER4] = LAYOUT(LALT(KC_CAPS), LCTL(KC_CAPS), LSFT(KC_CAPS), LALT(KC_TILD), LCTL(KC_TILD), KC_NO, KC_NO, KC_UP, KC_NO, KC_NO, KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, LSFT(KC_LALT), KC_NO, KC_LEFT, KC_DOWN, KC_RGHT, KC_NO, TO(1), KC_NO, KC_NO, LALT(KC_GRV), LCTL(KC_GRV), KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_TRNS) 

};


// Key Overrides
const key_override_t dquo_key_override = ko_make_basic(MOD_MASK_SHIFT, KC_DOT, KC_COLN);
const key_override_t quot_key_override = ko_make_basic(MOD_MASK_SHIFT, KC_COMM, KC_SCLN);

// This globally defines all key overrides to be used
const key_override_t **key_overrides = (const key_override_t *[]){
    &dquo_key_override,
    &quot_key_override,
    NULL // Null terminate the array of overrides!
};


// Tap Dance
typedef struct {
    uint16_t tap;
    uint16_t hold;
    uint16_t held;
} tap_dance_tap_hold_t;

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    tap_dance_action_t *action;

    switch (keycode) {
        case TD(TD1):  // list all tap dance keycodes with tap-hold configurations
            action = &tap_dance_actions[QK_TAP_DANCE_GET_INDEX(keycode)];
            if (!record->event.pressed && action->state.count && !action->state.finished) {
                tap_dance_tap_hold_t *tap_hold = (tap_dance_tap_hold_t *)action->user_data;
                tap_code16(tap_hold->tap);
            }
    }
    return true;
}

// TD Settings
void tap_dance_tap_hold_finished(tap_dance_state_t *state, void *user_data) {
    tap_dance_tap_hold_t *tap_hold = (tap_dance_tap_hold_t *)user_data;

    if (state->pressed) {
        if (state->count == 1
#ifndef PERMISSIVE_HOLD
            && !state->interrupted
#endif
        ) {
            register_code16(tap_hold->hold);
            tap_hold->held = tap_hold->hold;
        } else {
            register_code16(tap_hold->tap);
            tap_hold->held = tap_hold->tap;
        }
    }
}

// TD Settings
void tap_dance_tap_hold_reset(tap_dance_state_t *state, void *user_data) {
    tap_dance_tap_hold_t *tap_hold = (tap_dance_tap_hold_t *)user_data;

    if (tap_hold->held) {
        unregister_code16(tap_hold->held);
        tap_hold->held = 0;
    }
}

// TD Settings
#define ACTION_TAP_DANCE_TAP_HOLD(tap, hold) \
    { .fn = {NULL, tap_dance_tap_hold_finished, tap_dance_tap_hold_reset}, .user_data = (void *)&((tap_dance_tap_hold_t){tap, hold, 0}), }

tap_dance_action_t tap_dance_actions[] = {
    [TD1] = ACTION_TAP_DANCE_TAP_HOLD(KC_BSPC, RCTL(KC_BSPC)),
};
