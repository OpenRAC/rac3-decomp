#ifndef PVARS_ARIDIA_H
#define PVARS_ARIDIA_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the aridia code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by func_L18_003E9E50. */
struct ClassL18_003e9e50Vars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[0xa];
    /* 0x3E */ u8 unk_3E;
};

#endif
