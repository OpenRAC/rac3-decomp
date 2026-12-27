#ifndef STRUCTS_VIDCOMIC_UNNAMED_RECORDS_H
#define STRUCTS_VIDCOMIC_UNNAMED_RECORDS_H

/* Records that the vidcomic unnamed code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by smoke_ring_spawn. */
struct SmokeRingParticleData {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 colour;
    /* 0x0B */ u8 unk_0B;
};

/* Used by vidcomic_bomber_burst. */
struct VidcomicBomberBurstParticleData {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
};

/* Used by vidcomic_camera_zone_position. */
struct VidcomicCameraZonePositionCam {
    /* 0x00 */ u8 unk_00[0xb0];
    /* 0xB0 */ f32 unk_B0;
    /* 0xB4 */ f32 unk_B4;
};

/* Used by vidcomic_leaping_boss_take_hits. */
struct VidcomicLeapingBossTakeHitsHit {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ void *attacker;
    /* 0x24 */ u8 unk_24[0x8];
    /* 0x2C */ f32 damage;
};

/* Used by vidcomic_turret_boss_take_hits. */
struct VidcomicTurretBossTakeHitsHit {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ void *attacker;
    /* 0x24 */ u8 unk_24[0x8];
    /* 0x2C */ f32 damage;
};

/* Used by vidcomic_turret_boss_update. */
struct VidcomicTurretBossData {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 unk_14[0x30];
    /* 0x44 */ u16 unk_44;
};

#endif
