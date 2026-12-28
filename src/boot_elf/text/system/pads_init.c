#include "common.h"
#include "version.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/pads_init.h"
#include "structs/boot_elf_records.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "structs/system_types.h"
#include "structs/audio_types.h"
#include "structs/pad.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void update_all_pads(void);
extern s32 pad_button_for(s32, s32);
extern s32 level_sound_play(s32, s32, s32);
extern void pads_init(void);
extern void sound_init(void);
extern void pads_queue_sound_command_51(void);
extern s32 sound_find_free_slot(s32);
/* --- end of declarations from other files --- */

extern struct Pad D_001CD0C0_003A2FC0[];
extern void *hero_pad;
extern void *second_port_pad;
extern void *second_port_pad_backup;
extern void mtap_init(void);
extern s32 sce_pad_init(s32);
extern s32 mtap_port_open(s32);
extern s32 mtap_get_connection(s32);
extern s32 sce_pad_port_open(s32, s32, void *);
extern void pad_reset_input_003A2FC0(struct Pad *);
/* localdecomp:start func_003A2FC0 */
/* Sets up the pad library and both multitaps, then opens all eight controller ports and resets
   their state. Also points `hero_pad` at the first pad of port 0 and `second_port_pad` and `second_port_pad_backup`
   at the first pad of port 1. */
void pads_init(void) {
    s32 multitap[2];
    s32 i, port, slot;
    struct Pad *pad;
    mtap_init();
    sce_pad_init(0);
    mtap_port_open(0);
    multitap[0] = mtap_get_connection(0);
    mtap_port_open(1);
    multitap[1] = mtap_get_connection(1);
    for (i = 0; i < 8; i++) {
        pad = &D_001CD0C0_003A2FC0[i];
        port = i >= 4;
        slot = i % 4;
        pad_reset_input_003A2FC0(pad);
        sce_pad_port_open(port, slot, pad);
        pad->slot = slot;
        pad->port = port;
        pad->setup_step = 0;
        pad->multitap = multitap[port];
        pad->input_filter = 0;
        pad->input_filter_arg = 0;
    }
    hero_pad = D_001CD0C0_003A2FC0;
    second_port_pad = &D_001CD0C0_003A2FC0[4];
    second_port_pad_backup = &D_001CD0C0_003A2FC0[4];
}
/* localdecomp:end func_003A2FC0 */

/* localdecomp:start func_003A30D8 */

/* Clears a pad's buffered samples, button states and stick values. */
void pad_reset_input(struct Pad *pad) {
    s32 sample, axis, entry, n;

    for (sample = 0; sample < pad->history_count; sample++) {
        entry = (pad->history_index - sample + 7) % 7;
        pad->button_history[entry] = 0;
        pad->raw_button_history[entry] = 0;
        for (axis = 15; axis >= 0; axis--) pad->analog_history[entry][axis] = 0.0f;
    }
    pad->raw_held = 0;
    pad->held = 0;
    pad->pressed = 0;
    pad->released = 0;
    pad->no_buttons = 1;
    pad->hands_off_stick = 1;
    pad->raw_pressed = 0;
    pad->raw_released = 0;
    pad->menu_held = 0;
    pad->menu_pressed = 0;
    pad->menu_released = 0;
    pad->stick_moved = 0;
    for (n = 0; n < 16; n++) {
        pad->analog[n] = 0.0f;
        pad->analog_unblocked[n] = 0.0f;
    }
}
/* localdecomp:end func_003A30D8 */

extern s32 game_mode;
extern f32 vec_length_xy(f32 *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
/* localdecomp:start func_003A31C8 */
/* from rac3-uya-decomp's func_003A3088 */
extern u8 cheat_big_clank[8];
/* Turns a raw controller report into the pad's input state: stick dead zone and pressures,
   optional left/right mirroring, an input delay, pressed and released buttons, a flick of the
   left stick (press bit 0x10000), a 30-frame history and button auto-repeat. */
void pad_update(struct Pad *pad, u8 *report, s32 report_size) {
    f32 stick[2];
    s32 i, n, j, v, held;
    f32 tilt, angle;
    u8 countdown, repeat_frames;
    s32 back;
    s32 held_now;

    pad->button_history[pad->history_index] = ((report[2] << 8) | report[3]) ^ 0xFFFF;
    pad->raw_button_history[pad->history_index] = pad->button_history[pad->history_index];
    for (i = 0; i < 16; i++) {
        pad->analog_history[pad->history_index][i] = 0.0f;
    }
    if (report_size >= 8) {
        for (i = 0; i < 4; i++) {
            v = report[i + 4] - 0x7F;
            if (v < 0) {
                v = -v;
            }
            if (v >= 0x30) {
                pad->analog_history[pad->history_index][i] = (f32)(v - 0x30) / 76.0f;
                if (pad->analog_history[pad->history_index][i] > 1.0f) {
                    pad->analog_history[pad->history_index][i] = 1.0f;
                }
                if (report[i + 4] < 0x7F) {
                    pad->analog_history[pad->history_index][i] = -pad->analog_history[pad->history_index][i];
                }
            }
        }
    }
    if (report_size >= 0x14) {
        for (i = 4; i < 16; i++) {
            pad->analog_history[pad->history_index][i] = report[i + 4] * 0.003921569f;
        }
    }
    if (cheat_big_clank[7]) {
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
    held = pad->held;
    pad->pressed = ~pad->previous_held & held;
    pad->hands_off_stick = (held & 0xF000) == 0;
    pad->no_buttons = held == 0;
    pad->released = ~held & pad->previous_held;
    pad->raw_pressed = ~pad->previous_held & pad->raw_held;
    pad->raw_released = ~held & pad->previous_raw_held;
    pad->menu_pressed = ~pad->previous_held & held;
    pad->menu_released = ~held & pad->previous_held;
    pad->menu_held = held;
    pad->latest_held = held;
    if (cheat_big_clank[7]) {
        pad->analog_unblocked[2] = -pad->analog_unblocked[2];
        pad->analog_unblocked[0] = -pad->analog_unblocked[0];
        if (pad->menu_held & 0x8000) { pad->menu_held = (pad->menu_held & ~0x8000) | 0x2000; }
        else if (pad->menu_held & 0x2000) { pad->menu_held = (pad->menu_held & ~0x2000) | 0x8000; }
        if (pad->menu_pressed & 0x8000) { pad->menu_pressed = (pad->menu_pressed & ~0x8000) | 0x2000; }
        else if (pad->menu_pressed & 0x2000) { pad->menu_pressed = (pad->menu_pressed & ~0x2000) | 0x8000; }
        if (pad->menu_released & 0x8000) { pad->menu_released = (pad->menu_released & ~0x8000) | 0x2000; }
        else if (pad->menu_released & 0x2000) { pad->menu_released = (pad->menu_released & ~0x2000) | 0x8000; }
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
    tilt = vec_length_xy(stick);
    angle = fast_atan2(stick[0], stick[1]);
    pad->length_ring[pad->ring_index] = tilt;
    pad->angle_ring[pad->ring_index] = angle;
    if (tilt > 0.9f) {
        for (back = 1; back < 3; back++) {
            j = (pad->ring_index - back + 30) % 30;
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
    repeat_frames = pad->repeat_frames;
    if (repeat_frames) {
        held_now = pad->held;
        if (held_now != 0 && held_now == pad->previous_held) {
            countdown = --pad->repeat_timer;
            if (countdown == 0 || countdown == 0xFF) {
                pad->repeat_timer = repeat_frames;
                pad->pressed = held_now;
            }
        } else {
            pad->repeat_timer = pad->repeat_delay;
        }
    }
}
/* localdecomp:end func_003A31C8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A3B38);

extern struct Pad *hero_pad_003A3B40;
extern u8 hero_pad_not_ready;
extern u8 pad_neutral_report[8];
extern void pad_update(struct Pad *, u8 *, s32);
extern s32 sce_pad_get_state(s32, s32);
extern s32 sce_pad_info_mode(s32, s32, s32, s32);
extern s32 sce_pad_set_main_mode(s32, s32, s32, s32);
extern s32 sce_pad_get_req_state(s32, s32);
extern s32 sce_pad_info_act(s32, s32, s32, s32);
extern s32 sce_pad_set_actuator_align(s32, s32, u8 *);
extern s32 sce_pad_has_full_button_mask(s32, s32);
extern s32 sce_pad_enter_press_mode(s32, s32);
extern s32 mtap_get_connection_short(s32);
extern s32 sce_pad_read(s32, s32, u8 *);
extern s32 sce_pad_set_actuators(s32, s32, u8 *);
/* localdecomp:start func_003A3B40 */
#ifdef VERSION_ASIA
extern struct Pad *pad_player;
extern u8 pad_player_not_ready;
extern u8 pad_raw_packet[8];
extern void func_003A3088(struct Pad *, u8 *, s32);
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
__asm__(".extern pad_raw_packet, 8");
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
        if (pad == pad_player) {
            pad_player_not_ready = 1;
            pad->multitap = mtap_get_connection(pad->port);
        }
        if (pad->pad_state != 6 && pad->pad_state != 2) {
            if (pad->input_filter) pad->input_filter(pad, pad_raw_packet, 0x20, pad->input_filter_arg);
            func_003A3088((struct Pad *)pad, pad_raw_packet, 0x20);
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
                if (pad->set_up == 0) {
            pad->multitap = mtap_get_connection(pad->port);
            if (pad->multitap != 0 && pad->port == 1) {
                pad->multitap = 0;
                break;
            }
        }
        pad->set_up = 1;
        if (pad->pad_state == 6 || pad->pad_state == 2) {
            u8 *buf = &pad->report_status;
            s32 v;
            if (sce_pad_read(port, slot, buf) == 0) break;
            if (pad->report_status == 0) {
                s32 n = (pad->report_type & 0xF) * 2 + 2;
                if (n >= 21) n = 20;
                if (pad->input_filter) pad->input_filter(pad, buf, n, pad->input_filter_arg);
                func_003A3088((struct Pad *)pad, buf, n);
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
#else
__asm__(".extern D_001D6DF0, 8");
/* Per-frame service of one controller. It steps the pad's set-up state machine (switching
   analog, actuator and pressure modes on as supported) and, once set up, reads the report,
   updates the input state and sends the vibration values. */
void pad_device_update(struct Pad *pad) {
    s32 port, slot, old_held, result;
    pad->held = 0;
    old_held = pad->raw_held;
    port = pad->port;
    slot = pad->slot;
    pad->raw_held = 0;
    pad->previous_held = pad->latest_held;
    pad->previous_raw_held = old_held;
    result = sce_pad_get_state(port, slot);
    pad->pad_state = result;
    if (result == 0) pad->setup_step = 0;
    if (pad == hero_pad_003A3B40) hero_pad_not_ready = 0;
    switch (pad->setup_step) {
    case 0:
        if (pad == hero_pad_003A3B40) hero_pad_not_ready = 1;
        if (pad->pad_state != 6 && pad->pad_state != 2) {
            if (pad->input_filter) pad->input_filter(pad, pad_neutral_report, 0x20, pad->input_filter_arg);
            pad_update(pad, pad_neutral_report, 0x20);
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
        if (pad->set_up == 0) pad->multitap = mtap_get_connection_short(pad->port);
        pad->set_up = 1;
        if (pad->pad_state == 6 || pad->pad_state == 2) {
            u8 *report = &pad->report_status;
            s32 mode_id;
            if (sce_pad_read(port, slot, report) == 0) break;
            if (pad->report_status == 0) {
                s32 report_size = (pad->report_type & 0xF) * 2 + 2;
                if (report_size >= 21) report_size = 20;
                if (pad->input_filter) pad->input_filter(pad, report, report_size, pad->input_filter_arg);
                pad_update(pad, report, report_size);
                pad->terminal_id = pad->report_type;
            }
            mode_id = pad->terminal_id;
            if (mode_id > 0 && pad->last_terminal_id != 0 && mode_id != pad->last_terminal_id) {
                pad->last_terminal_id = 0;
                pad->setup_step = 0;
            } else if (mode_id > 0) {
                pad->last_terminal_id = mode_id;
            }
            sce_pad_set_actuators(port, slot, &pad->small_motor);
            pad->small_motor = 0;
            pad->large_motor = 0;
        }
        break;
    }
}
#endif
/* localdecomp:end func_003A3B40 */

/* localdecomp:start func_003A3F70 */
extern struct Pad D_001CD0C0[];
/* Services all eight controller records. */
void update_all_pads(void) {
    s32 i;
    for (i = 0; i < 8; i++) pad_device_update((struct Pad *)&D_001CD0C0[i]);
}
/* localdecomp:end func_003A3F70 */

/* localdecomp:start func_003A3FB8 */
typedef struct {
    /* 0x00 */ u8 pad[0xA4];
    /* 0xA4 */ u8 arr[1];
} S_143950;
extern S_143950 display_is_50hz;
extern u8 hero_body_kind[];
/* Maps a default button mask to the configured one: when the setting for index i is on and the
   byte at `hero_body_kind` is 0, 0x40 also accepts L1, L1 becomes L2 and R1 becomes R2. */
s32 pad_button_for(s32 button, s32 i) {
    if (display_is_50hz.arr[i] != 0 && hero_body_kind[0] == 0) {
        switch (button) {
        case 0x40: return 0x44;
        case 4: return 1;
        case 8: return 2;
        }
    }
    return button;
}
/* localdecomp:end func_003A3FB8 */

/* localdecomp:start func_003A4030 */
#include "vu0.h"

extern s32 camera_eye_position[];
extern vu0_v4 collision_hit_position[];
extern s32 D_001A30F4[];
extern void rand_direction(s32, f32, f32);
extern s32 coll_line();
extern void vec_scale(f32 *, void *, f32);

/* Picks a random point 0.5 to 6 units from origin (the camera position when origin is 0) and
   writes it to point. If collision lies between the two, the point is pulled back to three
   quarters of the way to the hit. Same code as the front end's `random_point_near`. */
void random_point_near(void *point, void *origin) {
    if (origin == 0) {
        origin = camera_eye_position;
    }
    rand_direction((s32)point, 0.5f, 6.0f);
    vec_add_ab(point, point, origin);
    if (coll_line(origin, point, 0x82, D_001A30F4[0], 0) != 0) {
        vec_sub_ba(point, &collision_hit_position, origin);
        vec_scale(point, point, 0.75f);
        vec_add_ba(point, point, origin);
    }
}
/* localdecomp:end func_003A4030 */


LINKER_REMNANT("asm/boot_elf/remnants", func_003A40E8);

/* localdecomp:start func_003A40F0 */
typedef struct {
    /* 0x00 */ u8 pad[8];
    /* 0x08 */ s32 far_volume;
    /* 0x0C */ s32 near_volume;
    /* 0x10 */ u8 pad2[9];
    /* 0x19 */ u8 unk_19;
} SoundEntry;
/*
 * Returns a sound's volume for a listener at distance: the entry's near volume up to near, its far
 * volume (+8) from far, and in between a blend that is squared if bit 0 of the entry's flags or
 * the second argument is set, else linear.
 */
s32 sound_volume(f32 *entry_data, void *squared, f32 distance, f32 near, f32 far) {
    SoundEntry *entry = (SoundEntry *)entry_data;
    s32 far_volume = entry->far_volume;
    f32 remaining;
    if ((entry->unk_19 & 1) || squared != 0) {
        if (distance <= near) return entry->near_volume;
        if (far <= distance) return far_volume;
        remaining = far - distance;
        return far_volume + (s32)((remaining * remaining * (f32)(entry->near_volume - far_volume)) / ((far - near) * (far - near)));
    }
    if (distance <= near) return entry->near_volume;
    if (!(far <= distance)) return far_volume + (s32)(((far - distance) * (f32)(entry->near_volume - far_volume)) / (far - near));
    return far_volume;
}
/* localdecomp:end func_003A40F0 */

/* localdecomp:start func_003A41C8 */
extern f32 vec_distance(void *, void *);
extern s32 sound_volume(f32 *, void *, f32, f32, f32);
typedef struct {
    /* 0x00 */ s32 pad;
    /* 0x04 */ f32 *entry_data;
} S_39EB38;
/* Works out the volume of a sound at position, heard from listener (the camera when 0), using
   the near and far distances at the start of the slot's entry. The result is left in the return
   register. */
void sound_volume_at(S_39EB38 *sound_slot, void *position, void *listener, void *squared) {
    f32 distance;
    if (listener == 0) listener = camera_eye_position;
    distance = vec_distance(position, listener);
    sound_volume(sound_slot->entry_data, squared, distance, sound_slot->entry_data[0], sound_slot->entry_data[1]);
}
/* localdecomp:end func_003A41C8 */

extern u8 D_222800[];
extern void matrix_transpose_rotation(void *, void *);
extern void vec4_transform(vu0_v4 *, vu0_v4 *, vu0_v4 *);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
/* localdecomp:start func_003A4228 */
/* Returns a sound's pan in degrees from its position relative to the camera (0 ahead). For
   sounds within 2 units the angle moves at most 0.2 radians per call from the slot's last value. */
s32 sound_pan(SoundSlotPan *sound_slot, vu0_q *position) {
    vu0_v4 view[4];
    vu0_v4 v[1];
    vu0_v4 w[1];
    vu0_v4 local[1];
    f32 angle, turn;
    matrix_transpose_rotation(view, D_222800);
    *(vu0_q *)v = *(vu0_q *)(D_222800 - 0x380);
    {
        vu0_q x;
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(v[0]));
        __asm__("vsub.xyz %0, $vf0, %1" : "=j"(x) : "j"(x));
        __asm__("sqc2 %1, %0" : "=m"(v[0]) : "j"(x));
    }
    v[0].w = 1.0f;
    vec4_transform(&view[3], v, view);
    *(vu0_q *)local = *position;
    local[0].w = 1.0f;
    vec4_transform(local, local, view);
    angle = -fast_atan2(local[0].x, local[0].y);
    if (angle < 0.0f) angle += 6.2831855f;
    /* BUG: w is never set; the distance to the listener is probably meant. */
    if (vec_length_xy((f32 *)w) < 2.0f) {
        if (sound_slot->angle >= 0.0f) {
            turn = angle_sub(angle, sound_slot->angle);
            if (turn > 0.2f) angle = angle_add(sound_slot->angle, 0.2f);
            else if (turn < -0.2f) angle = angle_sub(sound_slot->angle, 0.2f);
        }
        sound_slot->angle = angle;
    } else {
        sound_slot->angle = -1.0f;
    }
    return angle * 180.0f * 0.31830987f;
}
/* localdecomp:end func_003A4228 */

/* localdecomp:start func_003A43E0 */
typedef struct {
    /* 0x00 */ u8 p[0xC];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 effects_setting;
} T_3A42A0;
extern T_3A42A0 display_is_50hz_b;
extern s32 D_1A30D0[];
extern void copy_qwords(void *, void *, s32);
/* Recomputes the sound group volumes from the two volume options at `display_is_50hz`+0xC and +0x10,
   keeping the previous values, and sets a dirty bit for each group that changed. */
void sound_group_volumes_rebuild(void) {
    s32 *previous = D_1A30D0;
    struct SoundGroupVolumesRecord *volumes = previous - 8;
    s32 *old_value, *new_value, *state;
    s32 i, effects_setting, scaled, changed;
    copy_qwords(previous, volumes, 0x20);
    effects_setting = display_is_50hz_b.effects_setting;
    volumes->unk_04 = display_is_50hz_b.unk_0C;
    volumes->effects_setting = effects_setting;
    volumes->unk_14 = effects_setting * 25 / 32;
    previous[-8] = effects_setting * 7 / 10;
    scaled = effects_setting * 6 / 10;
    volumes->scaled_C = scaled;
    volumes->scaled_10 = scaled;
    old_value = previous;
    new_value = volumes;
    state = new_value;
    for (i = 0; i < 6; i++) {
        changed = (*old_value != *new_value);
        state[0x6C8] |= changed << i;
        old_value++;
        new_value++;
    }
}
/* localdecomp:end func_003A43E0 */

/* localdecomp:start func_003A44D0 */
typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 unk_08;
} S_143950_3A4390;
extern S_143950_3A4390 display_is_50hz_003A44D0;
extern u8 D_1A3100[];
extern u8 sound_slots_base_short[];
extern void snd_start_sound_system(s32);
extern void snd_queue_command_0b(s32);
extern s32 snd_queue_command_64(s32);
extern s32 snd_queue_command_4e(s32, s32, s32);
extern void snd_queue_command_09(s32, s32); /* returns s32; retail calls it as void (`front_sound_update`) */
extern void snd_queue_command_60(s32, SoundReverbParams *);
extern void sound_group_volumes_rebuild(void);
extern void sound_records_reset_front(void);
/* Initialises the sound system: clears the listener history and all 52 sound slots, starts the
   sound library, sets voice allocation and group volumes, and resets the table at D_0022D430. */
void sound_init(void) {
    s32 i;
    struct Sound2 *sound; struct Sound2 *slot;
    struct SoundVolumes *volumes;
    SoundReverbParams reverb;
    for (i = 0; i < 4; i++) {
        qzero(D_1A3100 + i * 0x10);
    }
    sound = (struct Sound2 *)sound_slots_base_short;
    sound->unk_48 = 0;
    sound->unk_4C = 0;
    slot = sound;
    for (i = 0x33; i >= 0; i--) {
        slot->unk_C0 = 0;
        slot->unk_D0 = 0;
        slot = (struct Sound2 *)(slot->unk_80);
    }
    snd_start_sound_system(2);
    snd_queue_command_0b(display_is_50hz_003A44D0.unk_08 == 0);
    snd_queue_command_64(1);
    snd_queue_command_4e(1, 0x18, 0x2F);
    snd_queue_command_4e(2, 0x18, 0x2F);
    snd_queue_command_4e(4, 0x18, 0x2F);
    snd_queue_command_4e(5, 0x18, 0x2F);
    snd_queue_command_4e(6, 0x18, 0x2F);
    sound_group_volumes_rebuild();
    volumes = (struct SoundVolumes *)sound_slots_base_short;
    snd_queue_command_09(0, volumes->unk_00);
    snd_queue_command_09(1, volumes->unk_04);
    snd_queue_command_09(2, volumes->unk_08);
    snd_queue_command_09(3, volumes->unk_0C);
    snd_queue_command_09(4, volumes->unk_10);
    snd_queue_command_09(5, volumes->unk_14);
    snd_queue_command_09(6, volumes->unk_08);
    reverb.a = 6;
    reverb.b = 0x3B;
    reverb.c = 0x6666;
    reverb.d = 0x8000;
    reverb.e = 0x8000;
    snd_queue_command_60(0, &reverb);
    sound_records_reset_front();
}
/* localdecomp:end func_003A44D0 */

/* localdecomp:start func_003A4660 */
extern s32 D_001685EC[];
extern void snd_queue_command_51(s32, s32);
/* Calls `snd_queue_command_51` with 2 and the value at D_001685EC. */
void pads_queue_sound_command_51(void) {
    snd_queue_command_51(2, D_001685EC[0]);
}
/* localdecomp:end func_003A4660 */

/* localdecomp:start func_003A4688 */
/* The sound manager's per-frame voice update; the same routine as level 39's `sound_update_mp`
 * (src/levels/shared/audio/sound_update_mp.c) without its occlusion pass; boot_elf's copy of the frontbin's
 * `front_sound_update` (same C, callees renamed). `snd_queue_command_09` is declared void here (it returns s32):
 * retail compiled its calls as void calls (v0 free for the vol[0] >>= 1 load),
 * as src/levels/shared/audio/sound_update.c declares it. */
#include "vu0.h"


extern s32 camera_underwater_flag[];
extern f32 hero_water_height[];
extern u8 front_end_active;
extern s32 D_001D5B70;
extern s16 ship_sequence_mode __attribute__((section(".data")));
extern vu0_v4 hero_carried;
extern vu0_v4 camera_eye_position_003A4688;
extern void snd_Pump(void);
extern void random_point_near(void *, void *);
extern void snd_queue_command_50(s32, s32, s32, s32, s32);
extern void snd_queue_command_10(s32, s32, s32, s32);
extern void snd_queue_command_09(s32, s32);
extern void snd_queue_command_15(s32);
extern void snd_queue_command_19(s32, void *, void *);
extern void snd_queue_command_21(s32, s32, s32, s32, s32, s32, void *, void *);
extern void snd_queue_command_11(s32, s32, s32, s32, s32, s32, void *, void *);
extern s32 sound_doppler_pitch_mod(s32);
extern void func_0013CA28(void);
extern void func_0013CA20(void);
extern void stream_update(void);
extern void voice_update_callback();
extern void sound_slot_start_callback();
extern s32 timer_tick(void *);
extern void fill_words(void *, s32, s32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern s32 sound_volume_at_003A4688(void *, void *, void *, void *);
static __inline__ void copy_3A(vu0_v4 *d, vu0_v4 *s) {
    *d = *s;
}

/* Per-frame sound update of the front end: volumes, and the place and pitch of each playing
   sound. */
s32 front_sound_update(void) {
    vu0_v4 listener_point;
    vu0_v4 listener_velocity;
    vu0_v4 delta;
    s32 actions[52];
    s32 volumes[52];
    f32 radial_speeds[52];
    vu0_v4 to_listener;
    s32 i;
    s32 underwater;
    f32 water_height;
    Slot_3A *slots = ((UpdateAllPadsView *)sound_slots_base_short)->slots;

    underwater = camera_underwater_flag[0];
    water_height = 0.0f;
    if (underwater != 0) {
        water_height = hero_water_height[0];
    }
    snd_Pump();
    sound_group_volumes_rebuild();
    {
        u8 fl = ((UpdateAllPadsView *)sound_slots_base_short)->unk_43;
        if (fl & 8) {
            snd_queue_command_50(2, 0, 0, 0, 0);
        } else if (fl & 0x13) {
            snd_queue_command_50(2, ((UpdateAllPadsView *)sound_slots_base_short)->unk_40, ((UpdateAllPadsView *)sound_slots_base_short)->unk_B4,
                          ((UpdateAllPadsView *)sound_slots_base_short)->unk_41, ((UpdateAllPadsView *)sound_slots_base_short)->unk_42);
        } else if (fl & 4) {
            snd_queue_command_10(2, ((UpdateAllPadsView *)sound_slots_base_short)->unk_B4, 0xC, 3);
        }
    }
    ((UpdateAllPadsView *)sound_slots_base_short)->unk_43 = 0;
    if ((game_mode == 0 || game_mode == 2) && front_end_active == 0) {
        random_point_near(&listener_point, 0);
    }
    {
        s32 j, k, n, h;
        f32 last_step;
        n = 0;
        qzero(&listener_velocity);
        h = ((UpdateAllPadsView *)sound_slots_base_short)->ring_i + 1;
        h %= 4;
        ((UpdateAllPadsView *)sound_slots_base_short)->ring_i = h;
        copy_3A(&((UpdateAllPadsView *)sound_slots_base_short)->ring[h], &camera_eye_position_003A4688);
        last_step = vec_length(&hero_carried);
        j = ((UpdateAllPadsView *)sound_slots_base_short)->ring_i;
        k = (j + 3) % 4;
        if (k != j) {
            do {
                vec_sub_ab(&delta, &((UpdateAllPadsView *)sound_slots_base_short)->ring[j], &((UpdateAllPadsView *)sound_slots_base_short)->ring[k]);
                if (!(vec_length(&delta) < last_step + 1.2f)) {
                    break;
                }
                j = k;
                vec_add_ab(&listener_velocity, &listener_velocity, &delta);
                k = (j + 3) % 4;
                n++;
            } while (k != ((UpdateAllPadsView *)sound_slots_base_short)->ring_i);
        }
        if (n >= 2) {
            vec_scale((f32 *)&listener_velocity, &listener_velocity, 1.0f / n);
        }
    }
    if (D_001D5B70 != 0 || ((UpdateAllPadsView *)sound_slots_base_short)->state > 0) {
        f32 div = 1.0f;
        f32 v = ((UpdateAllPadsView *)sound_slots_base_short)->vol[0];
        s32 r;
        if (D_001D5B70 == 0) {
            if (((UpdateAllPadsView *)sound_slots_base_short)->state == 2) {
                ((UpdateAllPadsView *)sound_slots_base_short)->state = 3;
                ((UpdateAllPadsView *)sound_slots_base_short)->timer = 25;
            }
        } else if (((UpdateAllPadsView *)sound_slots_base_short)->state == 0) {
            if (D_001D5B70 == 2) {
                ((UpdateAllPadsView *)sound_slots_base_short)->state = 2;
            } else {
                ((UpdateAllPadsView *)sound_slots_base_short)->state = 1;
                ((UpdateAllPadsView *)sound_slots_base_short)->timer = 25;
            }
        }
        ((UpdateAllPadsView *)sound_slots_base_short)->timer--;
        switch (((UpdateAllPadsView *)sound_slots_base_short)->state) {
        case 3:
            div = ((UpdateAllPadsView *)sound_slots_base_short)->timer / 25.0f * 3.0f + 1.0f;
            if (((UpdateAllPadsView *)sound_slots_base_short)->timer <= 0) {
                ((UpdateAllPadsView *)sound_slots_base_short)->state = 0;
            }
            break;
        case 1:
            div = (1.0f - ((UpdateAllPadsView *)sound_slots_base_short)->timer / 25.0f) * 3.0f + 1.0f;
            if (((UpdateAllPadsView *)sound_slots_base_short)->timer <= 0) {
                ((UpdateAllPadsView *)sound_slots_base_short)->state = 2;
            }
            break;
        case 2:
            div = 4.0f;
            break;
        }
        v /= div;
        r = v;
        snd_queue_command_09(0, r);
        snd_queue_command_09(3, r);
    } else if (game_mode == 2 || (game_mode == 6 && (ship_sequence_mode == 3 || ship_sequence_mode == 0))) {
        ((UpdateAllPadsView *)sound_slots_base_short)->vol[1] = 0;
        snd_queue_command_09(1, 0);
        ((UpdateAllPadsView *)sound_slots_base_short)->vol[0] >>= 1;
        snd_queue_command_09(0, ((UpdateAllPadsView *)sound_slots_base_short)->vol[0]);
        ((UpdateAllPadsView *)sound_slots_base_short)->vol[3] >>= 1;
        snd_queue_command_09(3, ((UpdateAllPadsView *)sound_slots_base_short)->vol[3]);
    } else {
        if (((UpdateAllPadsView *)sound_slots_base_short)->unk_1B20 & 2) {
            s32 v = ((UpdateAllPadsView *)sound_slots_base_short)->vol[1];
            if (underwater != 0) {
                v = v * 3 / 5;
            }
            ((UpdateAllPadsView *)sound_slots_base_short)->vol[1] = v;
            snd_queue_command_09(1, v);
        }
        if (((UpdateAllPadsView *)sound_slots_base_short)->unk_1B20 & 1) {
            snd_queue_command_09(0, ((UpdateAllPadsView *)sound_slots_base_short)->vol[0]);
        }
        if (((UpdateAllPadsView *)sound_slots_base_short)->unk_1B20 & 8) {
            snd_queue_command_09(3, ((UpdateAllPadsView *)sound_slots_base_short)->vol[3]);
        }
    }
    if (((UpdateAllPadsView *)sound_slots_base_short)->unk_1B20 & 0x10) {
        snd_queue_command_09(4, ((UpdateAllPadsView *)sound_slots_base_short)->vol[4]);
    }
    if (((UpdateAllPadsView *)sound_slots_base_short)->unk_1B20 & 4) {
        snd_queue_command_09(2, ((UpdateAllPadsView *)sound_slots_base_short)->vol[2]);
        snd_queue_command_09(6, ((UpdateAllPadsView *)sound_slots_base_short)->vol[2]);
    }
    if (((UpdateAllPadsView *)sound_slots_base_short)->unk_1B20 & 0x20) {
        snd_queue_command_09(5, ((UpdateAllPadsView *)sound_slots_base_short)->vol[5]);
    }

    fill_words(actions, 0, 0xD0);
    fill_words(volumes, 0, 0xD0);
    fill_words(radial_speeds, 0, 0xD0);

    for (i = 0; i < 52; i++) {
        Moby_3A *m;
        s32 dead;
        if (slots[i].state != 7 && (slots[i].handle == 0 || slots[i].handle == 0xFFFFFFFF)) {
            continue;
        }
        m = slots[i].moby;
        dead = 0;
        if (m != 0 && (m->unk_20 == 0xFE || slots[i].moby->unk_20 == 0xFD)) {
            dead = 1;
        }
        if (dead) {
            slots[i].moby = 0;
        }
        if (timer_tick(slots[i].unk_54) == 0) {
            continue;
        }
        if (slots[i].state == 4 || (slots[i].state != 6 && dead && slots[i].info->unk_18 != 0)) {
            actions[i] = 0x20;
            continue;
        }
        if (game_mode == 0 || game_mode == 2 || game_mode == 6 || slots[i].state == 7) {
            s32 r;
            if (slots[i].flags & 0x100) {
                copy_3A(&slots[i].pos, &camera_eye_position_003A4688);
            }
            if (slots[i].moby != 0 && !(slots[i].flags & 8)) {
                if (slots[i].flags & 0x40) {
                    vec_rotate_by_matrix(&to_listener, &slots[i].offs, m->mtx);
                    vec_add_ba(&to_listener, &to_listener, &m->pos);
                    vec_sub_ba(&delta, &to_listener, &slots[i].pos);
                    copy_3A(&slots[i].pos, &to_listener);
                } else {
                    slots[i].pos.z -= 1.0f;
                    vec_sub_ab(&delta, &slots[i].moby->pos, &slots[i].pos);
                    copy_3A(&slots[i].pos, &slots[i].moby->pos);
                    slots[i].pos.z += 1.0f;
                }
            } else {
                qzero(&delta);
            }
            vec_sub_ab(&delta, &delta, &listener_velocity);
            vec_sub_ab(&to_listener, &camera_eye_position_003A4688, &slots[i].pos);
            vec_set_length(&to_listener, &to_listener, 1.0f);
            radial_speeds[i] = vec3_dot(&to_listener, &delta);
            if (!(slots[i].flags & 0x10)) {
                r = sound_volume_at_003A4688(&slots[i], &slots[i].pos, 0, 0);
                volumes[i] = r * slots[i].vol / 1024;
                if (!(slots[i].info->unk_19 & 2)) {
                    actions[i] |= 8;
                }
            } else {
                volumes[i] = slots[i].vol;
                r = 0x400;
                if (slots[i].flags & 0x200) {
                    actions[i] |= 8;
                }
            }
            if (underwater != 0 && !(slots[i].info->unk_19 & 4) && water_height < slots[i].pos.z) {
                volumes[i] /= 2;
            }
            actions[i] |= 1;
            if (r < 0x20 && volumes[i] < 0x20 && (slots[i].flags & 4)) {
                actions[i] = 0x20;
                continue;
            }
            if (((u8)slots[i].flags ^ 1) & 1) {
                actions[i] |= 2;
                if (!(slots[i].flags & 0x20) && !(slots[i].info->unk_19 & 0x10)) {
                    actions[i] |= 4;
                }
            }
        } else {
            actions[i] = 0x10;
        }
    }

    for (i = 0; i < 52; i++) {
        s32 h;
        if (actions[i] == 0) {
            continue;
        }
        h = slots[i].handle;
        slots[i].handle = 0xFFFFFFFF;
        if (actions[i] & 0x20) {
            if (slots[i].state == 7) {
                slots[i].moby = 0;
                slots[i].unk_40 = 0;
                slots[i].state = 0;
                continue;
            }
            snd_queue_command_15(h);
            slots[i].state = 6;
            snd_queue_command_19(h, voice_update_callback, &((UpdateAllPadsView *)sound_slots_base_short)->slots[i]);
            ((UpdateAllPadsView *)sound_slots_base_short)->slots[i].unk_4C = ((UpdateAllPadsView *)sound_slots_base_short)->slots[i].unk_13;
        } else if (actions[i] & 0x10) {
            snd_queue_command_19(h, voice_update_callback, &((UpdateAllPadsView *)sound_slots_base_short)->slots[i]);
            ((UpdateAllPadsView *)sound_slots_base_short)->slots[i].unk_4C = ((UpdateAllPadsView *)sound_slots_base_short)->slots[i].unk_13;
        } else {
            s32 a7 = 0;
            s32 a8 = 0;
            s32 a9 = slots[i].unk_14;
            s32 mode = 1;
            if ((actions[i] & 2) && !(slots[i].flags & 0x100)) {
                a7 = sound_pan((SoundSlotPan *)&slots[i], (vu0_q *)&slots[i].pos);
                mode = 7;
            }
            if (actions[i] & 4) {
                mode |= 8;
                {
                    f32 dd = radial_speeds[i];
                    if (slots[i].flags & 2) {
                        dd *= 500.0f;
                    } else {
                        dd *= 300.0f;
                    }
                    a8 = sound_doppler_pitch_mod(dd);
                }
            }
            if (a9 != 0) {
                mode |= 0x10;
            }
            if (slots[i].unk_18 != 0) {
                a8 += slots[i].unk_18;
                mode |= 8;
            }
            if (underwater != 0 && !(slots[i].info->unk_19 & 8)) {
                mode |= 8;
                a8 -= 0x5F4;
            }
            if (slots[i].state != 7) {
                snd_queue_command_21(h, mode, volumes[i] > 0x400 ? 0x400 : volumes[i], a7, a8, a9, voice_update_callback, &((UpdateAllPadsView *)sound_slots_base_short)->slots[i]);
                ((UpdateAllPadsView *)sound_slots_base_short)->slots[i].unk_4C = ((UpdateAllPadsView *)sound_slots_base_short)->slots[i].unk_13;
            } else {
                Info_3A *inf = slots[i].info;
                s32 c;
                if (inf == 0 || (c = ((UpdateAllPadsView *)sound_slots_base_short)->tbl90[inf->bank_index]) == -1 || c == 0) {
                    slots[i].moby = 0;
                    slots[i].unk_40 = 0;
                    slots[i].state = 0;
                } else {
                    slots[i].state = 1;
                    snd_queue_command_11(((UpdateAllPadsView *)sound_slots_base_short)->tbl90[inf->bank_index], inf->sound_id,
                                  volumes[i] > 0x400 ? 0x400 : volumes[i], a7, a8, a9, sound_slot_start_callback, &((UpdateAllPadsView *)sound_slots_base_short)->slots[i]);
                }
            }
        }
    }

    stream_update();
    func_0013CA28();
    snd_Pump();
    func_0013CA20();
    ((UpdateAllPadsView *)sound_slots_base_short)->unk_44 = 0;
    ((UpdateAllPadsView *)sound_slots_base_short)->unk_1B20 = 0;
    return 0;
}
/* localdecomp:end func_003A4688 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A5318);

/* localdecomp:start func_003A5328 */
/* Stops the sound in slot i: a playing sound is marked for stopping (state 4) and one still
   waiting to start is freed at once. */
void sound_stop(u32 slot) {
    if (slot < 52) {
        struct SoundSlot *slot_base = sound_slots_base_short + slot * 128;
        u8 state = slot_base->state;
        if (state == 7) {
            slot_base->owner = 0;
            slot_base->unk_100 = 0;
            slot_base->state = 0;
            return;
        }
        if (state != 0 && state != 6) slot_base->state = 4;
    }
}
/* localdecomp:end func_003A5328 */

/* localdecomp:start func_003A5380 */
typedef struct {
    /* 0x00 */ u8 pad[0x50];
    /* 0x50 */ u8 unk_50;
    /* 0x51 */ u8 pad2[0x2F];
} S2_39FB60;
extern struct Hero hero;
extern S2_39FB60 sound_slots_base[];
/* Returns the index of a free sound slot, or -1. Only the hero (either of the two mobys at
   `hero`) may use all 52; other sources are limited to the first 42. */
s32 sound_find_free_slot(s32 source) {
    s32 slot_count = 0x34;
    s32 i;
    if (source == 0 || ((s32)hero.body_moby != source && *(s32 *)&((struct Hero *)&hero)->item_slots[0].moby != source)) slot_count = 0x2A;
    for (i = 0; i < slot_count; i++) {
        if (sound_slots_base[i + 1].unk_50 == 0) break;
    }
    if (i == slot_count) return -1;
    return i;
}
/* localdecomp:end func_003A5380 */

typedef struct 
{
  u8 unk_00[0xC4];
  u8 *c4;
  u8 unk_C8[0x18];
  vu0_q unk_E0;
  vu0_q unk_F0;
} E_39FBD8;
extern s32 split_screen_mode;
extern u8 sound_serial;
extern u8 camera_views[];
extern s32 rand_below(s32);
/* localdecomp:start func_003A53F8 */
#include "vu0.h"
__asm__(".extern D_001D6E14, 1");
__asm__(".extern D_001D52E4, 16");
extern s32 sound_listener_volume_reserve;
extern s32 sound_volume_at_003A53F8(void *, void *, void *, void *);
/* Claims a sound slot and sets it up to start the sound table entry, at the source moby or at
   pos, with a random pitch from the entry's range. Returns the slot, or -1 if none is free, the
   entry's loop byte disagrees with flag 4 or the volume would be under 0x20. */
s32 sound_start(struct SoundStartRecord2 *entry, u32 flags, struct Moby *source, u8 *pos, s32 volume_scale) {
    s32 slot;
    s32 slot_offset;
    s32 loudness = 0;
    s32 one_shot = entry->unk_18 == 0;
    s32 pitch_high, pitch_low, pitch;
    if ((!(flags & 4) ? one_shot ^ 1 : one_shot) != 0) return -1;
    slot = sound_find_free_slot((s32)source);
    if (slot >= 0) {
        {
            struct SoundSlot *e;
            slot_offset = slot * 128;
            e = (struct SoundSlot *)(slot_offset + sound_slots_base_short);
            e->unk_114 = 0;
            e->definition = entry;
            e->unk_C8 = entry->unk_1A;
            e->unk_CA = -1;
            e->unk_110 = -1.0f;
            e->volume = volume_scale;
            e->owner = 0;
            e->unk_100 = 0;
            qzero(slot_offset + (sound_slots_base_short + 0xF0));
            if (pos != 0 || source != 0) {
                if (source != 0) {
                    ((vu0_q (*)[8])sound_slots_base_short)[slot][14] = *(vu0_q *)&source->position;
                    e->position.z += 1.0f;
                } else {
                    ((vu0_q (*)[8])sound_slots_base_short)[slot][14] = *(vu0_q *)pos;
                }
            } else {
                flags |= 0x11;
                qzero(slot * 128 + (sound_slots_base_short + 0xE0));
            }
        }
        if (!(flags & 0x10)) {
            if (split_screen_mode != 0) {
                s32 i;
                for (i = 0; i < split_screen_mode + 1; i++) {
                    f32 *o;
                    f32 f = vec_distance(slot * 128 + (sound_slots_base_short + 0xE0), camera_views + i * 0x460);
                    o = (f32 *)((E_39FBD8 *)(sound_slots_base_short + slot * 128))->c4;
                    loudness += sound_volume(o, (void *)1, f, o[0], o[1]);
                }
                {
                    s32 lim = 0x400 - sound_listener_volume_reserve;
                    if (loudness >= lim) loudness = lim;
                }
            } else {
                loudness = sound_volume_at_003A53F8(slot * 128 + (sound_slots_base_short + 0xC0), slot * 128 + (sound_slots_base_short + 0xE0), 0, 0);
            }
        } else {
            loudness = volume_scale;
        }
        if (loudness < 0x20) return -1;
        {
            struct SoundSlot *e = (struct SoundSlot *)(slot * 128 + sound_slots_base_short);
            e->flags = flags;
            e->state = 7;
            e->unk_CE = 0;
        }
        pitch_high = entry->pitch_high;
        pitch_low = entry->pitch_low;
        if (pitch_high != pitch_low) pitch = rand_below(pitch_high - pitch_low) + entry->pitch_low;
        else pitch = pitch_high;
        {
            struct SoundSlot *e = (struct SoundSlot *)(slot * 128 + sound_slots_base_short);
            u8 t = sound_serial;
            e->pitch = pitch;
            e->unk_C0 = 0xFFFFFFFF;
            sound_serial = t + 1;
            e->pitch_offset = 0;
            e->serial = t;
        }
    } else {
        slot = -1;
    }
    return slot;
}
/* localdecomp:end func_003A53F8 */

/* localdecomp:start func_003A56A0 */
typedef struct {
    /* 0x00 */ u8 pad[0xD];
    /* 0x0D */ u8 sound_count;
    /* 0x0E */ u8 pad2[0x1A];
    /* 0x28 */ s32 sounds;
} MobyClassSounds;
extern s32 sound_start();
/* Plays sound number index of a moby's class at the moby. Returns the sound slot, or -1 if the
   class has no such sound or it could not start. */
s32 moby_play_sound(s32 index, s32 flags, struct Moby *moby) {
    MobyClassSounds *moby_class;
    s32 slot;
    struct MobyPlaySoundSlotData *slot_data;
    if (moby == 0) return -1;
    moby_class = moby->pclass;
    if (moby_class == 0) return -1;
    if (moby_class->sounds == 0) return -1;
    if (index >= moby_class->sound_count) return -1;
    slot = sound_start(moby_class->sounds + index * 32, flags, moby, 0, 0x400);
    if (slot >= 0) {
        slot_data = sound_slots_base_short + slot * 128;
        slot_data->moby = (s32)moby;
        slot_data->sound_index = index;
        slot_data->unk_108 = -1;
    }
    return slot;
}
/* localdecomp:end func_003A56A0 */

/* localdecomp:start func_003A5748 */
/*
 * Retail reads `sound_def_table` and `sound_def_count` with lui/%lo, not through $gp (lui
 * $v1,%hi(D_1D9D2C); lw $v1,%lo(D_1D9D2C)($v1)). The .extern size hints say the two globals are
 * bigger than 8 bytes, so they are not small data and the assembler reaches them absolutely
 * (docs/us/compiler_matrix_findings.md, "Declaration rule for -G8"; the same idiom the other
 * matched files use).
 */

__asm__(".extern D_001D9D2C, 16");
__asm__(".extern D_001D5B9C, 16");
extern s32 sound_def_table;
extern s32 sound_def_count;
/* Plays entry index of the level's sound table (`sound_def_table`) from moby c. Returns the sound slot,
   or -1. */
s32 level_sound_play(s32 index, s32 flags, s32 moby) {
    s32 slot;
    struct LevelSoundPlaySlotData *slot_data;
    if (sound_def_table == 0) return -1;
    if (index >= sound_def_count) return -1;
    slot = sound_start(sound_def_table + index * 32, flags, moby, 0, 0x400);
    if (slot >= 0) {
        slot_data = sound_slots_base_short + slot * 128;
        slot_data->moby = moby;
        slot_data->sound_index = index;
    }
    return slot;
}
/* localdecomp:end func_003A5748 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A57D8);
