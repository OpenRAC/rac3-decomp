#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005C3E30 */
extern void pad_process_report_mp(u8 *, u8 *, s32);
/* Clears a pad's buttons, keeping the previous ones, and processes the last report again if the
   pad is connected and the report is valid. */
void pad_reprocess_report_mp(u8 *pad) {
    s32 report_length;
    *(s32 *)(pad + 416) = 0;
    *(s32 *)(pad + 428) = *(s32 *)(pad + 840);
    *(s32 *)(pad + 444) = *(s32 *)(pad + 432);
    *(s32 *)(pad + 432) = 0;
    if (*(s32 *)(pad + 408) != 0 && pad[1396] == 0) {
        report_length = (pad[1397] & 0xF) * 2 + 2;
        if (report_length > 20) {
            report_length = 20;
        }
        pad_process_report_mp(pad, pad + 1396, report_length);
    }
}
/* localdecomp:end func_L39_005C3E30 */

/* localdecomp:start func_L39_005C3EA0 */
extern u8 D_001D7D78_sda[8];
extern void pad_process_report_mp(u8 *, u8 *, s32);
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

/* The per-frame update of one controller: a state machine at +0x198 that detects the pad,
   selects analog mode, sets up the vibration motors and pressure buttons, then reads reports and
   processes them. */
void pad_update_mp(void *pad_ptr) {
    u8 *pad_bytes = pad_ptr;
    MpPadActuatorView *pad = pad_ptr;
    u8 port;
    u8 slot;
    s32 result;
    s32 report_length;
    s32 i;

    *(s32 *)(pad_bytes + 0x1A0) = 0;
    *(s32 *)(pad_bytes + 0x1AC) = *(s32 *)(pad_bytes + 0x348);
    *(s32 *)(pad_bytes + 0x1BC) = *(s32 *)(pad_bytes + 0x1B0);
    *(s32 *)(pad_bytes + 0x1B0) = 0;
    port = pad_bytes[0x54C];
    slot = pad_bytes[0x557];
    result = pad_get_state(port, slot);
    *(s32 *)(pad_bytes + 0x19C) = result;
    if (result == 0) {
        *(s32 *)(pad_bytes + 0x198) = 0;
    }
    switch (*(u32 *)(pad_bytes + 0x198)) {
    case 0:
        if (*(s32 *)(pad_bytes + 0x19C) != 6 && *(s32 *)(pad_bytes + 0x19C) != 2) {
            void (*callback)(u8 *, u8 *, s32, s32) = *(void (**)(u8 *, u8 *, s32, s32))(pad_bytes + 0x56C);
            if (callback != 0) {
                callback(pad_bytes, D_001D7D78_sda, 0x20, *(s32 *)(pad_bytes + 0x570));
            }
            pad_process_report_mp(pad_bytes, D_001D7D78_sda, 0x20);
            pad_bytes[0x558] = 0;
            break;
        }
        result = pad_info_mode(port, slot, 1, 0);
        *(s32 *)(pad_bytes + 0x560) = result;
        if (result == 0) break;
        result = pad_info_mode(port, slot, 2, 0);
        *(s32 *)(pad_bytes + 0x564) = result;
        if (result > 0) {
            *(s32 *)(pad_bytes + 0x560) = result;
        }
        *(s32 *)(pad_bytes + 0x55C) = 0;
        switch (*(s32 *)(pad_bytes + 0x560)) {
        case 4:
            *(s32 *)(pad_bytes + 0x198) = 0x28;
            break;
        case 7:
            *(s32 *)(pad_bytes + 0x198) = 0x46;
            break;
        default:
            *(s32 *)(pad_bytes + 0x198) = 0x63;
            break;
        }
        break;
    case 40:
        if (pad_info_mode(port, slot, 2, 0) == 0) {
            *(s32 *)(pad_bytes + 0x198) = 0x63;
            break;
        }
        *(s32 *)(pad_bytes + 0x198) += 1;
    case 41:
        if (pad_set_main_mode(port, slot, 1, 3) == 1) {
            *(s32 *)(pad_bytes + 0x198) += 1;
        }
        break;
    case 42:
        if (pad_get_request_state(port, slot) == 1) {
            *(s32 *)(pad_bytes + 0x198) -= 1;
        }
        if (pad_get_request_state(port, slot) == 0) {
            *(s32 *)(pad_bytes + 0x198) = 0;
        }
        break;
    case 70:
        result = pad_info_actuator(port, slot, -1, 0);
        if (result == 0) {
            *(s32 *)(pad_bytes + 0x198) = 0x63;
        }
        pad->align[1] = 1;
        pad->align[0] = 0;
        for (i = 2; i < 6; i++) {
            pad->align[i] = 0xFF;
        }
        if (pad_set_act_align(port, slot, pad->align) != 0) {
            *(s32 *)(pad_bytes + 0x198) += 1;
        }
        break;
    case 72:
        if (pad_info_press_mode(port, slot) == 0) {
            *(s32 *)(pad_bytes + 0x55C) = 0;
            *(s32 *)(pad_bytes + 0x198) = 0x63;
        } else {
            *(s32 *)(pad_bytes + 0x198) = 0x4C;
        }
        break;
    case 76:
        if (pad_enter_press_mode(port, slot) == 0) {
            *(s32 *)(pad_bytes + 0x198) = 0x48;
        } else {
            *(s32 *)(pad_bytes + 0x198) += 1;
        }
        break;
    case 71:
    case 77:
        if (pad_get_request_state(port, slot) == 1) {
            *(s32 *)(pad_bytes + 0x198) -= 1;
        }
        if (pad_get_request_state(port, slot) == 0) {
            *(s32 *)(pad_bytes + 0x198) += 1;
        }
        break;
    case 78:
        *(s32 *)(pad_bytes + 0x198) = 0x63;
        break;
    default:
        if (pad_bytes[0x558] == 0) {
            pad_bytes[0x550] = multitap_port_status(pad_bytes[0x54C]);
        }
        pad_bytes[0x558] = 1;
        if (*(s32 *)(pad_bytes + 0x19C) == 6 || *(s32 *)(pad_bytes + 0x19C) == 2) {
            u8 *report = pad_bytes + 0x574;
            if (pad_read(port, slot, report) == 0) break;
            if (pad_bytes[0x574] == 0) {
                void (*callback)(u8 *, u8 *, s32, s32) = *(void (**)(u8 *, u8 *, s32, s32))(pad_bytes + 0x56C);
                report_length = (pad_bytes[0x575] & 0xF) * 2 + 2;
                if (report_length > 20) report_length = 20;
                if (callback != 0) {
                    callback(pad_bytes, report, report_length, *(s32 *)(pad_bytes + 0x570));
                }
                pad_process_report_mp(pad_bytes, report, report_length);
                *(s32 *)(pad_bytes + 0x1DC) = pad_bytes[0x575];
            }
            if (*(s32 *)(pad_bytes + 0x1DC) > 0) {
                if (*(s32 *)(pad_bytes + 0x55C) != 0 && *(s32 *)(pad_bytes + 0x1DC) != *(s32 *)(pad_bytes + 0x55C)) {
                    *(s32 *)(pad_bytes + 0x55C) = 0;
                    *(s32 *)(pad_bytes + 0x198) = 0;
                } else if (*(s32 *)(pad_bytes + 0x1DC) > 0) {
                    *(s32 *)(pad_bytes + 0x55C) = *(s32 *)(pad_bytes + 0x1DC);
                }
            }
            pad_set_act_direct(port, slot, pad_bytes + 0x188);
            pad_bytes[0x188] = 0;
            pad_bytes[0x189] = 0;
        }
        break;
    }
}
/* localdecomp:end func_L39_005C3EA0 */
