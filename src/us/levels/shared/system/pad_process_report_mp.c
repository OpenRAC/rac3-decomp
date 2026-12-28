#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_system_records.h"
#include "structs/system_types.h"
#include "structs/pad.h"

/* localdecomp:start func_L39_005C1258 */

extern u8 pad_mirror_enabled_mp_us __attribute__((section(".data")));
extern s32 D_L39_002412A8;
extern s32 split_screen_alternate_mp_us;
extern f32 vec_length_xy_us(f32 *);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_between_us(f32, f32);

/*
 * Turns a raw controller report of n bytes into the pad record's state: buttons and history, stick
 * and pressure values, mirrored controls, input delay, pressed and released masks, input locks,
 * stick flicks (button bit 0x10000) and auto-repeat.
 */
void pad_process_report_mp_us(struct Pad *a0, u8 *a1, s32 n) {
    struct Pad *s = (struct Pad *)a0;
    s32 w;
    s32 w2;
    s32 m;
    s32 i, j, k;
    f32 v[2];
    f32 mag;
    f32 ang;

    s->button_history[s->history_index] = ((a1[2] << 8) | a1[3]) ^ 0xFFFF;
    s->raw_button_history[s->history_index] = s->button_history[s->history_index];
    for (i = 0; i < 16; i++) {
        s->analog_history[s->history_index][i] = 0.0f;
    }
    if (n >= 8) {
        for (i = 0; i < 4; i++) {
            s32 t = a1[4 + i] - 0x7F;
            if (t < 0) {
                t = -t;
            }
            if (t >= 0x30) {
                s->analog_history[s->history_index][i] = (f32)(t - 0x30) / 76.0f;
                if (1.0f < s->analog_history[s->history_index][i]) {
                    s->analog_history[s->history_index][i] = 1.0f;
                }
                if (a1[4 + i] < 0x7F) {
                    s->analog_history[s->history_index][i] = -s->analog_history[s->history_index][i];
                }
            }
        }
    }
    if (n >= 20) {
        for (i = 4; i < 16; i++) {
            s->analog_history[s->history_index][i] = (f32)a1[4 + i] * 0.003921569f;
        }
    }
    if (pad_mirror_enabled_mp_us != 0) {
        s->analog_history[s->history_index][2] = -s->analog_history[s->history_index][2];
        s->analog_history[s->history_index][0] = -s->analog_history[s->history_index][0];
        if (s->button_history[s->history_index] & 0x8000) {
            s->button_history[s->history_index] = s->button_history[s->history_index] & ~0x8000;
            s->button_history[s->history_index] |= 0x2000;
        } else if (s->button_history[s->history_index] & 0x2000) {
            s->button_history[s->history_index] = s->button_history[s->history_index] & ~0x2000;
            s->button_history[s->history_index] |= 0x8000;
        }
        s->raw_button_history[s->history_index] = s->button_history[s->history_index];
    }
    if (D_L39_002412A8 == 7) {
        if (s->analog_history[s->history_index][2] < 0.0f) {
            s->button_history[s->history_index] |= 0x8000;
        }
        if (s->analog_history[s->history_index][2] > 0.0f) {
            s->button_history[s->history_index] |= 0x2000;
        }
        if (s->analog_history[s->history_index][3] < 0.0f) {
            s->button_history[s->history_index] |= 0x1000;
        }
        if (s->analog_history[s->history_index][3] > 0.0f) {
            s->button_history[s->history_index] |= 0x4000;
        }
    }
    if (s->history_count >= s->input_delay) {
        s->held = s->button_history[(s->history_index - s->input_delay + 7) % 7];
        s->raw_held = s->raw_button_history[(s->history_index - s->input_delay + 7) % 7];
        for (i = 0; i < 16; i++) {
            s->analog[i] = s->analog_history[(s->history_index - s->input_delay + 7) % 7][i];
        }
    } else {
        s->held = s->previous_held;
        s->raw_held = s->previous_raw_held;
    }
    s->history_index = (s->history_index + 1) % 7;
    s->history_count++;
    if (s->input_delay < s->history_count) {
        s->history_count = s->input_delay;
    }
    for (i = 0; i < 16; i++) {
        s->analog_unblocked[i] = s->analog[i];
    }
    if (s->analog[2] != 0.0f || s->analog[3] != 0.0f) {
        s->stick_moved = 1;
    } else {
        s->stick_moved = 0;
    }
    if (s->analog[2] < 0.0f) {
        s->held |= 0x8000;
    }
    if (s->analog[2] > 0.0f) {
        s->held |= 0x2000;
    }
    if (s->analog[3] < 0.0f) {
        s->held |= 0x1000;
    }
    if (s->analog[3] > 0.0f) {
        s->held |= 0x4000;
    }
    w = s->held;
    s->hands_off_stick = (w & 0xF000) == 0;
    s->no_buttons = w == 0;
    s->pressed = ~s->previous_held & w;
    s->released = ~w & s->previous_held;
    s->raw_pressed = ~s->previous_held & s->raw_held;
    s->raw_released = ~w & s->previous_raw_held;
    s->menu_pressed = s->pressed;
    s->menu_released = s->released;
    s->menu_held = w;
    s->latest_held = w;
    if (pad_mirror_enabled_mp_us != 0) {
        s->analog_unblocked[2] = -s->analog_unblocked[2];
        s->analog_unblocked[0] = -s->analog_unblocked[0];
        if (s->menu_held & 0x8000) {
            s->menu_held = (s->menu_held & ~0x8000) | 0x2000;
        } else if (s->menu_held & 0x2000) {
            s->menu_held = (s->menu_held & ~0x2000) | 0x8000;
        }
        if (s->menu_pressed & 0x8000) {
            s->menu_pressed = (s->menu_pressed & ~0x8000) | 0x2000;
        } else if (s->menu_pressed & 0x2000) {
            s->menu_pressed = (s->menu_pressed & ~0x2000) | 0x8000;
        }
        if (s->menu_released & 0x8000) {
            s->menu_released = (s->menu_released & ~0x8000) | 0x2000;
        } else if (s->menu_released & 0x2000) {
            s->menu_released = (s->menu_released & ~0x2000) | 0x8000;
        }
    }
    if (s->input_block == 1) {
        s->held &= ~0x5030;
        s->pressed &= ~0x5030;
        s->released &= ~0x5030;
        s->analog[0] = 0.0f;
        s->analog[1] = 0.0f;
        if (split_screen_alternate_mp_us != 0) {
            s->input_block = 0;
        }
    }
    if (s->input_block == 2) {
        s->held &= 0x900;
        s->pressed &= 0x900;
        s->released &= 0x900;
        s->raw_held &= 0x900;
        s->hands_off_stick = 1;
        s->analog[2] = 0.0f;
        s->analog[3] = 0.0f;
        if (split_screen_alternate_mp_us != 0) {
            s->input_block = 0;
        }
    }
    v[0] = s->analog[2];
    v[1] = s->analog[3];
    mag = vec_length_xy_us(v);
    ang = fast_atan2_us(v[0], v[1]);
    s->length_ring[s->ring_index] = mag;
    s->angle_ring[s->ring_index] = ang;
    if (0.9f < mag) {
        for (j = 1; j < 4; j++) {
            m = (s->ring_index + 30 - j) % 30;
            if (0.9f < s->length_ring[m]) {
                break;
            }
            if (s->length_ring[m] < 0.25f) {
                s->pressed |= 0x10000;
                break;
            }
        }
        if (!(s->pressed & 0x10000)) {
            for (k = 1; k < 5; k++) {
                if (DEG_TO_RAD(55.0f) < angle_between_us(s->angle_ring[(s->ring_index - k + 30) % 30], ang)) {
                    s->pressed |= 0x10000;
                    break;
                }
            }
        }
    }
    if (D_L39_002412A8 != -1) {
        s->press_ring[s->ring_index] = s->pressed;
        s->ring_index = (s->ring_index + 1) % 30;
        s->ring_count++;
        if (s->ring_count >= 31) {
            s->ring_count = 30;
        }
    }
    if (s->repeat_frames != 0) {
        w2 = s->held;
        if (w2 != 0 && w2 == s->previous_held) {
            s->repeat_timer--;
            if (s->repeat_timer == 0 || s->repeat_timer == 0xFF) {
                s->repeat_timer = s->repeat_frames;
                s->pressed = w2;
            }
        } else {
            s->repeat_timer = s->repeat_delay;
        }
    }
}
/* localdecomp:end func_L39_005C1258 */
