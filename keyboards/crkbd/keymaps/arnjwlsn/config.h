/*
This is the c configuration file for the keymap

Copyright 2012 Jun Wako <wakojun@gmail.com>
                   Copyright 2015 Jack Humbert

                This program is free software: you can redistribute it and/or modify
           it under the terms of the GNU General Public License as published by
               the Free Software Foundation, either version 2 of the License, or
                                         (at your option) any later version.

                                         This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#pragma once

// Each half remembers which side it is, so USB can go in either one. The side is
// written by the split-left and split-right flash commands.
#define EE_HANDS

#define TAPPING_TERM_PER_KEY
#define TAPPING_TERM 200

#define PERMISSIVE_HOLD
#define HOLD_ON_OTHER_KEY_PRESS_PER_KEY

// Type the letter when a tap-hold key follows another key this quickly (ms)
#define FLOW_TAP_TERM 150
#define SLASH_FLOW_TERM 80 // For /, shorter so switching workspace while typing works

// Type A or Z when it's held past its tapping term but released within this
// time (ms) with no other key pressed (process_late_tap)
#define LATE_TAP_TERM 1000

// Tell the half without USB when either half is in use, so its screen sleeps and
// wakes, and the layer and typing speed, which the right screen shows
#define SPLIT_ACTIVITY_ENABLE
#define SPLIT_LAYER_STATE_ENABLE
#define SPLIT_WPM_ENABLE

#define OLED_FONT_H "keyboards/crkbd/lib/glcdfont.c"
