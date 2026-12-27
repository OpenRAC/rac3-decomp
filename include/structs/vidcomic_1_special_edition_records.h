#ifndef STRUCTS_VIDCOMIC_1_SPECIAL_EDITION_RECORDS_H
#define STRUCTS_VIDCOMIC_1_SPECIAL_EDITION_RECORDS_H

/* Records that the vidcomic 1 special edition code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by vidcomic_boss_body_burst and vidcomic_boss_body_damage_update. */
struct VidcomicBossBodyHit {
    /* 0x00 */ vu0_v4 hit;
    /* 0x10 */ vu0_v4 push;
    /* 0x20 */ u8 unk_20[0xc];
    /* 0x2C */ f32 unk_2C;
};

/* Used by vidcomic_destructible_emitter_particle_update. */
struct VidcomicDestructibleEmitterRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09[1];
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ vu0_v4 position;
};

/* Used by vidcomic_destructible_emitter_particle_update. */
struct VidcomicDestructibleEmitterRecord2 {
    /* 0x00 */ void *owner;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ u8 unk_0C[2];
    /* 0x0E */ u8 unk_0E;
};

/* Used by vidcomic_holo_shield_particles. */
struct VidcomicHoloShieldParticle {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[0x28];
    /* 0x2C */ f32 unk_2C;
};

/* Used by vidcomic_body_grab_piece. */
struct VidcomicBodyGrabPiecePiecePvars {
    /* 0x00 */ u8 unk_00[0x46];
    /* 0x46 */ s16 unk_46;
    /* 0x48 */ u8 unk_48[0x14];
    /* 0x5C */ s32 unk_5C;
};

/* Used by vidcomic_l36_camera_update. */
struct VidcomicL36CameraCam {
    /* 0x00 */ u8 unk_00[0xb0];
    /* 0xB0 */ f32 unk_B0;
    /* 0xB4 */ f32 unk_B4;
};

/* Used by vidcomic_boss_damage_update and vidcomic_boss_pick_spot. */
struct VidcomicBossDamageVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 vidcomic_boss_bar_health;
    /* 0x034 */ u8 unk_34[0x3C];
    /* 0x070 */ u8 unk_70[0x40];
    /* 0x0B0 */ f32 unk_B0;
    /* 0x0B4 */ f32 unk_B4;
    /* 0x0B8 */ f32 unk_B8;
    /* 0x0BC */ u8 unk_BC[0x4];
    /* 0x0C0 */ f32 unk_C0;
    /* 0x0C4 */ u8 unk_C4[0x4];
    /* 0x0C8 */ f32 unk_C8;
    /* 0x0CC */ u8 unk_CC[0x8];
    /* 0x0D4 */ s32 unk_D4;
    /* 0x0D8 */ s32 unk_D8;
    /* 0x0DC */ s32 unk_DC;
    /* 0x0E0 */ u8 unk_E0[0x8];
    /* 0x0E8 */ s32 unk_E8;
    /* 0x0EC */ u8 unk_EC[0x28];
    /* 0x114 */ f32 unk_114;
    /* 0x118 */ f32 unk_118;
    /* 0x11C */ f32 unk_11C;
    /* 0x120 */ f32 unk_120;
};

/* Used by vidcomic_l36_boss_body_update. */
struct VidcomicL36BossBodyRecord {
    /* 0x00 */ u8 unk_00[0x68];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0x88];
    /* 0xF4 */ f32 angle;
};

/* Used by vidcomic_l36_boss_init. */
struct VidcomicL36BossPartnerPvars {
    /* 0x00 */ u8 unk_00[0x80];
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ f32 unk_88;
};

/* Used by vidcomic_l36_boss_init. */
struct VidcomicL36BossRecord2 {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 unk_34[0x4];
    /* 0x38 */ f32 unk_38;
};

/* Used by vidcomic_l36_boss_update. */
struct VidcomicL36BossRecord3 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 unk_14[0x10];
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ u8 unk_28[0x1c];
    /* 0x44 */ u16 unk_44;
};

/* Used by vidcomic_l36_boss_update. */
struct VidcomicL36BossRecord4 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x48];
    /* 0x68 */ void *unk_68;
};

/* Used by vidcomic_l36_boss_update. */
struct VidcomicL36BossRecord5 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x48];
    /* 0x68 */ void *unk_68;
};

/* Used by vidcomic_l36_boss_update. */
struct VidcomicL36BossRecord6 {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[0xc];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0xc];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x32];
    /* 0x68 */ void *partner_pvars;
    /* 0x6C */ u8 unk_6C[0x2c];
    /* 0x98 */ s32 collision;
};

/* Used by vidcomic_l36_boss_update. */
struct VidcomicL36BossRecord7 {
    /* 0x00 */ u8 unk_00[0x28];
    /* 0x28 */ void *unk_28;
    /* 0x2C */ u8 unk_2C[0x3c];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0x3e];
    /* 0xAA */ s16 unk_AA;
};

#endif
