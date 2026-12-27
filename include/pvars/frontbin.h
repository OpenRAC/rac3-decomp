#ifndef PVARS_FRONTBIN_H
#define PVARS_FRONTBIN_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the frontbin code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by moby_damage_record. */
struct MobyDamageRecord2Vars {
    /* 0x00 */ s32 unk_00;
};

/* Used by moby_moving_collision. */
struct MobyMovingCollisionVars {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 unk_08;
};

#endif
