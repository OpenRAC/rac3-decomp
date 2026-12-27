#ifndef STRUCTS_ANNIHILATION_NATION_RECORDS_H
#define STRUCTS_ANNIHILATION_NATION_RECORDS_H

/* Records that the annihilation nation code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by arena_announce_rules_first_time. */
struct ArenaAnnounceRulesObjective {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
};

/* Used by arena_beam_enemy_init and arena_beam_enemy_tip_flames. */
struct ArenaBeamEnemyRecord {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[0xe];
    /* 0x044 */ u8 unk_44;
    /* 0x045 */ u8 unk_45;
    /* 0x046 */ u8 unk_46;
    /* 0x047 */ u8 unk_47[0x39];
    /* 0x080 */ u8 unk_80;
    /* 0x081 */ u8 unk_81[0x1f];
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ u8 unk_A8[0x4];
    /* 0x0AC */ f32 unk_AC;
    /* 0x0B0 */ u8 unk_B0[0x8];
    /* 0x0B8 */ u8 unk_B8;
    /* 0x0B9 */ u8 unk_B9[0x67];
    /* 0x120 */ f32 unk_120;
    /* 0x124 */ s32 unk_124;
    /* 0x128 */ u8 unk_128[0x28];
    /* 0x150 */ f32 unk_150;
    /* 0x154 */ f32 unk_154;
    /* 0x158 */ f32 unk_158;
    /* 0x15C */ f32 unk_15C;
    /* 0x160 */ f32 unk_160;
    /* 0x164 */ u8 unk_164[0x18];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ u8 unk_184[0xb8];
    /* 0x23C */ s32 unk_23C;
    /* 0x240 */ u8 unk_240[0x4];
    /* 0x244 */ void *unk_244;
    /* 0x248 */ void *unk_248;
    /* 0x24C */ s16 unk_24C;
    /* 0x24E */ u8 unk_24E[0xf];
    /* 0x25D */ u8 unk_25D;
    /* 0x25E */ u8 unk_25E;
    /* 0x25F */ u8 unk_25F;
    /* 0x260 */ u8 unk_260[0x2c0];
    /* 0x520 */ vu0_v4 unk_520;
    /* 0x530 */ u8 unk_530[0x3];
    /* 0x533 */ u8 unk_533;
    /* 0x534 */ u8 unk_534[0x4];
    /* 0x538 */ f32 unk_538;
};

/* Used by arena_beam_enemy_init. */
struct ArenaBeamEnemyHealthBlock {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s16 health;
    /* 0x06 */ u8 unk_06[3];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u8 unk_0A[5];
    /* 0x0F */ u8 unk_0F;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ u8 unk_16;
    /* 0x17 */ u8 unk_17[0x11];
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 unk_29[1];
    /* 0x2A */ u8 unk_2A;
};

/* Used by arena_blade_enemy_init. */
struct ArenaBladeEnemyHitConfig {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11[0x1f];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ u8 unk_38[4];
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 unk_40[8];
    /* 0x48 */ u8 unk_48;
    /* 0x49 */ u8 unk_49[0xf];
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ u8 unk_60[0x17];
    /* 0x77 */ u8 unk_77;
    /* 0x78 */ u8 unk_78[0x30];
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ u8 unk_AC[4];
    /* 0xB0 */ f32 unk_B0;
};

/* Used by arena_blade_enemy_init. */
struct ArenaBladeEnemyStats {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s16 health;
    /* 0x06 */ u8 unk_06[3];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u8 unk_0A[5];
    /* 0x0F */ u8 unk_0F;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ u8 unk_16;
    /* 0x17 */ u8 unk_17[0x11];
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 unk_29[1];
    /* 0x2A */ u8 unk_2A;
};

/* Used by arena_blade_enemy_update. */
struct ArenaBladeEnemyRecord {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 unk_2C[0xc];
    /* 0x38 */ u32 unk_38;
};

/* In annihilation_camera. Used by arena_boss_reset, arena_boss_update and 3 more. */
struct AnnihilationCameraRecord {
    /* 0x000 */ u8 unk_00[0x20];
    /* 0x020 */ f32 unk_20;
    /* 0x024 */ u8 unk_24[4];
    /* 0x028 */ s32 unk_28;
    /* 0x02C */ s32 unk_2C;
    /* 0x030 */ u8 unk_30[0x10];
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44[4];
    /* 0x048 */ s32 unk_48;
    /* 0x04C */ u8 unk_4C[0xf8];
    /* 0x144 */ void *unk_144;
};

/* Used by arena_boss_update. */
struct ArenaBossRecord {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 unk_2C[0xc];
    /* 0x38 */ s32 unk_38;
};

/* Used by arena_challenge_start_us. */
struct ArenaChallengeRecord {
    /* 0x00 */ u8 unk_00[0x9e];
    /* 0x9E */ u8 challenge;
    /* 0x9F */ u8 round;
    /* 0xA0 */ u8 unk_A0[8];
    /* 0xA8 */ u8 unk_A8;
    /* 0xA9 */ u8 unk_A9[1];
    /* 0xAA */ u8 unk_AA;
    /* 0xAB */ u8 unk_AB[0x15];
    /* 0xC0 */ s32 unk_C0;
    /* 0xC4 */ s32 unk_C4;
    /* 0xC8 */ s32 unk_C8;
    /* 0xCC */ s32 unk_CC;
    /* 0xD0 */ s16 unk_D0;
    /* 0xD2 */ s16 unk_D2;
    /* 0xD4 */ s16 unk_D4;
    /* 0xD6 */ s16 unk_D6;
    /* 0xD8 */ s16 unk_D8;
    /* 0xDA */ u8 unk_DA[4];
    /* 0xDE */ u8 health;
    /* 0xDF */ u8 health2;
    /* 0xE0 */ s32 unk_E0;
};

/* Used by arena_enemy_activate. */
struct ArenaEnemyActivateDamage {
    /* 0x00 */ u8 unk_00[0xe];
    /* 0x0E */ u8 unk_0E;
    /* 0x0F */ u8 unk_0F[0x1f];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 unk_2F;
    /* 0x30 */ u8 unk_30;
};

/* Used by arena_enemy_retarget and arena_enemy_targeting_update. */
struct ArenaEnemyRecord {
    /* 0x00 */ struct Moby *controller;
    /* 0x04 */ u8 unk_04[0x18];
    /* 0x1C */ u8 unk_1C;
    /* 0x1D */ u8 unk_1D[2];
    /* 0x1F */ u8 unk_1F;
};

/* Used by arena_group_attack_order_next. */
struct ArenaGroupAttackRecord {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ s16 order;
    /* 0x0E */ u8 unk_0E[0xe];
    /* 0x1C */ u8 unk_1C;
    /* 0x1D */ u8 unk_1D;
};

/* Used by arena_group_may_attack. */
struct ArenaGroupMayRecord {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ s16 order;
    /* 0x0E */ u8 unk_0E[0xe];
    /* 0x1C */ u8 unk_1C;
    /* 0x1D */ u8 unk_1D;
};

/* Used by arena_group_spread_angle. */
struct ArenaGroupSpreadRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 angle;
    /* 0x14 */ f32 angle2;
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ u8 unk_1C;
};

/* Used by arena_hover_enemy_common. */
struct ArenaHoverEnemyHit {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
};

/* Used by arena_hover_enemy_common_update. */
struct ArenaHoverEnemyHit2 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 push_x;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
};

/* Used by arena_hover_enemy_init. */
struct ArenaHoverEnemyHealthBlock {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s16 health_before;
    /* 0x06 */ u8 unk_06[3];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u8 unk_0A[6];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ u8 unk_16;
    /* 0x17 */ u8 unk_17[0x11];
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 unk_29[1];
    /* 0x2A */ u8 unk_2A;
};

/* Used by arena_l07_enemy_activate. */
struct ArenaEnemyActivateDamageRecord {
    /* 0x00 */ u8 unk_00[0xe];
    /* 0x0E */ u8 unk_0E;
    /* 0x0F */ u8 unk_0F[0x1f];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 unk_2F;
    /* 0x30 */ u8 unk_30;
};

/* Used by arena_l07_enemy_deactivate. */
struct ArenaEnemyDeactivateColorPulse {
    /* 0x00 */ u8 unk_00[7];
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u8 unk_0A[0x2e];
    /* 0x38 */ s16 unk_38;
};

/* Used by arena_l07_hover_enemy_init. */
struct ArenaHoverEnemyStats {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s16 health;
    /* 0x06 */ u8 unk_06[3];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u8 unk_0A[6];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ u8 unk_16;
    /* 0x17 */ u8 unk_17[0x11];
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 unk_29[1];
    /* 0x2A */ u8 unk_2A;
};

/* Used by arena_l07_hover_enemy_init. */
struct ArenaHoverEnemyWalker {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ u8 unk_08[0xc];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 unk_1C[0x10];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 unk_30[4];
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ u32 unk_38;
    /* 0x3C */ u8 unk_3C[0x78];
    /* 0xB4 */ f32 unk_B4;
    /* 0xB8 */ u8 unk_B8[0x34];
    /* 0xEC */ s32 unk_EC;
};

/* Used by arena_l07_hover_enemy_init. */
struct ArenaHoverEnemyHitConfig {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11;
    /* 0x12 */ u8 unk_12;
    /* 0x13 */ u8 unk_13[0x35];
    /* 0x48 */ u8 unk_48;
};

/* Used by arena_l07_hover_enemy_update. */
struct ArenaHoverEnemyRecord {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 unk_2C[0x98];
    /* 0xC4 */ void *unk_C4;
    /* 0xC8 */ s16 unk_C8;
    /* 0xCA */ s16 unk_CA;
};

/* Used by arena_menu_input_us. */
struct ArenaMenuInputRecord {
    /* 0x00 */ u8 unk_00[0x28];
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 unk_2C[0xc];
    /* 0x38 */ u8 unk_38;
    /* 0x39 */ u8 unk_39;
    /* 0x3A */ u8 unk_3A;
};

/* Used by arena_round_setup. */
struct ArenaRoundSetupObjective {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01[1];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
};

/* Used by arena_round_setup. */
struct ArenaRoundSetupPrevious {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01[1];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ s32 unk_08;
};

/* Used by arena_sliding_block_update. */
struct ArenaSlidingBlockTiming {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ u16 frames;
    /* 0x72 */ u8 unk_72[0xe];
    /* 0x80 */ s16 unk_80;
    /* 0x82 */ u8 unk_82[0xe];
    /* 0x90 */ s16 unk_90;
    /* 0x92 */ u8 unk_92[0xe];
    /* 0xA0 */ s16 frames2;
    /* 0xA2 */ u8 unk_A2[0xe];
    /* 0xB0 */ u16 frames22;
};

/* Used by arena_spectator_update. */
struct ArenaSpectatorRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[8];
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[0x22];
    /* 0x43 */ u8 unk_43;
    /* 0x44 */ u8 unk_44[0x1c];
    /* 0x60 */ u8 unk_60;
};

/* Used by arena_trail_enemy_init. */
struct ArenaTrailEnemyHealthBlock {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s16 health;
    /* 0x06 */ u8 unk_06[3];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u8 unk_0A[5];
    /* 0x0F */ u8 unk_0F;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ u8 unk_16;
    /* 0x17 */ u8 unk_17[0x11];
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 unk_29[1];
    /* 0x2A */ u8 unk_2A;
};

/* Used by arena_trail_enemy_init_us and arena_trail_enemy_update_us. */
struct ArenaTrailEnemyRecord {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 health;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[0xe];
    /* 0x044 */ u8 unk_44;
    /* 0x045 */ u8 unk_45;
    /* 0x046 */ u8 unk_46;
    /* 0x047 */ u8 unk_47[0x29];
    /* 0x070 */ u8 hit_block[0x10];
    /* 0x080 */ u8 unk_80;
    /* 0x081 */ u8 unk_81[0x1f];
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ u8 unk_A8[0x4];
    /* 0x0AC */ f32 unk_AC;
    /* 0x0B0 */ u8 unk_B0[0x8];
    /* 0x0B8 */ u8 unk_B8;
    /* 0x0B9 */ u8 unk_B9[0x67];
    /* 0x120 */ f32 unk_120;
    /* 0x124 */ s32 unk_124;
    /* 0x128 */ u8 unk_128[0x8];
    /* 0x130 */ vu0_v4 unk_130;
    /* 0x140 */ u8 unk_140[0x10];
    /* 0x150 */ f32 unk_150;
    /* 0x154 */ f32 unk_154;
    /* 0x158 */ f32 unk_158;
    /* 0x15C */ f32 unk_15C;
    /* 0x160 */ f32 unk_160;
    /* 0x164 */ u8 unk_164[0x18];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ u8 unk_184[0x4];
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ u8 unk_18C[0xb0];
    /* 0x23C */ s32 unk_23C;
    /* 0x240 */ void *controller;
    /* 0x244 */ void *unk_244;
    /* 0x248 */ void *unk_248;
    /* 0x24C */ s16 unk_24C;
    /* 0x24E */ u8 unk_24E[0xf];
    /* 0x25D */ u8 unk_25D;
    /* 0x25E */ u8 unk_25E;
    /* 0x25F */ u8 unk_25F;
    /* 0x260 */ u8 unk_260[0x304];
    /* 0x564 */ s16 unk_564;
    /* 0x566 */ u8 unk_566;
};

/* Used by blade_bot_init. */
struct BladeBotMove {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11;
    /* 0x12 */ u8 unk_12;
    /* 0x13 */ u8 unk_13[0x1d];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ u8 unk_38[4];
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 unk_40[8];
    /* 0x48 */ u8 unk_48;
    /* 0x49 */ u8 unk_49[0x23];
    /* 0x6C */ u8 unk_6C;
    /* 0x6D */ u8 unk_6D;
    /* 0x6E */ u8 unk_6E;
    /* 0x6F */ u8 unk_6F;
    /* 0x70 */ u8 unk_70[8];
    /* 0x78 */ u8 unk_78;
    /* 0x79 */ u8 unk_79;
    /* 0x7A */ u8 unk_7A[1];
    /* 0x7B */ u8 unk_7B;
};

/* Used by blade_bot_init. */
struct BladeBotStats {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s16 health;
    /* 0x06 */ u8 unk_06[3];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u8 unk_0A[5];
    /* 0x0F */ u8 unk_0F;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ u8 unk_16;
    /* 0x17 */ u8 unk_17[0x11];
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 unk_29[1];
    /* 0x2A */ u8 unk_2A;
};

/* Used by blade_bot_set_state_us. */
struct BladeBotRecord {
    /* 0x000 */ u8 unk_00[0x170];
    /* 0x170 */ f32 unk_170;
    /* 0x174 */ f32 unk_174;
    /* 0x178 */ f32 unk_178;
    /* 0x17C */ u8 unk_17C[0x28b];
    /* 0x407 */ u8 unk_407;
};

/* Used by enemy_hatch_init. */
struct EnemyHatchDoor {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ u8 update_dist;
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u16 draw_dist;
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[2];
    /* 0x38 */ long light;
    /* 0x40 */ u8 unk_40[0xb8];
    /* 0xF8 */ f32 unk_F8;
};

/* Used by enemy_hatch_init. */
struct EnemyHatchLinkedMoby {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ u8 update_dist;
    /* 0x31 */ u8 unk_31[1];
    /* 0x32 */ u16 draw_dist;
    /* 0x34 */ u8 unk_34[0xbc];
    /* 0xF0 */ vu0_v4 rotation;
};

/* Used by enemy_hatch_place_member. */
struct EnemyHatchPlaceGroupBlock {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ void *callback;
    /* 0x08 */ u8 unk_08[6];
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ u8 unk_10[0xe];
    /* 0x1E */ u8 unk_1E;
};

/* Used by enemy_hatch_place_member. */
struct EnemyHatchPlaceRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ u8 unk_20[0xd8];
    /* 0xF8 */ f32 rotation_z;
};

/* Used by enemy_hatch_update. */
struct EnemyHatchVars2 {
    /* 0x00 */ u8 unk_00[0x28];
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 unk_30[0xc];
    /* 0x3C */ u8 unk_3C;
};

/* Used by enemy_l07_spawner_init. */
struct EnemySpawnerAttached {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 joint_position;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ u8 update_dist;
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u16 draw_dist;
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[2];
    /* 0x38 */ long light;
    /* 0x40 */ u8 unk_40[0xb8];
    /* 0xF8 */ f32 rotation_z;
};

/* Used by enemy_spawner_release. */
struct EnemySpawnerReleaseGroupBlock {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ void *callback;
    /* 0x08 */ u8 unk_08[6];
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ u8 unk_10[0xd];
    /* 0x1D */ u8 unk_1D;
    /* 0x1E */ u8 unk_1E;
};

/* Used by enemy_spawner_release. */
struct EnemySpawnerReleaseRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[0xd7];
    /* 0xF8 */ f32 angle;
};

/* Used by func_U_L07_003B5C58. */
struct ClassU_l07_003b5c58Record {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 unk_2C[0xc];
    /* 0x38 */ s32 unk_38;
};

/* Used by green_gladiator_init. */
struct GreenGladiatorRecord2 {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s16 health;
    /* 0x06 */ u8 unk_06[3];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u8 unk_0A[5];
    /* 0x0F */ u8 unk_0F;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ u8 unk_16;
    /* 0x17 */ u8 unk_17[0x11];
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 unk_29[1];
    /* 0x2A */ u8 unk_2A;
};

/* Used by green_gladiator_init_us. */
struct GreenGladiatorRecord {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 health;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[0xe];
    /* 0x044 */ u8 unk_44;
    /* 0x045 */ u8 unk_45;
    /* 0x046 */ u8 unk_46;
    /* 0x047 */ u8 unk_47[0x39];
    /* 0x080 */ u8 unk_80;
    /* 0x081 */ u8 unk_81[0x1f];
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ u8 unk_A8[4];
    /* 0x0AC */ f32 unk_AC;
    /* 0x0B0 */ u8 unk_B0[8];
    /* 0x0B8 */ u8 unk_B8;
    /* 0x0B9 */ u8 unk_B9[0x67];
    /* 0x120 */ f32 unk_120;
    /* 0x124 */ s32 unk_124;
    /* 0x128 */ u8 unk_128[0x28];
    /* 0x150 */ f32 unk_150;
    /* 0x154 */ f32 unk_154;
    /* 0x158 */ f32 unk_158;
    /* 0x15C */ f32 unk_15C;
    /* 0x160 */ f32 unk_160;
    /* 0x164 */ u8 unk_164[0x18];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ f32 unk_184;
    /* 0x188 */ u8 unk_188[0xb8];
    /* 0x240 */ u8 unk_240;
    /* 0x241 */ u8 unk_241;
    /* 0x242 */ u8 unk_242;
    /* 0x243 */ u8 unk_243;
    /* 0x244 */ u8 unk_244;
    /* 0x245 */ u8 unk_245[0x1b];
    /* 0x260 */ s32 unk_260;
    /* 0x264 */ s32 unk_264;
    /* 0x268 */ u8 unk_268[0xc];
    /* 0x274 */ void *unk_274;
    /* 0x278 */ void *unk_278;
    /* 0x27C */ s16 unk_27C;
    /* 0x27E */ u8 unk_27E[0xf];
    /* 0x28D */ u8 unk_28D;
    /* 0x28E */ u8 unk_28E[1];
    /* 0x28F */ u8 unk_28F;
    /* 0x290 */ u8 unk_290[0x204];
    /* 0x494 */ s32 unk_494;
    /* 0x498 */ s32 unk_498;
};

/* Used by green_gladiator_side_clear_us. */
struct GreenGladiatorSideRecord {
    /* 0x000 */ u8 unk_00[0x130];
    /* 0x130 */ vu0_v4 unk_130;
    /* 0x140 */ u8 unk_140[0x130];
    /* 0x270 */ s32 controller;
    /* 0x274 */ u8 unk_274[0xc];
    /* 0x280 */ f32 angle;
};

/* Used by hover_drone_init_us. */
struct HoverDroneRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ u8 unk_08[0xc];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 unk_2C[0xc];
    /* 0x38 */ s32 unk_38;
};

/* Used by hover_drone_init_us. */
struct HoverDroneRecord2 {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ u8 unk_34[0x1ec];
    /* 0x220 */ vu0_v4 unk_220;
    /* 0x230 */ vu0_v4 unk_230;
    /* 0x240 */ vu0_v4 unk_240;
    /* 0x250 */ u8 unk_250[0x20];
    /* 0x270 */ f32 angle;
    /* 0x274 */ u8 unk_274[4];
    /* 0x278 */ f32 unk_278;
    /* 0x27C */ f32 unk_27C;
};

/* Used by hover_drone_init_us. */
struct HoverDroneRecord3 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x48];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0x84];
    /* 0xF0 */ vu0_v4 unk_F0;
};

/* Used by laser_bot_beam_sparks. */
struct LaserBotBeamRecord {
    /* 0x000 */ u8 unk_00[0x470];
    /* 0x470 */ vu0_v4 unk_470;
    /* 0x480 */ u8 unk_480[8];
    /* 0x488 */ f32 unk_488;
    /* 0x48C */ u8 unk_48C[0x50];
    /* 0x4DC */ u8 unk_4DC;
};

/* Used by laser_bot_init. */
struct LaserBotStats {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s16 health;
    /* 0x06 */ u8 unk_06[3];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u8 unk_0A[5];
    /* 0x0F */ u8 unk_0F;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ u8 unk_16;
    /* 0x17 */ u8 unk_17[0x11];
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 unk_29[1];
    /* 0x2A */ u8 unk_2A;
};

/* Used by laser_bot_init. */
struct LaserBotRecord {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 health;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[0xe];
    /* 0x044 */ u8 unk_44;
    /* 0x045 */ u8 unk_45;
    /* 0x046 */ u8 unk_46;
    /* 0x047 */ u8 unk_47[0x3f9];
    /* 0x440 */ vu0_v4 unk_440;
    /* 0x450 */ vu0_v4 unk_450;
};

/* Used by laser_bot_init. */
struct LaserBotRecord2 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x48];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0x84];
    /* 0xF0 */ vu0_v4 unk_F0;
};

/* Used by petal_lift_pose. */
struct PetalLiftPoseSegment {
    /* 0x00 */ u8 unk_00[0x31];
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32[2];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x46];
    /* 0x7C */ u16 unk_7C;
    /* 0x7E */ u8 unk_7E[0x7a];
    /* 0xF8 */ f32 angle;
};

/* Used by rope_straighten. */
struct RopeStraightenRecord {
    /* 0x000 */ vu0_v4 translation_0;
    /* 0x010 */ u8 pos[0x70];
    /* 0x080 */ vu0_v4 translation_80;
    /* 0x090 */ u8 unk_90[0x80];
    /* 0x110 */ void *unk_110;
    /* 0x114 */ void *unk_114;
};

/* Used by shock_trap_init. */
struct ShockTrapChild {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ u8 unk_20[4];
    /* 0x24 */ void *model;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 update_dist;
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u16 draw_dist;
    /* 0x34 */ u8 unk_34[4];
    /* 0x38 */ long light;
    /* 0x40 */ u8 unk_40[0xb0];
    /* 0xF0 */ vu0_v4 rotation;
};

/* Used by textured_quad_init_annihilation. */
struct TexturedQuadInitRecord {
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

/* In twin_blade_trail_vertices. Used by twin_blade_enemy_draw_trail. */
struct TwinBladeTrailVertice {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
};

/* Used by twin_blade_enemy_init. */
struct TwinBladeEnemyRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s16 health;
    /* 0x06 */ u8 unk_06[3];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u8 unk_0A[5];
    /* 0x0F */ u8 unk_0F;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ u8 unk_16;
    /* 0x17 */ u8 unk_17[0x11];
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 unk_29[1];
    /* 0x2A */ u8 unk_2A;
};

/* Used by walker_check_gap. */
struct WalkerCheckGapRecord {
    /* 0x000 */ u8 unk_00[0x3c];
    /* 0x03C */ f32 unk_3C;
    /* 0x040 */ u8 unk_40[0x120];
    /* 0x160 */ vu0_v4 probe;
    /* 0x170 */ u8 unk_170[0x5c];
    /* 0x1CC */ f32 height;
};

/* Used by Angle_00310160. */
struct Angle00310160Record {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
};

/* Used by arena_announce_weapon_change. */
struct ArenaAnnounceWeaponChangeRecord {
    /* 0x00 */ u8 unk_00[0xb1];
    /* 0xB1 */ u8 unk_B1;
    /* 0xB2 */ u8 unk_B2[0x2e];
    /* 0xE0 */ s32 unk_E0;
};

/* Used by arena_group_attack_order_next. */
struct ArenaGroupAttackOrderNextOtherBlock {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ s16 other_order;
    /* 0x0E */ u8 unk_0E[0xe];
    /* 0x1C */ u8 unk_1C;
};

/* Used by arena_group_attack_order_release. */
struct ArenaGroupAttackOrderReleaseBlock {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ u8 unk_0E[0xe];
    /* 0x1C */ u8 unk_1C;
};

/* Used by arena_group_spread_angle. */
struct ArenaGroupSpreadAngleController {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 angle;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[0x4];
    /* 0x1C */ u8 unk_1C;
};

/* Used by arena_objective_get. */
struct ArenaObjectiveGetEntry {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C;
};

/* Used by blade_bot_update. */
struct BladeBotTgt {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
};

/* Used by cone_wave_update. */
struct ConeWaveState {
    /* 0x00 */ u8 unk_00[0x74];
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ f32 unk_78;
};

/* Used by enemy_hatch_move_platform. */
struct EnemyHatchMovePlatformVars {
    /* 0x00 */ u8 unk_00[0x28];
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 unk_2C[0x4];
    /* 0x30 */ s32 platform_index;
};

/* Used by enemy_hatch_place_member. */
struct EnemyHatchPlaceMemberGroupBlock {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ void *callback;
    /* 0x08 */ u8 unk_08[0x6];
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ u8 unk_10[0xe];
    /* 0x1E */ u8 unk_1E;
};

/* Used by laser_bot_look_at. */
struct LaserBotLookAtPoint {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
};

/* Used by mortar_shell_update. */
struct MortarShellRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0x30];
    /* 0x44 */ u16 unk_44;
};

/* Used by arena_blade_enemy_disengage, arena_blade_enemy_engage and 2 more. */
struct ArenaBladeEnemyDisengageVars {
    /* 0x000 */ u8 unk_00[0x2ac];
    /* 0x2AC */ f32 unk_2AC;
    /* 0x2B0 */ u8 unk_2B0[0xe8];
    /* 0x398 */ s32 unk_398;
    /* 0x39C */ s32 unk_39C;
};

/* Used by arena_blade_enemy_orient. */
struct ArenaBladeEnemyOrientVars {
    /* 0x000 */ u8 unk_00[0x130];
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ u8 unk_138[0x2c];
    /* 0x164 */ f32 accel;
    /* 0x168 */ f32 top;
    /* 0x16C */ f32 mode;
    /* 0x170 */ u8 unk_170[0x18];
    /* 0x188 */ u32 unk_188;
    /* 0x18C */ u8 unk_18C[0x11c];
    /* 0x2A8 */ f32 angle;
};

/* Used by arena_boss_take_damage and ranger_take_damage. */
struct ArenaBossTakeDamageRecord {
    /* 0x00 */ u8 unk_00[0x68];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0x3e];
    /* 0xAA */ s16 unk_AA;
};

/* Used by arena_group_token_give_back. */
struct ArenaGroupTokenGiveBackBlock {
    /* 0x00 */ u8 unk_00[0x1c];
    /* 0x1C */ u8 unk_1C;
    /* 0x1D */ u8 unk_1D;
};

/* Used by arena_moby_collision_radius and moby_damageable. */
struct ArenaMobyCollisionRadiusCollision {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[0x20];
    /* 0x2C */ f32 unk_2C;
};

/* Used by arena_reward_trigger_a and arena_reward_trigger_b. */
struct ArenaRewardTriggerAVars {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
};

/* Used by attack_queue_is_first and attack_spread_angle. */
struct AttackQueueIsFirstVars {
    /* 0x000 */ u8 unk_00[0x414];
    /* 0x414 */ f32 unk_414;
    /* 0x418 */ s32 unk_418;
};

/* Used by camera_volume_trigger_apply_settings. */
struct CameraVolumeTarget {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ u8 unk_1C[0x4];
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ u16 unk_30;
    /* 0x32 */ u16 unk_32;
};

/* Used by enemy_l07_spawner_update and enemy_spawner_follow_parts. */
struct EnemyL07SpawnerRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 joint_position;
    /* 0x20 */ u8 unk_20[0xd0];
    /* 0xF0 */ f32 unk_F0;
};

/* Used by enemy_spawner_release. */
struct EnemySpawnerReleaseVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
};

/* Used by green_gladiator_upkeep. */
struct GreenGladiatorUpkeepRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
};

/* Used by jumping_boss_leap_around. */
struct JumpingBossLeapAroundAnim {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
};

/* Used by laser_bot_engage, laser_bot_go_idle and 1 more. */
struct LaserBotEngageVars {
    /* 0x000 */ u8 unk_00[0x4a8];
    /* 0x4A8 */ s32 unk_4A8;
    /* 0x4AC */ s32 unk_4AC;
};

/* Used by twin_blade_enemy_upkeep. */
struct TwinBladeEnemyUpkeepRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
};

/* Used by whip_simulate. */
struct WhipSimulateRecord {
    /* 0x000 */ u8 unk_00[0x140];
    /* 0x140 */ vu0_v4 unk_140;
    /* 0x150 */ u8 unk_150[0x140];
    /* 0x290 */ void *unk_290;
    /* 0x294 */ void *unk_294;
    /* 0x298 */ f32 unk_298;
    /* 0x29C */ f32 unk_29C;
};

#endif
