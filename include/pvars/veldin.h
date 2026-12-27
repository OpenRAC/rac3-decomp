#ifndef PVARS_VELDIN_H
#define PVARS_VELDIN_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the veldin code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by carrier_destroy. */
struct CarrierDestroyVars {
    /* 0x000 */ u8 unk_00[0x2e0];
    /* 0x2E0 */ s32 unk_2E0;
    /* 0x2E4 */ s32 moby_group_index;
    /* 0x2E8 */ u8 unk_2E8[0x4c];
    /* 0x334 */ s32 sound_slot;
};

/* Used by carrier_fire_shot. */
struct CarrierFireShotVars {
    /* 0x000 */ u8 unk_00[0x44];
    /* 0x044 */ u8 unk_44;
    /* 0x045 */ u8 unk_45[0x30f];
    /* 0x354 */ s32 unk_354;
};

/* Used by func_L01_00361880. */
struct ClassL01_00361880Vars {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ u8 unk_10[0x30];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 unk_44[4];
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ u8 unk_4C[4];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
};

/* Used by func_L01_003D4768. */
struct ClassL01_003d4768Vars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ u16 unk_20;
    /* 0x22 */ u16 unk_22;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 curve;
};

/* Used by func_L01_003DE3A8. */
struct ClassL01_003de3a8Vars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ s16 unk_20;
    /* 0x22 */ u8 unk_22[6];
    /* 0x28 */ s32 curve;
};

/* Used by qwack_beam_target. */
struct QwackBeamTargetVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ void *unk_10;
};

/* Used by small_carrier_fire_shot. */
struct SmallCarrierFireShotVars {
    /* 0x00 */ u8 unk_00[0x44];
    /* 0x44 */ u8 unk_44;
};

/* Used by tyhrranoid_two_eyed_copy_spawn_settings, tyhrranoid_two_eyed_die and 4 more. */
struct TyhrranoidTwoEyedVars {
    /* 0x000 */ u8 unk_00[0x10];
    /* 0x010 */ f32 unk_10;
    /* 0x014 */ u8 unk_14[0x4];
    /* 0x018 */ f32 unk_18;
    /* 0x01C */ u8 unk_1C[0x14];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 full_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x14];
    /* 0x098 */ f32 unk_98;
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ u8 unk_A4[0x74];
    /* 0x118 */ f32 unk_118;
    /* 0x11C */ u8 unk_11C[0x4];
    /* 0x120 */ f32 unk_120;
    /* 0x124 */ u8 unk_124[0x3C];
    /* 0x160 */ u8 unk_160[0x10];
    /* 0x170 */ u8 unk_170;
    /* 0x171 */ u8 unk_171[5];
    /* 0x176 */ u8 unk_176;
    /* 0x177 */ u8 unk_177[5];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ f32 unk_184;
    /* 0x188 */ f32 unk_188;
    /* 0x18C */ f32 unk_18C;
    /* 0x190 */ f32 unk_190;
    /* 0x194 */ f32 unk_194;
    /* 0x198 */ u8 unk_198[4];
    /* 0x19C */ f32 unk_19C;
    /* 0x1A0 */ f32 unk_1A0;
    /* 0x1A4 */ u8 unk_1A4[4];
    /* 0x1A8 */ u8 unk_1A8;
    /* 0x1A9 */ u8 unk_1A9[0xF];
    /* 0x1B8 */ f32 unk_1B8;
    /* 0x1BC */ f32 unk_1BC;
    /* 0x1C0 */ u8 unk_1C0[0x12];
    /* 0x1D2 */ u8 unk_1D2;
    /* 0x1D3 */ u8 unk_1D3;
    /* 0x1D4 */ u8 unk_1D4[3];
    /* 0x1D7 */ u8 unk_1D7;
    /* 0x1D8 */ u8 unk_1D8;
    /* 0x1D9 */ u8 unk_1D9;
    /* 0x1DA */ u8 unk_1DA;
    /* 0x1DB */ u8 unk_1DB;
    /* 0x1DC */ u8 unk_1DC[0x34];
    /* 0x210 */ f32 full_210;
    /* 0x214 */ u8 unk_214[0xC];
    /* 0x220 */ f32 unk_220;
    /* 0x224 */ f32 unk_224;
    /* 0x228 */ f32 unk_228;
    /* 0x22C */ u8 unk_22C[0x4];
    /* 0x230 */ u8 *unk_230;
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0xA];
    /* 0x240 */ void *unk_240;
    /* 0x244 */ u8 unk_244[0xc];
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ u8 unk_254[0xa];
    /* 0x25E */ u8 unk_25E;
    /* 0x25F */ u8 unk_25F;
    /* 0x260 */ u8 layer[0x80];
    /* 0x2E0 */ s32 zone_2E0;
    /* 0x2E4 */ f32 position_2E4;
    /* 0x2E8 */ s32 zone_2E8;
    /* 0x2EC */ f32 position_2EC;
    /* 0x2F0 */ s32 timer_2F0;
    /* 0x2F4 */ s16 timer_2F4;
    /* 0x2F6 */ s16 unk_2F6;
    /* 0x2F8 */ s32 unk_2F8;
    /* 0x2FC */ u8 unk_2FC[4];
    /* 0x300 */ vu0_v4 position;
    /* 0x310 */ s32 unk_310;
    /* 0x314 */ f32 unk_314;
    /* 0x318 */ f32 unk_318;
    /* 0x31C */ u8 unk_31C[4];
    /* 0x320 */ vu0_v4 ignore_hero_state;
    /* 0x330 */ f32 unk_330;
    /* 0x334 */ f32 unk_334;
    /* 0x338 */ u8 unk_338[0x8];
    /* 0x340 */ s32 unk_340;
    /* 0x344 */ s32 linked_index;
    /* 0x348 */ s32 unk_348;
    /* 0x34C */ s32 unk_34C;
    /* 0x350 */ s32 unk_350;
    /* 0x354 */ u8 *unk_354;
    /* 0x358 */ f32 unk_358;
    /* 0x35C */ s32 unk_35C;
    /* 0x360 */ void *unk_360;
    /* 0x364 */ s32 unk_364;
    /* 0x368 */ s32 unk_368;
    /* 0x36C */ s32 unk_36C[1];
    /* 0x370 */ u8 unk_370[0x40];
    /* 0x3B0 */ s32 unk_3B0;
    /* 0x3B4 */ u8 unk_3B4[0x3C];
    /* 0x3F0 */ u8 unk_3F0[0x30];
    /* 0x420 */ u8 unk_420;
    /* 0x421 */ u8 unk_421[0x2F];
    /* 0x450 */ u8 *unk_450;
    /* 0x454 */ s32 unk_454;
    /* 0x458 */ s32 unk_458;
};

/* Used by tyhrranoid_two_eyed_forget_launcher. */
struct TyhrranoidTwoEyedForgetLauncherVars {
    /* 0x000 */ u8 unk_00[0x354];
    /* 0x354 */ s32 unk_354;
};

/* Used by veldin_events_update. */
struct VeldinEventsVars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 moby_group_index;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 flag;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 record_index;
    /* 0x38 */ s16 timer_38;
    /* 0x3A */ s16 timer_3A;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
};

/* Used by veldin_moby_copy_spawner_settings. */
struct VeldinMobyCopySpawnerSettingsVars {
    /* 0x000 */ u8 unk_00[0x2f0];
    /* 0x2F0 */ s32 unk_2F0;
    /* 0x2F4 */ f32 unk_2F4;
    /* 0x2F8 */ s32 unk_2F8;
    /* 0x2FC */ u8 unk_2FC[0x24];
    /* 0x320 */ s32 unk_320;
    /* 0x324 */ u8 unk_324[0x10];
    /* 0x334 */ f32 unk_334;
    /* 0x338 */ f32 unk_338;
};

#endif
