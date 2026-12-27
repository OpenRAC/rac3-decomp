#ifndef PVARS_SHARED_MOVIE_H
#define PVARS_SHARED_MOVIE_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the shared movie code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by func_L01_003C93E0. */
struct ClassL01_003c93e0Vars {
    /* 0x000 */ u8 unk_00[0x4a0];
    /* 0x4A0 */ vu0_v4 unk_4A0;
    /* 0x4B0 */ u8 unk_4B0[0x68];
    /* 0x518 */ f32 unk_518;
    /* 0x51C */ u8 unk_51C[0x34];
    /* 0x550 */ s32 unk_550;
};

/* Used by func_L01_003CAC78. */
struct ClassL01_003cac78Vars {
    /* 0x000 */ u8 unk_00[0x4a0];
    /* 0x4A0 */ vu0_v4 unk_4A0;
    /* 0x4B0 */ u8 unk_4B0[0x68];
    /* 0x518 */ f32 unk_518;
    /* 0x51C */ u8 unk_51C[0x34];
    /* 0x550 */ s32 unk_550;
};

/* Used by galactic_ranger_hide, galactic_ranger_init and 28 more. */
struct GalacticRangerOrderVars {
    /* 0x000 */ struct EnemyBlocks blocks;
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ u8 unk_70[0x60];
    /* 0x0D0 */ struct HitReaction reaction;
    /* 0x190 */ f32 walker_radius;
    /* 0x194 */ f32 clearance;
    /* 0x198 */ f32 step_up;
    /* 0x19C */ f32 step_down;
    /* 0x1A0 */ f32 max_slope;
    /* 0x1A4 */ f32 slew;
    /* 0x1A8 */ f32 accel;
    /* 0x1AC */ f32 top;
    /* 0x1B0 */ u8 unk_1B0[8];
    /* 0x1B8 */ f32 max_speed;
    /* 0x1BC */ f32 gravity;
    /* 0x1C0 */ f32 turn_limit;
    /* 0x1C4 */ f32 stop_distance;
    /* 0x1C8 */ s32 walker_flags;
    /* 0x1CC */ u8 unk_1CC[0x14];
    /* 0x1E0 */ vu0_v4 ground_normal;
    /* 0x1F0 */ u8 unk_1F0[0x28];
    /* 0x218 */ s32 ground_moby;
    /* 0x21C */ s32 walker_count;
    /* 0x220 */ s32 unk_220;
    /* 0x224 */ u8 unk_224[0xc];
    /* 0x230 */ vu0_v4 walker_velocity;
    /* 0x240 */ f32 walker_speed;
    /* 0x244 */ u8 unk_244[0x24];
    /* 0x268 */ s32 ground_material;
    /* 0x26C */ u8 unk_26C[0x208];
    /* 0x474 */ f32 rotation_z;
    /* 0x478 */ f32 target_z;
    /* 0x47C */ s32 blend_ticks;
    /* 0x480 */ u8 unk_480[4];
    /* 0x484 */ f32 unk_484;
    /* 0x488 */ u8 unk_488[8];
    /* 0x490 */ u8 report;
    /* 0x491 */ u8 unk_491;
    /* 0x492 */ u8 unk_492[0xe];
    /* 0x4A0 */ vu0_v4 unk_4A0;
    /* 0x4B0 */ vu0_v4 home_pos;
    /* 0x4C0 */ vu0_v4 home_rot;
    /* 0x4D0 */ struct SpringJointLayer layer;
    /* 0x550 */ struct Moby *torso;
    /* 0x554 */ s32 unk_554;
    /* 0x558 */ u8 unk_558;
    /* 0x559 */ u8 unk_559;
    /* 0x55A */ u8 unk_55A[2];
    /* 0x55C */ s32 unk_55C;
};

/* Used by galactic_ranger_hover. */
struct GalacticRangerHoverVars {
    /* 0x000 */ u8 unk_00[0x220];
    /* 0x220 */ f32 ground_z;
    /* 0x224 */ u8 unk_224[0xc];
    /* 0x230 */ vu0_v4 unk_230;
    /* 0x240 */ u8 unk_240[0x248];
    /* 0x488 */ f32 unk_488;
    /* 0x48C */ f32 unk_48C;
    /* 0x490 */ u8 unk_490[0x20];
    /* 0x4B0 */ vu0_v4 unk_4B0;
};

/* Used by teleport_fade_update. */
struct TeleportFadeVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 rotation[0x10];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s16 phase;
    /* 0x2A */ u8 unk_2A[2];
    /* 0x2C */ s16 frames;
    /* 0x2E */ u8 fade_out;
    /* 0x2F */ u8 fade_in;
    /* 0x30 */ u8 unk_30;
};

#endif
