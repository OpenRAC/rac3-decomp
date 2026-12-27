#ifndef STRUCTS_RSA_TYPES_H
#define STRUCTS_RSA_TYPES_H

/* Types that several rsa files use. */

#include "common.h"

typedef struct {
    /* 0x00 */ u32 *d;
    /* 0x04 */ s32 top;
    /* 0x08 */ s32 dmax;
    /* 0x0C */ s32 neg;
    /* 0x10 */ s32 flags;
} BigNumber;

typedef struct {
    /* 0x000 */ u8 unk_00[0x10C];
    /* 0x10C */ s32 options;
} BnCtx;

#endif
