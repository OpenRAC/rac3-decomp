#ifndef STRUCTS_MP_INPUT_PAD_H
#define STRUCTS_MP_INPUT_PAD_H

#include "common.h"

/* PAL mp_core layouts from the matched accesses in src/mp_core/input/pad.c. */

typedef struct {
    u8 payload[0x58];
    s32 frame;
    u8 status[0x80 - 0x5C];
} PadFrame_12F2A0;

typedef struct {
    u8 pad0[0x10];
    s32 open;
    u8 pad14[0x1C - 0x14];
} PadSlot_12F470;

typedef struct {
    u8 pad0[0x10];
    s32 open;
    u8 pad14[0x1C - 0x14];
} PadSlot_12FAB8;

#endif
