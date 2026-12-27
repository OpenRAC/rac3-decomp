#ifndef STRUCTS_MP_GFX_TYPES_H
#define STRUCTS_MP_GFX_TYPES_H

/* Types that several mp gfx files use. */

#include "common.h"

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 pad_04[0x4];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} MpPacketCursorData;

#endif
