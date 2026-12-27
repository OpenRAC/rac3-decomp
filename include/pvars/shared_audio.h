#ifndef PVARS_SHARED_AUDIO_H
#define PVARS_SHARED_AUDIO_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the shared audio code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by func_L01_00305970, lava_gun_update and 4 more. */
struct LavaVars {
    /* 0x00 */ vu0_v4 from;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x14];
    /* 0x34 */ s32 entity_slot;
    /* 0x38 */ s32 sound_slot;
    /* 0x3C */ s32 next_point;
    /* 0x40 */ s32 ring_full;
    /* 0x44 */ s32 point_count;
    /* 0x48 */ s32 newest_point;
    /* 0x4C */ u8 unk_4C[4];
    /* 0x50 */ f32 strength;
    /* 0x54 */ s32 strength_rate;
    /* 0x58 */ f32 scroll_1;
    /* 0x5C */ f32 scroll_2;
    /* 0x60 */ s32 frames_held;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 sound_cooldown;
};

/* Used by func_L39_00524380, lava_l39_gun_update and 6 more. */
struct LavaStreamVars {
    /* 0x00 */ vu0_v4 from;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ s32 sound_slot;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 cooldown;
    /* 0x2C */ void *ratchet;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 count;
    /* 0x38 */ s32 index;
    /* 0x3C */ u8 unk_3C[4];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ s32 rate;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ void *unk_58;
    /* 0x5C */ void *shots;
    /* 0x60 */ void *unk_60;
};

/* Used by func_L39_005247C0, lava_gun_draw and 2 more. */
struct LavaGunVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 pos[0x1c];
    /* 0x2C */ void *player;
    /* 0x30 */ u8 unk_30[4];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u8 unk_3C[4];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ u8 unk_44[4];
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ u8 unk_50[0xc];
    /* 0x5C */ void *unk_5C;
    /* 0x60 */ s32 unk_60;
};

#endif
