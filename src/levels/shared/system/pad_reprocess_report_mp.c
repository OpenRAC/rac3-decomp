#include "common.h"

/* localdecomp:start func_L39_005C3E30 */
extern void func_L39_005C34A8(u8 *, u8 *, s32);
/* Clears a pad's buttons, keeping the previous ones, and processes the last report again if the
   pad is connected and the report is valid. */
void func_L39_005C3E30(u8 *pad) {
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
        func_L39_005C34A8(pad, pad + 1396, report_length);
    }
}
/* localdecomp:end func_L39_005C3E30 */

/* localdecomp:start func_L39_005C3EA0 */
extern u8 D_001D7D78_sda[8];
extern void func_L39_005C34A8(u8 *, u8 *, s32);
extern s32 func_0013CB00(s32, s32);
extern s32 func_0013CDB8(s32, s32, s32, s32);
extern s32 func_0013CEF0(s32, s32, s32, s32);
extern s32 func_0013CC38(s32, s32);
extern s32 func_0013CC98(s32, s32, s32, s32);
extern s32 func_0013D070(s32, s32, u8 *);
extern s32 func_0013D2A8(s32, s32);
extern s32 func_0013D308(s32, s32);
extern s32 func_0013C190(s32);
extern s32 func_0013CA88(s32, s32, u8 *);
extern void func_0013CFA8(s32, s32, u8 *);

typedef struct Pad_005C3EA0 {
    u8 pad0[0x551];
    u8 align[6];
} Pad_005C3EA0;

/* The per-frame update of one controller: a state machine at +0x198 that detects the pad,
   selects analog mode, sets up the vibration motors and pressure buttons, then reads reports and
   processes them. */
void func_L39_005C3EA0(void *pad_ptr) {
    u8 *pad_bytes = pad_ptr;
    Pad_005C3EA0 *pad = pad_ptr;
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
    result = func_0013CB00(port, slot);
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
            func_L39_005C34A8(pad_bytes, D_001D7D78_sda, 0x20);
            pad_bytes[0x558] = 0;
            break;
        }
        result = func_0013CDB8(port, slot, 1, 0);
        *(s32 *)(pad_bytes + 0x560) = result;
        if (result == 0) break;
        result = func_0013CDB8(port, slot, 2, 0);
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
        if (func_0013CDB8(port, slot, 2, 0) == 0) {
            *(s32 *)(pad_bytes + 0x198) = 0x63;
            break;
        }
        *(s32 *)(pad_bytes + 0x198) += 1;
    case 41:
        if (func_0013CEF0(port, slot, 1, 3) == 1) {
            *(s32 *)(pad_bytes + 0x198) += 1;
        }
        break;
    case 42:
        if (func_0013CC38(port, slot) == 1) {
            *(s32 *)(pad_bytes + 0x198) -= 1;
        }
        if (func_0013CC38(port, slot) == 0) {
            *(s32 *)(pad_bytes + 0x198) = 0;
        }
        break;
    case 70:
        result = func_0013CC98(port, slot, -1, 0);
        if (result == 0) {
            *(s32 *)(pad_bytes + 0x198) = 0x63;
        }
        pad->align[1] = 1;
        pad->align[0] = 0;
        for (i = 2; i < 6; i++) {
            pad->align[i] = 0xFF;
        }
        if (func_0013D070(port, slot, pad->align) != 0) {
            *(s32 *)(pad_bytes + 0x198) += 1;
        }
        break;
    case 72:
        if (func_0013D2A8(port, slot) == 0) {
            *(s32 *)(pad_bytes + 0x55C) = 0;
            *(s32 *)(pad_bytes + 0x198) = 0x63;
        } else {
            *(s32 *)(pad_bytes + 0x198) = 0x4C;
        }
        break;
    case 76:
        if (func_0013D308(port, slot) == 0) {
            *(s32 *)(pad_bytes + 0x198) = 0x48;
        } else {
            *(s32 *)(pad_bytes + 0x198) += 1;
        }
        break;
    case 71:
    case 77:
        if (func_0013CC38(port, slot) == 1) {
            *(s32 *)(pad_bytes + 0x198) -= 1;
        }
        if (func_0013CC38(port, slot) == 0) {
            *(s32 *)(pad_bytes + 0x198) += 1;
        }
        break;
    case 78:
        *(s32 *)(pad_bytes + 0x198) = 0x63;
        break;
    default:
        if (pad_bytes[0x558] == 0) {
            pad_bytes[0x550] = func_0013C190(pad_bytes[0x54C]);
        }
        pad_bytes[0x558] = 1;
        if (*(s32 *)(pad_bytes + 0x19C) == 6 || *(s32 *)(pad_bytes + 0x19C) == 2) {
            u8 *report = pad_bytes + 0x574;
            if (func_0013CA88(port, slot, report) == 0) break;
            if (pad_bytes[0x574] == 0) {
                void (*callback)(u8 *, u8 *, s32, s32) = *(void (**)(u8 *, u8 *, s32, s32))(pad_bytes + 0x56C);
                report_length = (pad_bytes[0x575] & 0xF) * 2 + 2;
                if (report_length > 20) report_length = 20;
                if (callback != 0) {
                    callback(pad_bytes, report, report_length, *(s32 *)(pad_bytes + 0x570));
                }
                func_L39_005C34A8(pad_bytes, report, report_length);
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
            func_0013CFA8(port, slot, pad_bytes + 0x188);
            pad_bytes[0x188] = 0;
            pad_bytes[0x189] = 0;
        }
        break;
    }
}
/* localdecomp:end func_L39_005C3EA0 */
