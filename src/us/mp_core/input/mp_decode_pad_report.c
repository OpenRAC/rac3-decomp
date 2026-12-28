#include "common.h"
#include "names/us/mp_core.h"
#include "structs/pad.h"

/* NTSC-U version of func_0028E140 (src/mp_core/input/controller.c): its two loop bounds 3 -> 4 and 4 -> 5 */

/* localdecomp:start func_U_0028E100 */

extern u8 pad_mirror_enabled_core_us __attribute__((section(".data")));
extern s32 D_U_002412A8;
extern s32 D_U_00241F70;
extern f32 func_U_00280360(f32 *);
extern f32 func_U_00280508(f32, f32);
extern f32 func_U_00280A60(f32, f32);

/* Apply input delay, stick limits and button mapping. Detect press, release, repeat and rapid
   stick movement. */
void mp_decode_pad_report_us(u8 *a0, u8 *a1, s32 n) {
    struct Pad *pad = (struct Pad *)a0;
    s32 w;
    s32 w2;
    s32 m;
    s32 i, j, k;
    f32 v[2];
    f32 mag;
    f32 ang;

    pad->button_history[pad->history_index] = ((a1[2] << 8) | a1[3]) ^ 0xFFFF;
    pad->raw_button_history[pad->history_index] = pad->button_history[pad->history_index];
    for (i = 0; i < 16; i++) {
        pad->analog_history[pad->history_index][i] = 0.0f;
    }
    if (n >= 8) {
        for (i = 0; i < 4; i++) {
            s32 t = a1[4 + i] - 0x7F;
            if (t < 0) {
                t = -t;
            }
            if (t >= 0x30) {
                pad->analog_history[pad->history_index][i] = (f32)(t - 0x30) / 76.0f;
                if (1.0f < pad->analog_history[pad->history_index][i]) {
                    pad->analog_history[pad->history_index][i] = 1.0f;
                }
                if (a1[4 + i] < 0x7F) {
                    pad->analog_history[pad->history_index][i] = -pad->analog_history[pad->history_index][i];
                }
            }
        }
    }
    if (n >= 20) {
        for (i = 4; i < 16; i++) {
            pad->analog_history[pad->history_index][i] = (f32)a1[4 + i] * 0.003921569f;
        }
    }
    if (pad_mirror_enabled_core_us != 0) {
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
    if (D_U_002412A8 == 7) {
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
    w = pad->held;
    pad->hands_off_stick = (w & 0xF000) == 0;
    pad->no_buttons = w == 0;
    pad->pressed = ~pad->previous_held & w;
    pad->released = ~w & pad->previous_held;
    pad->raw_pressed = ~pad->previous_held & pad->raw_held;
    pad->raw_released = ~w & pad->previous_raw_held;
    pad->menu_pressed = pad->pressed;
    pad->menu_released = pad->released;
    pad->menu_held = w;
    pad->latest_held = w;
    if (pad_mirror_enabled_core_us != 0) {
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
        if (D_U_00241F70 != 0) {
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
        if (D_U_00241F70 != 0) {
            pad->input_block = 0;
        }
    }
    v[0] = pad->analog[2];
    v[1] = pad->analog[3];
    mag = func_U_00280360(v);
    ang = func_U_00280508(v[0], v[1]);
    pad->length_ring[pad->ring_index] = mag;
    pad->angle_ring[pad->ring_index] = ang;
    if (0.9f < mag) {
        for (j = 1; j < 4; j++) {
            m = (pad->ring_index + 30 - j) % 30;
            if (0.9f < pad->length_ring[m]) {
                break;
            }
            if (pad->length_ring[m] < 0.25f) {
                pad->pressed |= 0x10000;
                break;
            }
        }
        if (!(pad->pressed & 0x10000)) {
            for (k = 1; k < 5; k++) {
                if (DEG_TO_RAD(55.0f) < func_U_00280A60(pad->angle_ring[(pad->ring_index - k + 30) % 30], ang)) {
                    pad->pressed |= 0x10000;
                    break;
                }
            }
        }
    }
    if (D_U_002412A8 != -1) {
        pad->press_ring[pad->ring_index] = pad->pressed;
        pad->ring_index = (pad->ring_index + 1) % 30;
        pad->ring_count++;
        if (pad->ring_count >= 31) {
            pad->ring_count = 30;
        }
    }
    if (pad->repeat_frames != 0) {
        w2 = pad->held;
        if (w2 != 0 && w2 == pad->previous_held) {
            pad->repeat_timer--;
            if (pad->repeat_timer == 0 || pad->repeat_timer == 0xFF) {
                pad->repeat_timer = pad->repeat_frames;
                pad->pressed = w2;
            }
        } else {
            pad->repeat_timer = pad->repeat_delay;
        }
    }
}
/* localdecomp:end func_U_0028E100 */
