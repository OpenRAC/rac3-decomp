#ifndef STRUCTS_AQUATOS_RECORDS_H
#define STRUCTS_AQUATOS_RECORDS_H

/* Records that the aquatos code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by aquatos_path_lift_update_us. */
struct AquatosPathLiftRecord {
    /* 0x00 */ u8 unk_00[0x88];
    /* 0x88 */ void *unk_88;
    /* 0x8C */ u8 unk_8C[0x24];
    /* 0xB0 */ f32 unk_B0;
    /* 0xB4 */ u8 unk_B4[0xc];
    /* 0xC0 */ s16 unk_C0;
};

/* Used by aquatos_path_lift_update_us. */
struct AquatosPathLiftRecord2 {
    /* 0x00 */ u8 unk_00[0x88];
    /* 0x88 */ void *unk_88;
    /* 0x8C */ u8 unk_8C[0x24];
    /* 0xB0 */ f32 unk_B0;
    /* 0xB4 */ u8 unk_B4[0xc];
    /* 0xC0 */ s16 unk_C0;
};

/* Used by aquatos_pod_update. */
struct AquatosPodRecord {
    /* 0x00 */ u8 unk_00[0x88];
    /* 0x88 */ void *unk_88;
    /* 0x8C */ u8 unk_8C[0x24];
    /* 0xB0 */ f32 unk_B0;
    /* 0xB4 */ u8 unk_B4[0xc];
    /* 0xC0 */ s16 unk_C0;
};

/* Used by aquatos_pod_update. */
struct AquatosPodRecord2 {
    /* 0x00 */ u8 unk_00[0x88];
    /* 0x88 */ void *unk_88;
    /* 0x8C */ u8 unk_8C[0x24];
    /* 0xB0 */ f32 unk_B0;
    /* 0xB4 */ u8 unk_B4[0xc];
    /* 0xC0 */ s16 unk_C0;
};

/* Used by aquatos_scripted_actor_update. */
struct AquatosScriptedActorRecord2 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x54];
    /* 0x74 */ f32 top;
    /* 0x78 */ u8 unk_78[0x80];
    /* 0xF8 */ f32 angle;
};

/* Used by hero_change_state_aquatos. */
struct HeroChangeStateComboRow4d {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
};

/* Used by hero_ground_material_update_us. */
struct HeroGroundMaterialRecord {
    /* 0x0000 */ u8 unk_00[0x1dc];
    /* 0x01DC */ s16 invulnerable_frames;
    /* 0x01DE */ u8 unk_1DE[0x15a];
    /* 0x0338 */ f32 ground_z;
    /* 0x033C */ u8 unk_33C[0x14];
    /* 0x0350 */ f32 water_height;
    /* 0x0354 */ u8 unk_354[0x18];
    /* 0x036C */ s16 frames_off_any;
    /* 0x036E */ u8 unk_36E[0x1108];
    /* 0x1476 */ u8 in_puddle;
    /* 0x1477 */ u8 unk_1477[5];
    /* 0x147C */ u8 unk_147C;
    /* 0x147D */ u8 unk_147D[0x114f];
    /* 0x25CC */ s32 state_type;
    /* 0x25D0 */ u8 unk_25D0[0x1a];
    /* 0x25EA */ u8 wading;
    /* 0x25EB */ u8 unk_25EB[0x25d];
    /* 0x2848 */ f32 water_depth;
};

/* Used by hero_ground_material_update_us. */
struct HeroGroundMaterialRecord2 {
    /* 0x0000 */ u8 unk_00[0x360];
    /* 0x0360 */ s32 ground_frames;
    /* 0x0364 */ u8 unk_364[4];
    /* 0x0368 */ s16 unk_368;
    /* 0x036A */ u8 unk_36A[0x1106];
    /* 0x1470 */ s16 ground_type;
    /* 0x1472 */ u8 unk_1472[0xd];
    /* 0x147F */ u8 keep;
    /* 0x1480 */ u8 unk_1480[0x116a];
    /* 0x25EA */ u8 wading;
    /* 0x25EB */ u8 unk_25EB[3];
    /* 0x25EE */ u8 hide_hero;
};

/* Used by hero_ground_material_update_us. */
struct HeroGroundMaterialRecord3 {
    /* 0x0000 */ u8 unk_00[0x1de];
    /* 0x01DE */ s16 unk_1DE;
    /* 0x01E0 */ u8 unk_1E0[0x15c];
    /* 0x033C */ f32 ground_clearance;
    /* 0x0340 */ u8 unk_340[0x28];
    /* 0x0368 */ s16 unk_368;
    /* 0x036A */ u8 unk_36A[2];
    /* 0x036C */ s16 frames_off_any;
    /* 0x036E */ u8 unk_36E[0x110b];
    /* 0x1479 */ u8 walk_slow_flag;
    /* 0x147A */ u8 unk_147A[0x116a];
    /* 0x25E4 */ u8 body_kind;
};

/* Used by launch_step. */
struct LaunchStepRecord {
    /* 0x00 */ vu0_v4 drift;
    /* 0x10 */ f32 max_step;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ f32 drift_z;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 unk_2C[2];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 mask;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 unk_34[0xa];
    /* 0x3E */ s16 state;
    /* 0x40 */ f32 target;
    /* 0x44 */ u8 rate[4];
    /* 0x48 */ f32 limit;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ u8 unk_58[4];
    /* 0x5C */ f32 unk_5C;
};

/* Used by particle_emitter_emit_us. */
struct ParticleEmitterEmitRecord {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[4];
    /* 0x28 */ s32 unk_28;
};

/* Used by restore_flags. */
struct RestoreFlagsRecord {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0xc];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x62];
    /* 0x98 */ s32 collision;
};

/* Used by splitter_medium_upkeep. */
struct SplitterMediumUpkeepHit {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ struct Moby *moby;
    /* 0x24 */ u8 unk_24[8];
    /* 0x2C */ f32 unk_2C;
};

/* Used by aquatos_scripted_actor_update. */
struct AquatosScriptedActorVars2 {
    /* 0x000 */ u8 unk_00[0xc4];
    /* 0x0C4 */ s16 unk_C4;
    /* 0x0C6 */ u8 unk_C6[0xde];
    /* 0x1A4 */ f32 unk_1A4;
    /* 0x1A8 */ f32 unk_1A8;
    /* 0x1AC */ f32 unk_1AC;
    /* 0x1B0 */ u8 unk_1B0[0x8];
    /* 0x1B8 */ f32 unk_1B8;
    /* 0x1BC */ u8 unk_1BC[0x5c];
    /* 0x218 */ s32 unk_218;
    /* 0x21C */ s32 unk_21C;
    /* 0x220 */ s32 unk_220;
    /* 0x224 */ u8 unk_224[0xc];
    /* 0x230 */ f32 unk_230;
    /* 0x234 */ f32 unk_234;
    /* 0x238 */ f32 unk_238;
    /* 0x23C */ u8 unk_23C[0x4];
    /* 0x240 */ f32 unk_240;
    /* 0x244 */ u8 unk_244[0x24];
    /* 0x268 */ s32 unk_268;
    /* 0x26C */ u8 unk_26C[0x14];
    /* 0x280 */ vu0_v4 unk_280;
    /* 0x290 */ u8 unk_290[0x11c];
    /* 0x3AC */ s32 unk_3AC;
    /* 0x3B0 */ u8 unk_3B0[0x1c];
    /* 0x3CC */ s32 unk_3CC;
    /* 0x3D0 */ u8 unk_3D0[0xac];
    /* 0x47C */ s32 ticks;
    /* 0x480 */ u8 unk_480[0x10];
    /* 0x490 */ u8 unk_490;
    /* 0x491 */ u8 unk_491[0xf];
    /* 0x4A0 */ vu0_v4 unk_4A0;
    /* 0x4B0 */ u8 unk_4B0[0x80];
    /* 0x530 */ vu0_v4 unk_530;
    /* 0x540 */ u8 unk_540[0x90];
    /* 0x5D0 */ s32 unk_5D0;
    /* 0x5D4 */ s16 unk_5D4;
    /* 0x5D6 */ s16 unk_5D6;
    /* 0x5D8 */ f32 unk_5D8;
    /* 0x5DC */ s32 unk_5DC;
    /* 0x5E0 */ s32 unk_5E0;
    /* 0x5E4 */ s32 unk_5E4;
    /* 0x5E8 */ s32 unk_5E8;
};

/* Used by battledrone_shot_update, bolt_projectile_update and 20 more. */
struct FireballDamage {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[0x2];
    /* 0x1A */ u16 oclass;
    /* 0x1C */ u8 unk_1C[0x4];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[0x4];
    /* 0x28 */ s32 skip_source;
};

/* Used by hero_ground_probe_aquatos. */
struct HeroGroundProbeAquatosInfo {
    /* 0x00 */ u8 unk_00[0x1e];
    /* 0x1E */ u16 unk_1E;
    /* 0x20 */ u8 unk_20[0x1c];
    /* 0x3C */ s32 unk_3C;
};

/* Used by amoeboid_large_update, amoeboid_medium_update and 13 more. */
struct HeroTransitionsAquatosRec {
    /* 0x000 */ u8 unk_00[0xc];
    /* 0x00C */ s32 unk_0C;
    /* 0x010 */ s32 unk_10;
    /* 0x014 */ s32 unk_14;
    /* 0x018 */ s32 unk_18;
    /* 0x01C */ u8 unk_1C[0x4];
    /* 0x020 */ f32 unk_20;
    /* 0x024 */ u8 unk_24[0x4];
    /* 0x028 */ s32 unk_28;
    /* 0x02C */ s32 unk_2C;
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ u8 unk_34[0x2];
    /* 0x036 */ s16 unk_36;
    /* 0x038 */ u8 unk_38[0xc];
    /* 0x044 */ s32 unk_44;
    /* 0x048 */ s32 sequence;
    /* 0x04C */ u8 unk_4C[0x10];
    /* 0x05C */ f32 unk_5C;
    /* 0x060 */ s32 unk_60;
    /* 0x064 */ u8 unk_64[0x40];
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ u8 unk_AC[0x24];
    /* 0x0D0 */ u8 unk_D0;
    /* 0x0D1 */ u8 unk_D1[0xb];
    /* 0x0DC */ s32 unk_DC;
    /* 0x0E0 */ u8 unk_E0[0x4c];
    /* 0x12C */ s32 unk_12C;
    /* 0x130 */ u8 unk_130[0x40];
    /* 0x170 */ s32 unk_170;
    /* 0x174 */ s16 unk_174;
    /* 0x176 */ u8 unk_176[0x2a];
    /* 0x1A0 */ f32 unk_1A0;
    /* 0x1A4 */ f32 unk_1A4;
    /* 0x1A8 */ u8 unk_1A8[0x8];
    /* 0x1B0 */ f32 unk_1B0;
    /* 0x1B4 */ f32 unk_1B4;
    /* 0x1B8 */ s32 unk_1B8;
    /* 0x1BC */ s32 unk_1BC;
    /* 0x1C0 */ s32 linked_index;
    /* 0x1C4 */ u8 unk_1C4[0x4];
    /* 0x1C8 */ f32 scale;
    /* 0x1CC */ s32 unk_1CC;
    /* 0x1D0 */ s32 unk_1D0;
    /* 0x1D4 */ u8 unk_1D4[0x4];
    /* 0x1D8 */ f32 scale2;
    /* 0x1DC */ u8 unk_1DC[0x54];
    /* 0x230 */ s32 unk_230;
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0xa6];
    /* 0x2DC */ void *ground_moby;
    /* 0x2E0 */ f32 unk_2E0;
    /* 0x2E4 */ f32 unk_2E4;
    /* 0x2E8 */ u8 unk_2E8[0x8];
    /* 0x2F0 */ s32 linked_index2;
    /* 0x2F4 */ u8 unk_2F4[0x4];
    /* 0x2F8 */ s32 unk_2F8;
    /* 0x2FC */ s32 unk_2FC;
    /* 0x300 */ s32 unk_300;
    /* 0x304 */ u8 unk_304[0x4];
    /* 0x308 */ f32 unk_308;
};

/* Used by restore_flags. */
struct RestoreFlagsRecord5 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 unk_14[0x30];
    /* 0x44 */ u16 unk_44;
};

/* Used by splitter_small_upkeep. */
struct SplitterSmallUpkeepHit {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ void *moby;
    /* 0x24 */ u8 unk_24[0x8];
    /* 0x2C */ f32 unk_2C;
};

/* Used by billboard_l01_draw, boss_explosion_draw and 4 more. */
struct FxL08BillboardQuad {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ s32 rgba;
    /* 0x44 */ s32 rgba2;
    /* 0x48 */ s32 rgba3;
    /* 0x4C */ s32 color;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ long unk_70;
    /* 0x78 */ long unk_78;
    /* 0x80 */ long unk_80;
    /* 0x88 */ long clamp_bits;
    /* 0x90 */ u8 unk_90[0x30];
    /* 0xC0 */ f32 target_0_x;
    /* 0xC4 */ f32 target_0_y;
    /* 0xC8 */ f32 target_0_z;
    /* 0xCC */ f32 unk_CC;
    /* 0xD0 */ f32 roll;
    /* 0xD4 */ f32 unk_D4;
    /* 0xD8 */ f32 yaw;
    /* 0xDC */ s32 unk_DC;
};

/* Used by hero_update_state_aquatos. */
struct HeroUpdateStateAquatosRecord {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u16 unk_0A;
};

/* Used by hero_update_state_aquatos. */
struct HeroUpdateStateAquatosSideVec {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u16 unk_0A;
};

#endif
