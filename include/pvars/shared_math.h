#ifndef PVARS_SHARED_MATH_H
#define PVARS_SHARED_MATH_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the shared math code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by angle_approach. */
struct AngleApproachVars {
    /* 0x00 */ f32 vel;
};

/* Used by squad_promote_next_leader. */
struct SquadPromoteNextLeaderVars {
    /* 0x000 */ u8 unk_00[0x264];
    /* 0x264 */ s32 unk_264;
};

/* Used by unit_take_damage_common. */
struct UnitTakeVars {
    /* 0x00 */ u8 unk_00[0x2c];
    /* 0x2C */ s32 unk_2C;
};

/* Used by vec_split_along. */
struct VecSplitAlongVars {
    /* 0x00 */ vu0_v4 unk_00;
};

#endif
