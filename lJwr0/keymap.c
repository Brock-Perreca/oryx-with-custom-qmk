#include QMK_KEYBOARD_H
#include "version.h"
#define MOON_LED_LEVEL LED_LEVEL
#ifndef ZSA_SAFE_RANGE
#define ZSA_SAFE_RANGE SAFE_RANGE
#endif

enum custom_keycodes {
  RGB_SLD = ZSA_SAFE_RANGE,
};



#define DUAL_FUNC_0 LT(6, KC_F21)

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [0] = LAYOUT_voyager(
    KC_ESCAPE,      KC_1,           KC_2,           KC_3,           KC_4,           KC_5,                                           KC_6,           KC_7,           KC_8,           KC_9,           KC_0,           TT(4),          
    KC_TAB,         KC_Q,           KC_W,           KC_E,           KC_R,           KC_T,                                           KC_Y,           KC_U,           KC_I,           KC_O,           KC_P,           KC_BSLS,        
    KC_LEFT_SHIFT,  LT(3, KC_A),    MT(MOD_LCTL, KC_S),MT(MOD_LSFT, KC_D),LT(2, KC_F),    KC_G,                                           KC_H,           LT(2, KC_J),    MT(MOD_RSFT, KC_K),MT(MOD_RCTL, KC_L),LT(3, KC_SCLN), KC_QUOTE,
    KC_LEFT_CTRL,   MT(MOD_LGUI, KC_Z),MT(MOD_LALT, KC_X),KC_C,           KC_V,           KC_B,                                           KC_N,           KC_M,           KC_COMMA,       MT(MOD_RALT, KC_DOT),KC_SLASH,       KC_MEH,
                                                    LT(3, KC_SPACE),KC_BSPC,                                        TT(1),          LT(2, KC_ENTER)
  ),
  [1] = LAYOUT_voyager(
    KC_TRANSPARENT, KC_1,           KC_2,           KC_3,           KC_4,           KC_5,                                           KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, OSL(3),         
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_A,           KC_S,           KC_D,           KC_F,           KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_J,           KC_K,           KC_L,           KC_SCLN,        KC_QUOTE,       
    KC_TRANSPARENT, KC_Z,           KC_X,           KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_SLASH,       KC_TRANSPARENT, 
                                                    KC_SPACE,       KC_TRANSPARENT,                                 KC_TRANSPARENT, LT(2, KC_ENTER)
  ),
  [2] = LAYOUT_voyager(
    KC_ESCAPE,      KC_F1,          KC_F2,          KC_F3,          KC_F4,          KC_F5,                                          KC_F6,          KC_F7,          KC_F8,          KC_F9,          KC_F10,         QK_LLCK,        
    KC_AT,          KC_HASH,        KC_EXLM,        KC_DLR,         KC_LCBR,        KC_RCBR,                                        KC_LABK,        KC_7,           KC_8,           KC_9,           KC_SLASH,       KC_F11,         
    KC_TRANSPARENT, LT(3, KC_GRAVE),MT(MOD_LCTL, KC_MINUS),MT(MOD_LSFT, KC_EQUAL),KC_LPRN,        KC_RPRN,                                        KC_RABK,        KC_4,           MT(MOD_RSFT, KC_5),MT(MOD_RCTL, KC_6),DUAL_FUNC_0,    KC_F12,         
    KC_TRANSPARENT, KC_CIRC,        KC_AMPR,        KC_PERC,        KC_LBRC,        KC_RBRC,                                        KC_0,           KC_1,           KC_2,           KC_3,           KC_DOT,         KC_TRANSPARENT, 
                                                    KC_TRANSPARENT, KC_DELETE,                                      KC_0,           KC_TRANSPARENT
  ),
  [3] = LAYOUT_voyager(
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, QK_LLCK,
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_MS_WH_UP,    KC_TRANSPARENT, NAVIGATOR_INC_CPI,                                KC_MS_BTN1,     KC_HOME,        KC_UP,          KC_END,         KC_TRANSPARENT, KC_TRANSPARENT,
    KC_TRANSPARENT, CW_TOGG,        KC_MS_BTN2,     KC_MS_WH_DOWN,  KC_MS_BTN1,     NAVIGATOR_DEC_CPI,                                LCTL(KC_LEFT),  KC_LEFT,        KC_DOWN,        KC_RIGHT,       LCTL(KC_RIGHT), KC_TRANSPARENT,
    KC_CAPS,        KC_TRANSPARENT, KC_TRANSPARENT, KC_MS_BTN3,     KC_TRANSPARENT, KC_TRANSPARENT,                                 KC_TRANSPARENT, LCTL(LSFT(KC_TAB)),LCTL(KC_TAB),   KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
                                                    KC_TRANSPARENT, KC_TRANSPARENT,                                 TO(0),          KC_TRANSPARENT
  ),
  [4] = LAYOUT_voyager(
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, DRAG_SCROLL,                                    KC_TRANSPARENT, RGB_VAD,        RGB_VAI,        RGB_TOG,        KC_TRANSPARENT, KC_TRANSPARENT, 
    KC_TRANSPARENT, KC_TRANSPARENT, KC_MS_BTN2,     OM_U,           KC_MS_BTN1,     KC_MS_WH_UP,                                    KC_TRANSPARENT, KC_AUDIO_VOL_DOWN,KC_AUDIO_VOL_UP,KC_AUDIO_MUTE,  KC_TRANSPARENT, KC_TRANSPARENT,
    KC_LEFT_SHIFT,  KC_TRANSPARENT, OM_L,           OM_D,           OM_R,           KC_MS_WH_DOWN,                                  KC_KP_SLASH,    KC_MEDIA_PREV_TRACK,KC_MEDIA_NEXT_TRACK,KC_MEDIA_PLAY_PAUSE,KC_TRANSPARENT, KC_TRANSPARENT,
    KC_LEFT_CTRL,   OM_CS_L,        OM_CS_U,        OM_CS_D,        OM_CS_R,        KC_MS_BTN3,                                     KC_TRANSPARENT, KC_MY_COMPUTER, KC_SYSTEM_SLEEP,KC_SYSTEM_POWER,KC_TRANSPARENT, KC_TRANSPARENT,
                                                    OM_FAST,        OM_SLOW,                                        KC_TRANSPARENT, KC_TRANSPARENT
  ),
};



uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case MT(MOD_LCTL, KC_S):
            return TAPPING_TERM + 100;
        case MT(MOD_LGUI, KC_Z):
            return TAPPING_TERM + 50;
        case MT(MOD_LALT, KC_X):
            return TAPPING_TERM + 50;
        case MT(MOD_RCTL, KC_L):
            return TAPPING_TERM + 100;
        case KC_QUOTE:
            return TAPPING_TERM + 50;
        case MT(MOD_RALT, KC_DOT):
            return TAPPING_TERM + 50;
        case KC_SLASH:
            return TAPPING_TERM + 50;
        case LT(3, KC_GRAVE):
            return TAPPING_TERM + 50;
        case MT(MOD_LCTL, KC_MINUS):
            return TAPPING_TERM + 50;
        case MT(MOD_RCTL, KC_6):
            return TAPPING_TERM + 50;
        case DUAL_FUNC_0:
            return TAPPING_TERM + 50;
        default:
            return TAPPING_TERM;
    }
}

// ---- Chordal Hold (custom, not from Oryx) ----
// A home-row Ctrl or Shift only acts as a modifier when the next key is on the other hand.
// Same-hand rolls type letters instead of firing shortcuts. Keycodes below are QWERTY; the
// comments give the Colemak letter Windows types.
const char chordal_hold_layout[MATRIX_ROWS][MATRIX_COLS] PROGMEM = LAYOUT(
  'L', 'L', 'L', 'L', 'L', 'L', 'R', 'R', 'R', 'R', 'R', 'R',
  'L', 'L', 'L', 'L', 'L', 'L', 'R', 'R', 'R', 'R', 'R', 'R',
  'L', 'L', 'L', 'L', 'L', 'L', 'R', 'R', 'R', 'R', 'R', 'R',
  'L', 'L', 'L', 'L', 'L', 'L', 'R', 'R', 'R', 'R', 'R', 'R',
  '*', '*', '*', '*'
);

bool get_chordal_hold(uint16_t tap_hold_keycode, keyrecord_t *tap_hold_record,
                      uint16_t other_keycode, keyrecord_t *other_record) {
    // Layer keys (A, T, N, O, Space, Enter, the * key) work as before: either hand.
    if (!IS_QK_MOD_TAP(tap_hold_keycode)) {
        return true;
    }
    // Only Ctrl and Shift get the rule. Win (Z), Alt (X) and AltGr (.) work as before,
    // so Alt+Tab and Win shortcuts stay one-handed.
    if ((QK_MOD_TAP_GET_MODS(tap_hold_keycode) & (MOD_LCTL | MOD_LSFT)) == 0) {
        return true;
    }
    // The left Ctrl (R) keeps its one-handed shortcuts.
    if (tap_hold_keycode == MT(MOD_LCTL, KC_S)) {
        switch (get_tap_keycode(other_keycode)) {
            case KC_Z:   // undo
            case KC_X:   // cut
            case KC_C:   // copy
            case KC_V:   // paste
            case KC_A:   // select all
            case KC_D:   // save (Colemak S)
            case KC_W:   // close tab
            case KC_F:   // new tab (Colemak T)
            case KC_TAB: // switch tab
                return true;
        }
    }
    return get_chordal_hold_default(tap_hold_record, other_record);
}

// ---- Flow Tap tweak ----
// Flow Tap turns a home-row key into a plain letter when it follows another key within
// FLOW_TAP_TERM, which also ate Shift when capitalizing right after a space. Shift after
// Space is now always allowed; mid-word, Flow Tap still guards against misfires.
uint16_t get_flow_tap_term(uint16_t keycode, keyrecord_t *record, uint16_t prev_keycode) {
    if (!is_flow_tap_key(keycode) || !is_flow_tap_key(prev_keycode)) {
        return 0;
    }
    if (IS_QK_MOD_TAP(keycode) && (QK_MOD_TAP_GET_MODS(keycode) & MOD_LSFT) &&
        get_tap_keycode(prev_keycode) == KC_SPC) {
        return 0;
    }
    return FLOW_TAP_TERM;
}


extern rgb_config_t rgb_matrix_config;

RGB hsv_to_rgb_with_value(HSV hsv) {
  RGB rgb = hsv_to_rgb( hsv );
  float f = (float)rgb_matrix_config.hsv.v / UINT8_MAX;
  return (RGB){ f * rgb.r, f * rgb.g, f * rgb.b };
}

void keyboard_post_init_user(void) {
  rgb_matrix_enable();
}

const uint8_t PROGMEM ledmap[][RGB_MATRIX_LED_COUNT][3] = {
    [0] = { {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255}, {188,255,255} },

    [1] = { {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126}, {74,222,126} },

    [2] = { {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255}, {152,255,255} },

    [3] = { {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255}, {63,255,255} },

    [4] = { {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84}, {169,255,84} },

};

void set_layer_color(int layer) {
  for (int i = 0; i < RGB_MATRIX_LED_COUNT; i++) {
    HSV hsv = {
      .h = pgm_read_byte(&ledmap[layer][i][0]),
      .s = pgm_read_byte(&ledmap[layer][i][1]),
      .v = pgm_read_byte(&ledmap[layer][i][2]),
    };
    if (!hsv.h && !hsv.s && !hsv.v) {
        rgb_matrix_set_color( i, 0, 0, 0 );
    } else {
        RGB rgb = hsv_to_rgb_with_value(hsv);
        rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
    }
  }
}

bool rgb_matrix_indicators_user(void) {
  if (rawhid_state.rgb_control) {
      return false;
  }
  if (!keyboard_config.disable_layer_led) { 
    switch (biton32(layer_state)) {
      case 0:
        set_layer_color(0);
        break;
      case 1:
        set_layer_color(1);
        break;
      case 2:
        set_layer_color(2);
        break;
      case 3:
        set_layer_color(3);
        break;
      case 4:
        set_layer_color(4);
        break;
     default:
        if (rgb_matrix_get_flags() == LED_FLAG_NONE) {
          rgb_matrix_set_color_all(0, 0, 0);
        }
    }
  } else {
    if (rgb_matrix_get_flags() == LED_FLAG_NONE) {
      rgb_matrix_set_color_all(0, 0, 0);
    }
  }

  return true;
}




// Override Caps Word to keep it active on KC_SCLN.
// The keyboard sends QWERTY keycodes, but Windows remaps to Colemak.
// In Colemak, QWERTY ';' becomes 'O', so KC_SCLN should behave like a letter.
bool caps_word_press_user(uint16_t keycode) {
    switch (keycode) {
        // Keycodes that continue Caps Word, with shift applied.
        case KC_A ... KC_Z:
        case KC_MINS:
        case KC_SCLN:  // QWERTY ';' is Colemak 'O'
            add_weak_mods(MOD_BIT(KC_LSFT));
            return true;

        // Keycodes that continue Caps Word, without shifting.
        case KC_1 ... KC_0:
        case KC_BSPC:
        case KC_DEL:
        case KC_UNDS:
            return true;

        default:
            return false;
    }
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  // Prevent QMK's default mouse keys from processing - let Orbital Mouse handle it exclusively
  if (IS_MOUSE_KEYCODE(keycode)) {
    return false;
  }

  switch (keycode) {
  case QK_MODS ... QK_MODS_MAX: 
    // Mouse and consumer keys (volume, media) with modifiers work inconsistently across operating systems,
    // this makes sure that modifiers are always applied to the key that was pressed.
    if (IS_MOUSE_KEYCODE(QK_MODS_GET_BASIC_KEYCODE(keycode)) || IS_CONSUMER_KEYCODE(QK_MODS_GET_BASIC_KEYCODE(keycode))) {
    if (record->event.pressed) {
        add_mods(QK_MODS_GET_MODS(keycode));
        send_keyboard_report();
        wait_ms(2);
        register_code(QK_MODS_GET_BASIC_KEYCODE(keycode));
        return false;
      } else {
        wait_ms(2);
        del_mods(QK_MODS_GET_MODS(keycode));
      }
    }
    break;

    case DUAL_FUNC_0:
      if (record->tap.count > 0) {
        if (record->event.pressed) {
          register_code16(KC_ASTR);
        } else {
          unregister_code16(KC_ASTR);
        }
      } else {
        if (record->event.pressed) {
          layer_on(3);
        } else {
          if (!is_layer_locked(3)) {
          layer_off(3);
          }
        }  
      }  
      return false;
    case RGB_SLD:
      if (record->event.pressed) {
        rgblight_mode(1);
      }
      return false;
  }
  return true;
}
