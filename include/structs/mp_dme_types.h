#ifndef STRUCTS_MP_DME_TYPES_H
#define STRUCTS_MP_DME_TYPES_H

/* Types that several mp dme files use. */

#include "common.h"

typedef struct {
    /* 0x00 */ u32 magic;
    /* 0x04 */ u32 type;
    /* 0x08 */ u32 playerId;
} DmePlayerIdMessage;

typedef struct {
    /* 0x000 */ u8 pad000[0x1A4];
    /* 0x1A4 */ u32 playerId;
} DmeServiceId;

#endif
