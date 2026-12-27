#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_00241128.h"
#include "structs/shared_system_records.h"
#include "structs/pad.h"

/* localdecomp:start func_L39_005C34A8 */
extern u8 mp_mirror_input_l39 __attribute__((section(".data")));
extern s32 mp_current_mode;
extern s32 split_screen_alternate_mp;
extern f32 vec_length_xy(f32 *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);

/* Turns a raw controller report of n bytes into the pad record's state: buttons and history,
   stick and pressure values, mirrored controls, input delay, pressed and released masks, input
   locks, stick flicks (button bit 0x10000) and auto-repeat. */
void pad_process_report_mp(struct Pad *pad_bytes, u8 *report, s32 report_length) {
    struct Pad *pad = (struct Pad *)pad_bytes;
    s32 buttons;
    s32 held;
    s32 past;
    s32 i, j, k;
    f32 v[2];
    f32 tilt;
    f32 stick_angle;

    pad->button_history[pad->history_index] = ((report[2] << 8) | report[3]) ^ 0xFFFF;
    pad->raw_button_history[pad->history_index] = pad->button_history[pad->history_index];
    for (i = 0; i < 16; i++) {
        pad->analog_history[pad->history_index][i] = 0.0f;
    }
    if (report_length >= 8) {
        for (i = 0; i < 4; i++) {
            s32 t = report[4 + i] - 0x7F;
            if (t < 0) {
                t = -t;
            }
            if (t >= 0x30) {
                pad->analog_history[pad->history_index][i] = (f32)(t - 0x30) / 76.0f;
                if (1.0f < pad->analog_history[pad->history_index][i]) {
                    pad->analog_history[pad->history_index][i] = 1.0f;
                }
                if (report[4 + i] < 0x7F) {
                    pad->analog_history[pad->history_index][i] = -pad->analog_history[pad->history_index][i];
                }
            }
        }
    }
    if (report_length >= 20) {
        for (i = 4; i < 16; i++) {
            pad->analog_history[pad->history_index][i] = (f32)report[4 + i] * 0.003921569f;
        }
    }
    if (mp_mirror_input_l39 != 0) {
        pad->analog_history[pad->history_index][2] = -pad->analog_history[pad->history_index][2];
        pad->analog_history[pad->history_index][0] = -pad->analog_history[pad->history_index][0];
        if (pad->button_history[pad->history_index] & 0x8000) {
            pad->button_history[pad->history_index] = pad->button_history[pad->history_index] & ~0x8000;
            pad->button_history[pad->history_index] |= 0x2000;
        } else if (pad->button_history[pad->history_index] & 0x2000) {
            pad->button_history[pad->history_index] = pad->button_history[pad->history_index] & ~0x2000;
            pad->button_history[pad->history_index] |= 0x8000;
        }
        pad->raw_button_history[pad->history_index] = pad->button_history[pad->history_index];
    }
    if (mp_current_mode == 7) {
        if (pad->analog_history[pad->history_index][2] < 0.0f) {
            pad->button_history[pad->history_index] |= 0x8000;
        }
        if (pad->analog_history[pad->history_index][2] > 0.0f) {
            pad->button_history[pad->history_index] |= 0x2000;
        }
        if (pad->analog_history[pad->history_index][3] < 0.0f) {
            pad->button_history[pad->history_index] |= 0x1000;
        }
        if (pad->analog_history[pad->history_index][3] > 0.0f) {
            pad->button_history[pad->history_index] |= 0x4000;
        }
    }
    if (pad->history_count >= pad->input_delay) {
        pad->held = pad->button_history[(pad->history_index - pad->input_delay + 7) % 7];
        pad->raw_held = pad->raw_button_history[(pad->history_index - pad->input_delay + 7) % 7];
        for (i = 0; i < 16; i++) {
            pad->analog[i] = pad->analog_history[(pad->history_index - pad->input_delay + 7) % 7][i];
        }
    } else {
        pad->held = pad->previous_held;
        pad->raw_held = pad->previous_raw_held;
    }
    pad->history_index = (pad->history_index + 1) % 7;
    pad->history_count++;
    if (pad->input_delay < pad->history_count) {
        pad->history_count = pad->input_delay;
    }
    for (i = 0; i < 16; i++) {
        pad->analog_unblocked[i] = pad->analog[i];
    }
    if (pad->analog[2] != 0.0f || pad->analog[3] != 0.0f) {
        pad->stick_moved = 1;
    } else {
        pad->stick_moved = 0;
    }
    if (pad->analog[2] < 0.0f) {
        pad->held |= 0x8000;
    }
    if (pad->analog[2] > 0.0f) {
        pad->held |= 0x2000;
    }
    if (pad->analog[3] < 0.0f) {
        pad->held |= 0x1000;
    }
    if (pad->analog[3] > 0.0f) {
        pad->held |= 0x4000;
    }
    buttons = pad->held;
    pad->hands_off_stick = (buttons & 0xF000) == 0;
    pad->no_buttons = buttons == 0;
    pad->pressed = ~pad->previous_held & buttons;
    pad->released = ~buttons & pad->previous_held;
    pad->raw_pressed = ~pad->previous_held & pad->raw_held;
    pad->raw_released = ~buttons & pad->previous_raw_held;
    pad->menu_pressed = pad->pressed;
    pad->menu_released = pad->released;
    pad->menu_held = buttons;
    pad->latest_held = buttons;
    if (mp_mirror_input_l39 != 0) {
        pad->analog_unblocked[2] = -pad->analog_unblocked[2];
        pad->analog_unblocked[0] = -pad->analog_unblocked[0];
        if (pad->menu_held & 0x8000) {
            pad->menu_held = (pad->menu_held & ~0x8000) | 0x2000;
        } else if (pad->menu_held & 0x2000) {
            pad->menu_held = (pad->menu_held & ~0x2000) | 0x8000;
        }
        if (pad->menu_pressed & 0x8000) {
            pad->menu_pressed = (pad->menu_pressed & ~0x8000) | 0x2000;
        } else if (pad->menu_pressed & 0x2000) {
            pad->menu_pressed = (pad->menu_pressed & ~0x2000) | 0x8000;
        }
        if (pad->menu_released & 0x8000) {
            pad->menu_released = (pad->menu_released & ~0x8000) | 0x2000;
        } else if (pad->menu_released & 0x2000) {
            pad->menu_released = (pad->menu_released & ~0x2000) | 0x8000;
        }
    }
    if (pad->input_block == 1) {
        pad->held &= ~0x5030;
        pad->pressed &= ~0x5030;
        pad->released &= ~0x5030;
        pad->analog[0] = 0.0f;
        pad->analog[1] = 0.0f;
        if (split_screen_alternate_mp != 0) {
            pad->input_block = 0;
        }
    }
    if (pad->input_block == 2) {
        pad->held &= 0x900;
        pad->pressed &= 0x900;
        pad->released &= 0x900;
        pad->raw_held &= 0x900;
        pad->hands_off_stick = 1;
        pad->analog[2] = 0.0f;
        pad->analog[3] = 0.0f;
        if (split_screen_alternate_mp != 0) {
            pad->input_block = 0;
        }
    }
    v[0] = pad->analog[2];
    v[1] = pad->analog[3];
    tilt = vec_length_xy(v);
    stick_angle = fast_atan2(v[0], v[1]);
    pad->length_ring[pad->ring_index] = tilt;
    pad->angle_ring[pad->ring_index] = stick_angle;
    if (0.9f < tilt) {
        for (j = 1; j < 3; j++) {
            past = (pad->ring_index + 30 - j) % 30;
            if (0.9f < pad->length_ring[past]) {
                break;
            }
            if (pad->length_ring[past] < 0.25f) {
                pad->pressed |= 0x10000;
                break;
            }
        }
        if (!(pad->pressed & 0x10000)) {
            for (k = 1; k < 4; k++) {
                if (0.9599311f < angle_between(pad->angle_ring[(pad->ring_index - k + 30) % 30], stick_angle)) {
                    pad->pressed |= 0x10000;
                    break;
                }
            }
        }
    }
    if (mp_current_mode != -1) {
        pad->press_ring[pad->ring_index] = pad->pressed;
        pad->ring_index = (pad->ring_index + 1) % 30;
        pad->ring_count++;
        if (pad->ring_count >= 31) {
            pad->ring_count = 30;
        }
    }
    if (pad->repeat_frames != 0) {
        held = pad->held;
        if (held != 0 && held == pad->previous_held) {
            pad->repeat_timer--;
            if (pad->repeat_timer == 0 || pad->repeat_timer == 0xFF) {
                pad->repeat_timer = pad->repeat_frames;
                pad->pressed = held;
            }
        } else {
            pad->repeat_timer = pad->repeat_delay;
        }
    }
}
/* localdecomp:end func_L39_005C34A8 */
