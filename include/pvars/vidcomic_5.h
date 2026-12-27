#ifndef PVARS_VIDCOMIC_5_H
#define PVARS_VIDCOMIC_5_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the vidcomic 5 code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by vidcomic_announcer_play_next and vidcomic_l35_announcer_init. */
struct VidcomicAnnouncerVars {
    /* 0x00 */ s32 snd_0;
    /* 0x04 */ s32 snd_4;
    /* 0x08 */ s32 snd_8;
    /* 0x0C */ s32 snd_C;
    /* 0x10 */ s32 snd_10;
    /* 0x14 */ s32 snd_14;
    /* 0x18 */ s32 snd_18;
    /* 0x1C */ s32 snd_1C;
    /* 0x20 */ s32 snd_20;
    /* 0x24 */ s32 snd_24;
    /* 0x28 */ s32 snd_28;
    /* 0x2C */ s32 snd_2C;
    /* 0x30 */ s32 snd_30;
    /* 0x34 */ s32 snd_34;
    /* 0x38 */ s32 snd_38;
    /* 0x3C */ u8 unk_3C[4];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 state;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ s32 unk_7C;
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ s32 unk_84;
};

/* Used by vidcomic_block_dispose, vidcomic_block_init and 3 more. */
struct VidcomicBlockVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ u8 unk_30[0x40];
    /* 0x70 */ struct ColourPulse pulse;
    /* 0x80 */ vu0_v4 axis;
    /* 0x90 */ s32 timer2;
    /* 0x94 */ f32 unk_94;
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ s32 timer;
    /* 0xA0 */ s32 linked_index;
    /* 0xA4 */ void *moby;
    /* 0xA8 */ u8 unk_A8[8];
    /* 0xB0 */ s32 timer3;
    /* 0xB4 */ f32 fraction;
};

/* Used by vidcomic_hazard_area_settings, vidcomic_hazard_init and 2 more. */
struct VidcomicHazardL35Vars {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ s32 zone;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ f32 height;
    /* 0x4C */ u8 unk_4C[8];
    /* 0x54 */ f32 start_height;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 cuboid_index;
    /* 0x60 */ void *unk_60;
    /* 0x64 */ s32 vidcomic_spline_index;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ s32 vidcomic_moby_base_index;
};

/* Used by vidcomic_hazard_build_surface and vidcomic_hazard_rise. */
struct VidcomicHazardVars {
    /* 0x00 */ u8 unk_00[0x48];
    /* 0x48 */ f32 height;
    /* 0x4C */ u8 unk_4C[4];
    /* 0x50 */ f32 max_height;
    /* 0x54 */ u8 unk_54[4];
    /* 0x58 */ f32 rise;
    /* 0x5C */ u8 unk_5C[0x14];
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ s32 unk_74;
};

/* Used by vidcomic_hazard_raise_entries. */
struct VidcomicHazardRaiseEntriesVars {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 unk_20;
};

/* Used by vidcomic_rocket_shooter_flinch, vidcomic_rocket_shooter_init_attacks and 8 more. */
struct VidcomicL35Vars {
    /* 0x000 */ f32 unk_00;
    /* 0x004 */ u8 unk_04[0x3c];
    /* 0x040 */ struct ColourPulse pulse;
    /* 0x050 */ struct SpringJointLayer layer;
    /* 0x0D0 */ vu0_v4 motion;
    /* 0x0E0 */ s32 velocity;
    /* 0x0E4 */ u8 unk_E4[0x10];
    /* 0x0F4 */ s32 timer_F4;
    /* 0x0F8 */ s32 timer_F8;
    /* 0x0FC */ u8 unk_FC[0x84];
    /* 0x180 */ s32 attack;
    /* 0x184 */ s32 unk_184;
    /* 0x188 */ s32 attack_count;
    /* 0x18C */ s32 zone;
    /* 0x190 */ f32 unk_190;
    /* 0x194 */ s32 unk_194;
    /* 0x198 */ s32 timer_198;
    /* 0x19C */ s32 timer_19C;
    /* 0x1A0 */ s32 rate;
};

/* Used by vidcomic_rocket_spawn and vidcomic_rocket_update. */
struct VidcomicRocketVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 push;
    /* 0x20 */ f32 angle;
    /* 0x24 */ s32 timer;
    /* 0x28 */ s32 unk_28;
};

#endif
