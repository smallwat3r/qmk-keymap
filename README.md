# Smallwat3r's QMK Keymap

Custom 26-key layout for the [Smallcat](https://github.com/smallwat3r/smallcat) keyboard.

Uses very light switches (Kailh Ambients Nocturnal, 20g) and relies heavily on combos for missing keys.

![Smallcat keymap, every layer with its combos](docs/keymap.png)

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
make format      # Format code with clang-format
make autocorrect # Generate autocorrect data from dictionary
make copy-boards # Copy keyboard definitions to qmk_firmware (builds do it too)
make clean       # Clean build artifacts
```

UF2 files go to `uf2/`. CI also builds both keyboards against the latest QMK,
the UF2 files are in the `firmware` artefact of each run.

To flash, hold the controller's BOOT button while plugging it in, it shows up
as an `RPI-RP2` drive, then run a flash target or copy a UF2 file onto it. The
split `26` has a controller in each half, flash both.

## Behaviour

What the picture does not show:

- The text combos follow Caps Word, Sentence Case and Autocorrect.
- The accented letters of UNI follow Shift, Caps Word and Sentence Case. Shift
  goes first: for É, tap `R+T+S`, then hold P and press E.
- `R+S` and `R+T+S` hold their modifiers straight away, and only count as a
  tap when released within 220 ms with no other key pressed.
- Sentence Case and Autocorrect are on at power-up. GAM pauses both without
  switching them off.
- Autocorrect fixes about 1,200 typos from `autocorrection_dict.txt`, run
  `make autocorrect` after editing it.
- Clipboard, undo, find, word navigation and deletion, Home/End, zoom,
  screenshot and Select Word send the macOS shortcut to a Mac and the Ctrl one
  elsewhere, using OS detection, and the Unicode input follows. QMK's guess
  can be wrong, a hub or KVM can hide the OS. `Mute+Vol-+Vol+` on SYS swaps the
  choice for the OS detected and remembers it: pressed on a Mac taken for
  Windows, it lasts across replugs and leaves Linux machines alone.
- `£`, `€`, `#` and UNI are typed through the host's Unicode input, whatever
  its keyboard layout. macOS needs the Unicode Hex Input input source
  selected, Linux needs IBus (otherwise only GTK apps work), Windows is not
  supported.
- Tapping term is 220 ms, with Permissive Hold and Chordal Hold: a tap-hold
  key pressed with another key on the same hand is a tap, thumb keys are
  exempt. Combo term is 35 ms, 20 ms for brackets and 50 ms for a few harder
  ones, see `smallwat3r_config.h` and `get_combo_term()`.
- Flow Tap: within 120 ms of a letter, a tap-hold key types its own letter
  straight away, so pause briefly before holding one. `W`, `I`, `R`, `E` and `P`
  are left out, for Shift, symbols and accents, and so are Tab, Backspace and
  Enter.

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
"Embed scene" ticked. Keep it in sync with the layers in `smallwat3r.c` and
the combos in `combos.def`.
