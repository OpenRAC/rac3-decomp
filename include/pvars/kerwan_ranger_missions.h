#ifndef PVARS_KERWAN_RANGER_MISSIONS_H
#define PVARS_KERWAN_RANGER_MISSIONS_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the kerwan ranger missions code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by ranger_dispose_l26. */
struct RangerDisposeVars {
    /* 0x000 */ u8 unk_00[0x130];
    /* 0x130 */ s32 unk_130;
};

#endif
