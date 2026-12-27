#ifndef STRUCTS_SHARED_PARTICLES_RECORDS_H
#define STRUCTS_SHARED_PARTICLES_RECORDS_H

/* Records that the shared particles code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* In hero_moby. Used by kerwan_boss_shot_update, particle_spawn_still and
   vehicle_move_and_collide. */
struct HeroMobyRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x78];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ s32 unk_9C;
};

/* Used by rail_camera_update and spline_advance. */
struct RailCameraFollow {
    /* 0x00 */ s32 node;
    /* 0x04 */ f32 hero_distance;
    /* 0x08 */ u8 unk_08[8];
    /* 0x10 */ s32 unk_10;
};

/* Used by particle_fire_vent_update. */
struct ParticleFireVentHeroData {
    /* 0x0000 */ u8 unk_00[0x88];
    /* 0x0088 */ f32 unk_88;
    /* 0x008C */ u8 unk_8C[0x2534];
    /* 0x25C0 */ s32 unk_25C0;
};

/* Used by particle_moby_follow_update. */
struct ParticleMobyFollowVars {
    /* 0x000 */ u8 unk_00[0xe0];
    /* 0x0E0 */ vu0_v4 position;
    /* 0x0F0 */ vu0_v4 position2;
    /* 0x100 */ u8 unk_100[0x100];
    /* 0x200 */ vu0_v4 position3;
};

/* Used by particle_update_fire_smoke. */
struct ParticleUpdateFireSmokeExtra {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
};

/* Used by particle_update_fire_smoke. */
struct ParticleUpdateFireSmokeVelocityData {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
};

#endif
