#include "common.h"
#include "names/us/frontbin.h"
#include "structs/system_types.h"
#include "structs/pad.h"

/* NTSC-U frontend counterpart of PAL `pad_update`. */
extern s32 game_mode_us;
extern f32 vec_length_xy(f32 *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
/* localdecomp:start func_U_0039DB38 */
extern u8 cheat_big_clank_us[8];

/*
 * Turns a raw pad packet into input state: buttons, dead-zoned sticks and pressure values, delayed
 * by a set number of frames, with pressed and released edges, a flag (0x10000) for a flick of the
 * left stick and button auto-repeat. A mirror setting swaps left and right.
 */
void pad_update_us(struct Pad *o, u8 *raw, s32 len) {
    f32 v2[2];
    s32 i, n, j, v, b;
    f32 m, a;
    u8 c, r;
    s32 q;
    s32 b2;

    o->button_history[o->history_index] = ((raw[2] << 8) | raw[3]) ^ 0xFFFF;
    o->raw_button_history[o->history_index] = o->button_history[o->history_index];
    for (i = 0; i < 16; i++) {
        o->analog_history[o->history_index][i] = 0.0f;
    }
    if (len >= 8) {
        for (i = 0; i < 4; i++) {
            v = raw[i + 4] - 0x7F;
            if (v < 0) {
                v = -v;
            }
            if (v >= 0x30) {
                o->analog_history[o->history_index][i] = (f32)(v - 0x30) / 76.0f;
                if (o->analog_history[o->history_index][i] > 1.0f) {
                    o->analog_history[o->history_index][i] = 1.0f;
                }
                if (raw[i + 4] < 0x7F) {
                    o->analog_history[o->history_index][i] = -o->analog_history[o->history_index][i];
                }
            }
        }
    }
    if (len >= 0x14) {
        for (i = 4; i < 16; i++) {
            o->analog_history[o->history_index][i] = raw[i + 4] * 0.003921569f;
        }
    }
    if (cheat_big_clank_us[7]) {
        o->analog_history[o->history_index][2] = -o->analog_history[o->history_index][2];
        o->analog_history[o->history_index][0] = -o->analog_history[o->history_index][0];
        if (o->button_history[o->history_index] & 0x8000) {
            o->button_history[o->history_index] &= ~0x8000;
            o->button_history[o->history_index] |= 0x2000;
        } else if (o->button_history[o->history_index] & 0x2000) {
            o->button_history[o->history_index] &= ~0x2000;
            o->button_history[o->history_index] |= 0x8000;
        }
        o->raw_button_history[o->history_index] = o->button_history[o->history_index];
    }
    if (game_mode_us == 7) {
        if (o->analog_history[o->history_index][2] < 0.0f) {
            o->button_history[o->history_index] |= 0x8000;
        }
        if (o->analog_history[o->history_index][2] > 0.0f) {
            o->button_history[o->history_index] |= 0x2000;
        }
        if (o->analog_history[o->history_index][3] < 0.0f) {
            o->button_history[o->history_index] |= 0x1000;
        }
        if (o->analog_history[o->history_index][3] > 0.0f) {
            o->button_history[o->history_index] |= 0x4000;
        }
    }
    if (o->history_count >= o->input_delay) {
        j = (o->history_index - o->input_delay + 7) % 7;
        o->held = o->button_history[j];
        o->raw_held = o->raw_button_history[j];
        for (i = 0; i < 16; i++) {
            o->analog[i] = o->analog_history[(o->history_index - o->input_delay + 7) % 7][i];
        }
    } else {
        o->held = o->previous_held;
        o->raw_held = o->previous_raw_held;
    }
    o->history_index = (o->history_index + 1) % 7;
    if (++o->history_count > o->input_delay) {
        o->history_count = o->input_delay;
    }
    for (i = 0; i < 16; i++) {
        o->analog_unblocked[i] = o->analog[i];
    }
    if (o->analog[2] != 0.0f || o->analog[3] != 0.0f) {
        o->stick_moved = 1;
    } else {
        o->stick_moved = 0;
    }
    if (o->analog[2] < 0.0f) {
        o->held |= 0x8000;
    }
    if (o->analog[2] > 0.0f) {
        o->held |= 0x2000;
    }
    if (o->analog[3] < 0.0f) {
        o->held |= 0x1000;
    }
    if (o->analog[3] > 0.0f) {
        o->held |= 0x4000;
    }
    b = o->held;
    o->pressed = ~o->previous_held & b;
    o->hands_off_stick = (b & 0xF000) == 0;
    o->no_buttons = b == 0;
    o->released = ~b & o->previous_held;
    o->raw_pressed = ~o->previous_held & o->raw_held;
    o->raw_released = ~b & o->previous_raw_held;
    o->menu_pressed = ~o->previous_held & b;
    o->menu_released = ~b & o->previous_held;
    o->menu_held = b;
    o->latest_held = b;
    if (cheat_big_clank_us[7]) {
        o->analog_unblocked[2] = -o->analog_unblocked[2];
        o->analog_unblocked[0] = -o->analog_unblocked[0];
        if ((o->menu_held) & 0x8000) {
            o->menu_held = ((o->menu_held) & ~0x8000) | 0x2000;
        } else if ((o->menu_held) & 0x2000) {
            o->menu_held = ((o->menu_held) & ~0x2000) | 0x8000;
        }
        if ((o->menu_pressed) & 0x8000) {
            o->menu_pressed = ((o->menu_pressed) & ~0x8000) | 0x2000;
        } else if ((o->menu_pressed) & 0x2000) {
            o->menu_pressed = ((o->menu_pressed) & ~0x2000) | 0x8000;
        }
        if ((o->menu_released) & 0x8000) {
            o->menu_released = ((o->menu_released) & ~0x8000) | 0x2000;
        } else if ((o->menu_released) & 0x2000) {
            o->menu_released = ((o->menu_released) & ~0x2000) | 0x8000;
        }
    }
    if (o->input_block == 1) {
        o->held &= ~0x5030;
        o->pressed &= ~0x5030;
        o->released &= ~0x5030;
        o->analog[0] = 0.0f;
        o->analog[1] = 0.0f;
        o->input_block = 0;
    }
    if (o->input_block == 2) {
        o->held &= 0x900;
        o->pressed &= 0x900;
        o->released &= 0x900;
        o->raw_held &= 0x900;
        o->hands_off_stick = 1;
        o->analog[2] = 0.0f;
        o->analog[3] = 0.0f;
        o->input_block = 0;
    }
    v2[0] = o->analog[2];
    v2[1] = o->analog[3];
    m = vec_length_xy(v2);
    a = fast_atan2(v2[0], v2[1]);
    o->length_ring[o->ring_index] = m;
    o->angle_ring[o->ring_index] = a;
    if (m > 0.9f) {
        for (q = 1; q < 4; q++) {
            j = (o->ring_index - q + 30) % 30;
            if (o->length_ring[j] > 0.9f) {
                break;
            }
            if (o->length_ring[j] < 0.25f) {
                o->pressed |= 0x10000;
                break;
            }
        }
        if (!(o->pressed & 0x10000)) {
            for (n = 1; n < 5; n++) {
                if (angle_between(o->angle_ring[(o->ring_index - n + 30) % 30], a) > DEG_TO_RAD(55.0f)) {
                    o->pressed |= 0x10000;
                    break;
                }
            }
        }
    }
    if (game_mode_us != -1) {
        o->press_ring[o->ring_index] = o->pressed;
        o->ring_index = (o->ring_index + 1) % 30;
        if (++o->ring_count > 30) {
            o->ring_count = 30;
        }
    }
    r = o->repeat_frames;
    if (r) {
        b2 = o->held;
        if (b2 != 0 && b2 == o->previous_held) {
            c = --o->repeat_timer;
            if (c == 0 || c == 0xFF) {
                o->repeat_timer = r;
                o->pressed = b2;
            }
        } else {
            o->repeat_timer = o->repeat_delay;
        }
    }
}
/* localdecomp:end func_U_0039DB38 */
