#ifndef STRUCTS_SHARED_TYPES_H
#define STRUCTS_SHARED_TYPES_H

/* Types that several files use. */

#include "common.h"

typedef struct {
    /* 0x00 */ u8 unk_00[6];
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07[5];
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ u8 unk_0D[0x3B];
    /* 0x48 */ s32 unk_48[1];
} SceneActorClass;

#endif
