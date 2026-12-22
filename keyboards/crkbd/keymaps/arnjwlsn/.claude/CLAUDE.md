# Corne keymap (crkbd/rev1)

This fork only adds two `arnjwlsn` keymap folders and the `flash` script to upstream QMK. The other folder is
`keyboards/sofle_choc/keymaps/arnjwlsn`. Keep edits inside them so upstream merges stay conflict-free. Work happens on
the `arnjwlsn` branch; the fork's `master` is an old upstream snapshot (2023), so don't diff against it. To see the
fork's own changes: `git log --no-merges -- flash keyboards/crkbd/keymaps/arnjwlsn`.

## Hardware

- Corne rev1, ATmega32U4, `atmel-dfu` bootloader (set in `rules.mk`), one OLED per half. No LEDs are fitted,
  so RGB is off in `rules.mk`.
- USB can go in either half (`EE_HANDS`: each half stores its side). Both halves must be connected to each other.
- USB IDs in `lsusb`: `4653:0001` when running normally, `03eb:2ff4` when in the bootloader.

## Build

Run from the repo root. There is no native toolchain (`qmk`, `avr-gcc`) on the host; the script runs the
`ghcr.io/qmk/qmk_cli` image, using podman if it is installed and docker otherwise.

```sh
./flash corne
```

- This runs `SKIP_FLASHING_SUPPORT=1 ./util/docker_build.sh crkbd:arnjwlsn`. `SKIP_FLASHING_SUPPORT=1` skips the
  privileged container and `/dev` mount, which only flashing needs.
- Takes a few seconds. Output is `crkbd_rev1_arnjwlsn.hex` in the repo root (gitignored).
- Harmless noise: "input device is not a TTY", and `cp: cannot create regular file '/qmk_userspace/...'`.
- `./util/docker_build.sh clean` clears `.build`; use it after merging upstream and running
  `git submodule update --init --recursive`.
- Check the size line at the end. The limit is 28672 bytes; the keymap was at 25318 (88%) in December 2026.

## Flash

```sh
./flash corne right   # USB in the right half
./flash corne left    # USB in the left half
```

These run the `dfu-split-right` and `dfu-split-left` targets.

1. Start the command for the half that has USB. It builds, then waits for the bootloader, printing dots.
2. The user presses the reset button next to that half's screen. The keyboard stops typing until flashing finishes.
3. `dfu-programmer` erases, writes the side and the firmware, and resets the board.

If the halves swap keys, a half has the wrong side stored: flash it again with the right command. Plain `:flash` doesn't
write the side.

`EXEC_DFU` in `rules.mk` replaces QMK's own flash command, using `override` so QMK's later definition is ignored.
QMK's version ended with `Error 254` after a good flash because the final restart reports an error, and ignored
failures while erasing or writing. If upstream changes `EXEC_DFU` in `platforms/avr/flash.mk`, check whether this
override is still needed.

- Only flash when the user asks: it needs a button press and takes their keyboard offline.
- The target only finishes once a bootloader appears, so don't run it as a blocking command.
- Each half has its own controller, and the one with USB handles the keys. Flash both after any change, so the keyboard
  works the same from either side. After a merge or a change to split settings, screens or `rules.mk`, both must match.
- Fallback for entering the bootloader: hold P (right half) or Q (left half) while plugging in that half. This also
  resets the EEPROM.
- If the bootloader is never found, check that `/etc/udev/rules.d/50-qmk.rules` has a line for `03eb:2ff4`. If not,
  the user can run `./util/install_udev.sh`, which downloads and installs the rules with sudo.

## Keymap

| Layer   | Reached by holding         | Contents                                                          |
|---------|----------------------------|-------------------------------------------------------------------|
| `_BASE` | -                          | QWERTY                                                            |
| `_SYM`  | right outer thumb (tap Win)| F-keys, symbols, brackets                                         |
| `_NAV1` | `/`                        | left: number pad; right: arrows, Home/End, Page Up/Down, desktops, volume, mic |
| `_NAV2` | `A`                        | left hand: arrows, Home/End, Page Up/Down, cut/copy/paste, mic    |

- Mod-tap: `Z` is Alt when held. `\` was Ctrl when held until December 2026; it's a plain key so `\n` can't become Ctrl+N.
- Tapping term is 200 ms, with 400 for `A` and 300 for `Z` (`get_tapping_term`).
- The `_SYM` and `_NAV1` keys switch to hold as soon as another key is pressed (`get_hold_on_other_key_press`), so
  `/` must be released before the next key to type it. After a letter, Flow Tap still makes a fast `/` type;
  `PERMISSIVE_HOLD` applies to all of them.
- A new layer needs an entry in `enum layers`, `keymaps` and the OLED `switch` in `render_layer_name`.
- `FLOW_TAP_TERM` (150 ms): `A` and `Z` type their letter when pressed this soon after another letter, comma, period,
  semicolon, slash or space. Holding them for a layer or Alt needs a short pause after typing.
- `SLASH_FLOW_TERM` (80 ms) is the same for `/`, except after a space or a Ctrl, Alt or Win shortcut (`after_shortcut`).
  It was 150 until December 2026, when switching workspace soon after typing or Ctrl+S sent `/.`. Too short, and typing
  `/` overlapped with the next letter uses the NAV layer; if that happens often, try 100.
- Mic mute is `KC_F20`: QMK has no mic mute keycode, and Linux (xkb) maps F20 to `XF86AudioMicMute`.
- `?` (Shift and `/`) was often lost until December 2026, when held over 200 ms or when the next key came before letting
  go. With Shift down, `/` no longer switches to hold on the next key press, and `process_late_tap` types a late `?`.
  Shift+arrows on NAV still selects text.
- `process_late_tap`: `A` or `Z` still types if released between its tapping term and `LATE_TAP_TERM` (1000 ms) with no
  other key pressed. Don't swap it for QMK's `RETRO_TAPPING`: in simulated tests (December 2026) that added Ctrl or
  Shift left over from an earlier tap-hold key, so a slow `z` could come out as Ctrl+Z.
- To test tap-hold changes without flashing, write a unit test like those in `tests/tap_hold_configurations` and run it
  in the container with `make test:<folder>`.
- Shift+Backspace = Delete was tried as a key override and reverted (43d2262c2c). Delete is on `_NAV1`.

## Screens

- Both are 32x128 upright (`OLED_ROTATION_270`).
- They go by physical half (`is_keyboard_left`), not by which half has USB.
- Right: a rocket with stars and asteroids behind it, and a solid bar with the layer name on top (5 characters at most).
- Left: stars and asteroids, without the rocket. A pressed key shows as a circle in its own spot, and fades on release. The
  spots are seven even rows of six: left half, all six thumb keys, right half. It has no layer name.
- A circle breaks the asteroids it touches when the key goes down (`press_key`): big into two medium, medium into two
  small, small into dust. `render_asteroids` moves and draws it all. Pieces that drift off a side are gone; the
  sides don't connect.
- Both screens pick from the 11 outlines in `rock_shapes`, 24 bytes each. After adding one, update `first_shape` and
  `shape_count`. Avoid outlines with a notch in one side; they look like hearts or Pac-Man at this size.
- The rocket is stored once and drawn by `render_rocket`. Avoid `oled_clear` in animations: it marks the whole screen as
  changed, so everything is sent again each frame.
- The left half sees key presses from both halves because QMK's Corne config turns on `SPLIT_TRANSPORT_MIRROR`. The
  layer and typing speed are synced too, for the right screen when USB is in the left half. Read the speed from
  `typing_speed`: on the half without USB, QMK overwrites `get_current_wpm()` before the screens are drawn.
- Screens turn off after `SCREEN_SLEEP` without typing. QMK's own timeout never fires, since the animation resets it.
- To check a drawing without flashing, compile the `OLED_ENABLE` block with gcc against stubs of the `oled_*` functions
  and save the 512-byte buffer as an image.
- https://claude.ai/artifact/J71dK67sjqQB4H9MQRM96j is a private preview of both screens. Show design changes there and
  get an OK before changing `keymap.c`.

## Layer diagram

`layers.html` in the keymap folder shows every layer; open it in a browser. It's an exact copy of the private page below,
so update both together.

https://claude.ai/artifact/WW7NotUDrszPaq9jVY5opY is a private page showing every layer on the Corne layout. It is a
hand-made copy of `keymap.c`. Update it in the same turn as any change to a key or tapping term, even before the change is
committed: edit the `L` table, the timing bars and the text around them. Start new or changed keys with `§` to tint them,
and drop the old tints. Read the live page first, since it may have been edited by hand.

## Commits

```
<type>: <subject>

* <bullet>
```

- **Type:** `feat`, `fix`, `refactor`, `perf`, `test`, `build`, `ci`, `docs`, `style` or `chore`.
- **Subject:** imperative ("add", not "added"), lowercase first letter, no trailing period. Aim for about 50
  characters, 72 at most, counting the type.
- **Body:** optional, wrapped at 72. `*` bullets in the imperative that say what changed and why, with
  continuation lines indented 2 spaces. Add a short paragraph before them only if the subject leaves something out.
- No `Refs:` line, and no AI attribution (`Co-Authored-By`, "Generated with").
- Show the message before committing. Commits are GPG signed; never bypass signing.
