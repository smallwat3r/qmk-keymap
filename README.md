# Smallwat3r's QMK Keymap

Custom 26-key layout for the [Smallcat](https://github.com/smallwat3r/smallcat) keyboard.

Uses very light switches (Kailh Ambients Nocturnal, 20g) and relies heavily on
combos for missing keys.

![Smallcat keymap, every layer with its combos](docs/keymap.png)

The base layer is my own letter layout. I started on
[Colemak-DH](https://colemakmods.github.io/mod-dh/), moved to
[Canary](https://github.com/Apsu/Canary), then to
[Graphite](https://github.com/rdavison/graphite-layout), and after some tweaking
and experimenting built a custom one inspired by all three.

The same keymap builds for both RP2040 versions of the Smallcat:

| Keyboard       | Build    | Indicator |
|----------------|----------|-----------|
| `smallcat/26`  | split    | RGB LED   |
| `smallcat/uni` | unibody  | LED       |

## Setup

This is a [QMK external userspace](https://docs.qmk.fm/newbs_external_userspace),
it needs the [QMK CLI](https://docs.qmk.fm/newbs_getting_started) and a
`qmk_firmware` checkout. Clone with `git clone --recurse-submodules`, or run
`git submodule update --init`, for the community modules in `modules/getreuer`.

Every build copies the keyboard definitions in `keyboards/smallcat` to
`qmk_firmware`, and removes any keymap folder for these keyboards there:
`qmk compile` would silently take its `rules.mk` and `config.h` instead of
this userspace's.

## Building and flashing

```
make             # Show available targets
make all         # Build all keyboards
make 26          # Build smallcat/26
make uni         # Build smallcat/uni
make flash-26    # Flash smallcat/26
make flash-uni   # Flash smallcat/uni
make test        # Test the keymap in QMK's simulator
make format      # Format code with clang-format
make autocorrect # Generate autocorrect data from dictionary
make copy-boards # Copy keyboard definitions to qmk_firmware (builds do it too)
make clean       # Clean build artifacts
```

UF2 files go to `uf2/`. CI also tests the keymap and builds both keyboards
against the latest QMK, its UF2 files are in the `firmware` artefact of each
run.

The tests in `tests/test_keymap.cpp` type on the real keymap and check the text
the computer receives. A new case is one line: the keys, then the text.
`tests/indicator_led` and `tests/indicator_rgb` check what each indicator shows
meanwhile.

To flash, hold the controller's BOOT button while plugging it in, it shows up
as an `RPI-RP2` drive, then run a flash target or copy a UF2 file onto it. The
split `26` has a controller in each half, flash both.

## Behaviour

### Typing

- Text combos and accents follow Caps Word and Sentence Case, like any letter.
- For a capital accent, Shift goes first: for É, tap `R+T+S`, hold P, press E.
- Autocorrect and Sentence Case are on at power-up, and paused on GAM.
- Autocorrect fixes the typos listed in `autocorrection_dict.txt`. Run
  `make autocorrect` after editing it.

### Tap or hold

- A key counts as held after 220 ms, or sooner if a key of the other hand is
  tapped meanwhile. Thumb keys work with either hand.
- Right after typing a letter, pause briefly (120 ms) before holding `G`, `N`,
  Space or a key of the bottom row. The others can be held straight away.
- The timings are in `smallwat3r_config.h`.

### macOS and Linux

- Shortcuts such as copy, undo and word navigation adapt to the OS detected.
- If they are wrong, behind a hub or KVM for example, press `Mute+Vol-+Vol+` on
  SYS to swap them. The keyboard remembers it for that OS.
- `£`, `€`, `#` and UNI need the Unicode Hex Input source on macOS, and IBus on
  Linux (GTK apps work without it). They do not work on Windows.

### Indicators

| Event                                | `uni` (LED)       | `26` (RGB LED)          |
|--------------------------------------|-------------------|-------------------------|
| Idle                                 | off               | white                   |
| Caps Word                            | on                | red                     |
| Caps Lock                            |                   | red                     |
| One-shot Shift armed                 | slow blink        | green                   |
| Autocorrect fixes a word             | double flash      | blue, 2 flashes         |
| Autocorrect or Sentence Case toggled | 1 flash on, 2 off | blue, 1 flash on, 2 off |
| macOS shortcuts swapped              | 1 flash on, 2 off | blue, 1 flash on, 2 off |
| Power-up                             | 3 blinks          |                         |

Each keyboard's `keymaps/default/rules.mk` picks one with `INDICATOR` (`led`,
`rgb` or `none`). A new indicator only implements `features/indicator.h`.

## Editing the picture

`docs/keymap.png` holds its Excalidraw scene: open it on
[excalidraw.com](https://excalidraw.com), then export it again as a PNG with
"Embed scene" ticked. Keep it in sync with the layers in
`smallwat3r_layers.h` and the combos in `combos.def`.
