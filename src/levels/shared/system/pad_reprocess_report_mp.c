#include "common.h"
#include "version.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/shared_system_records.h"
#include "structs/pad.h"

/* localdecomp:start func_L39_005C3E30 */
extern void pad_process_report_mp(struct Pad *, u8 *, s32);
/* Clears a pad's buttons, keeping the previous ones, and processes the last report again if the
   pad is connected and the report is valid. */
void pad_reprocess_report_mp(struct Pad *pad) {
    s32 report_length;
    pad->held = 0;
    pad->previous_held = pad->latest_held;
    pad->previous_raw_held = pad->raw_held;
    pad->raw_held = 0;
    if (pad->setup_step != 0 && pad->report_status == 0) {
        report_length = (pad->report_type & 0xF) * 2 + 2;
        if (report_length > 20) {
            report_length = 20;
        }
        pad_process_report_mp(pad, &pad->report_status, report_length);
    }
}
/* localdecomp:end func_L39_005C3E30 */

/* localdecomp:start func_L39_005C3EA0 */
extern u8 D_001D7D78_sda[8];
extern s32 pad_get_state(s32, s32);
extern s32 pad_info_mode(s32, s32, s32, s32);
extern s32 pad_set_main_mode(s32, s32, s32, s32);
extern s32 pad_get_request_state(s32, s32);
extern s32 pad_info_actuator(s32, s32, s32, s32);
extern s32 pad_set_act_align(s32, s32, u8 *);
extern s32 pad_info_press_mode(s32, s32);
extern s32 pad_enter_press_mode(s32, s32);
extern s32 multitap_port_status(s32);
extern s32 pad_read(s32, s32, u8 *);
extern void pad_set_act_direct(s32, s32, u8 *);

typedef struct MpPadActuatorView {
    u8 pad0[0x551];
    u8 align[6];
} MpPadActuatorView;

/*
 * The per-frame update of one controller: a state machine that detects the pad, selects analog
 * mode, sets up the vibration motors and pressure buttons, then reads reports and processes them.
 */
void pad_update_mp(void *pad_ptr) {
    struct Pad *pad_bytes = pad_ptr;
    MpPadActuatorView *pad = pad_ptr;
    u8 port;
    u8 slot;
    s32 result;
    s32 report_length;
    s32 i;

    pad_bytes->held = 0;
    pad_bytes->previous_held = pad_bytes->latest_held;
    pad_bytes->previous_raw_held = pad_bytes->raw_held;
    pad_bytes->raw_held = 0;
    port = pad_bytes->port;
    slot = pad_bytes->slot;
    result = pad_get_state(port, slot);
    pad_bytes->pad_state = result;
    if (result == 0) {
        pad_bytes->setup_step = 0;
    }
    switch (pad_bytes->setup_step) {
    case 0:
        if (pad_bytes->pad_state != 6 && pad_bytes->pad_state != 2) {
            void (*callback)(u8 *, u8 *, s32, s32) = (*(void (**)(u8 *, u8 *, s32, s32))&pad_bytes->input_filter);
            if (callback != 0) {
                callback(pad_bytes, D_001D7D78_sda, 0x20, pad_bytes->input_filter_arg);
            }
            pad_process_report_mp(pad_bytes, D_001D7D78_sda, 0x20);
            pad_bytes->set_up = 0;
            break;
        }
        result = pad_info_mode(port, slot, 1, 0);
        pad_bytes->mode_id = result;
        if (result == 0) break;
        result = pad_info_mode(port, slot, 2, 0);
        pad_bytes->extended_mode_id = result;
        if (result > 0) {
            pad_bytes->mode_id = result;
        }
        pad_bytes->last_terminal_id = 0;
        switch (pad_bytes->mode_id) {
        case 4:
            pad_bytes->setup_step = 0x28;
            break;
        case 7:
            pad_bytes->setup_step = 0x46;
            break;
        default:
            pad_bytes->setup_step = 0x63;
            break;
        }
        break;
    case 40:
        if (pad_info_mode(port, slot, 2, 0) == 0) {
            pad_bytes->setup_step = 0x63;
            break;
        }
        pad_bytes->setup_step += 1;
    case 41:
        if (pad_set_main_mode(port, slot, 1, 3) == 1) {
            pad_bytes->setup_step += 1;
        }
        break;
    case 42:
        if (pad_get_request_state(port, slot) == 1) {
            pad_bytes->setup_step -= 1;
        }
        if (pad_get_request_state(port, slot) == 0) {
            pad_bytes->setup_step = 0;
        }
        break;
    case 70:
        result = pad_info_actuator(port, slot, -1, 0);
        if (result == 0) {
            pad_bytes->setup_step = 0x63;
        }
        pad->align[1] = 1;
        pad->align[0] = 0;
        for (i = 2; i < 6; i++) {
            pad->align[i] = 0xFF;
        }
        if (pad_set_act_align(port, slot, pad->align) != 0) {
            pad_bytes->setup_step += 1;
        }
        break;
    case 72:
        if (pad_info_press_mode(port, slot) == 0) {
            pad_bytes->last_terminal_id = 0;
            pad_bytes->setup_step = 0x63;
        } else {
            pad_bytes->setup_step = 0x4C;
        }
        break;
    case 76:
        if (pad_enter_press_mode(port, slot) == 0) {
            pad_bytes->setup_step = 0x48;
        } else {
            pad_bytes->setup_step += 1;
        }
        break;
    case 71:
    case 77:
        if (pad_get_request_state(port, slot) == 1) {
            pad_bytes->setup_step -= 1;
        }
        if (pad_get_request_state(port, slot) == 0) {
            pad_bytes->setup_step += 1;
        }
        break;
    case 78:
        pad_bytes->setup_step = 0x63;
        break;
    default:
        if (pad_bytes->set_up == 0) {
            pad_bytes->multitap = multitap_port_status(pad_bytes->port);
#ifdef VERSION_ASIA
            /* a multitap in the second port is not used */
            if (pad_bytes->multitap != 0 && pad_bytes->port == 1) {
                pad_bytes->multitap = 0;
                break;
            }
#endif
        }
        pad_bytes->set_up = 1;
        if (pad_bytes->pad_state == 6 || pad_bytes->pad_state == 2) {
            u8 *report = &pad_bytes->report_status;
            if (pad_read(port, slot, report) == 0) break;
            if (pad_bytes->report_status == 0) {
                void (*callback)(u8 *, u8 *, s32, s32) = (*(void (**)(u8 *, u8 *, s32, s32))&pad_bytes->input_filter);
                report_length = (pad_bytes->report_type & 0xF) * 2 + 2;
                if (report_length > 20) report_length = 20;
                if (callback != 0) {
                    callback(pad_bytes, report, report_length, pad_bytes->input_filter_arg);
                }
                pad_process_report_mp(pad_bytes, report, report_length);
                pad_bytes->terminal_id = pad_bytes->report_type;
            }
            if (pad_bytes->terminal_id > 0) {
                if (pad_bytes->last_terminal_id != 0 && pad_bytes->terminal_id != pad_bytes->last_terminal_id) {
                    pad_bytes->last_terminal_id = 0;
                    pad_bytes->setup_step = 0;
                } else if (pad_bytes->terminal_id > 0) {
                    pad_bytes->last_terminal_id = pad_bytes->terminal_id;
                }
            }
            pad_set_act_direct(port, slot, &pad_bytes->small_motor);
            pad_bytes->small_motor = 0;
            pad_bytes->large_motor = 0;
        }
        break;
    }
}
/* localdecomp:end func_L39_005C3EA0 */
