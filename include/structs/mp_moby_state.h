#ifndef STRUCTS_MP_MOBY_STATE_H
#define STRUCTS_MP_MOBY_STATE_H

#include "common.h"

/* PAL mp_core layouts from the matched accesses in src/mp_core/moby/state.c. */

typedef struct {
    /* 0x00 */ u8 p10[0x10];
    /* 0x10 */ u8 frameCount;
    /* 0x11 */ u8 flags;
} AnimationSequence;

typedef struct {
    /* 0x00 */ u8 unk_00[0x48];
    /* 0x48 */ AnimationSequence *sequences[1];
} MobyModel;

#endif
