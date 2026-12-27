#ifndef PVARS_VIDCOMIC_2_H
#define PVARS_VIDCOMIC_2_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the vidcomic 2 code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by explode, vidcomic_glob_bounce_update and 4 more. */
struct VidcomicGlobVars {
    /* 0x00 */ vu0_v4 vector;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ void *unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s32 handle;
    /* 0x28 */ f32 angle;
    /* 0x2C */ f32 speed_scale;
    /* 0x30 */ f32 gravity;
    /* 0x34 */ s32 max_count;
    /* 0x38 */ s32 min_count;
    /* 0x3C */ s32 split_class;
    /* 0x40 */ f32 radius;
    /* 0x44 */ f32 size;
    /* 0x48 */ f32 spread;
};

/* Used by vidcomic2_spawner_init_l33. */
struct Vidcomic2SpawnerVars {
    /* 0x000 */ u8 unk_00[0x190];
    /* 0x190 */ s32 unk_190;
    /* 0x194 */ s32 unk_194;
    /* 0x198 */ s32 unk_198;
    /* 0x19C */ u8 unk_19C[4];
    /* 0x1A0 */ s32 unk_1A0;
    /* 0x1A4 */ u8 unk_1A4;
    /* 0x1A5 */ u8 unk_1A5;
};

/* Used by vidcomic_blob_common_update, vidcomic_blob_goal_x and 5 more. */
struct VidcomicBlobVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ u8 unk_06[0xe];
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15[0x2b];
    /* 0x40 */ struct ColourPulse pulse;
    /* 0x50 */ u8 motion[0x10];
    /* 0x60 */ vu0_v4 unk_60;
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ s32 timer_74;
    /* 0x78 */ u8 unk_78[8];
    /* 0x80 */ vu0_v4 edge;
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ s32 trigger_moby_index;
    /* 0x9C */ s32 jump_cuboid;
    /* 0xA0 */ s32 wake_cuboid;
    /* 0xA4 */ s32 unk_A4;
    /* 0xA8 */ s32 timer_A8;
    /* 0xAC */ s32 unk_AC;
    /* 0xB0 */ s32 timer_B0;
    /* 0xB4 */ f32 unk_B4;
    /* 0xB8 */ f32 unk_B8;
    /* 0xBC */ f32 unk_BC;
    /* 0xC0 */ f32 unk_C0;
};

/* Used by vidcomic_breakable_update_l33. */
struct VidcomicBreakableVars {
    /* 0x00 */ s32 intact_class;
    /* 0x04 */ s32 broken_class;
    /* 0x08 */ s32 breaks_on_hit;
};

/* Used by vidcomic_narrator_init, vidcomic_narrator_request_line and
   vidcomic_narrator_watch_stream. */
struct VidcomicNarratorVars {
    /* 0x00 */ s32 cuboid_line;
    /* 0x04 */ s32 first_line;
    /* 0x08 */ s32 count_line;
    /* 0x0C */ u8 unk_0C[0x14];
    /* 0x20 */ s32 cuboid;
    /* 0x24 */ s32 last_count;
    /* 0x28 */ s32 line_pending;
};

/* Used by vidcomic_spitter_init, vidcomic_spitter_spray_particle_update and
   vidcomic_spitter_streak_particle_update. */
struct VidcomicSpitterVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ u8 unk_16[0xa];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 damage;
    /* 0x25 */ u8 unk_25[0x2b];
    /* 0x50 */ u8 motion[0x30];
    /* 0x80 */ vu0_v4 unk_80;
    /* 0x90 */ u8 unk_90[0x10];
    /* 0xA0 */ f32 minimum;
    /* 0xA4 */ s32 unk_A4;
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ s32 unk_AC;
    /* 0xB0 */ s32 unk_B0;
    /* 0xB4 */ f32 unk_B4;
    /* 0xB8 */ f32 unk_B8;
    /* 0xBC */ f32 unk_BC;
    /* 0xC0 */ s32 unk_C0;
    /* 0xC4 */ s32 unk_C4;
};

#endif
