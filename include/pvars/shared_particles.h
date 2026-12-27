#ifndef PVARS_SHARED_PARTICLES_H
#define PVARS_SHARED_PARTICLES_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the shared particles code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by MuseumTweakMenuAddItem, museum_flame_exhibit_update and particle_spawn_flame. */
struct MuseumFlameExhibitVars {
    /* 0x00 */ f32 velocity;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 delay;
    /* 0x10 */ s32 life;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 green;
    /* 0x1C */ s32 blue;
    /* 0x20 */ s32 spin;
    /* 0x24 */ s32 alpha;
    /* 0x28 */ s32 end_alpha;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 end_size;
    /* 0x38 */ s32 gravity;
    /* 0x3C */ struct Moby *menu;
    /* 0x40 */ s32 texture_set;
    /* 0x44 */ s32 texture_index;
    /* 0x48 */ s32 cuboid;
    /* 0x4C */ s16 delay_min;
    /* 0x4E */ s16 delay_max;
    /* 0x50 */ s32 trigger_moby;
    /* 0x54 */ f32 start_z;
};

/* Used by particle_spawn_packed_frames. */
struct ParticleSpawnPackedFramesVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
};

#endif
