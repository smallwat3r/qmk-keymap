#pragma once

#include "quantum.h"
#ifdef OS_KEYS_ENABLE
#    include "features/os_keys.h"
#    define USER_SAFE_RANGE OS_KEYS_SAFE_RANGE
#else
#    define USER_SAFE_RANGE SAFE_RANGE
#endif

// Layers and custom keycodes, shared by smallwat3r.c and the features.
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
