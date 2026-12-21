#ifndef STRUCTS_MP_INPUT_POLL_CONTROLLER_H
#define STRUCTS_MP_INPUT_POLL_CONTROLLER_H

#include "common.h"

/* PAL mp_core layouts from the matched accesses in src/mp_core/input/poll_controller.c. */

typedef struct PadDevice {
    u8 pad[0x188]; u8 smallMotor; u8 largeMotor; u8 pad18A[0x198 - 0x18A];
    s32 phase; s32 connection; s32 buttons; u8 pad1A4[8]; s32 lastButtons; s32 rawButtons; u8 pad1B4[8]; s32 lastRawButtons;
    u8 pad1C0[0x1DC - 0x1C0]; s32 reportId; u8 pad1E0[0x348 - 0x1E0]; s32 savedButtons;
    u8 pad34C[0x54C - 0x34C]; u8 port; u8 pad54D[3]; u8 multitap; u8 motorMap[6]; u8 slot; u8 padReady; u8 pad559[3];
    s32 lastReportId; s32 padType; s32 extendedType; u8 pad568[4];
    void (*filter)(struct PadDevice *, u8 *, s32, s32); s32 filterArg; u8 reportStatus; u8 reportType;
} PadDevice;

#endif
