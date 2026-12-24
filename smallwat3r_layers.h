#pragma once

// The layers, their keys and the Unicode characters. This defines the tables
// that QMK reads (keymaps, unicode_map), so only smallwat3r.c may include it.

#include QMK_KEYBOARD_H
#include "smallwat3r_keycodes.h"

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

// Shared by both keyboards, whose keymap.c only includes smallwat3r.c.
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
