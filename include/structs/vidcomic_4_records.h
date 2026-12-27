#ifndef STRUCTS_VIDCOMIC_4_RECORDS_H
#define STRUCTS_VIDCOMIC_4_RECORDS_H

/* Records that the vidcomic 4 code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by ride_platform_smoke_particle_update. */
struct RidePlatformSmokeRecord {
    /* 0x00 */ struct Moby *moby;
    /* 0x04 */ void *emitter;
    /* 0x08 */ s16 total;
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ u8 unk_0D[1];
    /* 0x0E */ u16 spin;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ s32 color;
    /* 0x1C */ s32 color2;
};

/* Used by ride_platform_smoke_particle_update. */
struct RidePlatformSmokeRecord2 {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 color;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09[1];
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ vu0_v4 unk_10;
};

/* Used by vidcomic4_ring_boss_arc_particle_update and vidcomic4_ring_boss_particle_update. */
struct Vidcomic4RingBossParams {
    /* 0x00 */ void *owner;
    /* 0x04 */ u8 unk_04[0x4];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u16 bits;
};

/* Used by vidcomic4_ring_boss_glow_particle_update. */
struct Vidcomic4RingBossRecord {
    /* 0x00 */ void *moby;
    /* 0x04 */ s32 active;
    /* 0x08 */ s16 total;
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ s16 orbiter_index;
    /* 0x0E */ u8 unk_0E;
    /* 0x0F */ u8 unk_0F[9];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ f32 unk_1C;
};

/* Used by vidcomic4_ring_boss_particle_update. */
struct Vidcomic4RingBossRecord2 {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ s32 color;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 point;
};

/* Used by vidcomic4_ring_boss_set_orbiter_mode. */
struct Vidcomic4RingBossOrbiterVars {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ u8 unk_30[0x1c];
    /* 0x4C */ s32 mode;
    /* 0x50 */ u8 unk_50[0xc];
    /* 0x5C */ f32 unk_5C;
};

/* Used by ride_platform_damage_particle_update. */
struct RidePlatformDamageParticleInfo {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ void *emitter;
    /* 0x08 */ s16 total;
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ u8 unk_0C[0x2];
    /* 0x0E */ u16 unk_0E;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ s32 unk_18;
};

/* Used by ride_platform_smoke_particle_update. */
struct RidePlatformSmokeParticleRecord {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[0x8];
    /* 0x24 */ f32 unk_24;
};

/* Used by vidcomic4_boss_state_jump. */
struct Vidcomic4BossStateJumpVars {
    /* 0x000 */ u8 unk_00[0x90];
    /* 0x090 */ f32 velocity_x;
    /* 0x094 */ u8 unk_94[0x4];
    /* 0x098 */ f32 z_speed;
    /* 0x09C */ u8 unk_9C[0x44];
    /* 0x0E0 */ f32 unk_E0;
    /* 0x0E4 */ u8 unk_E4[0x2c];
    /* 0x110 */ s32 unk_110;
    /* 0x114 */ u8 unk_114[0xc];
    /* 0x120 */ s32 unk_120;
};

/* Used by vidcomic4_boss_update_common. */
struct Vidcomic4BossUpdateCommonHit {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 unk_14[0xc];
    /* 0x20 */ void *unk_20;
    /* 0x24 */ u8 unk_24[0x8];
    /* 0x2C */ f32 unk_2C;
};

/* Used by vidcomic4_boss_update_common. */
struct Vidcomic4BossUpdateCommonVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ u8 unk_34[0x43];
    /* 0x077 */ u8 unk_77;
    /* 0x078 */ u8 unk_78[0x20];
    /* 0x098 */ f32 unk_98;
    /* 0x09C */ u8 unk_9C[0x8];
    /* 0x0A4 */ s32 unk_A4;
    /* 0x0A8 */ u8 unk_A8[0x4c];
    /* 0x0F4 */ s32 unk_F4;
    /* 0x0F8 */ s32 unk_F8;
    /* 0x0FC */ u8 unk_FC[0x10];
    /* 0x10C */ s32 unk_10C;
    /* 0x110 */ u8 unk_110[0x14];
    /* 0x124 */ s32 unk_124;
    /* 0x128 */ s32 unk_128;
    /* 0x12C */ u8 unk_12C[0x3c];
    /* 0x168 */ void *unk_168;
    /* 0x16C */ u8 unk_16C[0x8];
    /* 0x174 */ f32 unk_174;
    /* 0x178 */ f32 unk_178;
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ u8 unk_184[0x4];
    /* 0x188 */ void *pickup;
};

/* Used by vidcomic_l32_camera_update. */
struct VidcomicL32CameraCam {
    /* 0x00 */ u8 unk_00[0xb0];
    /* 0xB0 */ f32 unk_B0;
    /* 0xB4 */ f32 unk_B4;
};

/* Used by vidcomic4_boss_init. */
struct Vidcomic4BossRecord2 {
    /* 0x00 */ u8 unk_00[0x32];
    /* 0x32 */ u16 unk_32;
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x62];
    /* 0x98 */ s32 unk_98;
};

/* Used by vidcomic4_ring_boss_arc_particle_update. */
struct Vidcomic4RingBossArcParticleOrbiters {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x48];
    /* 0x68 */ void *unk_68;
};

#endif
