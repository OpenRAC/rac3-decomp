#include "common.h"
#include "version.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/pad_update.h"
#include "structs/pad.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 game_mode;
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
void pad_update(struct Pad *pad, u8 *raw, s32 length) {
    f32 stick[2];
    s32 i, n, j, v, b;
    f32 magnitude, angle;
    u8 c, r;
    s32 q;
    s32 b2;

    pad->button_history[pad->history_index] = ((raw[2] << 8) | raw[3]) ^ 0xFFFF;
    pad->raw_button_history[pad->history_index] = pad->button_history[pad->history_index];
    for (i = 0; i < 16; i++) {
        pad->analog_history[pad->history_index][i] = 0.0f;
    }
    if (length >= 8) {
        for (i = 0; i < 4; i++) {
            v = raw[i + 4] - 0x7F;
            if (v < 0) {
                v = -v;
            }
            if (v >= 0x30) {
                pad->analog_history[pad->history_index][i] = (f32)(v - 0x30) / 76.0f;
                if (pad->analog_history[pad->history_index][i] > 1.0f) {
                    pad->analog_history[pad->history_index][i] = 1.0f;
                }
                if (raw[i + 4] < 0x7F) {
                    pad->analog_history[pad->history_index][i] = -pad->analog_history[pad->history_index][i];
                }
            }
        }
    }
    if (length >= 0x14) {
        for (i = 4; i < 16; i++) {
            pad->analog_history[pad->history_index][i] = raw[i + 4] * 0.003921569f;
        }
    }
    if ((&cheat_big_clank)[7]) {
        pad->analog_history[pad->history_index][2] = -pad->analog_history[pad->history_index][2];
        pad->analog_history[pad->history_index][0] = -pad->analog_history[pad->history_index][0];
        if (pad->button_history[pad->history_index] & 0x8000) {
            pad->button_history[pad->history_index] &= ~0x8000;
            pad->button_history[pad->history_index] |= 0x2000;
        } else if (pad->button_history[pad->history_index] & 0x2000) {
            pad->button_history[pad->history_index] &= ~0x2000;
            pad->button_history[pad->history_index] |= 0x8000;
        }
        pad->raw_button_history[pad->history_index] = pad->button_history[pad->history_index];
    }
    if (game_mode == 7) {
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
        j = (pad->history_index - pad->input_delay + 7) % 7;
        pad->held = pad->button_history[j];
        pad->raw_held = pad->raw_button_history[j];
        for (i = 0; i < 16; i++) {
            pad->analog[i] = pad->analog_history[(pad->history_index - pad->input_delay + 7) % 7][i];
        }
    } else {
        pad->held = pad->previous_held;
        pad->raw_held = pad->previous_raw_held;
    }
    pad->history_index = (pad->history_index + 1) % 7;
    if (++pad->history_count > pad->input_delay) {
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
    b = pad->held;
    pad->pressed = ~pad->previous_held & b;
    pad->hands_off_stick = (b & 0xF000) == 0;
    pad->no_buttons = b == 0;
    pad->released = ~b & pad->previous_held;
    pad->raw_pressed = ~pad->previous_held & pad->raw_held;
    pad->raw_released = ~b & pad->previous_raw_held;
    pad->menu_pressed = ~pad->previous_held & b;
    pad->menu_released = ~b & pad->previous_held;
    pad->menu_held = b;
    pad->latest_held = b;
    if ((&cheat_big_clank)[7]) {
        pad->analog_unblocked[2] = -pad->analog_unblocked[2];
        pad->analog_unblocked[0] = -pad->analog_unblocked[0];
        if ((pad->menu_held) & 0x8000) {
            pad->menu_held = ((pad->menu_held) & ~0x8000) | 0x2000;
        } else if ((pad->menu_held) & 0x2000) {
            pad->menu_held = ((pad->menu_held) & ~0x2000) | 0x8000;
        }
        if ((pad->menu_pressed) & 0x8000) {
            pad->menu_pressed = ((pad->menu_pressed) & ~0x8000) | 0x2000;
        } else if ((pad->menu_pressed) & 0x2000) {
            pad->menu_pressed = ((pad->menu_pressed) & ~0x2000) | 0x8000;
        }
        if ((pad->menu_released) & 0x8000) {
            pad->menu_released = ((pad->menu_released) & ~0x8000) | 0x2000;
        } else if ((pad->menu_released) & 0x2000) {
            pad->menu_released = ((pad->menu_released) & ~0x2000) | 0x8000;
        }
    }
    if (pad->input_block == 1) {
        pad->held &= ~0x5030;
        pad->pressed &= ~0x5030;
        pad->released &= ~0x5030;
        pad->analog[0] = 0.0f;
        pad->analog[1] = 0.0f;
        pad->input_block = 0;
    }
    if (pad->input_block == 2) {
        pad->held &= 0x900;
        pad->pressed &= 0x900;
        pad->released &= 0x900;
        pad->raw_held &= 0x900;
        pad->hands_off_stick = 1;
        pad->analog[2] = 0.0f;
        pad->analog[3] = 0.0f;
        pad->input_block = 0;
    }
    stick[0] = pad->analog[2];
    stick[1] = pad->analog[3];
    magnitude = vec_length_xy(stick);
    angle = fast_atan2(stick[0], stick[1]);
    pad->length_ring[pad->ring_index] = magnitude;
    pad->angle_ring[pad->ring_index] = angle;
    if (magnitude > 0.9f) {
        for (q = 1; q < 3; q++) {
            j = (pad->ring_index - q + 30) % 30;
            if (pad->length_ring[j] > 0.9f) {
                break;
            }
            if (pad->length_ring[j] < 0.25f) {
                pad->pressed |= 0x10000;
                break;
            }
        }
        if (!(pad->pressed & 0x10000)) {
            for (n = 1; n < 4; n++) {
                if (angle_between(pad->angle_ring[(pad->ring_index - n + 30) % 30], angle) > 0.959931076f) {
                    pad->pressed |= 0x10000;
                    break;
                }
            }
        }
    }
    if (game_mode != -1) {
        pad->press_ring[pad->ring_index] = pad->pressed;
        pad->ring_index = (pad->ring_index + 1) % 30;
        if (++pad->ring_count > 30) {
            pad->ring_count = 30;
        }
    }
    r = pad->repeat_frames;
    if (r) {
        b2 = pad->held;
        if (b2 != 0 && b2 == pad->previous_held) {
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
extern struct Pad *pad_player;
extern u8 pad_player_not_ready;
extern u8 pad_raw_packet[8];
extern void pad_update(struct Pad *, u8 *, s32);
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
void pad_device_update(struct Pad *pad) {
    s32 port, slot, t, result;
    pad->held = 0;
    t = pad->raw_held;
    port = pad->port;
    slot = pad->slot;
    pad->raw_held = 0;
    pad->previous_held = pad->latest_held;
    pad->previous_raw_held = t;
    result = sce_pad_get_state(port, slot);
    pad->pad_state = result;
    if (result == 0) pad->setup_step = 0;
    if (pad == pad_player) pad_player_not_ready = 0;
    switch (pad->setup_step) {
    case 0:
#ifdef VERSION_ASIA
        if (pad == pad_player) {
            pad_player_not_ready = 1;
            pad->multitap = mtap_get_connection(pad->port);
        }
#else
        if (pad == pad_player) pad_player_not_ready = 1;
#endif
        if (pad->pad_state != 6 && pad->pad_state != 2) {
            if (pad->input_filter) pad->input_filter(pad, pad_raw_packet, 0x20, pad->input_filter_arg);
            pad_update((struct Pad *)pad, pad_raw_packet, 0x20);
            pad->set_up = 0;
            break;
        }
        result = sce_pad_info_mode(port, slot, 1, 0);
        pad->mode_id = result;
        if (result == 0) break;
        result = sce_pad_info_mode(port, slot, 2, 0);
        pad->extended_mode_id = result;
        if (result > 0) pad->mode_id = result;
        pad->last_terminal_id = 0;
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
        pad->motor_map[1] = 1;
        pad->motor_map[0] = 0;
        for (i = 2; i < 6; i++) pad->motor_map[i] = 0xFF;
        if (sce_pad_set_actuator_align(port, slot, pad->motor_map) == 0) break;
        pad->setup_step++;
        break;
    }
    case 72:
        if (sce_pad_has_full_button_mask(port, slot) == 0) {
            pad->last_terminal_id = 0;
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
#ifdef VERSION_ASIA
        /* A multitap put into port 1 is not used until the pad is set up again. */
        if (pad->set_up == 0) {
            pad->multitap = mtap_get_connection(pad->port);
            if (pad->multitap != 0 && pad->port == 1) {
                pad->multitap = 0;
                break;
            }
        }
#else
        if (pad->set_up == 0) pad->multitap = mtap_get_connection(pad->port);
#endif
        pad->set_up = 1;
        if (pad->pad_state == 6 || pad->pad_state == 2) {
            u8 *buf = &pad->report_status;
            s32 v;
            if (sce_pad_read(port, slot, buf) == 0) break;
            if (pad->report_status == 0) {
                s32 n = (pad->report_type & 0xF) * 2 + 2;
                if (n >= 21) n = 20;
                if (pad->input_filter) pad->input_filter(pad, buf, n, pad->input_filter_arg);
                pad_update((struct Pad *)pad, buf, n);
                pad->terminal_id = pad->report_type;
            }
            v = pad->terminal_id;
            if (v > 0 && pad->last_terminal_id != 0 && v != pad->last_terminal_id) {
                pad->last_terminal_id = 0;
                pad->setup_step = 0;
            } else if (v > 0) {
                pad->last_terminal_id = v;
            }
            sce_pad_set_actuators(port, slot, &pad->small_motor);
            pad->small_motor = 0;
            pad->large_motor = 0;
        }
        break;
    }
}
/* localdecomp:end func_003A3740 */
