# Smallwat3r's QMK Keymap

Custom 26-key layout for the [Smallcat](https://github.com/smallwat3r/smallcat) keyboard, designed to minimise pinky strain.

Uses very light switches (Kailh Ambients Nocturnal, 20g) and relies heavily on combos for missing keys.

The same keymap builds for both versions of the Smallcat, both RP2040-based:

| Keyboard       | Build                          | Indicator |
|----------------|--------------------------------|-----------|
| `smallcat/26`  | split, one controller per half | RGB LED   |
| `smallcat/uni` | unibody                        | LED       |

## Setup

This is a [QMK external userspace](https://docs.qmk.fm/newbs_external_userspace).
It needs the [QMK CLI](https://docs.qmk.fm/newbs_getting_started), with
`qmk_firmware` in `~/qmk_firmware`.

An external userspace only holds keymaps, so the keyboard definitions in
`keyboards/smallcat` have to be copied into `qmk_firmware` before the first
build, and again after changing a `keyboard.json`:

```
make copy-boards # Replaces ~/qmk_firmware/keyboards/smallcat
```

## Building

```
make             # Show available targets
make all         # Build all keyboards
make 26          # Build smallcat/26
make uni         # Build smallcat/uni
make flash-26    # Flash smallcat/26
make flash-uni   # Flash smallcat/uni
make format      # Format code with clang-format
make autocorrect # Generate autocorrect data from dictionary
make copy-boards # Copy board files to qmk_firmware
make clean       # Clean build artifacts
```

Compiled UF2 files are placed in the `uf2/` directory, which is not tracked.

CI builds both keyboards against the latest QMK on every push to `main`, every
week and on demand. The UF2 files are in the `firmware` artefact of each run,
in the Actions tab.

## Flashing

`make flash-26` and `make flash-uni` build the firmware, then wait for the
controller to be in bootloader mode: hold its BOOT button while plugging it
in, and it shows up as an `RPI-RP2` drive.

Without the QMK toolchain, copy a UF2 file (from `uf2/` or from CI) onto that
drive instead. The split `26` has a controller in each half, flash both.

## Features

- **Combos** type the letters and symbols that have no key of their own, they
  are listed under each layer below. The text combos (`th`, `wh`, `br`, `sh`,
  `you`, `ion`, `ing`) follow Caps Word and Sentence Case.
- **Combo tap-holds** (`R+S`, `R+T+S`) hold their modifiers straight away. They
  only count as a tap when released within 220 ms with no other key pressed.
- **Caps Word** (`S+N`) types the current word in capitals.
- **Sentence Case** capitalises the first letter of each sentence. It is on at
  power-up and toggled with `Mctl+Bri-+Bri+` on SYS.
- **Autocorrect** fixes about 1,200 common typos listed in
  `autocorrection_dict.txt`. It is on at power-up and toggled with
  `Play+M4+M5` on SYS. Run `make autocorrect` after editing the dictionary.
- **GAM** pauses Autocorrect and Sentence Case while it is on, and restores
  them when it is toggled off.
- **OS-aware shortcuts**: clipboard, undo, find, word navigation, Home/End,
  zoom and screenshot send the macOS shortcut (Cmd or Option) on macOS and the
  Ctrl one elsewhere, using QMK's OS detection.
- **Select word** (NAV2): `SelB`/`SelF` select the word backward or forward,
  pressing again extends the selection, `Sel` selects the line.
- **Unicode**: `£`, `€`, `#` and the French characters of UNI are typed through
  the host's Unicode input, so they work whatever the host keyboard layout is.
  The input mode follows OS detection, and the host needs:
  - macOS: the Unicode Hex Input input source, added in the keyboard settings
    and selected.
  - Linux: IBus, which handles Ctrl+Shift+U. Without IBus it only works in GTK
    apps.
  - Windows is not set up, these keys do not work there.

### Indicators

| Event                                | `uni` (LED)       | `26` (RGB LED)              |
|--------------------------------------|-------------------|-----------------------------|
| Idle                                 | off               | white                       |
| Caps Word                            | on                | red                         |
| Caps Lock                            |                   | red                         |
| One-shot Shift armed                 | slow blink        | green                       |
| Autocorrect fixes a word             | double flash      |                             |
| Autocorrect or Sentence Case toggled | 1 flash on, 2 off | blue, 1 flash on, 2 off     |
| Power-up                             | 3 blinks          |                             |

### Timing

Tapping term is 220 ms, with Permissive Hold and Chordal Hold: a tap-hold key
pressed together with another key on the same hand counts as a tap (thumb keys
are exempt). Combo keys must be pressed within 35 ms of each other, 20 ms for
the bracket combos and 50 ms for a few that are harder to hit together. These
are set in `smallwat3r_config.h` and `get_combo_term()`.

### Optional modules

`rules.mk` switches some modules with flags: `SELECT_WORD_ENABLE`,
`SENTENCE_CASE_ENABLE`, `LED_INDICATOR_ENABLE` and `RGB_INDICATOR_ENABLE`. A
keyboard's own `keymaps/default/rules.mk` sets them before including the shared
one. The LED and RGB indicators cannot both be enabled.

## Repository layout

| Path                      | Contents |
|---------------------------|----------|
| `smallwat3r.c`            | Layers, custom keycodes and macros, shared by both keyboards |
| `combos.def`              | Combos |
| `smallwat3r_config.h`     | Timing, mouse keys and Unicode settings |
| `rules.mk`                | QMK features and optional modules |
| `features/`               | OS-aware shortcuts and the indicators, `external/` holds third-party code |
| `keyboards/smallcat/`     | Keyboard definitions and per-keyboard keymap settings |
| `autocorrection_dict.txt` | Autocorrect dictionary, `autocorrect_data.h` is generated from it |

## Smallcat keymap

Legend: `░░░░` = held key to activate layer. Most layers are held,
GAM is toggled on/off via the `G+I` combo.

```
BASE
     ┌────┬────┬────┐                    ┌────┬────┬────┐
     │ L  │ D  │ P  │                    │ F  │ O  │ U  │
┌────┼────┼────┼UNI─┼────┐          ┌────┼────┼────┼────┼────┐
│ W  │ R  │ T  │ S  │ G  │          │ Y  │ N  │ A  │ E  │ I  │
└LSft┼SYM2┼NUM─┼NAV─┼ROS─┘          └────┼SYS─┼────┼SYM2┼RSft┘
     │ K  │ M  │ C  │                    │ H  │ ,  │ .  │
     └LCtl┴LAlt┴LGui┘                    └RGui┴RAlt┴RCtl┘
               ┌────┬────┐    ┌────┬────┐
               │Tab │Spc │    │Bsp │Ent │
               └EDIT┴FUN─┘    └SYS─┴SYM─┘

  Combos (left):
    L+D+P = Z     D+P = Q     L+P = [      K+C = (
    R+T = B       R+C = "br"  K+M = X      M+C = J      T+C = V
    T+S = "th"    W+S = "wh"
    R+S tap = "sh"       R+S hold = Ctl+Gui
    R+T+S tap = OSM Sft  R+T+S hold = Sft+Ctl+Gui
    W+C = ".com"  W+P = "@gmail.com"  W+G = "smallwat3r"

  Combos (right):
    N+A+E = Esc  N+E = '      F+U = ]      H+. = )
    H+A = _      H+, = -      ,+. = ;
    U+N = "you"  H+E = "ion"  N+I = "ing"

  Combos (both):
    S+N = Caps Word           G+Y = Screenshot           G+I = Toggle GAM

NUM (hold T) - number pad
     ┌────┬────┬────┐                    ┌────┬────┬────┐
     │    │    │    │                    │ 7  │ 8  │ 9  │
┌────┼────┼────┼────┼────┐          ┌────┼────┼────┼────┼────┐
│    │    │░░T░│ .  │    │          │000 │ 4  │ 5  │ 6  │ 0  │
└────┼────┼────┼────┼────┘          └────┼────┼────┼────┼────┘
     │    │    │ ,  │                    │ 1  │ 2  │ 3  │
     └────┴────┴────┘                    └────┴────┴────┘
               ┌────┬────┐    ┌────┬────┐
               │    │Spc │    │Bsp │Del │
               └────┴────┘    └────┴────┘

SYM (hold Ent) - symbols
     ┌────┬────┬────┐                    ┌────┬────┬────┐
     │ @  │ £  │ $  │                    │ \  │ /  │ ?  │
┌────┼────┼────┼────┼────┐          ┌────┼────┼────┼────┼────┐
│ *  │ -  │ =  │ "  │ %  │          │ !  │ :  │ #  │ ~  │ |  │
└────┼────┼────┼────┼────┘          └────┼────┼────┼────┼────┘
     │ +  │ &  │ `  │                    │ <  │ >  │ -> │
     └────┴────┴────┘                    └────┴────┴────┘
               ┌────┬────┐    ┌────┬────┐
               │    │Spc │    │    │░░░░│
               └────┴────┘    └────┴────┘

  Combos: £+$ = €    =+" = """    &+` = ```    =+` = ^    *+Spc = indent
  (^ has no key of its own, this combo is the only way to type it)

SYM2 (hold R or E) - symbols with home row passthrough for rolls
     ┌────┬────┬────┐                    ┌────┬────┬────┐
     │ @  │ £  │ $  │                    │ \  │ /  │ ?  │
┌────┼────┼────┼────┼────┐          ┌────┼────┼────┼────┼────┐
│ *  │░░R░│ =  │ "  │ %  │          │ !  │ :  │ a  │░░E░│ |  │
└────┼─r──┼────┼────┼────┘          └────┼────┼────┼─e──┼────┘
     │ +  │ &  │ `  │                    │ <  │ >  │ -> │
     └────┴────┴────┘                    └────┴────┴────┘
               ┌────┬────┐    ┌────┬────┐
               │    │Spc │    │    │    │
               └────┴────┘    └────┴────┘

  Combos: £+$ = €    =+" = """    &+` = ```    =+` = ^    *+Spc = indent
  (^ has no key of its own, this combo is the only way to type it)

NAV (hold S) - navigation and brackets
     ┌────┬────┬────┐                    ┌────┬────┬────┐
     │    │    │    │                    │ {  │ }  │    │
┌────┼────┼────┼────┼────┐          ┌────┼────┼────┼────┼────┐
│End │    │NAV2│░░S░│    │          │ ←  │ ↓  │ ↑  │ →  │Home│
└────┼────┼────┼────┼────┘          └────┼────┼────┼────┼────┘
     │    │    │    │                    │ [  │ ]  │    │
     └────┴────┴────┘                    └────┴────┴────┘
               ┌────┬────┐    ┌────┬────┐
               │ M2 │ M1 │    │Bsp │Del │
               └────┴────┘    └────┴────┘

NAV2 (hold S + NAV2) - word navigation and selection
     ┌────┬────┬────┐                    ┌────┬────┬────┐
     │    │    │    │                    │    │    │    │
┌────┼────┼────┼────┼────┐          ┌────┼────┼────┼────┼────┐
│    │    │░░░░│░░S░│    │          │ ←W │SelB│SelF│ →W │    │
└────┼────┼────┼────┼────┘          └────┼────┼────┼────┼────┘
     │    │    │    │                    │Sel │    │    │
     └────┴────┴────┘                    └────┴────┴────┘
               ┌────┬────┐    ┌────┬────┐
               │    │    │    │BsW │DeW │
               └────┴────┘    └────┴────┘

  ←W/→W = word left/right    SelB/SelF = select word back/fwd
  Sel = select line          BsW/DeW = backspace/delete word

EDIT (hold Tab) - editing operations
     ┌────┬────┬────┐                    ┌────┬────┬────┐
     │ F← │Find│ F→ │                    │ {  │ }  │    │
┌────┼────┼────┼────┼────┐          ┌────┼────┼────┼────┼────┐
│All │Cut │Copy│Pste│    │          │ ←  │ ↓  │ ↑  │ →  │    │
└────┼────┼────┼────┼────┘          └────┼────┼────┼────┼────┘
     │    │Undo│Redo│                    │ [  │ ]  │    │
     └────┴────┴────┘                    └────┴────┴────┘
               ┌────┬────┐    ┌────┬────┐
               │░░░░│    │    │Bsp │Del │
               └────┴────┘    └────┴────┘

  F←/F→ = find prev/next     Combos: Copy+Pste = Save

FUN (hold Spc) - function keys
     ┌────┬────┬────┐                    ┌────┬────┬────┐
     │    │    │    │                    │ F7 │ F8 │ F9 │
┌────┼────┼────┼────┼────┐          ┌────┼────┼────┼────┼────┐
│    │    │    │    │    │          │    │ F4 │ F5 │ F6 │    │
└────┼────┼────┼────┼────┘          └────┼────┼────┼────┼────┘
     │    │    │    │                    │ F1 │ F2 │ F3 │
     └────┴────┴────┘                    └────┴────┴────┘
               ┌────┬────┐    ┌────┬────┐
               │    │░░░░│    │BsW │DeW │
               └────┴────┘    └────┴────┘

  Combos: F7+F8 = F10    F8+F9 = F11    F7+F8+F9 = F12

SYS (hold N or Bsp) - system, mouse, media
     ┌────┬────┬────┐                    ┌────┬────┬────┐
     │Play│ M4 │ M5 │                    │Mute│Vol-│Vol+│
┌────┼────┼────┼────┼────┐          ┌────┼────┼────┼────┼────┐
│End │Wh→ │Wh↑ │Wh↓ │Wh← │          │Ms← │░░N░│Ms↑ │Ms→ │Home│
└────┼────┼────┼────┼────┘          └────┼Ms↓─┼────┼────┼────┘
     │Mctl│Bri-│Bri+│                    │RGB │Zm- │Zm+ │
     └────┴────┴────┘                    └────┴────┴────┘
               ┌────┬────┐    ┌────┬────┐
               │ M2 │ M1 │    │░░░░│    │
               └────┴────┘    └────┴────┘

  Wh = scroll wheel    Ms = mouse cursor    Bri = brightness    Zm = zoom
  Mctl = mission control    M1/M2 = mouse buttons    M4/M5 = back/forward

  Combos:
    Wh↑+Wh↓ = Accel 1         Wh→+Wh↑+Wh↓ = Accel 0
    Play+M4+M5 = Toggle Autocorrect
    Mctl+Bri-+Bri+ = Toggle Sentence Case

ROS (hold G) - ROS2 teleop_twist_keyboard
     ┌────┬────┬────┐                    ┌────┬────┬────┐
     │    │    │    │                    │ U  │ I  │ O  │
┌────┼────┼────┼────┼────┐          ┌────┼────┼────┼────┼────┐
│    │    │    │    │░░G░│          │ Q  │ J  │ K  │ L  │ Z  │
└────┼────┼────┼────┼────┘          └────┼────┼────┼────┼────┘
     │    │    │    │                    │ M  │ ,  │ .  │
     └────┴────┴────┘                    └────┴────┴────┘
               ┌────┬────┐    ┌────┬────┐
               │    │    │    │    │    │
               └────┴────┘    └────┴────┘

  Q = increase all speeds    Z = decrease all speeds

UNI (hold P) - French unicode characters
     ┌────┬────┬────┐                    ┌────┬────┬────┐
     │ ë  │ ï  │░░P░│                    │ ê  │ â  │ û  │
┌────┼────┼────┼────┼────┐          ┌────┼────┼────┼────┼────┐
│ «  │ »  │    │    │    │          │ ù  │ è  │ à  │ é  │ ç  │
└────┼────┼────┼────┼────┘          └────┼────┼────┼────┼────┘
     │    │    │    │                    │ ô  │ î  │ œ  │
     └────┴────┴────┘                    └────┴────┴────┘
               ┌────┬────┐    ┌────┬────┐
               │    │    │    │    │    │
               └────┴────┘    └────┴────┘

GAM (toggle with G+I combo) - gaming layer
     ┌────┬────┬────┐                    ┌────┬────┬────┐
     │ Q  │ W  │ E  │                    │ F1 │ F2 │ F5 │
┌────┼────┼────┼────┼────┐          ┌────┼────┼────┼────┼────┐
│Shft│ A  │ S  │ D  │ R  │          │ Y  │ 4  │ 5  │ 6  │ G  │
└────┼────┼────┼────┼────┘          └────┼────┼────┼────┼────┘
     │Ctrl│ B  │ X  │                    │ 1  │ 2  │ 3  │
     └────┴────┴────┘                    └────┴────┴────┘
               ┌────┬────┐    ┌────┬────┐
               │Tab │Spc │    │TOGG│Ent │
               └────┴────┘    └────┴────┘

  TOGG = TG(GAM) toggles back to BASE

  Combos:
    4+5+6 = Esc    B+X = `    F1+F2 = F3
```
