#ifndef PVARS_SHARED_CAMERA_H
#define PVARS_SHARED_CAMERA_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the shared camera code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by arc_effect_update and arc_update. */
struct ArcVars {
    /* 0x000 */ u8 unk_00[0x2a0];
    /* 0x2A0 */ s32 unk_2A0;
    /* 0x2A4 */ s32 unk_2A4;
};

/* Used by camera_steer_zone_update. */
struct CameraSteerZoneVars {
    /* 0x00 */ s32 cuboid;
    /* 0x04 */ s32 unk_04;
};

/* Used by camera_vehicle_aim_mp. */
struct CameraVehicleAimVars {
    /* 0x000 */ u8 unk_00[0x2e0];
    /* 0x2E0 */ vu0_v4 unk_2E0;
    /* 0x2F0 */ u8 unk_2F0[0xcc];
    /* 0x3BC */ s32 unk_3BC;
    /* 0x3C0 */ vu0_v4 unk_3C0;
};

/* Used by camera_vehicle_move_mp. */
struct CameraVehicleVars {
    /* 0x000 */ u8 unk_00[0x350];
    /* 0x350 */ f32 offset_pitch;
    /* 0x354 */ u8 unk_354[0x6c];
    /* 0x3C0 */ vu0_v4 unk_3C0;
};

/* Used by debris_explosion_update, explosion_debris_chunk_throw and 4 more. */
struct ExplosionVars {
    /* 0x00 */ vu0_v4 direction;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 point[0x80];
    /* 0xA0 */ f32 radius;
    /* 0xA4 */ f32 height;
    /* 0xA8 */ f32 unk_A8;
    /* 0xAC */ s16 life_AC;
    /* 0xAE */ s16 life_AE;
    /* 0xB0 */ s32 timer;
    /* 0xB4 */ s32 unk_B4;
    /* 0xB8 */ f32 unk_B8;
    /* 0xBC */ u8 unk_BC;
    /* 0xBD */ u8 mask;
    /* 0xBE */ u8 own_gravity;
};

/* Used by flutter_pieces_update. */
struct FlutterPiecesVars {
    /* 0x000 */ u8 unk_00[0x3d1];
    /* 0x3D1 */ u8 unk_3D1;
    /* 0x3D2 */ u8 unk_3D2;
    /* 0x3D3 */ u8 unk_3D3[1];
    /* 0x3D4 */ f32 unk_3D4;
    /* 0x3D8 */ f32 unk_3D8;
};

/* Used by timed_lowering_switch_update. */
struct MobyHitLoweredPartVars {
    /* 0x000 */ u8 unk_00[0x70];
    /* 0x070 */ vu0_v4 wobble;
    /* 0x080 */ u8 unk_80[0xc8];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ s32 sound_slot;
    /* 0x150 */ f32 unk_150;
    /* 0x154 */ f32 unk_154;
    /* 0x158 */ f32 position_z;
};

/* Used by moby_sticking_beacon_draw_beam. */
struct MobyStickingBeaconDrawBeamVars {
    /* 0x00 */ u8 unk_00[0x28];
    /* 0x28 */ f32 unk_28;
};

/* Used by moby_sticking_beacon_update. */
struct MobyStickingBeaconVars {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ vu0_v4 anchor;
    /* 0x20 */ u8 unk_20[0xc];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ void *owner;
};

/* Used by qwack_duck_egg_lay. */
struct QwackDuckEggLayVars {
    /* 0x000 */ u8 unk_00[0x18c];
    /* 0x18C */ s32 unk_18C;
};

/* Used by qwack_duck_egg_update. */
struct QwackDuckEggVars {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ u8 quat[0x10];
    /* 0x20 */ s16 fuse_timer;
    /* 0x22 */ s16 arm_timer;
    /* 0x24 */ s32 big;
    /* 0x28 */ s32 curve_slot;
};

/* Used by qwack_duck_spawn. */
struct QwackDuckVars {
    /* 0x000 */ void *unk_00;
    /* 0x004 */ u8 unk_04[0x18];
    /* 0x01C */ void *unk_1C;
    /* 0x020 */ u8 unk_20[0x10];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ f32 unk_34;
    /* 0x038 */ f32 unk_38;
    /* 0x03C */ f32 unk_3C;
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44[0x18];
    /* 0x05C */ f32 unk_5C;
    /* 0x060 */ f32 unk_60;
    /* 0x064 */ f32 unk_64;
    /* 0x068 */ u8 unk_68[0xc1];
    /* 0x129 */ u8 unk_129;
    /* 0x12A */ u8 unk_12A[0x3a];
    /* 0x164 */ s16 unk_164;
    /* 0x166 */ s16 unk_166;
    /* 0x168 */ u8 accel[4];
    /* 0x16C */ s32 unk_16C;
    /* 0x170 */ s32 unk_170;
    /* 0x174 */ u8 unk_174[4];
    /* 0x178 */ f32 unk_178;
    /* 0x17C */ u8 unk_17C[4];
    /* 0x180 */ s32 unk_180;
    /* 0x184 */ s32 unk_184;
    /* 0x188 */ s32 unk_188;
};

/* Used by ride_group_above_minimum. */
struct RideGroupAboveMinimumVars {
    /* 0x00 */ u8 unk_00[0xe4];
    /* 0xE4 */ s32 unk_E4;
    /* 0xE8 */ s32 unk_E8;
};

/* Used by ride_particles_draw. */
struct RideParticlesVars {
    /* 0x000 */ u8 unk_00[0x13c];
    /* 0x13C */ void *node;
};

/* Used by sparkle_vanish_moby_update. */
struct SparkleVanishMobyVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 period;
    /* 0x2C */ s32 timer;
};

#endif
