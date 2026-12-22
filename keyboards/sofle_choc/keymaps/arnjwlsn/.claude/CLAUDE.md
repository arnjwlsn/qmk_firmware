# Sofle Choc keymap (sofle_choc)

Aaron's Sofle Choc v2.1, mainly for gaming on a Windows PC. The branch, build, commit and preview rules in
`keyboards/crkbd/keymaps/arnjwlsn/.claude/CLAUDE.md` apply here too. Keep edits inside this folder.

## Build

```sh
./flash sofle
```

- Output is `sofle_choc_arnjwlsn.hex` in the repo root. It was 26336 of 28672 bytes (91%) in December 2026,
  with the lights off.
- The right half has a SparkFun-style Pro Micro 5V (ATmega32U4, Caterina bootloader), which is QMK's default for this
  board. The left half flashes the same way.

## Flash

```sh
./flash sofle right   # USB in the right half
./flash sofle left    # USB in the left half
```

These run the `avrdude-split-right` and `avrdude-split-left` targets.

- Press reset **twice quickly** when it says to reset. One press only restarts the keyboard. The bootloader stays for
  about 8 seconds, then the keyboard restarts by itself.
- Unplug USB before touching the cable between the halves.
- USB IDs in `lsusb`: `424c:5343` running this firmware, `fc32:0287` with the old one, `1b4f:9205` in the bootloader.
- As with the Corne, only flash when the user asks, and don't run it as a blocking command.

## Which half is which

- `EE_HANDS`: each half stores its side, so USB can go in either one. Normally it's in the right, like the Corne. The left
  half is also used alone for gaming, so everything a game needs, including the mode switch, must be reachable on it.
- The side is only written by the split flash commands. Use the right one for each half the first time. If the halves swap
  keys, flash them again that way.
- The saved mode belongs to whichever half has USB, so each side remembers its own.

## Keymap

| Layer   | Reached by                                   | Contents                                             |
|---------|----------------------------------------------|------------------------------------------------------|
| `_TYPE` | default                                      | the Corne's layout with a number row                 |
| `_GAME` | hold `/` + top-left key, or SYM + left knob  | Esc top left, Shift beside A, Space under the thumb  |
| `_SYM`  | left SYM key, or right Win key               | F-keys, symbols, and 6 to 0 on Q to T                |
| `_NAV`  | `/`                                          | as on the Corne, with Windows shortcuts              |

- `_TYPE` and `_GAME` are default layers. `SW_MODE` switches them and saves the choice. `_GAME` only lists the keys that
  differ; the rest fall through to `_TYPE`, which must stay layer 0 for that to work.
- Keep the left hand free of tap-hold keys: holding A or Shift in a game must never trigger a layer.
- `FLOW_TAP_TERM` (80 ms) only affects `/`, and works like `SLASH_FLOW_TERM` on the Corne.
- `process_late_question` and `get_hold_on_other_key_press` keep `?` from getting lost, as on the Corne.
- Win can't be tapped in `_GAME`, so it can't minimize a game.
- The right knob scrolls up when turned clockwise. To flip a knob, swap its pair in `encoder_map`.
- The knobs do the same on every layer. The one exception is SYM + left knob press, which switches modes.
- Windows ignores F20 (`MIC_MUT`). It has to be set as the mute shortcut in Discord or similar.

## Screens

- Both are copied from the Corne, so a fix in one probably belongs in the other. The Corne's notes explain the asteroids.
- Different here: the layer name is on both, the keys are ten rows of six (`update_keys`, `key_top`), and the speed comes
  from held keys.
- Both have the layer or `GAME` in a bar on top, blank in typing mode. The left needs it too, for when it's used alone.
- Left: pressed keys as circles that break asteroids. Right: rocket.
- They go by physical half (`is_keyboard_left`), not by which half has USB.
- The rocket follows held keys (`update_speed`), not typing speed, which would ignore a held W.

## Lights

**Off since 2026-12-22**, because each half has a break in its lights and fixing them needs soldering. To turn them
back on, uncomment `LIGHTS_ON` in `config.h`, build, and flash both halves.

### Repair notes

From photos of the underside, 2026-12-22. All 58 lights are fitted. They're wired in a chain, and each passes the signal
on, so one bad light or joint darkens every light after it.

| Half  | Last light working  | First dark light                | Reheat the joints on |
|-------|---------------------|---------------------------------|----------------------|
| Left  | `V` (8th)           | `F` (9th), then the rest, so WASD | `V` and `F`        |
| Right | Shift thumb (6th)   | Win thumb (7th), then the rest  | Shift and Win        |

- Right Enter is dark but passes the signal on: a bad joint, or a damaged light.
- Left Tab's part looks black, not white: upside down, burnt or the wrong part. It's 28th of 29, so it can only affect
  Tab and the key above it.
- There may be more breaks further along.
- To find a bad joint without soldering: turn `LIGHTS_ON`, press on a suspect light with something plastic, and tap the
  SYM key while pressing. Colors are only sent when the layer changes.
- To repair: unplug USB and the cable between the halves, add flux, and reheat the four joints briefly at a low
  temperature. If that fails, replace the light. They look like SK6812 MINI-E; check the Sofle Choc parts list first.

### How they work

- The keymap drives them itself (`update_lights`), one color per mode or layer. QMK's RGB Matrix was 2142 bytes over the
  limit, even with every effect turned off.
- Each half lights its own keys from the synced layer. `light_keys` is the wiring order from `rgb_matrix.layout` in
  `keyboard.json`; both halves use the same order.
- Keep the colors dim: 58 bright lights can draw more than USB allows.
- The screens and lights turn off after `IDLE_TIMEOUT`.

## Layer diagram

`layers.html` in the keymap folder shows every layer; open it in a browser. It's an exact copy of the private page at
https://claude.ai/artifact/2j6AvfiBW77NRyEJ3fQYrb. Update both in the same turn as any key
change. Keep the text to a line or two per section.
