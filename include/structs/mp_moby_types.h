#ifndef STRUCTS_MP_MOBY_TYPES_H
#define STRUCTS_MP_MOBY_TYPES_H

/* Types that several mp moby files use. */

#include "common.h"

typedef struct {
    /* 0x00 */ s16 count;
    /* 0x02 */ s16 pending;
    /* 0x04 */ u8 r;
    /* 0x05 */ u8 g;
    /* 0x06 */ u8 b;
    /* 0x07 */ u8 pad[5];
    /* 0x0C */ s16 duration;
    /* 0x0E */ s16 previous;
} MobyHitFlash;

#endif
