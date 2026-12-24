// smallwat3r's QMK keymap

#include QMK_KEYBOARD_H
#ifdef COMMUNITY_MODULE_SENTENCE_CASE_ENABLE
#    include "sentence_case.h"
#    include "features/external/sentence_case_default.h"
#endif
#include "features/indicator.h"
#ifdef OS_DETECTION_ENABLE
#    include "features/host_os.h"
#endif
#ifdef OS_KEYS_ENABLE
#    include "features/os_keys.h"
#    define USER_SAFE_RANGE OS_KEYS_SAFE_RANGE
#else
#    define USER_SAFE_RANGE SAFE_RANGE
#endif

enum layers {
    BASE, // default layout
    NUM,  // number pad (right side)
    SYM,  // symbols
    SYM2, // lighter symbols, home row passthrough for rolls
    NAV,  // navigation, arrows, brackets
    NAV2, // word navigation, selection
    EDIT, // clipboard, find operations
    FUN,  // function keys
    SYS,  // system (mouse, media, brightness, RGB)
    ROS,  // ROS2 teleop_twist_keyboard
    UNI,  // unicode (French accents)
    GAM,  // gaming (FPS, e.g. Counter-Strike)
};

enum custom_keycodes {
    // macros
    MK_ARROW = USER_SAFE_RANGE, // types "->"
    MK_000,                     // types "000"
    // unicode
    MK_EURO,  // types € (unicode)
    MK_POUND, // types £ (unicode)
    MK_HASH,  // types # (unicode, layout-safe)
    // tap-hold
    MK_RTS, // tap: OSM Shift, hold: Shift+Ctrl+Gui
    MK_RS,  // tap: "sh", hold: Ctrl+Gui
    // text, follows Caps Word, Sentence Case and Autocorrect (see send_text)
    MK_TH,   // types "th"
    MK_WH,   // types "wh"
    MK_BR,   // types "br"
    MK_YOU,  // types "you"
    MK_ION,  // types "ion"
    MK_ING,  // types "ing"
    MK_USER, // types "smallwat3r", always in lowercase
    // host
    MK_MAC, // swaps macOS and Linux shortcuts for the detected OS (host_os.h)
};

enum unicode_names {
    UN_A_GRAVE,      // à
    UN_A_CIRCUMFLEX, // â
    UN_C_CEDILLA,    // ç
    UN_E_ACUTE,      // é
    UN_E_GRAVE,      // è
    UN_E_CIRCUMFLEX, // ê
    UN_E_DIAERESIS,  // ë
    UN_I_CIRCUMFLEX, // î
    UN_I_DIAERESIS,  // ï
    UN_O_CIRCUMFLEX, // ô
    UN_U_GRAVE,      // ù
    UN_U_CIRCUMFLEX, // û
    UN_OE_LIGATURE,  // œ
    UN_GUILL_L,      // «
    UN_GUILL_R,      // »
    UN_EURO,         // €
    UN_POUND,        // £
    UN_HASH,         // #

    // capitals, paired with their lowercase letter by ACCENT()
    UN_A_GRAVE_CAP,      // À
    UN_A_CIRCUMFLEX_CAP, // Â
    UN_C_CEDILLA_CAP,    // Ç
    UN_E_ACUTE_CAP,      // É
    UN_E_GRAVE_CAP,      // È
    UN_E_CIRCUMFLEX_CAP, // Ê
    UN_E_DIAERESIS_CAP,  // Ë
    UN_I_CIRCUMFLEX_CAP, // Î
    UN_I_DIAERESIS_CAP,  // Ï
    UN_O_CIRCUMFLEX_CAP, // Ô
    UN_U_GRAVE_CAP,      // Ù
    UN_U_CIRCUMFLEX_CAP, // Û
    UN_OE_LIGATURE_CAP,  // Œ
};

const uint32_t PROGMEM unicode_map[] = {
    [UN_A_GRAVE]      = 0x00E0, // à
    [UN_A_CIRCUMFLEX] = 0x00E2, // â
    [UN_C_CEDILLA]    = 0x00E7, // ç
    [UN_E_ACUTE]      = 0x00E9, // é
    [UN_E_GRAVE]      = 0x00E8, // è
    [UN_E_CIRCUMFLEX] = 0x00EA, // ê
    [UN_E_DIAERESIS]  = 0x00EB, // ë
    [UN_I_CIRCUMFLEX] = 0x00EE, // î
    [UN_I_DIAERESIS]  = 0x00EF, // ï
    [UN_O_CIRCUMFLEX] = 0x00F4, // ô
    [UN_U_GRAVE]      = 0x00F9, // ù
    [UN_U_CIRCUMFLEX] = 0x00FB, // û
    [UN_OE_LIGATURE]  = 0x0153, // œ
    [UN_GUILL_L]      = 0x00AB, // «
    [UN_GUILL_R]      = 0x00BB, // »
    [UN_EURO]         = 0x20AC, // €
    [UN_POUND]        = 0x00A3, // £
    [UN_HASH]         = 0x0023, // #

    [UN_A_GRAVE_CAP]      = 0x00C0, // À
    [UN_A_CIRCUMFLEX_CAP] = 0x00C2, // Â
    [UN_C_CEDILLA_CAP]    = 0x00C7, // Ç
    [UN_E_ACUTE_CAP]      = 0x00C9, // É
    [UN_E_GRAVE_CAP]      = 0x00C8, // È
    [UN_E_CIRCUMFLEX_CAP] = 0x00CA, // Ê
    [UN_E_DIAERESIS_CAP]  = 0x00CB, // Ë
    [UN_I_CIRCUMFLEX_CAP] = 0x00CE, // Î
    [UN_I_DIAERESIS_CAP]  = 0x00CF, // Ï
    [UN_O_CIRCUMFLEX_CAP] = 0x00D4, // Ô
    [UN_U_GRAVE_CAP]      = 0x00D9, // Ù
    [UN_U_CIRCUMFLEX_CAP] = 0x00DB, // Û
    [UN_OE_LIGATURE_CAP]  = 0x0152, // Œ
};

// define one alias per key to use on the base layer, this is a
// useful level of abstraction in order to define combos
// naming: K_<side><row><position> (L/R, T/H/B/TH, 1-5)
#define K_LT1 KC_L
#define K_LT2 KC_D
#define K_LT3 LT(UNI, KC_P)
#define K_LH1 MT(MOD_LSFT, KC_W)
#define K_LH2 LT(SYM2, KC_R)
#define K_LH3 LT(NUM, KC_T)
#define K_LH4 LT(NAV, KC_S)
#define K_LH5 LT(ROS, KC_G)
#define K_LB1 MT(MOD_LCTL, KC_K)
#define K_LB2 MT(MOD_LALT, KC_M)
#define K_LB3 MT(MOD_LGUI, KC_C)
#define K_LTH1 LT(EDIT, KC_TAB)
#define K_LTH2 LT(FUN, KC_SPC)
#define K_RT1 KC_F
#define K_RT2 KC_O
#define K_RT3 KC_U
#define K_RH1 KC_Y
#define K_RH2 LT(SYS, KC_N)
#define K_RH3 KC_A
#define K_RH4 LT(SYM2, KC_E)
#define K_RH5 MT(MOD_RSFT, KC_I)
#define K_RB1 MT(MOD_RGUI, KC_H)
#define K_RB2 MT(MOD_RALT, KC_COMMA)
#define K_RB3 MT(MOD_RCTL, KC_DOT)
#define K_RTH1 LT(SYS, KC_BSPC)
#define K_RTH2 LT(SYM, KC_ENT)

#ifdef COMBO_ENABLE
#    include "g/keymap_combo.h" // must follow K_* definitions used in combos.def
#endif

// base
//      ┌────┬────┬────┐                    ┌────┬────┬────┐
//      │ L  │ D  │ P  │                    │ F  │ O  │ U  │
// ┌────┼────┼────┼UNI─┼────┐          ┌────┼────┼────┼────┼────┐
// │ W  │ R  │ T  │ S  │ G  │          │ Y  │ N  │ A  │ E  │ I  │
// └LSft┼SYM2┼NUM─┼NAV─┼ROS─┘          └────┼SYS─┼────┼SYM2┼RSft┘
//      │ K  │ M  │ C  │                    │ H  │ ,  │ .  │
//      └LCtl┴LAlt┴LGui┘                    └RGui┴RAlt┴RCtl┘
//                ┌────┬────┐    ┌────┬────┐
//                │Tab │Spc │    │Bsp │Ent │
//                └EDIT┴FUN─┘    └SYS─┴SYM─┘
#define BASE_L_TOP K_LT1, K_LT2, K_LT3
#define BASE_L_HOME K_LH1, K_LH2, K_LH3, K_LH4, K_LH5
#define BASE_L_BOT K_LB1, K_LB2, K_LB3
#define BASE_L_THUMB K_LTH1, K_LTH2
#define BASE_R_TOP K_RT1, K_RT2, K_RT3
#define BASE_R_HOME K_RH1, K_RH2, K_RH3, K_RH4, K_RH5
#define BASE_R_BOT K_RB1, K_RB2, K_RB3
#define BASE_R_THUMB K_RTH1, K_RTH2

// num
//      ┌────┬────┬────┐                    ┌────┬────┬────┐
//      │    │    │    │                    │ 7  │ 8  │ 9  │
// ┌────┼────┼────┼────┼────┐          ┌────┼────┼────┼────┼────┐
// │    │    │░░T░│ .  │    │          │000 │ 4  │ 5  │ 6  │ 0  │
// └────┼────┼────┼────┼────┘          └────┼────┼────┼────┼────┘
//      │    │    │ ,  │                    │ 1  │ 2  │ 3  │
//      └────┴────┴────┘                    └────┴────┴────┘
//                ┌────┬────┐    ┌────┬────┐
//                │    │Spc │    │Bsp │Del │
//                └────┴────┘    └────┴────┘
#define NUM_L_TOP KC_TRNS, KC_TRNS, KC_TRNS
#define NUM_L_HOME KC_TRNS, KC_TRNS, KC_TRNS, KC_DOT, KC_TRNS
#define NUM_L_BOT KC_TRNS, KC_TRNS, KC_COMMA
#define NUM_L_THUMB KC_TRNS, KC_SPC
#define NUM_R_TOP KC_7, KC_8, KC_9
#define NUM_R_HOME MK_000, KC_4, KC_5, KC_6, KC_0
#define NUM_R_BOT KC_1, KC_2, KC_3
#define NUM_R_THUMB KC_BSPC, KC_DEL

// sym
//      ┌────┬────┬────┐                    ┌────┬────┬────┐
//      │ @  │ £  │ $  │                    │ \  │ /  │ ?  │
// ┌────┼────┼────┼────┼────┐          ┌────┼────┼────┼────┼────┐
// │ *  │ -  │ =  │ "  │ %  │          │ !  │ :  │ #  │ ~  │ |  │
// └────┼────┼────┼────┼────┘          └────┼────┼────┼────┼────┘
//      │ +  │ &  │ `  │                    │ <  │ >  │ -> │
//      └────┴────┴────┘                    └────┴────┴────┘
//                ┌────┬────┐    ┌────┬────┐
//                │    │Spc │    │    │░░░░│
//                └────┴────┘    └────┴────┘
#define SYM_L_TOP KC_AT, MK_POUND, S(KC_4)
#define SYM_L_HOME S(KC_8), KC_MINUS, KC_EQUAL, S(KC_QUOTE), S(KC_5)
#define SYM_L_BOT S(KC_EQUAL), S(KC_7), KC_GRAVE
#define SYM_L_THUMB KC_TRNS, KC_SPC
#define SYM_R_TOP KC_BSLS, KC_SLASH, S(KC_SLASH)
#define SYM_R_HOME S(KC_1), S(KC_SCLN), MK_HASH, S(KC_GRAVE), S(KC_BSLS)
#define SYM_R_BOT S(KC_COMMA), S(KC_DOT), MK_ARROW
#define SYM_R_THUMB KC_TRNS, KC_TRNS

// sym2 (lighter layer that eases rolls for home row)
//      ┌────┬────┬────┐                    ┌────┬────┬────┐
//      │ @  │ £  │ $  │                    │ \  │ /  │ ?  │
// ┌────┼────┼────┼────┼────┐          ┌────┼────┼────┼────┼────┐
// │ *  │░░R░│ =  │ "  │ %  │          │ !  │ :  │ a  │░░E░│ |  │
// └────┼─r──┼────┼────┼────┘          └────┼────┼────┼─e──┼────┘
//      │ +  │ &  │ `  │                    │ <  │ >  │ -> │
//      └────┴────┴────┘                    └────┴────┴────┘
//                ┌────┬────┐    ┌────┬────┐
//                │    │Spc │    │    │    │
//                └────┴────┘    └────┴────┘
#define SYM2_L_TOP SYM_L_TOP
#define SYM2_L_HOME S(KC_8), KC_R, KC_EQUAL, S(KC_QUOTE), S(KC_5)
#define SYM2_L_BOT SYM_L_BOT
#define SYM2_L_THUMB SYM_L_THUMB
#define SYM2_R_TOP SYM_R_TOP
#define SYM2_R_HOME S(KC_1), S(KC_SCLN), KC_A, KC_E, S(KC_BSLS)
#define SYM2_R_BOT SYM_R_BOT
#define SYM2_R_THUMB SYM_R_THUMB

// nav
//      ┌────┬────┬────┐                    ┌────┬────┬────┐
//      │    │    │    │                    │ {  │ }  │    │
// ┌────┼────┼────┼────┼────┐          ┌────┼────┼────┼────┼────┐
// │End │    │NAV2│░░S░│    │          │ ←  │ ↓  │ ↑  │ →  │Home│
// └────┼────┼────┼────┼────┘          └────┼────┼────┼────┼────┘
//      │    │    │    │                    │ [  │ ]  │    │
//      └────┴────┴────┘                    └────┴────┴────┘
//                ┌────┬────┐    ┌────┬────┐
//                │ M2 │ M1 │    │Bsp │Del │
//                └────┴────┘    └────┴────┘
#define NAV_L_TOP KC_TRNS, KC_TRNS, KC_TRNS
#define NAV_L_HOME OS_END, KC_TRNS, MO(NAV2), KC_TRNS, KC_TRNS
#define NAV_L_BOT KC_TRNS, KC_TRNS, KC_TRNS
#define NAV_L_THUMB MS_BTN2, MS_BTN1
#define NAV_R_TOP S(KC_LBRC), S(KC_RBRC), KC_TRNS
#define NAV_R_HOME KC_LEFT, KC_DOWN, KC_UP, KC_RIGHT, OS_HOME
#define NAV_R_BOT KC_LBRC, KC_RBRC, KC_TRNS
#define NAV_R_THUMB KC_BSPC, KC_DEL

// nav2
//      ┌────┬────┬────┐                    ┌────┬────┬────┐
//      │    │    │    │                    │    │    │    │
// ┌────┼────┼────┼────┼────┐          ┌────┼────┼────┼────┼────┐
// │    │    │░░░░│░░S░│    │          │ ←W │SelB│SelF│ →W │    │
// └────┼────┼────┼────┼────┘          └────┼────┼────┼────┼────┘
//      │    │    │    │                    │Sel │PgDn│PgUp│
//      └────┴────┴────┘                    └────┴────┴────┘
//                ┌────┬────┐    ┌────┬────┐
//                │    │    │    │BsW │DeW │
//                └────┴────┘    └────┴────┘
#define NAV2_L_TOP KC_TRNS, KC_TRNS, KC_TRNS
#define NAV2_L_HOME KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS
#define NAV2_L_BOT KC_TRNS, KC_TRNS, KC_TRNS
#define NAV2_L_THUMB KC_TRNS, KC_TRNS
#define NAV2_R_TOP KC_TRNS, KC_TRNS, KC_TRNS
#define NAV2_R_HOME OS_L_W, SELWBAK, SELWORD, OS_R_W, KC_TRNS
#define NAV2_R_BOT SELLINE, KC_PGDN, KC_PGUP
#define NAV2_R_THUMB OS_BSPC_W, OS_DEL_W

// edit
//      ┌────┬────┬────┐                    ┌────┬────┬────┐
//      │ F← │Find│ F→ │                    │ {  │ }  │    │
// ┌────┼────┼────┼────┼────┐          ┌────┼────┼────┼────┼────┐
// │All │Cut │Copy│Pste│    │          │ ←  │ ↓  │ ↑  │ →  │    │
// └────┼────┼────┼────┼────┘          └────┼────┼────┼────┼────┘
//      │    │Undo│Redo│                    │ [  │ ]  │    │
//      └────┴────┴────┘                    └────┴────┴────┘
//                ┌────┬────┐    ┌────┬────┐
//                │░░░░│    │    │Bsp │Del │
//                └────┴────┘    └────┴────┘
#define EDIT_L_TOP OS_F_PREV, OS_FIND, OS_F_NEXT
#define EDIT_L_HOME OS_ALL, OS_CUT, OS_COPY, OS_PASTE, KC_TRNS
#define EDIT_L_BOT KC_TRNS, OS_UNDO, OS_REDO
#define EDIT_L_THUMB KC_TRNS, KC_TRNS
#define EDIT_R_TOP S(KC_LBRC), S(KC_RBRC), KC_TRNS
#define EDIT_R_HOME KC_LEFT, KC_DOWN, KC_UP, KC_RIGHT, KC_TRNS
#define EDIT_R_BOT KC_LBRC, KC_RBRC, KC_TRNS
#define EDIT_R_THUMB KC_BSPC, KC_DEL

// fun
//      ┌────┬────┬────┐                    ┌────┬────┬────┐
//      │    │    │    │                    │ F7 │ F8 │ F9 │
// ┌────┼────┼────┼────┼────┐          ┌────┼────┼────┼────┼────┐
// │    │    │    │    │    │          │    │ F4 │ F5 │ F6 │    │
// └────┼────┼────┼────┼────┘          └────┼────┼────┼────┼────┘
//      │    │    │    │                    │ F1 │ F2 │ F3 │
//      └────┴────┴────┘                    └────┴────┴────┘
//                ┌────┬────┐    ┌────┬────┐
//                │    │░░░░│    │BsW │DeW │
//                └────┴────┘    └────┴────┘
#define FUN_L_TOP KC_TRNS, KC_TRNS, KC_TRNS
#define FUN_L_HOME KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS
#define FUN_L_BOT KC_TRNS, KC_TRNS, KC_TRNS
#define FUN_L_THUMB KC_TRNS, KC_TRNS
#define FUN_R_TOP KC_F7, KC_F8, KC_F9
#define FUN_R_HOME KC_TRNS, KC_F4, KC_F5, KC_F6, KC_TRNS
#define FUN_R_BOT KC_F1, KC_F2, KC_F3
#define FUN_R_THUMB OS_BSPC_W, OS_DEL_W

// sys
//      ┌────┬────┬────┐                    ┌────┬────┬────┐
//      │Play│ M4 │ M5 │                    │Mute│Vol-│Vol+│
// ┌────┼────┼────┼────┼────┐          ┌────┼────┼────┼────┼────┐
// │End │Wh→ │Wh↑ │Wh↓ │Wh← │          │Ms← │░░N░│Ms↑ │Ms→ │Home│
// └────┼────┼────┼────┼────┘          └────┼Ms↓─┼────┼────┼────┘
//      │Mctl│Bri-│Bri+│                    │RGB │Zm- │Zm+ │
//      └────┴────┴────┘                    └────┴────┴────┘
//                ┌────┬────┐    ┌────┬────┐
//                │ M2 │ M1 │    │░░░░│    │
//                └────┴────┘    └────┴────┘
#define SYS_L_TOP KC_MPLY, MS_BTN4, MS_BTN5
#define SYS_L_HOME OS_END, MS_WHLR, MS_WHLU, MS_WHLD, MS_WHLL
#define SYS_L_BOT KC_MCTL, KC_BRID, KC_BRIU
#define SYS_L_THUMB MS_BTN2, MS_BTN1
#define SYS_R_TOP KC_MUTE, KC_VOLD, KC_VOLU
#define SYS_R_HOME MS_LEFT, MS_DOWN, MS_UP, MS_RGHT, OS_HOME
#define SYS_R_BOT UG_TOGG, OS_ZOOM_OUT, OS_ZOOM_IN
#define SYS_R_THUMB KC_TRNS, KC_TRNS

// ros (ros2 teleop)
//      ┌────┬────┬────┐                    ┌────┬────┬────┐
//      │    │    │    │                    │ U  │ I  │ O  │
// ┌────┼────┼────┼────┼────┐          ┌────┼────┼────┼────┼────┐
// │    │    │    │    │░░G░│          │ Q  │ J  │ K  │ L  │ Z  │
// └────┼────┼────┼────┼────┘          └────┼────┼────┼────┼────┘
//      │    │    │    │                    │ M  │ ,  │ .  │
//      └────┴────┴────┘                    └────┴────┴────┘
//                ┌────┬────┐    ┌────┬────┐
//                │    │    │    │    │    │
//                └────┴────┘    └────┴────┘
#define ROS_L_TOP KC_TRNS, KC_TRNS, KC_TRNS
#define ROS_L_HOME KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS
#define ROS_L_BOT KC_TRNS, KC_TRNS, KC_TRNS
#define ROS_L_THUMB KC_TRNS, KC_TRNS
#define ROS_R_TOP KC_U, KC_I, KC_O
#define ROS_R_HOME KC_Q, KC_J, KC_K, KC_L, KC_Z
#define ROS_R_BOT KC_M, KC_COMMA, KC_DOT
#define ROS_R_THUMB KC_TRNS, KC_TRNS

// gam (gaming layer)
//      ┌────┬────┬────┐                    ┌────┬────┬────┐
//      │ Q  │ W  │ E  │                    │ F1 │ F2 │ F5 │
// ┌────┼────┼────┼────┼────┐          ┌────┼────┼────┼────┼────┐
// │Shft│ A  │ S  │ D  │ R  │          │ Y  │ 4  │ 5  │ 6  │ G  │
// └────┼────┼────┼────┼────┘          └────┼────┼────┼────┼────┘
//      │Ctrl│ B  │ X  │                    │ 1  │ 2  │ 3  │
//      └────┴────┴────┘                    └────┴────┴────┘
//                ┌────┬────┐    ┌────┬────┐
//                │Tab │Spc │    │TOGG│Ent │
//                └────┴────┘    └────┴────┘
#define GAM_L_TOP KC_Q, KC_W, KC_E
#define GAM_L_HOME KC_LSFT, KC_A, KC_S, KC_D, KC_R
#define GAM_L_BOT KC_LCTL, KC_B, KC_X
#define GAM_L_THUMB KC_TAB, KC_SPC
#define GAM_R_TOP KC_F1, KC_F2, KC_F5
#define GAM_R_HOME KC_Y, KC_4, KC_5, KC_6, KC_G
#define GAM_R_BOT KC_1, KC_2, KC_3
#define GAM_R_THUMB TG(GAM), KC_ENT

// uni (unicode)
//      ┌────┬────┬────┐                    ┌────┬────┬────┐
//      │ ë  │ ï  │░░P░│                    │ ê  │ â  │ û  │
// ┌────┼────┼────┼────┼────┐          ┌────┼────┼────┼────┼────┐
// │ «  │ »  │    │    │    │          │ ù  │ è  │ à  │ é  │ ç  │
// └────┼────┼────┼────┼────┘          └────┼────┼────┼────┼────┘
//      │    │    │    │                    │ ô  │ î  │ œ  │
//      └────┴────┴────┘                    └────┴────┴────┘
//                ┌────┬────┐    ┌────┬────┐
//                │    │    │    │    │    │
//                └────┴────┘    └────┴────┘
// Lowercase letter, or its capital with Shift (see process_accent).
#define ACCENT(name) UP(name, name##_CAP)
#define UNI_L_TOP ACCENT(UN_E_DIAERESIS), ACCENT(UN_I_DIAERESIS), KC_TRNS
#define UNI_L_HOME UM(UN_GUILL_L), UM(UN_GUILL_R), KC_TRNS, KC_TRNS, KC_TRNS
#define UNI_L_BOT KC_TRNS, KC_TRNS, KC_TRNS
#define UNI_L_THUMB KC_TRNS, KC_TRNS
#define UNI_R_TOP ACCENT(UN_E_CIRCUMFLEX), ACCENT(UN_A_CIRCUMFLEX), ACCENT(UN_U_CIRCUMFLEX)
#define UNI_R_HOME                                                                  \
    ACCENT(UN_U_GRAVE), ACCENT(UN_E_GRAVE), ACCENT(UN_A_GRAVE), ACCENT(UN_E_ACUTE), \
        ACCENT(UN_C_CEDILLA)
#define UNI_R_BOT ACCENT(UN_O_CIRCUMFLEX), ACCENT(UN_I_CIRCUMFLEX), ACCENT(UN_OE_LIGATURE)
#define UNI_R_THUMB KC_TRNS, KC_TRNS

#define LAYOUT_wrapper(...) LAYOUT(__VA_ARGS__)
// clang-format off
#define LAYER_DEF(layer) LAYOUT_wrapper( \
    layer##_L_TOP,   layer##_R_TOP, \
    layer##_L_HOME,  layer##_R_HOME, \
    layer##_L_BOT,   layer##_R_BOT, \
    layer##_L_THUMB, layer##_R_THUMB \
)

// Shared by both keyboards, whose keymap.c only includes this file.
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [BASE] = LAYER_DEF(BASE),
    [NUM]  = LAYER_DEF(NUM),
    [SYM]  = LAYER_DEF(SYM),
    [SYM2] = LAYER_DEF(SYM2),
    [NAV]  = LAYER_DEF(NAV),
    [NAV2] = LAYER_DEF(NAV2),
    [EDIT] = LAYER_DEF(EDIT),
    [FUN]  = LAYER_DEF(FUN),
    [SYS]  = LAYER_DEF(SYS),
    [ROS]  = LAYER_DEF(ROS),
    [UNI]  = LAYER_DEF(UNI),
    [GAM]  = LAYER_DEF(GAM),
};
// clang-format on

// clang-format off
#ifdef CHORDAL_HOLD
const char chordal_hold_layout[MATRIX_ROWS][MATRIX_COLS] PROGMEM =
    LAYOUT(
             'L', 'L', 'L',            'R', 'R', 'R',
        'L', 'L', 'L', 'L', 'L',  'R', 'R', 'R', 'R', 'R',
             'L', 'L', 'L',            'R', 'R', 'R',
                       '*', '*',  '*', '*'
    );
#endif
// clang-format on

#ifdef OS_DETECTION_ENABLE
// The OS keys, Select Word and the Unicode input all follow host_os.h, so a
// swap with MK_MAC changes them together.
static void set_host_unicode_mode(bool mac) {
    set_unicode_input_mode(mac ? UNICODE_MODE_MACOS : UNICODE_MODE_LINUX);
}

bool process_detected_host_os_user(os_variant_t detected_os) {
    set_host_unicode_mode(host_os_is_mac_for(detected_os));
    return true;
}

#    ifdef COMMUNITY_MODULE_SELECT_WORD_ENABLE
bool select_word_host_is_mac(void) {
    return host_os_is_mac();
}
#    endif
#endif

#ifdef COMBO_TERM_PER_COMBO
uint16_t get_combo_term(uint16_t combo_index, combo_t *combo) {
    switch (combo_index) {
        case C_BL_RS:
        case C_BL_WH:
        case C_BR_UNDS:
        case C_BR_DASH:
        case C_BL_B:
            return COMBO_TERM_RELAXED;
        case C_BL_LBRC:
        case C_BR_RBRC:
        case C_BL_LPRN:
        case C_BR_RPRN:
            return COMBO_TERM_TIGHT;
    }
    return COMBO_TERM;
}
#endif

// Tap-hold keys that are held while typing, so they have to work as holds
// straight after any letter, their own included.
static bool is_held_while_typing(uint16_t keycode) {
    switch (keycode) {
        case K_LH1: // Shift
        case K_RH5: // Shift
        case K_LH2: // SYM2, quick symbols
        case K_RH4: // SYM2, quick symbols
        case K_LT3: // UNI, accents
        case K_LH4: // NAV, arrows
        case K_LH3: // NUM, numbers
            return true;
    }
    return false;
}

#ifdef FLOW_TAP_TERM
// Flow Tap: a tap-hold key pressed right after a letter types its own letter at
// once, without waiting to see whether it is held.
uint16_t get_flow_tap_term(uint16_t keycode, keyrecord_t *record, uint16_t prev_keycode) {
    if (is_held_while_typing(keycode)) {
        return 0;
    }
    return is_flow_tap_key(keycode) && is_flow_tap_key(prev_keycode) ? FLOW_TAP_TERM : 0;
}
#endif

#ifdef QUICK_TAP_TERM_PER_KEY
// Quick tap: a tap-hold key tapped then held repeats its letter. With no term
// the hold counts instead, as in "opé", where P is tapped then held for UNI.
uint16_t get_quick_tap_term(uint16_t keycode, keyrecord_t *record) {
    return is_held_while_typing(keycode) ? 0 : QUICK_TAP_TERM;
}
#endif

static bool is_gam_combo(uint16_t combo_index) {
    switch (combo_index) {
        case C_GAM_ESC:
        case C_GAM_GRV:
        case C_GAM_F3:
            return true;
    }
    return false;
}

// GAM has its own combos and no others. A key waits for the combos its keycode
// is in, so those of other layers would delay A, D and Space on GAM, and a fast
// roll on other layers, NUM for example, could fire those of GAM.
bool combo_should_trigger(uint16_t combo_index, combo_t *combo, uint16_t keycode,
                          keyrecord_t *record) {
    return is_gam_combo(combo_index) == IS_LAYER_ON(GAM);
}

static char to_upper(char c) {
    return (c >= 'a' && c <= 'z') ? (char)(c - 'a' + 'A') : c;
}

// Runs a letter through Autocorrect as if it had been typed. Returns false when
// it completed a typo: the correction is sent already, and includes the letter.
static bool autocorrect_letter(char letter) {
#ifdef AUTOCORRECT_ENABLE
    keyrecord_t record = {.event = MAKE_KEYEVENT(0, 0, true)};
    return process_autocorrect(KC_A + (letter - 'a'), &record);
#else
    return true;
#endif
}

// Types text, in lowercase letters only, as if each letter had been typed: all
// uppercase while Caps Word is on, first letter capitalised at the start of a
// sentence, typos corrected. Text sent from a macro bypasses these features, so
// they are applied here.
static void send_text(const char *text) {
    bool upper_all   = false;
    bool upper_first = false;
#ifdef CAPS_WORD_ENABLE
    upper_all = is_caps_word_on();
#endif
#ifdef COMMUNITY_MODULE_SENTENCE_CASE_ENABLE
    if (is_sentence_case_primed()) {
        upper_first = true;
        // The text opens the sentence, so the next letter typed must not be
        // capitalised as well.
        sentence_case_clear();
    }
#endif
    for (const char *c = text; *c != '\0'; ++c) {
        if (!autocorrect_letter(*c)) {
            continue;
        }
        const bool upper = upper_all || (upper_first && c == text);
        send_char(upper ? to_upper(*c) : *c);
    }
}

// Text typed by combos. These are custom keycodes rather than gboards SUBS,
// which sends its string straight to the host, so that they reach
// process_record_user and go through send_text.
static const char *text_macro(uint16_t keycode) {
    switch (keycode) {
        case MK_TH:
            return "th";
        case MK_WH:
            return "wh";
        case MK_BR:
            return "br";
        case MK_YOU:
            return "you";
        case MK_ION:
            return "ion";
        case MK_ING:
            return "ing";
        case MK_USER:
            return "smallwat3r";
    }
    return NULL;
}

static bool process_text_macro(uint16_t keycode, keyrecord_t *record) {
    const char *text = text_macro(keycode);
    if (text == NULL) {
        return true;
    }
    if (record->event.pressed) {
        if (keycode == MK_USER) {
            send_string(text); // a name, sent as is
        } else {
            send_text(text);
        }
    }
    return false;
}

// Accented letters of the UNI layer, capitalised as a plain letter would be: by
// Shift, held or one-shot, by Caps Word and by Sentence Case, which arms a
// one-shot Shift.
static bool process_accent(uint16_t keycode, keyrecord_t *record) {
    if (!IS_QK_UNICODEMAP_PAIR(keycode)) {
        return true;
    }
    if (record->event.pressed) {
#ifdef CAPS_WORD_ENABLE
        if (is_caps_word_on()) {
            add_weak_mods(MOD_BIT(KC_LSFT));
        }
#endif
        const uint8_t index = unicodemap_index(keycode);
        // Used up here, or it would shift the first digit of the Unicode input.
        del_oneshot_mods(MOD_MASK_SHIFT);
#ifdef AUTOCORRECT_ENABLE
        // Not a letter it knows, this makes it forget the word typed so far.
        process_autocorrect(keycode, record);
#endif
        register_unicodemap(index);
    }
    // Handled here in full: Caps Word would turn itself off on this keycode.
    return false;
}

// Combo tap-hold keys. Their mods are held from the press so that hotkeys work
// straight away. The release decides: a tap if it comes within TAPPING_TERM
// and no other key was pressed meanwhile, a hold otherwise.
typedef struct {
    uint16_t keycode;
    uint16_t time;
    bool     interrupted;
} tap_hold_state_t;

static tap_hold_state_t tap_hold_state = {0};

static uint8_t tap_hold_mods(uint16_t keycode) {
    switch (keycode) {
        case MK_RTS:
            return MOD_BIT(KC_LSFT) | MOD_BIT(KC_LCTL) | MOD_BIT(KC_LGUI);
        case MK_RS:
            return MOD_BIT(KC_LCTL) | MOD_BIT(KC_LGUI);
    }
    return 0;
}

static void tap_hold_tap(uint16_t keycode) {
    switch (keycode) {
        case MK_RTS:
            set_oneshot_mods(MOD_BIT(KC_LSFT));
            break;
        case MK_RS:
            send_text("sh");
            break;
    }
}

// Any other key pressed while a tap-hold is down means it is being used as a
// modifier, so its release must not tap.
static void tap_hold_track_interrupt(uint16_t keycode, keyrecord_t *record) {
    if (record->event.pressed && tap_hold_state.keycode != KC_NO &&
        keycode != tap_hold_state.keycode) {
        tap_hold_state.interrupted = true;
    }
}

static bool process_tap_hold(uint16_t keycode, keyrecord_t *record) {
    const uint8_t mods = tap_hold_mods(keycode);
    if (mods == 0) {
        return true;
    }

    if (record->event.pressed) {
        tap_hold_state.keycode     = keycode;
        tap_hold_state.time        = record->event.time;
        tap_hold_state.interrupted = false;
        register_mods(mods);
        return false;
    }

    unregister_mods(mods);
    const bool is_tap = tap_hold_state.keycode == keycode && !tap_hold_state.interrupted &&
                        TIMER_DIFF_16(record->event.time, tap_hold_state.time) < TAPPING_TERM;

    tap_hold_state.keycode = KC_NO;
    if (is_tap) {
        tap_hold_tap(keycode);
    }
    return false;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    // First, so that every key press interrupts a held combo tap-hold,
    // including the ones consumed by the handlers below.
    tap_hold_track_interrupt(keycode, record);
#ifdef OS_KEYS_ENABLE
    if (!process_os_keys(keycode, record)) {
        return false;
    }
#endif
    // Their casing follows Caps Word and Sentence Case through send_text.
    if (!process_tap_hold(keycode, record)) {
        return false;
    }
    if (!process_text_macro(keycode, record)) {
        return false;
    }
    if (!process_accent(keycode, record)) {
        return false;
    }

    if (!record->event.pressed) {
        return true;
    }

    switch (keycode) {
        case MK_ARROW:
            SEND_STRING("->");
            return false;
        case MK_000:
            SEND_STRING("000");
            return false;
        // Use unicode to ensure these symbols are always printed
        // correctly regardless of host keyboard layout
        case MK_EURO:
            register_unicodemap(UN_EURO);
            return false;
        case MK_POUND:
            register_unicodemap(UN_POUND);
            return false;
        case MK_HASH:
            register_unicodemap(UN_HASH);
            return false;
#ifdef AUTOCORRECT_ENABLE
        case AC_TOGG:
            // Autocorrect toggles after this: flash 1 = turning ON, 2 = OFF
            indicator_flash(autocorrect_is_enabled() ? 2 : 1);
            return true;
#endif
#ifdef OS_DETECTION_ENABLE
        case MK_MAC: {
            // flash 1 = macOS shortcuts now, 2 = Linux ones
            const bool mac = host_os_toggle_mac();
            set_host_unicode_mode(mac);
            indicator_flash(mac ? 1 : 2);
            return false;
        }
#endif
#ifdef COMMUNITY_MODULE_SENTENCE_CASE_ENABLE
        case SENTENCE_CASE_TOGGLE:
            // The module has toggled it already: flash 1 = now ON, 2 = OFF
            indicator_flash(is_sentence_case_on() ? 1 : 2);
            return false;
#endif
    }
    return true;
}

// Autocorrect and Sentence Case are paused on GAM by skipping them, not by
// switching them off: their on/off state is left alone, so there is nothing
// to restore afterwards, and autocorrect_enable/disable would write EEPROM on
// every GAM toggle.
#ifdef AUTOCORRECT_ENABLE
bool process_autocorrect_user(uint16_t *keycode, keyrecord_t *record, uint8_t *typo_buffer_size,
                              uint8_t *mods) {
    if (IS_LAYER_ON(GAM)) {
        *typo_buffer_size = 0; // nothing typed before GAM carries over
        return false;
    }
    return process_autocorrect_default_handler(keycode, record, typo_buffer_size, mods);
}
#endif

#ifdef COMMUNITY_MODULE_SENTENCE_CASE_ENABLE
// The Sentence Case module sees every key before process_record_user. Left to
// its default it resets itself on keycodes it does not know, so these are
// ignored instead:
// - the R+S tap, cased by send_text on release, which needs the state from
//   before the key
// - R+T+S, a modifier
// - everything on GAM, where Sentence Case is paused (see layer_state_set_user)
// The other text combos and the accented letters count as a letter, so that a
// sentence can start or end with one.
char sentence_case_press_user(uint16_t keycode, keyrecord_t *record, uint8_t mods) {
    if (IS_LAYER_ON(GAM) || tap_hold_mods(keycode) != 0) {
        return '\0';
    }
    if (keycode == MK_USER) {
        // Opens the sentence without a capital, nor one for the next word.
        sentence_case_clear();
    }
    if (text_macro(keycode) != NULL || IS_QK_UNICODEMAP_PAIR(keycode)) {
        keycode = KC_A;
    }
    return sentence_case_press_default(keycode, record, mods);
}

// Abbreviations that do not end a sentence. This replaces the module's own
// list, which is vs. and etc. only.
bool sentence_case_check_ending(const uint16_t *buffer) {
    return !(SENTENCE_CASE_JUST_TYPED(KC_SPC, KC_V, KC_S, KC_DOT) ||
             SENTENCE_CASE_JUST_TYPED(KC_SPC, KC_E, KC_T, KC_C, KC_DOT) ||
             SENTENCE_CASE_JUST_TYPED(KC_SPC, KC_C, KC_F, KC_DOT) ||
             SENTENCE_CASE_JUST_TYPED(KC_SPC, KC_A, KC_P, KC_P, KC_R, KC_O, KC_X, KC_DOT));
}
#endif

layer_state_t layer_state_set_user(layer_state_t state) {
#ifdef COMMUNITY_MODULE_SENTENCE_CASE_ENABLE
    // Sentence Case ignores every key on GAM (see sentence_case_press_user),
    // clearing it on the way in means it starts afresh when GAM is toggled
    // off.
    if (IS_LAYER_ON_STATE(state, GAM)) {
        sentence_case_clear();
    }
#endif
    return state;
}

// Indicator hooks. The indicator modules only expose functions (see
// features/indicator.h), every QMK hook lives here.
bool led_update_user(led_t led_state) {
    indicator_caps_lock(led_state.caps_lock);
    return true;
}

#ifdef CAPS_WORD_ENABLE
void caps_word_set_user(bool active) {
    indicator_caps_word(active);
}
#endif

#ifdef AUTOCORRECT_ENABLE
bool apply_autocorrect(uint8_t backspaces, const char *str, char *typo, char *correct) {
    indicator_autocorrected();
    return true;
}
#endif

void oneshot_mods_changed_user(uint8_t mods) {
    indicator_oneshot_mods(mods);
}

void keyboard_post_init_user(void) {
    indicator_init();
#ifdef OS_DETECTION_ENABLE
    host_os_init();
#endif
#ifdef AUTOCORRECT_ENABLE
    if (!autocorrect_is_enabled()) autocorrect_enable();
#endif
}
