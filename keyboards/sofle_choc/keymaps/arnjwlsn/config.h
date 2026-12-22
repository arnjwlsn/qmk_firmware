// Author: Aaron Wilson
#pragma once

// Each half remembers which side it is, so USB can go in either one, and the left
// half works alone. The side is written by the split-left and split-right flash
// commands.
#define EE_HANDS
#define SPLIT_USB_DETECT

#define TAPPING_TERM 200

// The two tap-hold keys (Win and /) turn on their layer as soon as another key
// is pressed, except / with Shift (get_hold_on_other_key_press)
#define PERMISSIVE_HOLD
#define HOLD_ON_OTHER_KEY_PRESS_PER_KEY

// Type ? when it's held past the tapping term but released within this time (ms)
// with no other key pressed (process_late_question)
#define LATE_TAP_TERM 1000

// Type / when it follows another key this quickly (ms). Longer gets in the way of
// switching desktops while typing.
#define FLOW_TAP_TERM 80

// Both screens need the keys, layers and activity of both halves
#define SPLIT_TRANSPORT_MIRROR
#define SPLIT_LAYER_STATE_ENABLE
#define SPLIT_ACTIVITY_ENABLE

// Turn the screens and lights off after this long without a key press (ms)
#define IDLE_TIMEOUT 60000

#define WS2812_LED_COUNT 29 // Lights on each half

// The lights are off until the broken ones are repaired (see .claude/CLAUDE.md).
// Uncomment to turn them on.
// #define LIGHTS_ON
