#ifndef STRUCTS_VIDCOMIC_2_RECORDS_H
#define STRUCTS_VIDCOMIC_2_RECORDS_H

/* Records that the vidcomic 2 code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by vidcomic_blob_common_update. */
struct VidcomicBlobHit {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ void *source;
    /* 0x24 */ u8 unk_24[8];
    /* 0x2C */ f32 damage;
};

/* Used by vidcomic_blob_goo_particle_update. */
struct VidcomicBlobGooRecord {
    /* 0x00 */ struct Moby *owner;
    /* 0x04 */ s32 active;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ u8 unk_0E;
    /* 0x0F */ u8 unk_0F[1];
    /* 0x10 */ f32 position_x;
    /* 0x14 */ f32 position_z;
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ struct Moby *hit_moby;
};

/* Used by vidcomic_blob_goo_particle_update. */
struct VidcomicBlobGooRecord2 {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03[1];
    /* 0x04 */ s32 color_4;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09[1];
    /* 0x0A */ s16 frames_left;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ vu0_v4 color_10;
};

/* Used by vidcomic_spitter_init. */
struct VidcomicSpitterRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ u8 unk_16[0xa];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 unk_24;
    /* 0x25 */ u8 unk_25[0x2b];
    /* 0x50 */ u8 motion[0x30];
    /* 0x80 */ vu0_v4 unk_80;
    /* 0x90 */ u8 unk_90[0x10];
    /* 0xA0 */ s32 lim;
    /* 0xA4 */ s32 unk_A4;
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ s32 unk_AC;
    /* 0xB0 */ u8 unk_B0[4];
    /* 0xB4 */ f32 unk_B4;
    /* 0xB8 */ f32 unk_B8;
    /* 0xBC */ f32 unk_BC;
    /* 0xC0 */ s32 unk_C0;
    /* 0xC4 */ s32 unk_C4;
};

/* Used by vidcomic_spitter_streak_particle_update. */
struct VidcomicSpitterStreakRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 color;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s32 color2;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
};

/* Used by vidcomic_spitter_streak_particle_update. */
struct VidcomicSpitterStreakRecord2 {
    /* 0x00 */ struct Moby *owner;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ f32 unk_0C;
};

/* Used by vidcomic_spitter_take_hits. */
struct VidcomicSpitterTakeHit {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 unk_14[0xc];
    /* 0x20 */ void *unk_20;
    /* 0x24 */ u8 unk_24[8];
    /* 0x2C */ f32 damage;
};

/* Used by vidcomic_blob_goal_x. */
struct VidcomicBlobGoalXCollision {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ void *hit_moby;
    /* 0x1C */ u8 unk_1C[0x4];
    /* 0x20 */ f32 unk_20;
};

/* Used by vidcomic_breakable_update. */
struct VidcomicBreakableRecord {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ void *unk_20;
    /* 0x24 */ u8 unk_24[0x8];
    /* 0x2C */ f32 unk_2C;
};

/* Used by vidcomic_breakable_update_l33. */
struct VidcomicBreakableUpdateL33Damage {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ void *unk_20;
    /* 0x24 */ u8 unk_24[0x8];
    /* 0x2C */ f32 unk_2C;
};

/* Used by vidcomic_camera_update_l33. */
struct VidcomicCameraUpdateL33Cam {
    /* 0x00 */ u8 unk_00[0xb0];
    /* 0xB0 */ f32 unk_B0;
    /* 0xB4 */ f32 unk_B4;
};

#endif
