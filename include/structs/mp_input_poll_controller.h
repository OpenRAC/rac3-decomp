#ifndef STRUCTS_MP_INPUT_POLL_CONTROLLER_H
#define STRUCTS_MP_INPUT_POLL_CONTROLLER_H

#include "common.h"

/* PAL mp_core layouts from the matched accesses in src/mp_core/input/poll_controller.c. */

typedef struct PadDevice {
    /* 0x000 */ u8 pad[0x188];
    /* 0x188 */ u8 smallMotor;
    /* 0x189 */ u8 largeMotor;
    /* 0x18A */ u8 pad18A[0x198 - 0x18A];
    /* 0x198 */ s32 phase;
    /* 0x19C */ s32 connection;
    /* 0x1A0 */ s32 buttons;
    /* 0x1A4 */ u8 pad1A4[8];
    /* 0x1AC */ s32 lastButtons;
    /* 0x1B0 */ s32 rawButtons;
    /* 0x1B4 */ u8 pad1B4[8];
    /* 0x1BC */ s32 lastRawButtons;
    /* 0x1C0 */ u8 pad1C0[0x1DC - 0x1C0];
    /* 0x1DC */ s32 reportId;
    /* 0x1E0 */ u8 pad1E0[0x348 - 0x1E0];
    /* 0x348 */ s32 savedButtons;
    /* 0x34C */ u8 pad34C[0x54C - 0x34C];
    /* 0x54C */ u8 port;
    /* 0x54D */ u8 pad54D[3];
    /* 0x550 */ u8 multitap;
    /* 0x551 */ u8 motorMap[6];
    /* 0x557 */ u8 slot;
    /* 0x558 */ u8 padReady;
    /* 0x559 */ u8 pad559[3];
    /* 0x55C */ s32 lastReportId;
    /* 0x560 */ s32 padType;
    /* 0x564 */ s32 extendedType;
    /* 0x568 */ u8 pad568[4];
    /* 0x56C */ void (*filter)(struct PadDevice *, u8 *, s32, s32);
    /* 0x570 */ s32 filterArg;
    /* 0x574 */ u8 reportStatus;
    /* 0x575 */ u8 reportType;
} PadDevice;

#endif
