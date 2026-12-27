#ifndef STRUCTS_MP_UI_TYPES_H
#define STRUCTS_MP_UI_TYPES_H

/* Types that several mp ui files use. */

#include "common.h"

typedef struct {
    /* 0x00 */ s16 top;
    /* 0x02 */ s16 bottom;
    /* 0x04 */ s16 left;
    /* 0x06 */ s16 right;
    /* 0x08 */ s16 x;
    /* 0x0A */ s16 y;
    /* 0x0C */ s16 maxw;
    /* 0x0E */ s16 height;
    /* 0x10 */ s16 lineh;
    /* 0x12 */ u16 flags;
    /* 0x14 */ s16 dx;
    /* 0x16 */ s16 dy;
    /* 0x18 */ s16 unk_18;
    /* 0x1A */ s16 unk_1A;
} FontPrintWindow;

#endif
