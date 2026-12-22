// Author: Aaron Wilson
// Keymap codes: https://github.com/qmk/qmk_firmware/blob/master/docs/keycodes.md
#include QMK_KEYBOARD_H
#include "ws2812.h"

enum layers {
    _TYPE, // Typing mode: the Corne's layout with a number row
    _GAME, // Gaming mode: moves a few keys for a left hand on WASD
    _SYM,  // Symbols, F-keys, and 6 to 0 for the left hand
    _NAV,  // Navigation (right hand) and number pad (left hand)
};

enum custom_keycodes {
    SW_MODE = SAFE_RANGE, // Switch between typing and gaming
};

#define SYM     MO(_SYM)          // Turn on symbol layer when held
#define WIN_SYM LT(_SYM, KC_LWIN) // Turn on symbol layer when held, kc when tapped
#define NV_SLSH LT(_NAV, KC_SLSH) // Turn on navigation layer when held, kc when tapped

// Windows shortcuts
#define PRV_DSK LCTL(LWIN(KC_LEFT))  // Previous desktop
#define NXT_DSK LCTL(LWIN(KC_RIGHT)) // Next desktop
#define ALL_WIN LWIN(KC_TAB)         // Show windows
#define LOCK    LWIN(KC_L)           // Lock the PC
#define WIN_DOT LWIN(KC_DOT)         // Emoji
#define DEL_WD  LCTL(KC_BSPC)        // Delete a word (backwards)
#define MIC_MUT KC_F20               // Set this as the mute shortcut in Discord; Windows ignores it

// The last key on the left of the fourth row, and the first on its right, are the
// knobs' buttons
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_TYPE] = LAYOUT(
         KC_GRV,    KC_1,    KC_2,    KC_3,    KC_4,    KC_5,                          KC_6,    KC_7,    KC_8,    KC_9,    KC_0,  KC_EQL,
         KC_TAB,    KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                          KC_Y,    KC_U,    KC_I,    KC_O,    KC_P, KC_MINS,
         KC_ESC,    KC_A,    KC_S,    KC_D,    KC_F,    KC_G,                          KC_H,    KC_J,    KC_K,    KC_L, KC_SCLN, KC_QUOT,
        KC_LCTL,    KC_Z,    KC_X,    KC_C,    KC_V,    KC_B, KC_MUTE,     MS_BTN3,    KC_N,    KC_M, KC_COMM,  KC_DOT, NV_SLSH, KC_BSLS,
                              SYM, KC_LALT, KC_LSFT,  KC_SPC, KC_BSPC,      KC_ENT, KC_LSFT, WIN_SYM, KC_RALT, KC_RCTL
    ),

    // Space moves under the thumb for WASD, and Win can no longer be tapped
    [_GAME] = LAYOUT(
         KC_ESC, _______, _______, _______, _______, _______,                       _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______,                       _______, _______, _______, _______, _______, _______,
        KC_LSFT, _______, _______, _______, _______, _______,                       _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______,     _______, _______, _______, _______, _______, _______, _______,
                          _______, _______,  KC_SPC, _______, _______,     _______, _______,     SYM, _______, _______
    ),

    // Left or right thumb layer. The mode switch is here as well as on _NAV so the
    // left half can reach it when it's used alone.
    [_SYM] = LAYOUT(
         KC_F12,   KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,                         KC_F6,   KC_F7,   KC_F8,   KC_F9,  KC_F10,  KC_F11,
        _______,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,                       _______, _______, _______, _______, _______, _______,
        _______, KC_EXLM,   KC_AT, KC_HASH,  KC_DLR, KC_PERC,                       KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN,  KC_GRV,
        _______, KC_TILD,  KC_EQL, KC_PLUS, KC_LCBR, KC_LBRC, SW_MODE,     _______, KC_RBRC, KC_RCBR,   KC_LT,   KC_GT, KC_PIPE, ALL_WIN,
                          _______, _______, _______, _______, _______,     _______, _______, _______, _______, _______
    ),

    // Right pinky layer
    [_NAV] = LAYOUT(
        SW_MODE, _______, _______, _______, _______, _______,                       _______, _______, _______, _______, _______, _______,
        _______,    KC_0,    KC_1,    KC_2,    KC_3, KC_PLUS,                       KC_PGUP, KC_HOME,   KC_UP,  KC_END, KC_PSCR,  KC_DEL,
        _______,  KC_DOT,    KC_4,    KC_5,    KC_6, KC_MINS,                       KC_PGDN, KC_LEFT, KC_DOWN, KC_RGHT, XXXXXXX,    LOCK,
        _______, XXXXXXX,    KC_7,    KC_8,    KC_9,    KC_0, _______,     _______, MIC_MUT,  DEL_WD, PRV_DSK, NXT_DSK, _______, WIN_DOT,
                          _______, _______, _______, _______, _______,     _______, KC_VOLD, KC_VOLU, _______, _______
    ),
};

// Knobs, left then right. They do the same on every layer.
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [_TYPE] = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(MS_WHLD, MS_WHLU)},
    [_GAME] = {ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______)},
    [_SYM]  = {ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______)},
    [_NAV]  = {ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______)},
};

static bool after_shortcut = false; // The last key was pressed with Ctrl, Alt or Win

// Skip Flow Tap for / after a space or a shortcut, so a layer key pressed right
// after a word or Ctrl+S doesn't come out as / and another key
uint16_t get_flow_tap_term(uint16_t keycode, keyrecord_t *record, uint16_t prev_keycode) {
    if (prev_keycode == KC_SPC || after_shortcut) return 0;
    return is_flow_tap_key(keycode) && is_flow_tap_key(prev_keycode) ? FLOW_TAP_TERM : 0;
}

// With Shift, / is nearly always a ?, often still down when the next key is pressed.
// Shift + arrows still works, as letting go of the arrow first or holding / past the
// tapping term turns the layer on.
bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
    return keycode != NV_SLSH || !(get_mods() & MOD_MASK_SHIFT);
}

// Type ? when it's released a little late and no other key was pressed
static void process_late_question(uint16_t keycode, keyrecord_t *record) {
    static bool     held      = false;
    static bool     shifted   = false; // Shift was down with /, or pressed just after it
    static uint16_t held_time = 0;

    bool late_question = held && shifted && timer_elapsed(held_time) < LATE_TAP_TERM;

    if (record->event.pressed) {
        if (held && keycode == KC_LSFT) {
            shifted = true;
            return;
        }
        // Space and Enter do nothing special on this layer, so they end a ?
        if (late_question && (keycode == KC_SPC || keycode == KC_ENT)) tap_code16(KC_QUES);
        held      = keycode == NV_SLSH && record->tap.count == 0;
        shifted   = get_mods() & MOD_MASK_SHIFT;
        held_time = record->event.time;
    } else if (keycode == NV_SLSH) {
        if (late_question) tap_code16(KC_QUES);
        held = false;
    }
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (record->event.pressed) after_shortcut = get_mods() & ~MOD_MASK_SHIFT;
    process_late_question(keycode, record);

    if (keycode == SW_MODE) {
        // Saved, so the keyboard starts in the same mode next time
        if (record->event.pressed) {
            set_single_persistent_default_layer(get_highest_layer(default_layer_state) == _GAME ? _TYPE : _GAME);
        }
        return false;
    }
    return true;
}

// The layer in use, or the mode when no layer key is held
static uint8_t current_layer(void) {
    return get_highest_layer(layer_state | default_layer_state);
}

// Lights: the keys on each half in the order their lights are wired
#define KEY_AT(row, col) ((row) << 4 | (col))
static const uint8_t PROGMEM light_keys[WS2812_LED_COUNT] = {
    KEY_AT(0, 5), KEY_AT(1, 5), KEY_AT(2, 5), KEY_AT(3, 5), KEY_AT(4, 4), KEY_AT(4, 3), KEY_AT(4, 2), KEY_AT(3, 4),
    KEY_AT(2, 4), KEY_AT(1, 4), KEY_AT(0, 4), KEY_AT(0, 3), KEY_AT(1, 3), KEY_AT(2, 3), KEY_AT(3, 3), KEY_AT(4, 1),
    KEY_AT(4, 0), KEY_AT(3, 2), KEY_AT(2, 2), KEY_AT(1, 2), KEY_AT(0, 2), KEY_AT(0, 1), KEY_AT(1, 1), KEY_AT(2, 1),
    KEY_AT(3, 1), KEY_AT(3, 0), KEY_AT(2, 0), KEY_AT(1, 0), KEY_AT(0, 0),
};

#define LIGHTS_OFF 0xfe // Used in place of a layer

// Keep these dim: 58 bright lights can draw more than USB allows
typedef struct {
    uint8_t r, g, b;
} color_t;
static const color_t dark = {0, 0, 0}, purple = {12, 4, 20}, green = {0, 60, 10}, white = {20, 20, 20}, pink = {60, 5, 15}, blue = {0, 20, 60};

static color_t light_color(uint8_t layer, keypos_t pos) {
    if (layer == LIGHTS_OFF) return dark;
    if (layer == _TYPE) return purple;

    uint16_t keycode = keymap_key_to_keycode(layer, pos);
    uint16_t typing  = keymap_key_to_keycode(_TYPE, pos);

    if (layer == _GAME) {
        if (pos.row >= MATRIX_ROWS / 2) return dark; // The right hand is on the mouse
        switch (keycode == KC_TRNS ? typing : keycode) {
            case KC_W:
            case KC_A:
            case KC_S:
            case KC_D:
                return green;
            case KC_LSFT:
            case KC_LCTL:
            case KC_SPC:
                return white;
        }
        return dark;
    }

    // Light the keys this layer uses, and the ones that turn it on
    bool holds_layer = layer == _SYM ? typing == SYM || typing == WIN_SYM : typing == NV_SLSH;
    if (keycode == KC_NO || (keycode == KC_TRNS && !holds_layer)) return dark;
    return layer == _SYM ? pink : blue;
}

// Only sends when something changes, since sending pauses everything else for
// about a millisecond
static void update_lights(uint8_t layer) {
    static uint8_t shown = 0xff;
    if (layer == shown) return;
    shown = layer;

    for (uint8_t i = 0; i < WS2812_LED_COUNT; i++) {
        uint8_t  key   = pgm_read_byte(&light_keys[i]);
        keypos_t pos   = {.row = (key >> 4) + (is_keyboard_left() ? 0 : MATRIX_ROWS / 2), .col = key & 0x0f};
        color_t  color = light_color(layer, pos);
        ws2812_set_color(i, color.r, color.g, color.b);
    }
    ws2812_flush();
}

void keyboard_post_init_user(void) {
    ws2812_init();
}

void housekeeping_task_user(void) {
#ifdef LIGHTS_ON
    update_lights(last_input_activity_elapsed() > IDLE_TIMEOUT ? LIGHTS_OFF : current_layer());
#else
    update_lights(LIGHTS_OFF); // Sent once, to clear any color left from before a flash
#endif
}

// The PC went to sleep
void suspend_power_down_user(void) {
    update_lights(LIGHTS_OFF);
}

#ifdef OLED_ENABLE

// The screens are 32 wide and 128 tall, stored as 16 pages of 32 bytes. Each
// byte is 8 pixels of one column, with the top pixel in the lowest bit.
#define SCREEN_WIDTH 32
#define SCREEN_PAGES 16

#define ROCKET_PAGES 6
#define ROCKET_LOW 62   // Top of the rocket when idle
#define ROCKET_HIGH 18  // Top of the rocket at full speed
#define FLAME_TOP 42    // Where the flame starts, from the top of the rocket
#define FLAME_LEFT 12
#define FLAME_WIDTH 8

#define MAX_SPEED 110 // Speed at which the rocket is highest and fastest

static const uint8_t PROGMEM rocket[ROCKET_PAGES * SCREEN_WIDTH] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0xc0, 0x70, 0x18, 0x0c, 0x06, 0x06, 0x03,
    0x03, 0x02, 0x06, 0x0c, 0x18, 0x70, 0xe0, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0xc0, 0xf8, 0x0e, 0x03, 0x00, 0x00, 0xc0, 0xf0, 0x18, 0x0c, 0x0c,
    0x0c, 0x0c, 0x18, 0xf0, 0xe0, 0x00, 0x00, 0x03, 0x0e, 0xf8, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x38, 0xff, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x06, 0x04, 0x04,
    0x04, 0x04, 0x06, 0x03, 0x00, 0x00, 0x00, 0xfc, 0xfe, 0x00, 0xff, 0x78, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0xf0, 0xd8, 0x0f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0xf8, 0x1f, 0x01, 0x00, 0x0f, 0xd8, 0xf0, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x07, 0x7e, 0xe0, 0x00, 0x00, 0x80, 0xc0, 0xc0, 0xc0, 0x80, 0x80, 0x80,
    0x80, 0x80, 0x80, 0xc0, 0xc6, 0x87, 0x80, 0x00, 0x00, 0xe0, 0x7c, 0x0f, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x03, 0x03, 0x01, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x01, 0x03, 0x07, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

// First lit row of each rocket column, so stars don't show through it
static const uint8_t PROGMEM rocket_top[SCREEN_WIDTH] = {
    255, 255, 255, 28, 19, 14, 11, 9, 7, 6, 4, 3, 2, 1, 1, 0,
    0, 1, 1, 2, 3, 4, 5, 7, 9, 11, 13, 19, 28, 255, 255, 255,
};

// One star at most per column: its starting row, and how fast it moves (0-2)
typedef struct {
    uint8_t x, y, depth;
} star_t;
static const star_t PROGMEM stars[] = {
    {1, 104, 1},
    {3, 9, 0},
    {5, 54, 0},
    {8, 75, 2},
    {11, 30, 2},
    {13, 120, 1},
    {17, 40, 1},
    {19, 68, 0},
    {21, 99, 0},
    {25, 88, 1},
    {28, 22, 0},
    {30, 60, 2},
};

// Three sizes of asteroid, numbered from 1, so 0 can mean an unused slot
#define ROCK_BIG 1
#define ROCK_MEDIUM 2
#define ROCK_SMALL 3
static const uint8_t PROGMEM rock_widths[]  = {0, 12, 7, 4};
static const uint8_t PROGMEM rock_weights[] = {0, 4, 2, 1};

// Their outlines: one 16-bit column of pixels per entry, with the top pixel in the
// lowest bit
#define ROCK_WIDTH 12
static const uint8_t PROGMEM first_shape[] = {0, 0, 4, 8};
static const uint8_t PROGMEM shape_count[] = {0, 4, 4, 3};
static const uint16_t PROGMEM rock_shapes[11][ROCK_WIDTH] = {
    // Big
    {0x188, 0xe54, 0x822, 0x401, 0x401, 0x401, 0x802, 0x802, 0x802, 0x444, 0x5a8, 0x210},
    {0x1f0, 0x210, 0x408, 0x80c, 0x803, 0x801, 0x801, 0xc01, 0x301, 0x101, 0x086, 0x0f8},
    {0x030, 0x04c, 0x784, 0x404, 0x804, 0x803, 0x801, 0x802, 0x406, 0x218, 0x220, 0x1e0},
    {0x044, 0x0bb, 0x101, 0x201, 0x201, 0x101, 0x101, 0x101, 0x102, 0x112, 0x0ac, 0x040},
    // Medium
    {0x03c, 0x023, 0x021, 0x041, 0x041, 0x022, 0x01c, 0x000, 0x000, 0x000, 0x000, 0x000},
    {0x010, 0x02c, 0x043, 0x041, 0x042, 0x062, 0x01c, 0x000, 0x000, 0x000, 0x000, 0x000},
    {0x004, 0x07a, 0x041, 0x041, 0x021, 0x011, 0x00e, 0x000, 0x000, 0x000, 0x000, 0x000},
    {0x00e, 0x012, 0x022, 0x022, 0x021, 0x032, 0x00c, 0x000, 0x000, 0x000, 0x000, 0x000},
    // Small
    {0x003, 0x005, 0x005, 0x006, 0x000, 0x000, 0x000, 0x000, 0x000, 0x000, 0x000, 0x000},
    {0x006, 0x005, 0x003, 0x000, 0x000, 0x000, 0x000, 0x000, 0x000, 0x000, 0x000, 0x000},
    {0x007, 0x009, 0x00a, 0x006, 0x000, 0x000, 0x000, 0x000, 0x000, 0x000, 0x000, 0x000},
};

// A random number below limit
static uint8_t pick(uint8_t limit) {
    static uint16_t state = 0xace1;
    state ^= state << 7;
    state ^= state >> 9;
    state ^= state << 8;
    return (state >> 4) % limit;
}

static uint8_t pick_shape(uint8_t size) {
    return pgm_read_byte(&first_shape[size]) + pick(pgm_read_byte(&shape_count[size]));
}

// Asteroids drift down behind the rocket. Heights and speeds are in 1/16 pixels.
typedef struct {
    uint8_t  size, shape, speed, x;
    uint16_t y;
} rock_t;
static rock_t rocks[] = {{ROCK_BIG, 0, 10, 1, 40 * 16}, {ROCK_MEDIUM, 5, 15, 23, 100 * 16}, {ROCK_MEDIUM, 6, 7, 14, 4 * 16}};

static uint8_t frame = 0;

oled_rotation_t oled_init_user(oled_rotation_t rotation) {
    return OLED_ROTATION_270;
}

static matrix_row_t pressed[MATRIX_ROWS]; // Keys pressed since the last frame

// Runs on every scan, so quick taps between frames still show
static void note_pressed(void) {
    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        pressed[row] |= matrix_get_row(row);
    }
}

void matrix_scan_user(void) {
    note_pressed();
}

void matrix_slave_scan_user(void) {
    note_pressed();
}

// Show the layer name in a solid bar across the top, or nothing in typing mode
static void render_layer_name(void) {
    static uint8_t shown = 0xff;
    uint8_t        layer = current_layer();
    if (layer == shown) return;
    shown = layer;

    const char *name = PSTR("");
    switch (layer) {
        case _SYM:
            name = PSTR("SYM");
            break;
        case _NAV:
            name = PSTR("NAV");
            break;
        case _GAME:
            name = PSTR("GAME");
            break;
    }
    oled_set_cursor(0, 0);
    oled_write_P(name, false);

    // Center the text, move it down 2 pixels, and invert it
    uint8_t width = strlen_P(name) * 6;
    uint8_t left  = (SCREEN_WIDTH + 1 - width) / 2;
    for (uint8_t x = SCREEN_WIDTH; x-- > 0;) {
        uint8_t column = x - left;
        uint8_t text   = column < width ? *oled_read_raw(column).current_element : 0;
        oled_write_raw_byte(layer == _TYPE ? 0 : ~(text << 2), x);
        oled_write_raw_byte(layer == _TYPE ? 0 : ~(text >> 6) & 0x07, x + SCREEN_WIDTH);
    }
}

// The bits of a page that fall between two rows
static uint8_t rows_mask(uint8_t page, uint8_t from, uint8_t to) {
    uint8_t mask = 0;
    for (uint8_t bit = 0; bit < 8; bit++) {
        uint8_t row = page * 8 + bit;
        if (row >= from && row < to) mask |= 1 << bit;
    }
    return mask;
}

static uint8_t rock_byte(const rock_t *rock, uint8_t x, uint8_t page) {
    uint8_t column = x - rock->x;
    if (column >= ROCK_WIDTH) return 0;
    // Rocks start 16 rows above the screen
    int16_t  row  = page * 8 + 16 - (int16_t)(rock->y / 16);
    uint16_t bits = pgm_read_word(&rock_shapes[rock->shape][column]);
    if (row <= -8 || row >= 16) return 0;
    return row < 0 ? bits << -row : bits >> row;
}

static uint8_t rocket_byte(uint8_t x, int8_t row) {
    if (row <= -8 || row >= ROCKET_PAGES * 8) return 0;
    if (row < 0) return pgm_read_byte(&rocket[x]) << -row;
    uint8_t page = row / 8, shift = row % 8;
    uint8_t bits = pgm_read_byte(&rocket[page * SCREEN_WIDTH + x]) >> shift;
    if (shift && page + 1 < ROCKET_PAGES) bits |= pgm_read_byte(&rocket[(page + 1) * SCREEN_WIDTH + x]) << (8 - shift);
    return bits;
}

static uint16_t sky[3] = {0}; // How far each depth of stars has moved, in 1/16 pixels

static void move_stars(uint8_t speed) {
    static const uint8_t PROGMEM star_speeds[3] = {5, 11, 19};
    for (uint8_t i = 0; i < 3; i++) {
        sky[i] = (sky[i] + 1 + (uint16_t)pgm_read_byte(&star_speeds[i]) * (11 + 2 * speed) / 44) % (128 * 16);
    }
}

static uint8_t star_row(uint8_t star) {
    return (pgm_read_byte(&stars[star].y) + sky[pgm_read_byte(&stars[star].depth)] / 16) % 128;
}

// Climbs while any key is down and falls when none are. Typing speed would
// ignore a held W.
static uint8_t update_speed(void) {
    static uint8_t speed = 0;
    bool           busy  = false;

    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        if (pressed[row]) busy = true;
    }
    if (busy) {
        speed += (MAX_SPEED - speed + 15) / 16;
    } else {
        speed -= (speed + 15) / 16;
    }
    return speed;
}

// The rocket climbs past stars and asteroids while keys are held or tapped, and settles
// when you stop
static void render_rocket(uint8_t speed) {
    static uint8_t top = ROCKET_LOW;

    if (speed > MAX_SPEED) speed = MAX_SPEED;
    uint8_t goal = speed ? 52 - (uint16_t)speed * (52 - ROCKET_HIGH) / MAX_SPEED : ROCKET_LOW;
    if (top > goal) top--;
    if (top < goal) top++;

    move_stars(speed);

    for (uint8_t i = 0; i < ARRAY_SIZE(rocks); i++) {
        rocks[i].y += (uint16_t)rocks[i].speed * (11 + speed) / 16;
        if (rocks[i].y >= (128 + 16) * 16) {
            // Start again from the top, somewhere else, with a new shape
            rocks[i].y     = 0;
            rocks[i].x     = pick(SCREEN_WIDTH + 1 - pgm_read_byte(&rock_widths[rocks[i].size]));
            rocks[i].shape = pick_shape(rocks[i].size);
        }
    }

    // Leave room for the layer name
    uint8_t first_page = current_layer() == _TYPE ? 0 : 2;

    uint8_t flame = 5 + speed / 9;
    uint8_t star  = 0;
    for (uint8_t x = 0; x < SCREEN_WIDTH; x++) {
        uint8_t star_y = 0xff;
        if (star < ARRAY_SIZE(stars) && pgm_read_byte(&stars[star].x) == x) {
            star_y = star_row(star);
            star++;
        }
        uint8_t edge = pgm_read_byte(&rocket_top[x]);

        for (uint8_t page = first_page; page < SCREEN_PAGES; page++) {
            uint8_t bits = star_y / 8 == page ? 1 << (star_y % 8) : 0;
            for (uint8_t i = 0; i < ARRAY_SIZE(rocks); i++) {
                bits |= rock_byte(&rocks[i], x, page);
            }
            // Hide whatever is behind the rocket
            if (bits && edge != 0xff) bits &= ~rows_mask(page, top + edge, top + FLAME_TOP);
            bits |= rocket_byte(x, page * 8 - top);

            uint8_t column = x - FLAME_LEFT;
            if (column < FLAME_WIDTH) {
                // Flicker, and get shorter towards the edges
                uint8_t edge   = column < FLAME_WIDTH / 2 ? column : FLAME_WIDTH - 1 - column;
                uint8_t length = flame * (edge + 2) / 5 + ((frame * 5 + column * 3) % 4);
                for (uint8_t bit = 0; bit < 8; bit++) {
                    uint8_t row = page * 8 + bit - top - FLAME_TOP;
                    if (row < length && (row < length / 3 || (row * 3 + column * 7 + frame * 2) % 5 < 3)) bits |= 1 << bit;
                }
            }
            oled_write_raw_byte(bits, page * SCREEN_WIDTH + x);
        }
    }
}

// The left screen: stars and asteroids like the right one, without the rocket.
// Each key you press shows as a circle in its own spot, and breaks any asteroid
// it lands on. The spots are ten rows of six, below the layer name: the left half,
// its thumb keys and knob, the right half's knob and thumb keys, then the right half.
#define KEY_LINES 10
#define KEY_FADE 4 // Frames a key takes to fade after it's released

static uint8_t light[KEY_LINES][MATRIX_COLS];

// Positions and speeds are in 1/16 pixels
typedef struct {
    uint8_t size, shape, fall;
    int8_t  drift;
    int16_t x, y;
} piece_t;
static piece_t pieces[10] = {
    {ROCK_BIG, 1, 10, 0, 1 * 16, 30 * 16},
    {ROCK_MEDIUM, 4, 15, 0, 22 * 16, 84 * 16},
    {ROCK_MEDIUM, 7, 7, 0, 13 * 16, 4 * 16},
};

typedef struct {
    uint8_t life;
    int8_t  drift, fall;
    int16_t x, y;
} dust_t;
static dust_t dust[16];

// An asteroid's column with its inside filled in
static uint16_t filled(uint16_t bits) {
    uint16_t below = bits, above = bits;
    for (uint8_t shift = 1; shift < 16; shift *= 2) {
        below |= below << shift;
        above |= above >> shift;
    }
    return below & above;
}

// One column of a key's circle, 6 wide and 6 tall, or of the dark edge around it,
// 8 by 8. Both are for an 8 by 8 box.
static uint8_t circle_column(uint8_t column, bool edge) {
    if (edge) return column == 0 || column == 7 ? 0x7e : 0xff;
    if (column == 0 || column == 7) return 0;
    return column == 1 || column == 6 ? 0x3c : 0x7e;
}

// The box around a key's circle. Its left can be -1.
static int8_t key_left(uint8_t place) {
    return place * 5 - 1;
}
static uint8_t key_top(uint8_t line) {
    return line * 11 + 17;
}

static bool key_hits(uint8_t line, uint8_t place, const piece_t *piece) {
    int16_t row = key_top(line) - (piece->y >> 4);
    if (row <= -8 || row >= ROCK_WIDTH) return false;
    for (uint8_t i = 1; i < 7; i++) {
        int16_t column = key_left(place) + i - (piece->x >> 4);
        if (column < 0 || column >= ROCK_WIDTH) continue;
        uint16_t rock   = filled(pgm_read_word(&rock_shapes[piece->shape][column]));
        uint16_t circle = circle_column(i, false);
        if (row < 0 ? (circle >> -row) & rock : (circle << row) & rock) return true;
    }
    return false;
}

static void add_dust(int16_t x, int16_t y, uint8_t step) {
    static const int8_t PROGMEM ways[10] = {18, 12, 0, -12, -18, -12, 0, 12, 18, 12};
    static uint8_t next = 0;
    for (uint8_t i = 0; i < 8; i += step) {
        dust[next] = (dust_t){.life = 7, .drift = pgm_read_byte(&ways[i]), .fall = pgm_read_byte(&ways[i + 2]), .x = x, .y = y};
        next       = (next + 1) % ARRAY_SIZE(dust);
    }
}

// Big breaks into two medium, medium into two small, and small into dust
static void break_piece(piece_t *piece) {
    piece_t old  = *piece;
    uint8_t half = pgm_read_byte(&rock_widths[old.size]) * 8;
    int16_t x = old.x + half, y = old.y + half;

    piece->size = 0;
    add_dust(x, y, old.size == ROCK_SMALL ? 1 : 2);
    if (old.size == ROCK_SMALL) return;

    uint8_t size  = old.size + 1;
    uint8_t apart = old.size == ROCK_BIG ? 48 : 32;
    half          = pgm_read_byte(&rock_widths[size]) * 8;

    int8_t side = -1;
    for (uint8_t i = 0; i < ARRAY_SIZE(pieces) && side <= 1; i++) {
        if (pieces[i].size) continue;
        int8_t fall = old.fall + pick(13) - 6;
        pieces[i]   = (piece_t){
            .size  = size,
            .shape = pick_shape(size),
            .fall  = fall < 3 ? 3 : fall,
            .drift = side * (6 + pick(5)),
            .x     = x - half + side * apart,
            .y     = y - half + side * (16 + pick(17)),
        };
        side += 2;
    }
}

static void press_key(uint8_t line, uint8_t place) {
    // Find every hit first, so the new pieces aren't hit by the same press
    uint16_t hits = 0;
    for (uint8_t i = 0; i < ARRAY_SIZE(pieces); i++) {
        if (pieces[i].size && key_hits(line, place, &pieces[i])) hits |= 1 << i;
    }
    // Break the last ones first, as new pieces go in the first free slots
    for (uint8_t i = ARRAY_SIZE(pieces); i-- > 0;) {
        if (hits & (1 << i)) break_piece(&pieces[i]);
    }
}

static void update_keys(void) {
    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        bool    right_half = row >= MATRIX_ROWS / 2;
        uint8_t half_row   = row % (MATRIX_ROWS / 2);
        uint8_t line       = half_row;
        if (right_half) line = half_row == MATRIX_ROWS / 2 - 1 ? 5 : half_row + 6;

        for (uint8_t col = 0; col < MATRIX_COLS; col++) {
            // Columns count outwards on the right half
            uint8_t place = right_half ? MATRIX_COLS - 1 - col : col;

            uint8_t *level = &light[line][place];
            if (pressed[row] & ((matrix_row_t)1 << col)) {
                // Holding a key only breaks what it first lands on
                if (*level < KEY_FADE) press_key(line, place);
                *level = KEY_FADE;
            } else if (*level) {
                (*level)--;
            }
        }
    }
}

static void move_pieces(uint8_t speed) {
    static uint8_t wait   = 0;
    uint8_t        weight = 0;

    for (uint8_t i = 0; i < ARRAY_SIZE(pieces); i++) {
        piece_t *piece = &pieces[i];
        if (!piece->size) continue;
        piece->y += (uint16_t)piece->fall * (11 + speed) / 16;
        piece->x += piece->drift;
        // Gone once it's all the way off the bottom or a side
        int16_t width = pgm_read_byte(&rock_widths[piece->size]) * 16;
        if (piece->y >= 128 * 16 || piece->x >= SCREEN_WIDTH * 16 || piece->x <= -width) piece->size = 0;
        weight += pgm_read_byte(&rock_weights[piece->size]);
    }
    for (uint8_t i = 0; i < ARRAY_SIZE(dust); i++) {
        if (!dust[i].life) continue;
        dust[i].life--;
        dust[i].x += dust[i].drift;
        dust[i].y += dust[i].fall;
    }

    // Send in another when there's room
    if (wait) {
        wait--;
    } else if (weight < 7) {
        for (uint8_t i = 0; i < ARRAY_SIZE(pieces); i++) {
            if (pieces[i].size) continue;
            uint8_t size  = pick(3) ? ROCK_BIG : ROCK_MEDIUM;
            uint8_t width = pgm_read_byte(&rock_widths[size]);
            pieces[i]     = (piece_t){.size = size, .shape = pick_shape(size), .fall = 7 + pick(8), .x = pick(SCREEN_WIDTH - width) * 16, .y = -width * 16};
            wait          = 25;
            break;
        }
    }
}

// The part of 8 rows of pixels that falls in a page, given how far below the top
// of the page they start
static uint8_t in_page(uint8_t bits, int16_t row) {
    if (row <= -8 || row >= 8) return 0;
    return row < 0 ? bits >> -row : bits << row;
}

static void render_asteroids(uint8_t speed) {
    if (speed > MAX_SPEED) speed = MAX_SPEED;
    move_stars(speed);
    move_pieces(speed);
    update_keys();

    uint8_t star_rows[ARRAY_SIZE(stars)];
    for (uint8_t i = 0; i < ARRAY_SIZE(stars); i++) {
        star_rows[i] = star_row(i);
    }

    // Leave room for the layer name
    for (uint8_t page = current_layer() == _TYPE ? 0 : 2; page < SCREEN_PAGES; page++) {
        uint8_t line[SCREEN_WIDTH] = {0};
        int16_t page_top           = page * 8;

        for (uint8_t i = 0; i < ARRAY_SIZE(stars); i++) {
            if (star_rows[i] / 8 == page) line[pgm_read_byte(&stars[i].x)] = 1 << (star_rows[i] % 8);
        }

        for (uint8_t i = 0; i < ARRAY_SIZE(pieces); i++) {
            if (!pieces[i].size) continue;
            int16_t row   = (pieces[i].y >> 4) - page_top;
            uint8_t width = pgm_read_byte(&rock_widths[pieces[i].size]);
            if (row >= 8 || row <= -(int16_t)width) continue;
            for (uint8_t column = 0; column < width; column++) {
                int16_t x = (pieces[i].x >> 4) + column;
                if (x < 0 || x >= SCREEN_WIDTH) continue;
                uint16_t edge   = pgm_read_word(&rock_shapes[pieces[i].shape][column]);
                uint16_t inside = filled(edge);
                line[x] &= ~(row < 0 ? inside >> -row : inside << row);
                line[x] |= row < 0 ? edge >> -row : edge << row;
            }
        }

        for (uint8_t i = 0; i < ARRAY_SIZE(dust); i++) {
            int16_t x = dust[i].x >> 4, row = (dust[i].y >> 4) - page_top;
            if (dust[i].life && x >= 0 && x < SCREEN_WIDTH && row >= 0 && row < 8) line[x] |= 1 << row;
        }

        // Clear around the keys that are down, then draw them all
        for (uint8_t pass = 0; pass < 2; pass++) {
            for (uint8_t i = 0; i < KEY_LINES; i++) {
                int16_t row = key_top(i) - page_top;
                if (row <= -8 || row >= 8) continue;
                for (uint8_t place = 0; place < MATRIX_COLS; place++) {
                    uint8_t level = light[i][place];
                    if (level == 0 || (pass == 0 && level < KEY_FADE)) continue;
                    for (uint8_t column = 0; column < 8; column++) {
                        int8_t x = key_left(place) + column;
                        if (x < 0 || x >= SCREEN_WIDTH) continue;
                        uint8_t bits = in_page(circle_column(column, pass == 0), row);
                        if (pass == 0) {
                            line[x] &= ~bits;
                        } else {
                            // Fade through a checkerboard, then every fourth pixel
                            if (level < KEY_FADE) bits &= level > 1 ? 0x55 << (x & 1) : 0x11 << (-x & 3);
                            line[x] |= bits;
                        }
                    }
                }
            }
        }

        for (uint8_t x = 0; x < SCREEN_WIDTH; x++) {
            oled_write_raw_byte(line[x], page * SCREEN_WIDTH + x);
        }
    }
}

bool oled_task_user(void) {
    if (last_input_activity_elapsed() > IDLE_TIMEOUT) {
        oled_off();
        return false;
    }
    oled_on();
    frame++;

    // On both screens, since the left half is also used alone
    render_layer_name();
    uint8_t speed = update_speed();
    if (is_keyboard_left()) {
        render_asteroids(speed);
    } else {
        render_rocket(speed);
    }
    memset(pressed, 0, sizeof(pressed));
    return false;
}

#endif // OLED_ENABLE
