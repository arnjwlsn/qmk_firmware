# Corne keymap (crkbd/rev1)

This folder is the only thing this fork changes from upstream QMK. Keep edits here so upstream merges stay
conflict-free. Work happens on the `arnjwlsn` branch; the fork's `master` is an old upstream snapshot (2023), so
don't diff against it. To see the fork's own changes: `git log --no-merges -- keyboards/crkbd/keymaps/arnjwlsn`.

## Hardware

- Corne rev1, ATmega32U4, `atmel-dfu` bootloader (set in `rules.mk`), one OLED per half. No LEDs are fitted,
  so RGB is off in `rules.mk`.
- `MASTER_RIGHT`: the USB cable goes in the right half.
- USB IDs in `lsusb`: `4653:0001` when running normally, `03eb:2ff4` when in the bootloader.

## Build

Run from the repo root. There is no native toolchain (`qmk`, `avr-gcc`) on the host; the script runs the
`ghcr.io/qmk/qmk_cli` image, using podman if it is installed and docker otherwise.

```sh
SKIP_FLASHING_SUPPORT=1 ./util/docker_build.sh crkbd:arnjwlsn
```

- `SKIP_FLASHING_SUPPORT=1` skips the privileged container and `/dev` mount, which only flashing needs.
- Takes a few seconds. Output is `crkbd_rev1_arnjwlsn.hex` in the repo root (gitignored).
- Harmless noise: "input device is not a TTY", and `cp: cannot create regular file '/qmk_userspace/...'`.
- `./util/docker_build.sh clean` clears `.build`; use it after merging upstream.
- Check the size line at the end. The limit is 28672 bytes; the keymap was at 22520 (78%) in December 2026.
  The eight 512-byte rocket frames in `keymap.c` take 4 KB of that.

## Flash

```sh
./util/docker_build.sh crkbd:arnjwlsn:flash
```

1. Start the command. It builds, then waits for the bootloader, printing dots.
2. The user presses the reset button next to the right screen. The keyboard stops typing until flashing finishes.
3. `dfu-programmer` erases, writes and resets the board.

- Only flash when the user asks: it needs a button press and takes their keyboard offline.
- The target only finishes once a bootloader appears, so don't run it as a blocking command.
- The left half has its own controller. Keymap and tapping changes only need the right half. Flash the left too
  (USB cable moved to it, same `.hex`) after merging upstream or changing split or OLED behaviour,
  or turning a feature on or off in `rules.mk` (both halves must agree on the data they sync).
- Fallback for entering the bootloader: hold P (right half) or Q (left half) while plugging in that half. This also
  resets the EEPROM.
- If the bootloader is never found, check that `/etc/udev/rules.d/50-qmk.rules` matches `util/udev/50-qmk.rules`,
  then reload udev (steps in `README.md`).

## Keymap

| Layer   | Reached by holding         | Contents                                                          |
|---------|----------------------------|-------------------------------------------------------------------|
| `_BASE` | -                          | QWERTY                                                            |
| `_SYM`  | right outer thumb (tap Win)| F-keys, symbols, brackets                                         |
| `_NAV1` | `/`                        | left: number pad; right: arrows, Home/End, workspaces, volume     |
| `_NAV2` | `A`                        | left-hand arrows on E/S/D/F                                       |

- Mod-taps: `Z` is Alt when held, `\` is Ctrl when held.
- Tapping term is 200 ms, with 400 for `A` and 300 for `Z` and `\` (`get_tapping_term`).
- Only the `_SYM` key switches to hold as soon as another key is pressed (`get_hold_on_other_key_press`);
  `PERMISSIVE_HOLD` applies to all of them.
- A new layer needs an entry in `enum layers`, `keymaps` and the OLED `switch` in `render_rocket`.
- `process_record_user` advances the rocket animation and sits inside `#ifdef OLED_ENABLE`. Move it out before
  adding custom keycodes that must work without the OLED.
- Shift+Backspace = Delete was tried as a key override and reverted (43d2262c2c). Delete is on `_NAV1`.

## Layer diagram

https://claude.ai/artifact/WW7NotUDrszPaq9jVY5opY is a private page showing every layer on the Corne layout. It is a
hand-made copy of `keymap.c`: after changing a key or a tapping term, update the `L` table or the timing bars in the
page's script.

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
