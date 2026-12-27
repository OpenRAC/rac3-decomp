#ifndef PVARS_HOLOSTAR_STUDIOS_RATCHET_H
#define PVARS_HOLOSTAR_STUDIOS_RATCHET_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the holostar studios ratchet code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by tyhrranoid_launcher_update. */
struct TyhrranoidLauncherVars {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ s32 group;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 moby_index;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 cuboid_index2;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 flag;
};

#endif
