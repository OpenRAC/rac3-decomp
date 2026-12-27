#ifndef STRUCTS_VIDCOMIC_3_RECORDS_H
#define STRUCTS_VIDCOMIC_3_RECORDS_H

/* Records that the vidcomic 3 code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by vidcomic_gunner_take_hit. */
struct VidcomicGunnerTakeRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ void *attacker;
    /* 0x24 */ u8 unk_24[8];
    /* 0x2C */ f32 unk_2C;
};

/* Used by vidcomic_launcher_update. */
struct VidcomicLauncherRecord {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[8];
    /* 0x0C */ f32 shot_speed;
    /* 0x10 */ u8 unk_10[0x58];
    /* 0x68 */ void *unk_68;
};

/* Used by vidcomic_narrator_reset_l34. */
struct VidcomicNarratorResetVars {
    /* 0x00 */ u8 unk_00[0x60];
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ s32 unk_7C;
    /* 0x80 */ s32 unk_80;
};

/* Used by vidcomic_gunner_take_hit. */
struct VidcomicGunnerTakeHitRecord {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ void *unk_20;
    /* 0x24 */ u8 unk_24[0x8];
    /* 0x2C */ f32 unk_2C;
};

/* Used by vidcomic_gunship_spawner_update. */
struct VidcomicGunshipSpawnerRecord {
    /* 0x00 */ u8 unk_00[0x28];
    /* 0x28 */ void *unk_28;
    /* 0x2C */ u8 unk_2C[0x7e];
    /* 0xAA */ s16 unk_AA;
};

/* Used by vidcomic_flying_bomber_update. */
struct VidcomicFlyingBomberModel {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 unk_14[0x30];
    /* 0x44 */ u16 unk_44;
};

#endif
