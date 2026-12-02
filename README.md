# Smallwat3r's QMK Keymap

Custom 26-key layout for the [Smallcat](https://github.com/smallwat3r/smallcat) keyboard.

Uses very light switches (Kailh Ambients Nocturnal, 20g) and relies heavily on combos for missing keys.

The same keymap builds for both versions of the Smallcat, both RP2040-based:

| Keyboard       | Build                          | Indicator |
|----------------|--------------------------------|-----------|
| `smallcat/26`  | split, one controller per half | RGB LED   |
| `smallcat/uni` | unibody                        | LED       |

## Setup

This is a [QMK external userspace](https://docs.qmk.fm/newbs_external_userspace).
It needs the [QMK CLI](https://docs.qmk.fm/newbs_getting_started) and a
`qmk_firmware` checkout, found the way the CLI finds it: `qmk config
user.qmk_home`, then `$QMK_HOME`, then `~/qmk_firmware`.

Two features come from a git submodule, so clone with
`git clone --recurse-submodules`, or run `git submodule update --init` in an
existing clone.

An external userspace only holds keymaps, so the keyboard definitions in
`keyboards/smallcat` have to live in `qmk_firmware`. Every build and flash
target copies them there first, so an edited `keyboard.json` is always the one
built. `make copy-boards` does only that step.

The keymaps are deliberately not copied, and any keymap folder for these
keyboards is removed from `qmk_firmware`: when one exists there, `qmk compile`
takes its `rules.mk` and `config.h` instead of this userspace's, without any
warning.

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
make copy-boards # Copy keyboard definitions to qmk_firmware (builds do it too)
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
  are drawn on the keymap below. The text combos (`th`, `wh`, `br`, `sh`,
  `you`, `ion`, `ing`) follow Caps Word and Sentence Case.
- **Combo tap-holds** (`R+S`, `R+T+S`) hold their modifiers straight away. They
  only count as a tap when released within 220 ms with no other key pressed.
- **Caps Word** (`S+N`) types the current word in capitals.
- **Sentence Case** capitalises the first letter of each sentence. It is on at
  power-up and toggled with `Mctl+Bri-+Bri+` on SYS.
- **Autocorrect** fixes about 1,200 common typos listed in
  `autocorrection_dict.txt`. It is on at power-up and toggled with
  `Play+Back+Fwd` on SYS. Run `make autocorrect` after editing the dictionary.
- **GAM** pauses Autocorrect and Sentence Case while it is on, without
  switching them off, so they work as before once it is toggled off.
- **OS-aware shortcuts**: clipboard, undo, find, word navigation, Home/End,
  zoom and screenshot send the macOS shortcut (Cmd or Option) on macOS and the
  Ctrl one elsewhere, using QMK's OS detection.
- **Select Word** (NAV2): `SelB`/`SelF` select the word backward or forward,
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
| Autocorrect fixes a word             | double flash      | blue, 2 flashes             |
| Autocorrect or Sentence Case toggled | 1 flash on, 2 off | blue, 1 flash on, 2 off     |
| Power-up                             | 3 blinks          |                             |

### Timing

Tapping term is 220 ms, with Permissive Hold and Chordal Hold: a tap-hold key
pressed together with another key on the same hand counts as a tap (thumb keys
are exempt). Combo keys must be pressed within 35 ms of each other, 20 ms for
the bracket combos and 50 ms for a few that are harder to hit together. These
are set in `smallwat3r_config.h` and `get_combo_term()`.

### Modules and options

Select Word and Sentence Case are Pascal Getreuer's
[community modules](https://docs.qmk.fm/features/community_modules), from the
`modules/getreuer` submodule, pinned to a commit (`git submodule update
--remote` moves it to the latest). Each keymap's `keymap.json` lists them.

QMK runs module hooks before the keymap's, so Sentence Case sees every key
first. `smallwat3r.c` overrides `sentence_case_press_user()` so that it ignores
the text combos, R+S, R+T+S and every key on GAM, which the keymap handles
itself, and hands the other keys to the module's default classification, kept
in `features/external/sentence_case_default.c`.

`INDICATOR` picks the status indicator (`led`, `rgb` or `none`). A keyboard's
own `keymaps/default/rules.mk` sets it before including the shared `rules.mk`:
`26` uses `rgb`, `uni` uses `led`.

The indicators share one interface, `features/indicator.h`, and all QMK hooks
stay in `smallwat3r.c`, so adding another indicator only means implementing
those functions.

## Repository layout

| Path                      | Contents |
|---------------------------|----------|
| `smallwat3r.c`            | The keymap: layers, custom keycodes, macros and QMK hooks, shared by both keyboards |
| `combos.def`              | Combos |
| `smallwat3r_config.h`     | Timing, mouse keys and Unicode settings |
| `rules.mk`                | QMK features and optional modules |
| `features/`               | OS-aware shortcuts and the indicators, `external/` holds third-party code |
| `modules/getreuer/`       | Community modules (git submodule), Select Word and Sentence Case are used |
| `keyboards/smallcat/`     | Keyboard definitions and per-keyboard keymap settings, modules in `keymap.json` |
| `docs/`                   | Keymap picture, an Excalidraw scene |
| `autocorrection_dict.txt` | Autocorrect dictionary, `autocorrect_data.h` is generated from it |

## Keymap

![Smallcat keymap, every layer with its combos](docs/keymap.png)

The picture holds its Excalidraw scene: open `docs/keymap.png` on
[excalidraw.com](https://excalidraw.com) to edit it, then export it again as a
PNG with "Embed scene" ticked. Keep it in sync with the layers in
`smallwat3r.c` and the combos in `combos.def`.
