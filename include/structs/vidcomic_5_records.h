#ifndef STRUCTS_VIDCOMIC_5_RECORDS_H
#define STRUCTS_VIDCOMIC_5_RECORDS_H

/* Records that the vidcomic 5 code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by vidcomic_hazard_init_us. */
struct VidcomicHazardRecord {
    /* 0x00 */ u8 unk_00[0x48];
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ u8 unk_4C[8];
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ void *unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ s32 vidcomic_moby_base_index;
};

/* Used by vidcomic_hazard_init_us. */
struct VidcomicHazardRecord2 {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31[1];
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ u8 unk_34[0x34];
    /* 0x68 */ void *unk_68;
};

/* Used by vidcomic_shooter_attack_level. */
struct VidcomicShooterAttackVars2 {
    /* 0x000 */ u8 unk_00[0xe0];
    /* 0x0E0 */ u8 velocity[0x18];
    /* 0x0F8 */ s32 timer_F8;
    /* 0x0FC */ u8 unk_FC[0x84];
    /* 0x180 */ s32 row_index;
    /* 0x184 */ u8 unk_184[4];
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ s32 zone;
    /* 0x190 */ u8 unk_190[8];
    /* 0x198 */ long timer_198;
};

/* Used by vidcomic_block_hit_sparks and vidcomic_block_intact_update. */
struct VidcomicBlockHitSparksHit {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ void *attacker;
    /* 0x24 */ u8 unk_24[0x8];
    /* 0x2C */ f32 unk_2C;
};

/* Used by vidcomic_breakable_block_update. */
struct VidcomicBreakableBlockTextures {
    /* 0x000 */ u8 unk_00[0xd4];
    /* 0x0D4 */ void *unk_D4;
    /* 0x0D8 */ u8 unk_D8[0x124];
    /* 0x1FC */ void *unk_1FC;
};

/* Used by vidcomic_camera_follow. */
struct VidcomicCameraFollowCam {
    /* 0x00 */ u8 unk_00[0xb0];
    /* 0xB0 */ f32 unk_B0;
    /* 0xB4 */ f32 unk_B4;
};

/* Used by vidcomic_hazard_area_settings. */
struct VidcomicHazardAreaSettingsSlot {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ u8 unk_04[0xC];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 unk_14[0xc];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 unk_24[0xc];
    /* 0x30 */ s32 unk_30;
};

/* Used by vidcomic_hazard_raise_entries. */
struct VidcomicHazardRaiseEntriesEntry {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[0x8];
    /* 0x14 */ s32 unk_14;
};

/* Used by vidcomic_shooter_attack_aimed. */
struct VidcomicShooterAttackAimedAction {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
};

/* Used by vidcomic_shooter_attack_aimed. */
struct VidcomicShooterAttackAimedVars {
    /* 0x000 */ u8 unk_00[0xb0];
    /* 0x0B0 */ f32 angle;
    /* 0x0B4 */ u8 unk_B4[0x44];
    /* 0x0F8 */ s32 unk_F8;
    /* 0x0FC */ u8 unk_FC[0x84];
    /* 0x180 */ s32 action_index;
    /* 0x184 */ u8 unk_184[0x4];
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ s32 zone;
    /* 0x190 */ f32 angle2;
    /* 0x194 */ u8 unk_194[0x4];
    /* 0x198 */ s32 unk_198;
    /* 0x19C */ s32 unk_19C;
};

/* Used by vidcomic_shooter_attack_level. */
struct VidcomicShooterAttackLevelAction {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
};

/* Used by vidcomic_shooter_attack_aimed. */
struct VidcomicShooterAttackAimedRecord {
    /* 0x000 */ u8 unk_00[0xb0];
    /* 0x0B0 */ f32 angle;
    /* 0x0B4 */ u8 unk_B4[0x44];
    /* 0x0F8 */ s32 unk_F8;
    /* 0x0FC */ u8 unk_FC[0x84];
    /* 0x180 */ s32 row_index;
    /* 0x184 */ u8 unk_184[0x4];
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ s32 zone;
    /* 0x190 */ f32 angle2;
    /* 0x194 */ u8 unk_194[0x4];
    /* 0x198 */ s32 unk_198;
    /* 0x19C */ s32 unk_19C;
};

/* Used by vidcomic_shooter_attack_aimed. */
struct VidcomicShooterAttackAimedRow {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
};

#endif
