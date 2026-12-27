#ifndef STRUCTS_MYLON_RECORDS_H
#define STRUCTS_MYLON_RECORDS_H

/* Records that the mylon code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by moby_l22_timed_smoke_emit. */
struct MobyTimedSmokeRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[0x75];
    /* 0x96 */ u16 unk_96;
};

/* Used by projectile_l22_impact_burst. */
struct ProjectileImpactBurstParticle {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[5];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 unk_0A;
};

/* Used by projectile_l22_impact_burst. */
struct ProjectileImpactBurstParticleData {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ f32 unk_1C;
};

/* Used by homing_projectile_spawn. */
struct HomingProjectileSpawnDamageRecord {
    /* 0x00 */ u8 unk_00[0xb];
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[0x12];
    /* 0x1E */ u16 unk_1E;
};

/* Used by laser_l22_beam_trace. */
struct LaserL22BeamTraceB68 {
    /* 0x000 */ u8 unk_00[0x12c];
    /* 0x12C */ void *unk_12C;
    /* 0x130 */ u8 unk_130[0xc];
    /* 0x13C */ s32 unk_13C;
};

/* Used by mylon_turret_red_flash_draw. */
struct MylonTurretRedFlashVars {
    /* 0x000 */ u8 unk_00[0x170];
    /* 0x170 */ s32 unk_170;
    /* 0x174 */ u8 unk_174[0x4];
    /* 0x178 */ s32 unk_178;
};

/* Used by floor_button_is_pressed_mylon. */
struct FloorButtonIsPressedMylonRecord {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x74];
    /* 0xAA */ s16 moby_class;
};

#endif
