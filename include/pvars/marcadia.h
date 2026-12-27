#ifndef PVARS_MARCADIA_H
#define PVARS_MARCADIA_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the marcadia code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by beam_follower_find_target, beam_follower_init and beam_follower_update. */
struct BeamFollowerVars {
    /* 0x000 */ u8 unk_00[0x64];
    /* 0x064 */ f32 unk_64;
    /* 0x068 */ u8 unk_68[0x64];
    /* 0x0CC */ s32 unk_CC;
    /* 0x0D0 */ u8 unk_D0[0x50];
    /* 0x120 */ s32 group;
    /* 0x124 */ s32 unk_124;
    /* 0x128 */ s32 cuboid_index;
    /* 0x12C */ void *receiver;
    /* 0x130 */ s32 timer;
    /* 0x134 */ u8 speed[4];
    /* 0x138 */ u8 angle[4];
    /* 0x13C */ s32 unk_13C;
    /* 0x140 */ u8 joint_mod[0x40];
    /* 0x180 */ u8 links[0x140];
    /* 0x2C0 */ vu0_v4 goal;
    /* 0x2D0 */ vu0_v4 facing;
    /* 0x2E0 */ vu0_v4 position;
    /* 0x2F0 */ vu0_v4 rotation;
    /* 0x300 */ s32 unk_300;
    /* 0x304 */ s32 zone;
};

/* Used by marcadia_gift_character_update. */
struct MarcadiaGiftCharacterVars {
    /* 0x000 */ struct SpringJointLayer head;
    /* 0x080 */ struct SpringJointLayer body;
    /* 0x100 */ vu0_q look_point; /* what he looks at while the hero is not near */
    /* 0x110 */ u8 unk_110[4];
    /* 0x114 */ s32 hero_look_timer; /* he looks at the hero while it runs */
    /* 0x118 */ s32 look_timer; /* frames until he looks somewhere else */
    /* 0x11C */ s32 idle_timer; /* frames until sequence 5 is played */
    /* 0x120 */ u8 unk_120[4];
    /* 0x124 */ void *progress_flag; /* set when the gift was given */
    /* 0x128 */ s32 trigger_moby; /* the index of the moby that is triggered then */
};

/* Used by energy_tube_draw and energy_tube_update. */
struct EnergyTubeVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ f32 angle;
};

/* Used by func_L04_003DE410. */
struct ClassL04_003de410Vars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ u8 unk_34[0x9c];
    /* 0x0D0 */ struct HitReaction reaction;
    /* 0x190 */ u8 unk_190[0x14];
    /* 0x1A4 */ f32 slew;
    /* 0x1A8 */ f32 accel;
    /* 0x1AC */ f32 top;
    /* 0x1B0 */ u8 unk_1B0[8];
    /* 0x1B8 */ f32 unk_1B8;
    /* 0x1BC */ u8 unk_1BC[0xc];
    /* 0x1C8 */ s32 unk_1C8;
    /* 0x1CC */ u8 unk_1CC[0x14];
    /* 0x1E0 */ vu0_v4 unk_1E0;
    /* 0x1F0 */ u8 unk_1F0[0x28];
    /* 0x218 */ s32 unk_218;
    /* 0x21C */ s32 unk_21C;
    /* 0x220 */ s32 unk_220;
    /* 0x224 */ u8 unk_224[0xc];
    /* 0x230 */ vu0_v4 unk_230;
    /* 0x240 */ f32 unk_240;
    /* 0x244 */ u8 unk_244[0x24];
    /* 0x268 */ s32 unk_268;
    /* 0x26C */ u8 unk_26C[0x208];
    /* 0x474 */ f32 rotation_z;
    /* 0x478 */ f32 unk_478;
    /* 0x47C */ s32 ticks;
    /* 0x480 */ u8 unk_480[4];
    /* 0x484 */ f32 unk_484;
    /* 0x488 */ u8 unk_488[8];
    /* 0x490 */ u8 unk_490;
    /* 0x491 */ u8 unk_491[0xf];
    /* 0x4A0 */ vu0_v4 unk_4A0;
    /* 0x4B0 */ u8 unk_4B0[0x88];
    /* 0x538 */ f32 unk_538;
    /* 0x53C */ u8 unk_53C[0x14];
    /* 0x550 */ struct Moby *owner;
    /* 0x554 */ s32 unk_554;
    /* 0x558 */ u8 unk_558;
    /* 0x559 */ u8 unk_559;
    /* 0x55A */ u8 unk_55A[2];
    /* 0x55C */ s32 unk_55C;
};

/* Used by galactic_ranger_solo_copy_settings, galactic_ranger_solo_hover and 10 more. */
struct GalacticRangerSoloVars {
    /* 0x000 */ void *damage_record;
    /* 0x004 */ u8 unk_04[0x1c];
    /* 0x020 */ void *bangles;
    /* 0x024 */ u8 unk_24[0xc];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x18];
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ u8 unk_A4[4];
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ u8 unk_AC[0x14];
    /* 0x0C0 */ vu0_v4 unk_C0;
    /* 0x0D0 */ u8 unk_D0[0x28];
    /* 0x0F8 */ s32 unk_F8;
    /* 0x0FC */ s32 unk_FC;
    /* 0x100 */ f32 ground_z;
    /* 0x104 */ u8 unk_104[0xc];
    /* 0x110 */ vu0_v4 unk_110;
    /* 0x120 */ u8 unk_120[0x28];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ u8 unk_14C[0x14];
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ vu0_v4 jittered_target;
    /* 0x230 */ s32 unk_230;
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0xa];
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ u8 unk_244[0xa];
    /* 0x24E */ u8 unk_24E;
    /* 0x24F */ u8 unk_24F;
    /* 0x250 */ u8 unk_250[0x80];
    /* 0x2D0 */ vu0_v4 position;
    /* 0x2E0 */ s32 zone_2E0;
    /* 0x2E4 */ f32 scale_2E4;
    /* 0x2E8 */ s32 zone_2E8;
    /* 0x2EC */ f32 scale_2EC;
    /* 0x2F0 */ s32 timer_2F0;
    /* 0x2F4 */ s32 timer_2F4;
    /* 0x2F8 */ s32 unk_2F8;
    /* 0x2FC */ s32 unk_2FC;
    /* 0x300 */ void *torso;
    /* 0x304 */ s32 cuboid_index;
    /* 0x308 */ s32 cuboid_index2;
    /* 0x30C */ s16 unk_30C;
    /* 0x30E */ s16 unk_30E;
    /* 0x310 */ f32 leave_distance;
    /* 0x314 */ f32 yaw;
    /* 0x318 */ f32 angle;
    /* 0x31C */ f32 unk_31C;
};

/* Used by item_presentation_pickup_update and item_presentation_start. */
struct ItemPresentationVars {
    /* 0x00 */ vu0_v4 position;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ f32 angle;
    /* 0x18 */ s16 timer;
};

/* Used by laser_l04_beam_trace. */
struct LaserBeamTraceL04Vars {
    /* 0x000 */ u8 unk_00[0x12c];
    /* 0x12C */ void *tgt;
    /* 0x130 */ u8 unk_130[0xc];
    /* 0x13C */ s32 unk_13C;
};

/* Used by light_bridge_chime. */
struct LightBridgeChimeVars {
    /* 0x00 */ u8 unk_00[0x8c];
    /* 0x8C */ f32 off_blend;
};

/* Used by light_bridge_swing_step. */
struct LightBridgeSwingStepVars {
    /* 0x00 */ u8 unk_00[0x78];
    /* 0x78 */ f32 swing_speed;
};

/* Used by marcadia_help_director_update. */
struct MarcadiaHelpDirectorVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x10];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[4];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 counter;
    /* 0x38 */ struct Moby *unk_38;
    /* 0x3C */ u8 unk_3C[8];
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 flag;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 track_60;
    /* 0x64 */ s32 track_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ s32 moby_group_index;
    /* 0x74 */ s32 unk_74;
};

/* Used by sparking_breakable_throw_sparks and sparking_breakable_update. */
struct SparkingBreakableVars {
    /* 0x00 */ s32 timer;
};

#endif
