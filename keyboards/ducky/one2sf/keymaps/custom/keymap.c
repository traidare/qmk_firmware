#include QMK_KEYBOARD_H

enum layers {
    _BASE,
    _GAME, // Toggled with Fn+G; sits below _FN so the Fn layer is the same in both modes
    _FN,
    _RGB,
};

enum custom_keycodes {
    // Fn+Esc: the counterpart of the Esc key in the current mode
    // (normal: Esc key = `, Fn+Esc = Esc; gaming: Esc key = Esc, Fn+Esc = `)
    ESC_SWP = SAFE_RANGE,
};

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case ESC_SWP: {
            // Remember what was pressed so toggling modes mid-press can't leave a key stuck
            static uint16_t sent;
            if (record->event.pressed) {
                sent = layer_state_is(_GAME) ? KC_GRV : KC_ESC;
                register_code(sent);
            } else {
                unregister_code(sent);
            }
            return false;
        }
        case KC_G: {
            // AltGr+G: Compose, G (the prefix for Greek letters in the system's XCompose)
            const uint8_t mods = get_mods();
            if (record->event.pressed && (mods & MOD_BIT(KC_RALT))) {
                clear_mods();
                tap_code(KC_APP); // Compose (XKB option compose:menu)
                tap_code(KC_G);
                set_mods(mods);
                send_keyboard_report();
                return false;
            }
            return true;
        }
    }
    return true;
}

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_BASE] = LAYOUT(
        KC_GRV,         KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_MINS, KC_EQL,  KC_BSPC, KC_DEL,
        LGUI_T(KC_TAB), KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_LBRC, KC_RBRC,          KC_PGUP,
        LCTL_T(KC_ESC), KC_A,    KC_S,    KC_D,    KC_F,    KC_G,    KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT, KC_NUHS, KC_ENT,  KC_PGDN,
        KC_LSFT,        KC_NUBS, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_RSFT, KC_UP,
        KC_LCTL,        KC_LGUI, KC_LALT,                            KC_SPC,             RALT_T(KC_APP), MO(_FN), KC_RCTL, KC_LEFT, KC_DOWN, KC_RGHT
    ),

    [_GAME] = LAYOUT(
        KC_ESC,          _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        KC_TAB,          _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,          _______,
        KC_CAPS,         _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______,         _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______,         _______, _______,                            _______,                   KC_RALT, _______, _______, _______, _______, _______
    ),

    [_FN] = LAYOUT(
        ESC_SWP, KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,  KC_DEL,  _______,
        _______, MS_BTN1, MS_UP,   MS_BTN2, MS_WHLU, _______, KC_INS,  _______, KC_UP,   KC_PAUS, KC_PGUP, KC_HOME, KC_PSCR,          KC_HOME,
        KC_CAPS, MS_LEFT, MS_DOWN, MS_RGHT, MS_WHLD, TG(_GAME), KC_SCRL, KC_LEFT, KC_DOWN, KC_RGHT, KC_PGDN, KC_END, _______, _______, KC_END,
        _______, _______, RM_TOGG, RM_NEXT, RM_HUEU, RM_HUED, RM_SATU, RM_SATD, KC_MUTE, KC_VOLD, KC_VOLU, KC_F20,  _______, _______,
        _______, _______, _______,                            _______,                   MO(_RGB), _______, _______, _______, _______, _______
    ),

    [_RGB] = LAYOUT(
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,          _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, RM_TOGG, RM_NEXT, RM_HUEU, RM_HUED, RM_SATU, RM_SATD, _______, _______, _______, _______, _______, _______,
        _______, _______, _______,                            _______,                   _______, _______, _______, _______, _______, _______
    ),
};
