#ifndef STRUCTS_MP_INPUT_PAD_H
#define STRUCTS_MP_INPUT_PAD_H

#include "common.h"

/* PAL mp_core layouts from the matched accesses in src/mp_core/input/pad.c. */

typedef struct {
    u8 payload[0x58];
    s32 frame;
    u8 status[0x80 - 0x5C];
} PadFrame_12F2A0;

#endif
