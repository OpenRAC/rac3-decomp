#ifndef STRUCTS_SHARED_EFFECTS_RECORDS_H
#define STRUCTS_SHARED_EFFECTS_RECORDS_H

/* Records that the shared effects code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by actor_script_setup, amoeboid_large_split and 30 more. */
struct VarsRecord {
    /* 0x000 */ void *unk_00;
    /* 0x004 */ u8 unk_04[4];
    /* 0x008 */ u8 unk_08[3];
    /* 0x00B */ u8 in_flight;
    /* 0x00C */ void *unk_0C;
    /* 0x010 */ u8 unk_10[0xc];
    /* 0x01C */ void *unk_1C;
    /* 0x020 */ u8 unk_20[0xc];
    /* 0x02C */ void *unk_2C;
    /* 0x030 */ s32 unk_30;
    /* 0x034 */ u8 unk_34[2];
    /* 0x036 */ s16 unk_36;
    /* 0x038 */ u8 unk_38[4];
    /* 0x03C */ u8 unk_3C;
    /* 0x03D */ u8 unk_3D[1];
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 unk_3F[1];
    /* 0x040 */ s32 class_id;
    /* 0x044 */ s32 unk_44;
    /* 0x048 */ u8 unk_48[4];
    /* 0x04C */ s32 unk_4C;
    /* 0x050 */ s32 unk_50;
    /* 0x054 */ s32 unk_54;
    /* 0x058 */ s32 unk_58;
    /* 0x05C */ s8 unk_5C;
    /* 0x05D */ u8 unk_5D;
    /* 0x05E */ u8 unk_5E;
    /* 0x05F */ u8 unk_5F;
    /* 0x060 */ s32 unk_60;
    /* 0x064 */ s32 unk_64;
    /* 0x068 */ s32 unk_68;
    /* 0x06C */ u8 unk_6C[4];
    /* 0x070 */ u8 unk_70[0xa];
    /* 0x07A */ u16 unk_7A;
    /* 0x07C */ u8 unk_7C[4];
    /* 0x080 */ vu0_v4 unk_80;
    /* 0x090 */ u8 unk_90[0x43];
    /* 0x0D3 */ u8 unk_D3;
    /* 0x0D4 */ u8 unk_D4;
    /* 0x0D5 */ u8 unk_D5[0x6b];
    /* 0x140 */ s32 unk_140;
    /* 0x144 */ u8 unk_144[0x28];
    /* 0x16C */ f32 unk_16C;
    /* 0x170 */ u8 unk_170[0x10];
    /* 0x180 */ s32 unk_180;
    /* 0x184 */ f32 unk_184;
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ f32 unk_18C;
    /* 0x190 */ s32 unk_190;
    /* 0x194 */ f32 unk_194;
    /* 0x198 */ s32 unk_198;
    /* 0x19C */ f32 unk_19C;
    /* 0x1A0 */ u8 unk_1A0[0x1c];
    /* 0x1BC */ s32 unk_1BC;
    /* 0x1C0 */ u8 unk_1C0[0xc];
    /* 0x1CC */ s32 unk_1CC;
    /* 0x1D0 */ u8 unk_1D0[0x60];
    /* 0x230 */ vu0_v4 unk_230;
    /* 0x240 */ vu0_v4 layer;
    /* 0x250 */ u8 unk_250[0x80];
    /* 0x2D0 */ u8 unk_2D0[4];
    /* 0x2D4 */ u8 unk_2D4[0x5c];
    /* 0x330 */ u8 unk_330[0x80];
    /* 0x3B0 */ u8 unk_3B0[0x80];
    /* 0x430 */ u8 unk_430[0x80];
    /* 0x4B0 */ u8 unk_4B0[0x80];
    /* 0x530 */ u8 unk_530[0x40];
    /* 0x570 */ u8 unk_570[0xa8];
    /* 0x618 */ f32 unk_618;
    /* 0x61C */ u8 unk_61C[0x48];
    /* 0x664 */ u8 unk_664[0xb2];
    /* 0x716 */ s16 timer;
    /* 0x718 */ u8 unk_718[0xc];
    /* 0x724 */ f32 yaw;
    /* 0x728 */ u8 unk_728[0x30];
    /* 0x758 */ s32 unk_758;
    /* 0x75C */ void *far_target;
    /* 0x760 */ s16 unk_760;
    /* 0x762 */ s16 unk_762;
    /* 0x764 */ f32 unk_764;
    /* 0x768 */ u8 unk_768[4];
    /* 0x76C */ u8 unk_76C[4];
    /* 0x770 */ f32 unk_770;
    /* 0x774 */ u8 unk_774[0x3a];
    /* 0x7AE */ u8 unk_7AE;
};

/* Used by actor_script_setup, actor_script_update and 14 more. */
struct OrderOrders {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11;
    /* 0x12 */ u8 unk_12[1];
    /* 0x13 */ u8 unk_13;
    /* 0x14 */ u8 unk_14[2];
    /* 0x16 */ u8 unk_16;
    /* 0x17 */ u8 unk_17[0x29];
    /* 0x40 */ s32 zone_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 moby_group_index;
    /* 0x50 */ s32 zone_50;
    /* 0x54 */ f32 range_54;
    /* 0x58 */ s32 zone_58;
    /* 0x5C */ f32 range_5C;
    /* 0x60 */ s32 moby_index;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 group;
    /* 0x6C */ s32 path_index;
    /* 0x70 */ s32 zone_70;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 line;
    /* 0x7C */ u8 unk_7C[0x10];
    /* 0x8C */ s16 timer_6C;
    /* 0x8E */ u8 unk_8E[1];
    /* 0x8F */ u8 unk_8F;
    /* 0x90 */ u8 unk_90;
    /* 0x91 */ u8 unk_91[1];
    /* 0x92 */ u8 unk_92;
    /* 0x93 */ u8 unk_93[4];
    /* 0x97 */ u8 unk_97;
    /* 0x98 */ u8 unk_98[1];
    /* 0x99 */ u8 unk_99;
    /* 0x9A */ u8 unk_9A[2];
    /* 0x9C */ u8 unk_9C;
};

/* Used by actor_script_setup, actor_script_update and 23 more. */
struct LaserRecord {
    /* 0x000 */ vu0_v4 node;
    /* 0x010 */ vu0_v4 position;
    /* 0x020 */ u8 unk_20;
    /* 0x021 */ u8 unk_21[2];
    /* 0x023 */ u8 opacity;
    /* 0x024 */ u8 unk_24[0x14];
    /* 0x038 */ long light;
    /* 0x040 */ u8 unk_40[0x28];
    /* 0x068 */ void *settings;
    /* 0x06C */ u8 unk_6C[0x3e];
    /* 0x0AA */ s16 unk_AA;
    /* 0x0AC */ u8 unk_AC[0x10];
    /* 0x0BC */ u8 unk_BC;
    /* 0x0BD */ u8 unk_BD[3];
    /* 0x0C0 */ vu0_v4 view_axis;
    /* 0x0D0 */ vu0_v4 unk_D0;
    /* 0x0E0 */ vu0_v4 unk_E0;
    /* 0x0F0 */ vu0_v4 rotation;
    /* 0x100 */ u8 unk_100[0x5c];
    /* 0x15C */ s16 unk_15C;
};

/* In hero_position. Used by ammo_pickup_update, florana_thrower_update and 8 more. */
struct HeroPositionRecord {
    /* 0x0000 */ vu0_v4 unk_00;
    /* 0x0010 */ u8 unk_10[0x50];
    /* 0x0060 */ vu0_v4 unk_60;
    /* 0x0070 */ u8 unk_70[0x20];
    /* 0x0090 */ vu0_v4 unk_90;
    /* 0x00A0 */ u8 unk_A0[0x30];
    /* 0x00D0 */ vu0_v4 unk_D0;
    /* 0x00E0 */ u8 unk_E0[0x1f0];
    /* 0x02D0 */ f32 unk_2D0;
    /* 0x02D4 */ u8 unk_2D4[0x774];
    /* 0x0A48 */ s32 unk_A48;
    /* 0x0A4C */ u8 unk_A4C[0x1af4];
    /* 0x2540 */ s32 owner;
    /* 0x2544 */ u8 unk_2544[0x20];
    /* 0x2564 */ u8 unk_2564;
    /* 0x2565 */ u8 unk_2565[0x5f];
    /* 0x25C4 */ s32 unk_25C4;
    /* 0x25C8 */ u8 unk_25C8[0x280];
    /* 0x2848 */ u8 unk_2848;
};

/* Used by arc_l01_quad_init. */
struct ArcQuadRecord {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 unk_40[0x10];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ long unk_70;
    /* 0x78 */ u8 unk_78[8];
    /* 0x80 */ long unk_80;
};

/* In player_bolts. Used by armor_change, challenge_mult_kill and 11 more. */
struct PlayerBolt {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[0x26];
    /* 0x32 */ u8 unk_32;
    /* 0x33 */ u8 unk_33[5];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u8 unk_3C[4];
    /* 0x40 */ s16 unk_40;
    /* 0x42 */ s16 crystals;
    /* 0x44 */ u8 unk_44[0x16];
    /* 0x5A */ u8 unk_5A;
    /* 0x5B */ u8 unk_5B;
    /* 0x5C */ u8 unk_5C[0x14];
    /* 0x70 */ s16 unk_70;
    /* 0x72 */ s16 unk_72;
    /* 0x74 */ u8 unk_74;
    /* 0x75 */ u8 unk_75;
    /* 0x76 */ u8 unk_76;
    /* 0x77 */ u8 unk_77;
    /* 0x78 */ s32 unk_78;
};

/* Used by big_blast_burst. */
struct BigBlastBurstRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ f32 unk_1C;
};

/* Used by big_blast_burst. */
struct BigBlastBurstRecord2 {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[5];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 unk_0A;
};

/* Used by big_blast_draw and big_blast_update. */
struct BigBlastRecord {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[0x2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[0x4];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x48];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0x54];
    /* 0xC0 */ u8 unk_C0[0x10];
    /* 0xD0 */ vu0_v4 unk_D0;
    /* 0xE0 */ vu0_v4 unk_E0;
};

/* In ball_touched_mobys. Used by func_L01_003DE4F0, holo_shield_update and 4 more. */
struct BallTouchedMoby {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[3];
    /* 0x24 */ void *cls;
    /* 0x28 */ u8 unk_28[9];
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x74];
    /* 0xAA */ s16 unk_AA;
    /* 0xAC */ u8 unk_AC[6];
    /* 0xB2 */ u16 unk_B2;
    /* 0xB4 */ u8 unk_B4[2];
    /* 0xB6 */ u16 unk_B6;
    /* 0xB8 */ u8 unk_B8[0x28];
    /* 0xE0 */ vu0_v4 unk_E0;
};

/* In game_camera. Used by breakable_container_draw, glow_billboard_draw and 5 more. */
struct GameCamera2 {
    /* 0x000 */ u8 unk_00[0x140];
    /* 0x140 */ vu0_v4 unk_140;
    /* 0x150 */ u8 unk_150[8];
    /* 0x158 */ f32 angle_b;
};

/* Used by debris_ball_step. */
struct DebrisBallStepRecord {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ u8 unk_20[0xc];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 unk_30[0x2e];
    /* 0x5E */ u8 unk_5E;
};

/* Used by deployable_10a9_trail_mp and deployable_10a9_update_mp. */
struct Deployable10a9Owner {
    /* 0x0000 */ u8 unk_00[0x40];
    /* 0x0040 */ u8 unk_40[0x60];
    /* 0x00A0 */ vu0_v4 unk_A0;
    /* 0x00B0 */ u8 unk_B0[0x1a0];
    /* 0x0250 */ u8 unk_250[0x22d4];
    /* 0x2524 */ void *unk_2524;
    /* 0x2528 */ u8 unk_2528[0x1c];
    /* 0x2544 */ s32 unk_2544;
};

/* Used by deployable_10a9_trail_mp. */
struct Deployable10a9TrailParticle {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[0x28];
    /* 0x2C */ f32 unk_2C;
};

/* Used by explosion_effects_spawn. */
struct ExplosionEffectsRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ f32 unk_1C;
};

/* Used by explosion_effects_spawn. */
struct ExplosionEffectsRecord2 {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[5];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 unk_0A;
};

/* Used by explosion_emit_particles. */
struct ExplosionEmitParticlesRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ f32 unk_1C;
};

/* Used by explosion_emitter_start. */
struct ExplosionEmitterRecord {
    /* 0x00 */ vu0_v4 source;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ void *owner;
    /* 0x34 */ s32 frames;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ f32 size;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
};

/* Used by explosion_mini_burst. */
struct ExplosionMiniBurstRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ f32 unk_1C;
};

/* Used by explosion_mini_burst. */
struct ExplosionMiniBurstRecord2 {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03[6];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 unk_0A;
};

/* Used by explosion_quad_init. */
struct ExplosionQuadRecord {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 unk_40[0x10];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ long unk_70;
    /* 0x78 */ u8 unk_78[8];
    /* 0x80 */ long unk_80;
};

/* Used by func_L01_0034BF98. */
struct ClassL01_0034bf98Record {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s8 unk_20;
    /* 0x21 */ u8 unk_21[0x3];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0xc];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x62];
    /* 0x98 */ s32 unk_98;
};

/* In item_xp. Used by func_L13_0033A4A8, holo_shield_update and 3 more. */
struct ItemXpRecord {
    /* 0x000 */ u8 unk_00[0x58];
    /* 0x058 */ s32 unk_58;
    /* 0x05C */ u8 unk_5C[0x80];
    /* 0x0DC */ s32 unk_DC;
    /* 0x0E0 */ u8 unk_E0[0x9c];
    /* 0x17C */ s32 unk_17C;
    /* 0x180 */ u8 unk_180[0x1c];
    /* 0x19C */ s32 unk_19C;
};

/* Used by func_L39_005247C0 and lava_pool_glow_draw. */
struct LavaPoolGlowNormal {
    /* 0x000 */ vu0_v4 normal;
    /* 0x010 */ u8 unk_10[0x10];
    /* 0x020 */ u8 pos[0x4f0];
    /* 0x510 */ f32 scale;
    /* 0x514 */ s32 unk_514;
    /* 0x518 */ s32 unk_518;
};

/* Used by fx_curve_wobble_init. */
struct FxCurveWobbleParams {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
};

/* Used by fx_l04_quad_init. */
struct FxQuadRecord {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 unk_40[0x10];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ long unk_70;
    /* 0x78 */ u8 unk_78[8];
    /* 0x80 */ long unk_80;
};

/* Used by fx_quad_init_centered. */
struct FxQuadInitPacket {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 unk_40[0x30];
    /* 0x70 */ long unk_70;
    /* 0x78 */ u8 unk_78[8];
    /* 0x80 */ long unk_80;
};

/* Used by fx_quad_init_colored. */
struct FxQuadInitRecord6 {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ s32 color_40;
    /* 0x44 */ s32 color_44;
    /* 0x48 */ s32 color_48;
    /* 0x4C */ s32 color_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ long unk_70;
};

/* Used by fx_quad_init_square. */
struct FxQuadInitRecord2 {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 unk_40[0x10];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ long unk_70;
    /* 0x78 */ u8 unk_78[8];
    /* 0x80 */ long unk_80;
};

/* Used by fx_quad_init_upright. */
struct FxQuadInitPacket2 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 unk_40[0x30];
    /* 0x70 */ long unk_70;
    /* 0x78 */ u8 unk_78[8];
    /* 0x80 */ long unk_80;
};

/* Used by fx_quad_set_colors and fx_quad_set_render_state. */
struct FxQuadSetRecord {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ s32 color0;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ u8 unk_50[0x20];
    /* 0x70 */ long unk_70;
    /* 0x78 */ u8 unk_78[0x8];
    /* 0x80 */ long unk_80;
    /* 0x88 */ long unk_88;
};

/* Used by fx_quad_set_unit. */
struct FxQuadSetPacket {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 unk_40[0x10];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ long unk_70;
    /* 0x78 */ u8 unk_78[8];
    /* 0x80 */ long unk_80;
};

/* Used by glow_emitter_flicker_update_us. */
struct GlowEmitterFlickerRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[3];
    /* 0x23 */ u8 unk_23;
    /* 0x24 */ u8 unk_24[0x10];
    /* 0x34 */ u16 unk_34;
};

/* Used by glow_quad_init. */
struct GlowQuadRecord {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 unk_40[0x10];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ long unk_70;
    /* 0x78 */ u8 unk_78[8];
    /* 0x80 */ long unk_80;
};

/* Used by infecto_burst_update. */
struct InfectoBurstDamageRecord {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 unk_04[0x2b];
    /* 0x2F */ u8 unk_2F;
    /* 0x30 */ u8 unk_30[5];
    /* 0x35 */ u8 unk_35;
    /* 0x36 */ u8 unk_36[2];
    /* 0x38 */ s32 unk_38;
};

/* Used by lava_pool_spawn. */
struct LavaPoolFlame {
    /* 0x00 */ u8 unk_00[0x64];
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ u8 unk_68[0xc];
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ u8 unk_7C[8];
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ u8 unk_88[0xc];
    /* 0x94 */ f32 unk_94;
    /* 0x98 */ f32 unk_98;
};

/* Used by lightning_bolt_hit_effects. */
struct LightningBoltHitParticle {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 flags;
    /* 0x04 */ u8 unk_04[5];
    /* 0x09 */ u8 flags2;
    /* 0x0A */ u16 unk_0A;
};

/* Used by lightning_bolt_hit_effects. */
struct LightningBoltHitParticleData {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ f32 unk_1C;
};

/* Used by materialize_effect_spawn. */
struct MaterializeEffectTarget {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x11];
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32[2];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x62];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 unk_9C[0x24];
    /* 0xC0 */ u8 unk_C0[0x30];
    /* 0xF0 */ vu0_v4 unk_F0;
};

/* Used by materialize_fx_draw_glow. */
struct MaterializeFxDrawRecord {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
};

/* Used by materialize_fx_emit_sparkles and materialize_fx_sparkle_moby. */
struct MaterializeFxRecord {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ f32 max_height;
    /* 0x14 */ f32 unk_14;
};

/* Used by mounted_turret_update. */
struct MountedTurretLight {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 unk_04[0xc];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
};

/* Used by n90_muzzle_draw and n90_muzzle_flash_draw. */
struct N90MuzzleGun {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x48];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0x54];
    /* 0xC0 */ vu0_v4 unk_C0;
};

/* Used by nitro_acid_arc_add. */
struct NitroAcidArcRecord {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ u8 unk_30[0x10];
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ f32 unk_94;
    /* 0x98 */ u8 unk_98[4];
    /* 0x9C */ void *owner;
};

/* Used by nitro_acid_cloud_spawn. */
struct NitroAcidCloudRecord {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 owner;
    /* 0x08 */ s32 unk_08;
};

/* Used by orb_trail_update. */
struct OrbTrailParticleVars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 unk_10[0xc];
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ s16 timer;
};

/* Used by orb_trail_update. */
struct OrbTrailParticle {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
};

/* Used by particle_spawn_with_velocity_mp. */
struct ParticleSpawnWithRecord {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 color;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s16 life;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ f32 size;
};

/* Used by rail_group_init. */
struct RailGroupRecord {
    /* 0x00 */ s32 point_count;
    /* 0x04 */ u8 unk_04[0xc];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
};

/* Used by rail_group_move_members_us. */
struct RailGroupMoveRecord {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[0x58];
    /* 0x70 */ void *unk_70;
    /* 0x74 */ u8 unk_74[0xc];
    /* 0x80 */ s16 unk_80;
};

/* Used by rift_flight_trail. */
struct RiftFlightTrailRecord {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[0x28];
    /* 0x2C */ f32 unk_2C;
};

/* Used by scene_spark_timeline. */
struct SceneSparkTimelineTiming {
    /* 0x00 */ s32 class_id;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
};

/* Used by script_node_run. */
struct ScriptNodeRunNodeVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x60];
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ u8 unk_68[0x3c];
    /* 0xA4 */ s32 target_index;
};

/* Used by shock_slot_restore_color. */
struct ShockSlotRestoreRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ u8 unk_07[0x11];
    /* 0x18 */ void *target;
};

/* Used by smoke_plume_emit. */
struct SmokePlumeEmitPuff {
    /* 0x00 */ u8 unk_00[3];
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[5];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 unk_0A;
};

/* Used by smoke_plume_emit. */
struct SmokePlumeEmitPuffData {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ f32 unk_1C;
};

/* Used by turret_chain_node_apply_settings. */
struct TurretChainNodeRecord {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[0x34];
    /* 0x58 */ s32 unk_58;
};

/* Used by annihilator_missile_spawn. */
struct AnnihilatorMissileSpawnTargetRecord {
    /* 0x00 */ u8 unk_00[0xb];
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[0x12];
    /* 0x1E */ u16 unk_1E;
};

/* Used by big_blast_update. */
struct BigBlastRecord3 {
    /* 0x00 */ u8 unk_00[0x9];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 unk_0A;
};

/* Used by destructible_burst_effects. */
struct DestructibleBurstEffectsMachineVars {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* Used by dread_blast_ball_draw_l01. */
struct DreadBlastBallDrawL01Vars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 unk_14[0x8];
    /* 0x1C */ s32 unk_1C;
};

/* Used by dread_blast_column_draw_l01. */
struct DreadBlastColumnDrawL01Vars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 unk_14[0x8];
    /* 0x1C */ s32 unk_1C;
};

/* Used by dread_blast_ring_draw_l01. */
struct DreadBlastRingDrawL01Vars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 unk_14[0x10];
    /* 0x24 */ s32 unk_24;
};

/* Used by dread_blast_ring_small_draw_l01. */
struct DreadBlastRingSmallDrawL01Vars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 unk_14[0x10];
    /* 0x24 */ s32 unk_24;
};

/* Used by explosion_burst_spawn. */
struct ExplosionBurstSpawnParticleTypeTextures {
    /* 0x000 */ u8 unk_00[0xd4];
    /* 0x0D4 */ void *unk_D4;
    /* 0x0D8 */ u8 unk_D8[0x98];
    /* 0x170 */ void *unk_170;
};

/* Used by explosion_emit_particles. */
struct ExplosionEmitParticlesQ {
    /* 0x00 */ u8 unk_00[0x9];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 unk_0A;
};

/* Used by fx_sprite_draw_on_surface. */
struct FxSpriteDrawOnSurfacePos {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
};

/* Used by glow_update. */
struct GlowSparkle {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 angle;
};

/* Used by glow_sparkle_set. */
struct GlowSparkleSetRecord {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* Used by gfx_draw_two_layered_sprites and impact_projectile_streak_draw. */
struct ImpactProjectileStreakObject {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10[0x1C];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 unk_30[0x38];
    /* 0x68 */ f32 *unk_68;
};

/* Used by infecto_small_blob_update. */
struct InfectoSmallBlobTargetRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 scale;
    /* 0x14 */ u8 unk_14[0x1b];
    /* 0x2F */ u8 unk_2F;
};

/* Used by lightning_bolt_draw_callback. */
struct LightningBoltDrawCallbackVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0x8];
    /* 0x1C */ s32 unk_1C;
};

/* Used by moby_collision_vertices. */
struct MobyCollisionVerticesCollision {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[0x4];
    /* 0x0C */ s32 unk_0C;
};

/* Used by muzzle_l39_flash_fire_data_reply. */
struct MuzzleL39FlashFireDataReplyMsg {
    /* 0x00 */ u8 unk_00[0x3];
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[0x4];
    /* 0x08 */ s32 unk_08;
};

/* Used by nitro_acid_cloud_draw_callback. */
struct NitroAcidCloudDrawCallbackTip {
    /* 0x00 */ u8 unk_00[0x6c];
    /* 0x6C */ void *unk_6C;
    /* 0x70 */ s32 unk_70;
};

/* Used by script_node_run. */
struct ScriptNodeRunMoved {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ u8 unk_20[0xd0];
    /* 0xF0 */ vu0_v4 angles;
};

/* Used by UpdateTimedChildEffects. */
struct UpdateTimedChildEffectsVars2 {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ f32 width;
    /* 0x0C */ f32 unk_0C;
};

/* Used by glow_sparkle_set. */
struct GlowSparkleSetSlot {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u8 unk_08[0x4];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ vu0_v4 unk_10;
};

/* Used by materialize_effect_spawn. */
struct MaterializeEffectSpawnRecord {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x62];
    /* 0x98 */ s32 unk_98;
};

/* Used by nanotech_orbs_fall. */
struct NanotechOrbsFallObject {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
};

/* Used by nitro_acid_cloud_update. */
struct NitroAcidCloudHits {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0xc];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x74];
    /* 0xAA */ u16 unk_AA;
};

/* Used by nitro_acid_cloud_update. */
struct NitroAcidCloudObjects {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0xc];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x74];
    /* 0xAA */ u16 unk_AA;
};

#endif
