#ifndef PVARS_STARSHIP_PHOENIX_UNDER_ATTACK_H
#define PVARS_STARSHIP_PHOENIX_UNDER_ATTACK_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the starship phoenix under attack code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by laser_l06_beam_trace. */
struct LaserBeamTraceVars {
    /* 0x000 */ u8 unk_00[0x12c];
    /* 0x12C */ void *tgt;
    /* 0x130 */ u8 unk_130[0xc];
    /* 0x13C */ s32 unk_13C;
};

#endif
