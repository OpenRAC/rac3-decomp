#ifndef STRUCTS_MP_MOBY_STATE_H
#define STRUCTS_MP_MOBY_STATE_H

#include "common.h"

/* PAL mp_core layouts from the matched accesses in src/mp_core/moby/state.c. */

typedef struct { u8 p10[0x10]; u8 frameCount; u8 flags; } AnimationSequence;

typedef struct { u8 p0[0x48]; AnimationSequence *sequences[1]; } MobyModel;

#endif
