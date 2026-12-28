#include "common.h"
#include "version.h"
#include "structs/mp_input_poll_controller.h"
#include "structs/globals_ui.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void mp_poll_controllers(void);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/mp_core/remnants", func_0028EAC8);
/* localdecomp:start mp_poll_controller */
extern u8 mp_neutral_pad_report[8];
extern void mp_decode_pad_report(u8 *, u8 *, s32);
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
extern s32 pad_set_act_direct(s32, s32, u8 *);
__asm__(".extern mp_neutral_pad_report, 8");
/*
 * Advance setup for one pad, read and filter its report when ready and send the two motor
 * settings. A changed device id restarts setup.
 */
void mp_poll_controller(PadDevice *pad) {
    s32 port, slot, previousRaw, result;
    pad->buttons = 0;
    previousRaw = pad->rawButtons;
    port = pad->port;
    slot = pad->slot;
    pad->rawButtons = 0;
    pad->lastButtons = pad->savedButtons;
    pad->lastRawButtons = previousRaw;
    result = pad_get_state(port, slot);
    pad->connection = result;
    if (result == 0) pad->phase = 0;
    switch (pad->phase) {
    case 0:
        if (pad->connection != 6 && pad->connection != 2) {
            if (pad->filter) pad->filter(pad, mp_neutral_pad_report, 0x20, pad->filterArg);
            mp_decode_pad_report((u8 *)pad, mp_neutral_pad_report, 0x20);
            pad->padReady = 0;
            break;
        }
        result = pad_info_mode(port, slot, 1, 0);
        pad->padType = result;
        if (result == 0) break;
        result = pad_info_mode(port, slot, 2, 0);
        pad->extendedType = result;
        if (result > 0) pad->padType = result;
        pad->lastReportId = 0;
        switch (pad->padType) {
        case 4: pad->phase = 0x28; break;
        case 7: pad->phase = 0x46; break;
        default: pad->phase = 0x63; break;
        }
        break;
    case 40:
        if (pad_info_mode(port, slot, 2, 0) == 0) {
            pad->phase = 0x63;
            break;
        }
        pad->phase++;
    case 41:
        if (pad_set_main_mode(port, slot, 1, 3) != 1) break;
        pad->phase++;
        break;
    case 42:
        if (pad_get_request_state(port, slot) == 1) pad->phase--;
        if (pad_get_request_state(port, slot) == 0) pad->phase = 0;
        break;
    /* Map the two vibration motors and mark the remaining actuator slots unused. */
    case 70: {
        s32 motor;
        if (pad_info_actuator(port, slot, -1, 0) == 0) pad->phase = 0x63;
        pad->motorMap[1] = 1;
        pad->motorMap[0] = 0;
        for (motor = 2; motor < 6; motor++) pad->motorMap[motor] = 0xFF;
        if (pad_set_act_align(port, slot, pad->motorMap) == 0) break;
        pad->phase++;
        break;
    }
    case 72:
        if (pad_info_press_mode(port, slot) == 0) {
            pad->lastReportId = 0;
            pad->phase = 0x63;
        } else {
            pad->phase = 0x4C;
        }
        break;
    case 76:
        if (pad_enter_press_mode(port, slot) != 0) {
            pad->phase++;
            break;
        }
        pad->phase = 0x48;
        break;
    case 71:
    case 77:
        if (pad_get_request_state(port, slot) == 1) pad->phase--;
        if (pad_get_request_state(port, slot) != 0) break;
        pad->phase++;
        break;
    case 78:
        pad->phase = 0x63;
        break;
    default:
#ifdef VERSION_ASIA
        if (pad->padReady == 0) {
            pad->multitap = multitap_port_status(pad->port);
            /* A multitap in the second port is not used. */
            if (pad->multitap != 0 && pad->port == 1) {
                pad->multitap = 0;
                break;
            }
        }
#else
        if (pad->padReady == 0) pad->multitap = multitap_port_status(pad->port);
#endif
        pad->padReady = 1;
        if (pad->connection == 6 || pad->connection == 2) {
            u8 *report = &pad->reportStatus;
            s32 reportId;
            if (pad_read(port, slot, report) == 0) break;
            if (pad->reportStatus == 0) {
                s32 length = (pad->reportType & 0xF) * 2 + 2;
                if (length >= 21) length = 20;
                if (pad->filter) pad->filter(pad, report, length, pad->filterArg);
                mp_decode_pad_report((u8 *)pad, report, length);
                pad->reportId = pad->reportType;
            }
            reportId = pad->reportId;
            if (reportId > 0 && pad->lastReportId != 0 && reportId != pad->lastReportId) {
                pad->lastReportId = 0;
                pad->phase = 0;
            } else if (reportId > 0) {
                pad->lastReportId = reportId;
            }
            pad_set_act_direct(port, slot, &pad->smallMotor);
            pad->smallMotor = 0;
            pad->largeMotor = 0;
        }
        break;
    }
}
/* localdecomp:end mp_poll_controller */

/* localdecomp:start mp_poll_controllers */
extern struct MpControllers mp_controllers[];
/* Update all eight controller slots before reading menu input. */
void mp_poll_controllers(void) {
    s32 slot;
    for (slot = 0; slot < 8; slot++) mp_poll_controller((PadDevice *)&mp_controllers[slot]);
}
/* localdecomp:end mp_poll_controllers */
