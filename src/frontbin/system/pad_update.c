#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/pad_update.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad0[0x100];
    f32 cur[16];
    f32 prev[16];
    u8 pad180[0xE];
    s16 history_pos;
    s32 history_count;
    u8 pad194[0xC];
    s32 held;
    s32 pressed;
    s32 released;
    s32 prev_held;
    s32 raw_held;
    s32 raw_pressed;
    s32 raw_released;
    s32 prev_raw_held;
    s32 x1C0;
    s32 x1C4;
    s32 x1C8;
    s32 suppress_mode;
    s32 x1D0;
    s32 x1D4;
    s32 x1D8;
    u8 pad1DC[4];
    s32 hist[30];
    f32 ang[30];
    f32 mag[30];
    s32 x348;
    s32 idx;
    s32 count;
    s32 btn[7];
    s32 btn2[7];
    f32 an[7][16];
    u8 pad54C;
    u8 repeat_delay;
    u8 repeat_interval;
    u8 repeat_timer;
    u8 pad550[0x18];
    s32 delay;
} PadInput;
extern s32 game_mode;
extern u8 mirror_mode_enabled[];
extern f32 vec_length_xy(f32 *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
#define SWAP_LR(x) \
    if ((x) & 0x8000) { (x) = ((x) & ~0x8000) | 0x2000; } \
    else if ((x) & 0x2000) { (x) = ((x) & ~0x2000) | 0x8000; }
/* localdecomp:start func_003A2DC8 */
extern u8 cheat_big_clank;

/* Turns a raw pad packet into input state: buttons, dead-zoned sticks and pressure values,
   delayed by a set number of frames, with pressed and released edges, a flag (0x10000) for a
   flick of the left stick and button auto-repeat. A mirror setting swaps left and right. */
void pad_update(PadInput *pad, u8 *raw, s32 length) {
    f32 stick[2];
    s32 i, n, j, v, b;
    f32 magnitude, angle;
    u8 c, r;
    s32 q;
    s32 b2;

    pad->btn[pad->idx] = ((raw[2] << 8) | raw[3]) ^ 0xFFFF;
    pad->btn2[pad->idx] = pad->btn[pad->idx];
    for (i = 0; i < 16; i++) {
        pad->an[pad->idx][i] = 0.0f;
    }
    if (length >= 8) {
        for (i = 0; i < 4; i++) {
            v = raw[i + 4] - 0x7F;
            if (v < 0) {
                v = -v;
            }
            if (v >= 0x30) {
                pad->an[pad->idx][i] = (f32)(v - 0x30) / 76.0f;
                if (pad->an[pad->idx][i] > 1.0f) {
                    pad->an[pad->idx][i] = 1.0f;
                }
                if (raw[i + 4] < 0x7F) {
                    pad->an[pad->idx][i] = -pad->an[pad->idx][i];
                }
            }
        }
    }
    if (length >= 0x14) {
        for (i = 4; i < 16; i++) {
            pad->an[pad->idx][i] = raw[i + 4] * 0.003921569f;
        }
    }
    if ((&cheat_big_clank)[7]) {
        pad->an[pad->idx][2] = -pad->an[pad->idx][2];
        pad->an[pad->idx][0] = -pad->an[pad->idx][0];
        if (pad->btn[pad->idx] & 0x8000) {
            pad->btn[pad->idx] &= ~0x8000;
            pad->btn[pad->idx] |= 0x2000;
        } else if (pad->btn[pad->idx] & 0x2000) {
            pad->btn[pad->idx] &= ~0x2000;
            pad->btn[pad->idx] |= 0x8000;
        }
        pad->btn2[pad->idx] = pad->btn[pad->idx];
    }
    if (game_mode == 7) {
        if (pad->an[pad->idx][2] < 0.0f) {
            pad->btn[pad->idx] |= 0x8000;
        }
        if (pad->an[pad->idx][2] > 0.0f) {
            pad->btn[pad->idx] |= 0x2000;
        }
        if (pad->an[pad->idx][3] < 0.0f) {
            pad->btn[pad->idx] |= 0x1000;
        }
        if (pad->an[pad->idx][3] > 0.0f) {
            pad->btn[pad->idx] |= 0x4000;
        }
    }
    if (pad->count >= pad->delay) {
        j = (pad->idx - pad->delay + 7) % 7;
        pad->held = pad->btn[j];
        pad->raw_held = pad->btn2[j];
        for (i = 0; i < 16; i++) {
            pad->cur[i] = pad->an[(pad->idx - pad->delay + 7) % 7][i];
        }
    } else {
        pad->held = pad->prev_held;
        pad->raw_held = pad->prev_raw_held;
    }
    pad->idx = (pad->idx + 1) % 7;
    if (++pad->count > pad->delay) {
        pad->count = pad->delay;
    }
    for (i = 0; i < 16; i++) {
        pad->prev[i] = pad->cur[i];
    }
    if (pad->cur[2] != 0.0f || pad->cur[3] != 0.0f) {
        pad->x1D8 = 1;
    } else {
        pad->x1D8 = 0;
    }
    if (pad->cur[2] < 0.0f) {
        pad->held |= 0x8000;
    }
    if (pad->cur[2] > 0.0f) {
        pad->held |= 0x2000;
    }
    if (pad->cur[3] < 0.0f) {
        pad->held |= 0x1000;
    }
    if (pad->cur[3] > 0.0f) {
        pad->held |= 0x4000;
    }
    b = pad->held;
    pad->pressed = ~pad->prev_held & b;
    pad->x1D4 = (b & 0xF000) == 0;
    pad->x1D0 = b == 0;
    pad->released = ~b & pad->prev_held;
    pad->raw_pressed = ~pad->prev_held & pad->raw_held;
    pad->raw_released = ~b & pad->prev_raw_held;
    pad->x1C4 = ~pad->prev_held & b;
    pad->x1C8 = ~b & pad->prev_held;
    pad->x1C0 = b;
    pad->x348 = b;
    if ((&cheat_big_clank)[7]) {
        pad->prev[2] = -pad->prev[2];
        pad->prev[0] = -pad->prev[0];
        if ((pad->x1C0) & 0x8000) {
            pad->x1C0 = ((pad->x1C0) & ~0x8000) | 0x2000;
        } else if ((pad->x1C0) & 0x2000) {
            pad->x1C0 = ((pad->x1C0) & ~0x2000) | 0x8000;
        }
        if ((pad->x1C4) & 0x8000) {
            pad->x1C4 = ((pad->x1C4) & ~0x8000) | 0x2000;
        } else if ((pad->x1C4) & 0x2000) {
            pad->x1C4 = ((pad->x1C4) & ~0x2000) | 0x8000;
        }
        if ((pad->x1C8) & 0x8000) {
            pad->x1C8 = ((pad->x1C8) & ~0x8000) | 0x2000;
        } else if ((pad->x1C8) & 0x2000) {
            pad->x1C8 = ((pad->x1C8) & ~0x2000) | 0x8000;
        }
    }
    if (pad->suppress_mode == 1) {
        pad->held &= ~0x5030;
        pad->pressed &= ~0x5030;
        pad->released &= ~0x5030;
        pad->cur[0] = 0.0f;
        pad->cur[1] = 0.0f;
        pad->suppress_mode = 0;
    }
    if (pad->suppress_mode == 2) {
        pad->held &= 0x900;
        pad->pressed &= 0x900;
        pad->released &= 0x900;
        pad->raw_held &= 0x900;
        pad->x1D4 = 1;
        pad->cur[2] = 0.0f;
        pad->cur[3] = 0.0f;
        pad->suppress_mode = 0;
    }
    stick[0] = pad->cur[2];
    stick[1] = pad->cur[3];
    magnitude = vec_length_xy(stick);
    angle = fast_atan2(stick[0], stick[1]);
    pad->mag[pad->history_pos] = magnitude;
    pad->ang[pad->history_pos] = angle;
    if (magnitude > 0.9f) {
        for (q = 1; q < 3; q++) {
            j = (pad->history_pos - q + 30) % 30;
            if (pad->mag[j] > 0.9f) {
                break;
            }
            if (pad->mag[j] < 0.25f) {
                pad->pressed |= 0x10000;
                break;
            }
        }
        if (!(pad->pressed & 0x10000)) {
            for (n = 1; n < 4; n++) {
                if (angle_between(pad->ang[(pad->history_pos - n + 30) % 30], angle) > 0.959931076f) {
                    pad->pressed |= 0x10000;
                    break;
                }
            }
        }
    }
    if (game_mode != -1) {
        pad->hist[pad->history_pos] = pad->pressed;
        pad->history_pos = (pad->history_pos + 1) % 30;
        if (++pad->history_count > 30) {
            pad->history_count = 30;
        }
    }
    r = pad->repeat_interval;
    if (r) {
        b2 = pad->held;
        if (b2 != 0 && b2 == pad->prev_held) {
            c = --pad->repeat_timer;
            if (c == 0 || c == 0xFF) {
                pad->repeat_timer = r;
                pad->pressed = b2;
            }
        } else {
            pad->repeat_timer = pad->repeat_delay;
        }
    }
}
/* localdecomp:end func_003A2DC8 */

LINKER_REMNANT("asm/remnants", func_003A3738);

/* localdecomp:start func_003A3740 */
typedef struct PadDevice {
    u8 pad[0x188]; u8 f188; u8 f189; u8 pad18A[0x198 - 0x18A];
    s32 setup_step; s32 pad_state; s32 f1A0; u8 pad1A4[8]; s32 f1AC; s32 f1B0; u8 pad1B4[8]; s32 f1BC;
    u8 pad1C0[0x1DC - 0x1C0]; s32 f1DC; u8 pad1E0[0x348 - 0x1E0]; s32 f348;
    u8 pad34C[0x54C - 0x34C]; u8 port; u8 pad54D[3]; u8 f550; u8 f551[6]; u8 slot; u8 f558; u8 pad559[3];
    s32 f55C; s32 mode_id; s32 f564; u8 pad568[4];
    void (*input_filter)(struct PadDevice *, u8 *, s32, s32); s32 input_filter_arg; u8 f574; u8 f575;
} PadDevice;
extern PadDevice *pad_player;
extern u8 pad_player_not_ready;
extern u8 pad_raw_packet[8];
extern void pad_update(PadInput *, u8 *, s32);
extern s32 sce_pad_get_state(s32, s32);
extern s32 sce_pad_info_mode(s32, s32, s32, s32);
extern s32 sce_pad_set_main_mode(s32, s32, s32, s32);
extern s32 sce_pad_get_req_state(s32, s32);
extern s32 sce_pad_info_act(s32, s32, s32, s32);
extern s32 sce_pad_set_actuator_align(s32, s32, u8 *);
extern s32 sce_pad_has_full_button_mask(s32, s32);
extern s32 sce_pad_enter_press_mode(s32, s32);
extern s32 mtap_get_connection(s32);
extern s32 sce_pad_read(s32, s32, u8 *);
extern s32 sce_pad_set_actuators(s32, s32, u8 *);
__asm__(".extern D_001D6DF0, 8");
/* Per-frame update of one controller: follows its connection state, sets up analog and pressure
   modes, reads its data, processes the input and sends the vibration values. */
void pad_device_update(PadDevice *pad) {
    s32 port, slot, t, result;
    pad->f1A0 = 0;
    t = pad->f1B0;
    port = pad->port;
    slot = pad->slot;
    pad->f1B0 = 0;
    pad->f1AC = pad->f348;
    pad->f1BC = t;
    result = sce_pad_get_state(port, slot);
    pad->pad_state = result;
    if (result == 0) pad->setup_step = 0;
    if (pad == pad_player) pad_player_not_ready = 0;
    switch (pad->setup_step) {
    case 0:
        if (pad == pad_player) pad_player_not_ready = 1;
        if (pad->pad_state != 6 && pad->pad_state != 2) {
            if (pad->input_filter) pad->input_filter(pad, pad_raw_packet, 0x20, pad->input_filter_arg);
            pad_update((PadInput *)pad, pad_raw_packet, 0x20);
            pad->f558 = 0;
            break;
        }
        result = sce_pad_info_mode(port, slot, 1, 0);
        pad->mode_id = result;
        if (result == 0) break;
        result = sce_pad_info_mode(port, slot, 2, 0);
        pad->f564 = result;
        if (result > 0) pad->mode_id = result;
        pad->f55C = 0;
        switch (pad->mode_id) {
        case 4: pad->setup_step = 0x28; break;
        case 7: pad->setup_step = 0x46; break;
        default: pad->setup_step = 0x63; break;
        }
        break;
    case 40:
        if (sce_pad_info_mode(port, slot, 2, 0) == 0) {
            pad->setup_step = 0x63;
            break;
        }
        pad->setup_step++;
    case 41:
        if (sce_pad_set_main_mode(port, slot, 1, 3) != 1) break;
        pad->setup_step++;
        break;
    case 42:
        if (sce_pad_get_req_state(port, slot) == 1) pad->setup_step--;
        if (sce_pad_get_req_state(port, slot) == 0) pad->setup_step = 0;
        break;
    case 70: {
        s32 i;
        if (sce_pad_info_act(port, slot, -1, 0) == 0) pad->setup_step = 0x63;
        pad->f551[1] = 1;
        pad->f551[0] = 0;
        for (i = 2; i < 6; i++) pad->f551[i] = 0xFF;
        if (sce_pad_set_actuator_align(port, slot, pad->f551) == 0) break;
        pad->setup_step++;
        break;
    }
    case 72:
        if (sce_pad_has_full_button_mask(port, slot) == 0) {
            pad->f55C = 0;
            pad->setup_step = 0x63;
        } else {
            pad->setup_step = 0x4C;
        }
        break;
    case 76:
        if (sce_pad_enter_press_mode(port, slot) != 0) {
            pad->setup_step++;
            break;
        }
        pad->setup_step = 0x48;
        break;
    case 71:
    case 77:
        if (sce_pad_get_req_state(port, slot) == 1) pad->setup_step--;
        if (sce_pad_get_req_state(port, slot) != 0) break;
        pad->setup_step++;
        break;
    case 78:
        pad->setup_step = 0x63;
        break;
    default:
        if (pad->f558 == 0) pad->f550 = mtap_get_connection(pad->port);
        pad->f558 = 1;
        if (pad->pad_state == 6 || pad->pad_state == 2) {
            u8 *buf = &pad->f574;
            s32 v;
            if (sce_pad_read(port, slot, buf) == 0) break;
            if (pad->f574 == 0) {
                s32 n = (pad->f575 & 0xF) * 2 + 2;
                if (n >= 21) n = 20;
                if (pad->input_filter) pad->input_filter(pad, buf, n, pad->input_filter_arg);
                pad_update((PadInput *)pad, buf, n);
                pad->f1DC = pad->f575;
            }
            v = pad->f1DC;
            if (v > 0 && pad->f55C != 0 && v != pad->f55C) {
                pad->f55C = 0;
                pad->setup_step = 0;
            } else if (v > 0) {
                pad->f55C = v;
            }
            sce_pad_set_actuators(port, slot, &pad->f188);
            pad->f188 = 0;
            pad->f189 = 0;
        }
        break;
    }
}
/* localdecomp:end func_003A3740 */
