#ifndef PVARS_SHARED_ENEMIES_H
#define PVARS_SHARED_ENEMIES_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the shared enemies code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by challenge_round_end and enemy_spawner_stop. */
struct ChallengeRoundEndVars {
    /* 0x00 */ u8 unk_00[0x50];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 timer;
    /* 0x58 */ struct Moby *node;
    /* 0x5C */ u8 unk_5C[0x64];
    /* 0xC0 */ s32 unk_C0;
    /* 0xC4 */ s32 unk_C4;
};

/* Used by enemy_death_8c4. */
struct EnemyDeath8c4Vars {
    /* 0x000 */ u8 unk_00[0x2e0];
    /* 0x2E0 */ s32 unk_2E0;
    /* 0x2E4 */ u8 unk_2E4[0x14];
    /* 0x2F8 */ s32 unk_2F8;
};

/* Used by enemy_reset_to_start. */
struct EnemyResetVars {
    /* 0x000 */ u8 unk_00[0x260];
    /* 0x260 */ vu0_v4 position;
    /* 0x270 */ vu0_v4 rotation;
};

/* Used by enemy_spawner_activate. */
struct EnemySpawnerActivateVars {
    /* 0x000 */ u8 unk_00[0xc];
    /* 0x00C */ f32 unk_0C;
    /* 0x010 */ s32 initial_count;
    /* 0x014 */ f32 first_set_share;
    /* 0x018 */ u8 unk_18[0xc];
    /* 0x024 */ s32 unk_24;
    /* 0x028 */ u8 unk_28[0x24];
    /* 0x04C */ s32 unk_4C;
    /* 0x050 */ u8 unk_50[0x10];
    /* 0x060 */ s32 unk_60;
    /* 0x064 */ s32 unk_64;
    /* 0x068 */ s32 unk_68;
    /* 0x06C */ u8 unk_6C[0xc];
    /* 0x078 */ s32 unk_78;
    /* 0x07C */ s32 unk_7C;
    /* 0x080 */ u8 unk_80[0xc];
    /* 0x08C */ s32 unk_8C;
    /* 0x090 */ u8 unk_90[0x30];
    /* 0x0C0 */ s32 unk_C0;
    /* 0x0C4 */ s32 unk_C4;
    /* 0x0C8 */ u8 unk_C8[0x48];
    /* 0x110 */ s32 unk_110;
    /* 0x114 */ s32 unk_114;
    /* 0x118 */ u8 unk_118[4];
    /* 0x11C */ s32 unk_11C;
};

/* Used by enemy_spawner_all_marked. */
struct EnemySpawnerAllMarkedVars {
    /* 0x00 */ u8 unk_00[0x4c];
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ u8 unk_50[0x70];
    /* 0xC0 */ s32 spawned;
    /* 0xC4 */ s32 unk_C4;
};

/* Used by enemy_spawner_counts_for_loss. */
struct EnemySpawnerCountsForLossVars {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
};

/* Used by enemy_spawner_counts_for_win. */
struct EnemySpawnerCountsForWinVars {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
};

/* Used by enemy_spawner_init, enemy_spawner_spawn and 2 more. */
struct EnemySpawner2Vars {
    /* 0x000 */ s32 spawner;
    /* 0x004 */ u8 unk_04[8];
    /* 0x00C */ f32 first_set_share;
    /* 0x010 */ u8 unk_10[8];
    /* 0x018 */ s32 max_alive;
    /* 0x01C */ s32 wave_size;
    /* 0x020 */ s32 timer2;
    /* 0x024 */ s32 timer;
    /* 0x028 */ u8 unk_28[8];
    /* 0x030 */ s32 unk_30;
    /* 0x034 */ u8 unk_34[0x38];
    /* 0x06C */ s32 unk_6C;
    /* 0x070 */ s32 unk_70;
    /* 0x074 */ s32 unk_74;
    /* 0x078 */ u8 unk_78[8];
    /* 0x080 */ s32 timer22;
    /* 0x084 */ u8 unk_84[4];
    /* 0x088 */ s32 unk_88;
    /* 0x08C */ s32 unk_8C;
    /* 0x090 */ u8 unk_90[0x2c];
    /* 0x0BC */ s32 unk_BC;
    /* 0x0C0 */ s32 unk_C0;
    /* 0x0C4 */ s32 unk_C4;
    /* 0x0C8 */ u8 unk_C8[0x48];
    /* 0x110 */ s32 unk_110;
    /* 0x114 */ s32 unk_114;
};

/* Used by enemy_spawner_kill_goal_met. */
struct EnemySpawnerKillGoalMetVars {
    /* 0x00 */ u8 unk_00[0x38];
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ u8 unk_40[0x48];
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ u8 unk_90[0x2c];
    /* 0xBC */ s32 unk_BC;
    /* 0xC0 */ s32 unk_C0;
    /* 0xC4 */ s32 unk_C4;
};

/* Used by enemy_spawner_kill_progress. */
struct EnemySpawnerKillProgressVars {
    /* 0x00 */ u8 unk_00[0x38];
    /* 0x38 */ f32 required_share;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ u8 unk_40[0x48];
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ u8 unk_90[0x2c];
    /* 0xBC */ s32 unk_BC;
    /* 0xC0 */ s32 unk_C0;
    /* 0xC4 */ s32 unk_C4;
};

/* Used by enemy_spawner_mark_counts_for_loss. */
struct EnemySpawnerMarkCountsForLossVars {
    /* 0x00 */ u8 unk_00[0x44];
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
};

/* Used by enemy_streak_shot_spawn. */
struct EnemyStreakShotVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ void *owner;
    /* 0x14 */ f32 damage;
    /* 0x18 */ u8 unk_18[8];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s32 unk_24;
};

/* Used by flame_enemy_aim_update and func_U_L07_00350588. */
struct FlameEnemyAimVars {
    /* 0x000 */ u8 unk_00[0x220];
    /* 0x220 */ vu0_v4 unk_220;
    /* 0x230 */ u8 unk_230[0x68];
    /* 0x298 */ u8 unk_298[4];
    /* 0x29C */ u8 unk_29C[0x14];
    /* 0x2B0 */ struct SpringJointLayer layer_2B0;
    /* 0x330 */ struct SpringJointLayer layer_330;
    /* 0x3B0 */ u8 unk_3B0[0x10];
    /* 0x3C0 */ struct SpringJointLayer layer_3C0;
};

/* Used by fly, target and 6 more. */
struct ZapperVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x18];
    /* 0x09C */ s32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ u8 unk_A4[4];
    /* 0x0A8 */ s32 move_flags;
    /* 0x0AC */ u8 unk_AC[0xb4];
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ vu0_v4 goal_220;
    /* 0x230 */ void *unk_230;
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0xa];
    /* 0x240 */ u8 layer[0x80];
    /* 0x2C0 */ s32 zone_2C0;
    /* 0x2C4 */ f32 position_2C4;
    /* 0x2C8 */ s32 zone_2C8;
    /* 0x2CC */ f32 position_2CC;
    /* 0x2D0 */ s32 timer_2D0;
    /* 0x2D4 */ s16 timer_2D4;
    /* 0x2D6 */ s16 timer_2D6;
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ u8 unk_2DC[4];
    /* 0x2E0 */ vu0_v4 goal_2E0;
    /* 0x2F0 */ s32 map_path_index;
    /* 0x2F4 */ s32 unk_2F4;
    /* 0x2F8 */ f32 color;
    /* 0x2FC */ f32 rate;
    /* 0x300 */ vu0_v4 goal_300;
    /* 0x310 */ vu0_v4 position;
    /* 0x320 */ s32 sound_handle;
    /* 0x324 */ s32 unk_324;
    /* 0x328 */ u8 unk_328[8];
    /* 0x330 */ vu0_v4 rotation;
    /* 0x340 */ vu0_v4 position2;
};

/* Used by flying_enemy_end_frame. */
struct FlyingEnemyEndFrameVars {
    /* 0x000 */ u8 unk_00[0x110];
    /* 0x110 */ u8 velocity[0x14];
    /* 0x124 */ f32 turn_rate;
    /* 0x128 */ u8 unk_128[0x118];
    /* 0x240 */ u8 unk_240[0x90];
    /* 0x2D0 */ u8 unk_2D0[0x4];
    /* 0x2D4 */ u8 unk_2D4[0x34];
    /* 0x308 */ u8 unk_308[0x4];
    /* 0x30C */ u8 unk_30C[0x10];
};

/* Used by func_L01_003A6168, func_L01_003A78E8 and n60_update. */
struct N60Vars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ vu0_v4 pos2;
    /* 0x30 */ vu0_v4 aim;
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ u8 unk_50[4];
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ f32 reticle_roll;
};

/* Used by func_L01_003AB598. */
struct ClassL01_003ab598Vars {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ s16 unk_34;
    /* 0x36 */ u8 unk_36[0xe];
    /* 0x44 */ u8 unk_44;
};

/* Used by lobbed_shot_update. */
struct LobbedShot2Vars {
    /* 0x00 */ vu0_v4 push;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ f32 damage;
};

/* Used by mecha_beam_draw, mecha_beam_spawn and mecha_beam_update. */
struct MechaBeamVars {
    /* 0x00 */ vu0_v4 push;
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ f32 damage;
};

/* Used by mecha_tyhrranoid_copy_spawn_settings and mecha_tyhrranoid_upkeep. */
struct MechaTyhrranoidVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ u8 unk_30[0x130];
    /* 0x160 */ u8 unk_160[0xF0];
    /* 0x250 */ u8 layer2[0x80];
    /* 0x2D0 */ s32 unk_2D0;
    /* 0x2D4 */ f32 unk_2D4;
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ f32 unk_2DC;
    /* 0x2E0 */ u8 unk_2E0[4];
    /* 0x2E4 */ u8 unk_2E4[8];
    /* 0x2EC */ s32 unk_2EC;
    /* 0x2F0 */ u8 slot[8];
    /* 0x2F8 */ s32 unk_2F8;
    /* 0x2FC */ s32 unk_2FC;
    /* 0x300 */ struct SpringJointLayer layer;
    /* 0x380 */ u8 unk_380[0x28];
    /* 0x3A8 */ s32 unk_3A8;
    /* 0x3AC */ u8 unk_3AC[4];
    /* 0x3B0 */ s32 unk_3B0;
    /* 0x3B4 */ s32 unk_3B4;
    /* 0x3B8 */ u8 unk_3B8[8];
    /* 0x3C0 */ s32 unk_3C0;
    /* 0x3C4 */ u8 unk_3C4[4];
    /* 0x3C8 */ s32 unk_3C8;
    /* 0x3CC */ s32 unk_3CC;
    /* 0x3D0 */ s32 unk_3D0;
    /* 0x3D4 */ u8 unk_3D4[0x3c];
    /* 0x410 */ s32 unk_410;
    /* 0x414 */ s32 unk_414;
    /* 0x418 */ u8 unk_418[0xc];
    /* 0x424 */ s32 unk_424;
};

/* Used by mecha_tyhrranoid_die. */
struct MechaTyhrranoid2Vars {
    /* 0x000 */ u8 unk_00[0x47];
    /* 0x047 */ u8 unk_47;
    /* 0x048 */ struct Moby *unk_48;
    /* 0x04C */ u8 unk_4C[0x12];
    /* 0x05E */ u8 unk_5E;
    /* 0x05F */ u8 unk_5F[0x361];
    /* 0x3C0 */ s32 unk_3C0;
    /* 0x3C4 */ u8 unk_3C4[0x68];
    /* 0x42C */ s32 unk_42C;
};

/* Used by mecha_tyhrranoid_remove. */
struct MechaTyhrranoid3Vars {
    /* 0x000 */ u8 unk_00[0x240];
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ u8 unk_244[0x1d8];
    /* 0x41C */ s32 unk_41C;
};

/* Used by mecha_tyhrranoid_respawn. */
struct MechaTyhrranoidRespawnVars {
    /* 0x000 */ u8 unk_00[0x5e];
    /* 0x05E */ u8 unk_5E;
    /* 0x05F */ u8 unk_5F;
    /* 0x060 */ u8 unk_60;
    /* 0x061 */ u8 unk_61[0x28b];
    /* 0x2EC */ s32 unk_2EC;
    /* 0x2F0 */ u8 unk_2F0[0x90];
    /* 0x380 */ vu0_v4 unk_380;
    /* 0x390 */ u8 unk_390[0x90];
    /* 0x420 */ f32 unk_420;
};

/* Used by mecha_tyhrranoid_upkeep. */
struct MechaTyhrranoidUpkeepVars {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ vu0_v4 unk_20;
};

/* Used by rider_carrier_attach. */
struct RiderCarrierAttachVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ f32 health2;
    /* 0x34 */ u16 health;
    /* 0x36 */ u8 unk_36[2];
    /* 0x38 */ u8 unk_38;
    /* 0x39 */ u8 unk_39;
    /* 0x3A */ u8 unk_3A[4];
    /* 0x3E */ u8 unk_3E;
    /* 0x3F */ u8 unk_3F;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ u8 unk_44[0x14];
    /* 0x58 */ u8 unk_58;
    /* 0x59 */ u8 unk_59[1];
    /* 0x5A */ u8 unk_5A;
    /* 0x5B */ u8 unk_5B[9];
    /* 0x64 */ u8 unk_64;
    /* 0x65 */ u8 unk_65[0x1b];
    /* 0x80 */ u8 unk_80;
    /* 0x81 */ u8 unk_81;
    /* 0x82 */ u8 unk_82[8];
    /* 0x8A */ u8 unk_8A;
    /* 0x8B */ u8 unk_8B[0x1d];
    /* 0xA8 */ u16 unk_A8;
    /* 0xAA */ u8 unk_AA[0xe];
    /* 0xB8 */ u8 unk_B8;
    /* 0xB9 */ u8 unk_B9[0x2d];
    /* 0xE6 */ u8 unk_E6;
    /* 0xE7 */ u8 unk_E7;
};

/* Used by rider_carrier_init, rider_carrier_move and 8 more. */
struct RiderCarrierVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ vu0_v4 unk_30;
    /* 0x040 */ u8 unk_40[4];
    /* 0x044 */ s16 unk_44;
    /* 0x046 */ u8 unk_46[0xa];
    /* 0x050 */ s32 unk_50;
    /* 0x054 */ u8 unk_54[0xa];
    /* 0x05E */ u8 unk_5E;
    /* 0x05F */ u8 unk_5F;
    /* 0x060 */ u8 unk_60[4];
    /* 0x064 */ struct Moby *owner;
    /* 0x068 */ void *settings;
    /* 0x06C */ s32 unk_6C;
    /* 0x070 */ vu0_v4 unk_70;
    /* 0x080 */ vu0_v4 unk_80;
    /* 0x090 */ vu0_v4 unk_90;
    /* 0x0A0 */ u8 unk_A0[0xb00];
    /* 0xBA0 */ struct SpringJointLayer layer;
    /* 0xC20 */ s32 unk_C20;
    /* 0xC24 */ s32 zone_C24;
    /* 0xC28 */ s32 unk_C28;
    /* 0xC2C */ s32 group_C2C;
    /* 0xC30 */ s32 zone_C30;
    /* 0xC34 */ f32 position;
    /* 0xC38 */ u8 unk_C38[8];
    /* 0xC40 */ s32 pulse_state;
    /* 0xC44 */ f32 unk_C44;
    /* 0xC48 */ s32 unk_C48;
    /* 0xC4C */ s32 unk_C4C;
    /* 0xC50 */ s32 spline_index;
    /* 0xC54 */ s32 unk_C54;
    /* 0xC58 */ s32 unk_C58;
    /* 0xC5C */ s32 unk_C5C;
    /* 0xC60 */ s32 unk_C60;
    /* 0xC64 */ f32 scale;
    /* 0xC68 */ f32 unk_C68;
    /* 0xC6C */ f32 scale2;
    /* 0xC70 */ s32 path;
    /* 0xC74 */ u8 unk_C74[0x78];
    /* 0xCEC */ s32 unk_CEC;
    /* 0xCF0 */ u8 unk_CF0[4];
    /* 0xCF4 */ s32 unk_CF4;
    /* 0xCF8 */ s32 unk_CF8;
    /* 0xCFC */ f32 unk_CFC;
    /* 0xD00 */ f32 unk_D00;
    /* 0xD04 */ f32 unk_D04;
    /* 0xD08 */ f32 phase;
    /* 0xD0C */ s32 x_d0_c;
    /* 0xD10 */ s32 unk_D10;
    /* 0xD14 */ f32 seg;
    /* 0xD18 */ f32 distance;
    /* 0xD1C */ s32 unk_D1C;
    /* 0xD20 */ s32 unk_D20;
    /* 0xD24 */ s32 unk_D24;
    /* 0xD28 */ s32 group_D28;
    /* 0xD2C */ s16 unk_D2C;
    /* 0xD2E */ s16 unk_D2E;
    /* 0xD30 */ vu0_v4 unk_D30;
    /* 0xD40 */ vu0_v4 unk_D40;
    /* 0xD50 */ vu0_v4 goal;
    /* 0xD60 */ vu0_v4 unk_D60;
    /* 0xD70 */ vu0_v4 unk_D70;
    /* 0xD80 */ vu0_v4 unk_D80;
};

/* Used by trigger_set_conditions_met, trigger_set_second_group_entered and
   two_post_ambush_enemy_update. */
struct TwoPostAmbushEnemyVars {
    /* 0x000 */ u8 unk_00[0x44];
    /* 0x044 */ u8 damage;
    /* 0x045 */ u8 unk_45[0x33];
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x20];
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ u8 unk_AC[0xb4];
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ vu0_v4 point;
    /* 0x230 */ u8 unk_230[4];
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0x8a];
    /* 0x2C0 */ vu0_v4 point2;
    /* 0x2D0 */ s32 unk_2D0;
    /* 0x2D4 */ s32 unk_2D4;
    /* 0x2D8 */ s32 shape_group_2D8;
    /* 0x2DC */ s32 unk_2DC;
    /* 0x2E0 */ s32 unk_2E0;
    /* 0x2E4 */ s32 unk_2E4;
    /* 0x2E8 */ s32 unk_2E8;
    /* 0x2EC */ s32 unk_2EC;
    /* 0x2F0 */ s32 shape_group_2F0;
    /* 0x2F4 */ s32 unk_2F4;
    /* 0x2F8 */ s32 unk_2F8;
    /* 0x2FC */ s32 unk_2FC;
    /* 0x300 */ u8 unk_300[0xc];
    /* 0x30C */ s32 unk_30C;
    /* 0x310 */ u8 unk_310[8];
    /* 0x318 */ s32 unk_318;
    /* 0x31C */ u8 unk_31C[4];
    /* 0x320 */ s32 unk_320;
    /* 0x324 */ s32 unk_324;
    /* 0x328 */ s32 counter;
};

/* Used by twin_side_spray_emit. */
struct TwinSideSprayEmitVars {
    /* 0x00 */ s32 unk_00;
};

/* Used by tyhrranoid_aim_joint. */
struct TyhrranoidAimJointVars {
    /* 0x000 */ u8 unk_00[0x130];
    /* 0x130 */ vu0_v4 unk_130;
    /* 0x140 */ u8 unk_140[0x198];
    /* 0x2D8 */ f32 yaw;
};

/* Used by tyhrranoid_can_engage. */
struct TyhrranoidCanEngageVars {
    /* 0x000 */ u8 unk_00[0x144];
    /* 0x144 */ s16 unk_144;
    /* 0x146 */ u8 unk_146[0x252];
    /* 0x398 */ s32 group;
    /* 0x39C */ s32 unk_39C;
    /* 0x3A0 */ u8 unk_3A0[0x44];
    /* 0x3E4 */ s32 unk_3E4;
};

/* Used by tyhrranoid_copy_settings. */
struct TyhrranoidCopySettingsVars {
    /* 0x000 */ u8 unk_00[0x26d];
    /* 0x26D */ u8 unk_26D;
    /* 0x26E */ u8 unk_26E[0x102];
    /* 0x370 */ s32 unk_370;
    /* 0x374 */ f32 radius;
    /* 0x378 */ s32 unk_378;
    /* 0x37C */ f32 radius_2;
    /* 0x380 */ s32 unk_380;
    /* 0x384 */ s32 unk_384;
    /* 0x388 */ s32 unk_388;
    /* 0x38C */ u8 unk_38C[4];
    /* 0x390 */ s32 unk_390;
    /* 0x394 */ s32 unk_394;
    /* 0x398 */ s32 unk_398;
    /* 0x39C */ s32 unk_39C;
    /* 0x3A0 */ u8 unk_3A0[8];
    /* 0x3A8 */ u16 unk_3A8;
    /* 0x3AA */ u8 unk_3AA[1];
    /* 0x3AB */ u8 unk_3AB;
    /* 0x3AC */ u8 unk_3AC[0x18];
    /* 0x3C4 */ f32 unk_3C4;
    /* 0x3C8 */ u8 unk_3C8[8];
    /* 0x3D0 */ s32 unk_3D0;
};

/* Used by tyhrranoid_die, tyhrranoid_enter_start_state and 3 more. */
struct TyhrranoidVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ u8 hit_block[0x40];
    /* 0x0B0 */ f32 unk_B0;
    /* 0x0B4 */ u8 unk_B4[5];
    /* 0x0B9 */ u8 unk_B9;
    /* 0x0BA */ u8 unk_BA[0x96];
    /* 0x150 */ u8 walker[0x38];
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ u8 unk_18C[0x88];
    /* 0x214 */ void *path;
    /* 0x218 */ s16 unk_218;
    /* 0x21A */ s16 unk_21A;
    /* 0x21C */ u8 unk_21C[0x44];
    /* 0x260 */ s32 unk_260;
    /* 0x264 */ u8 unk_264[0xa];
    /* 0x26E */ u8 unk_26E;
    /* 0x26F */ u8 unk_26F;
    /* 0x270 */ u8 unk_270[0x114];
    /* 0x384 */ s32 unk_384;
    /* 0x388 */ u8 unk_388[0x23];
    /* 0x3AB */ u8 unk_3AB;
    /* 0x3AC */ u8 unk_3AC;
    /* 0x3AD */ u8 unk_3AD[2];
    /* 0x3AF */ u8 unk_3AF;
    /* 0x3B0 */ u8 unk_3B0[0x10];
    /* 0x3C0 */ s32 unk_3C0;
    /* 0x3C4 */ u8 unk_3C4[0x10];
    /* 0x3D4 */ s32 unk_3D4;
    /* 0x3D8 */ u8 unk_3D8[8];
    /* 0x3E0 */ struct Moby *unk_3E0;
    /* 0x3E4 */ u8 unk_3E4[4];
    /* 0x3E8 */ s32 unk_3E8;
};

/* Used by tyhrranoid_fly_path and tyhrranoid_fly_to_point. */
struct TyhrranoidFlyVars {
    /* 0x000 */ u8 unk_00[0x130];
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ u8 unk_138[0x2c];
    /* 0x164 */ f32 accel;
    /* 0x168 */ f32 top;
    /* 0x16C */ f32 mode;
    /* 0x170 */ u8 unk_170[0x80];
    /* 0x1F0 */ u8 velocity[0x14];
    /* 0x204 */ f32 turn_speed;
    /* 0x208 */ u8 unk_208[0x1a8];
    /* 0x3B0 */ f32 angle;
    /* 0x3B4 */ f32 unk_3B4;
};

/* Used by tyhrranoid_four_eyed_melee_hit and tyhrranoid_four_eyed_volley_fire. */
struct TyhrranoidFourEyedVars {
    /* 0x000 */ u8 unk_00[0x44];
    /* 0x044 */ u8 type;
    /* 0x045 */ u8 second;
    /* 0x046 */ u8 unk_46[0x19];
    /* 0x05F */ u8 unk_5F;
    /* 0x060 */ u8 unk_60[0xd0];
    /* 0x130 */ vu0_v4 unk_130;
};

/* Used by tyhrranoid_four_eyed_shot_spawn. */
struct TyhrranoidFourEyedShotVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 spawn_pos;
    /* 0x20 */ s32 extra_word;
    /* 0x24 */ u8 type;
    /* 0x25 */ u8 unk_25;
    /* 0x26 */ u8 unk_26[6];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ s32 unk_34;
};

/* Used by tyhrranoid_hover. */
struct TyhrranoidHoverVars {
    /* 0x000 */ u8 unk_00[0x1f0];
    /* 0x1F0 */ vu0_v4 unk_1F0;
    /* 0x200 */ u8 unk_200[4];
    /* 0x204 */ s32 unk_204;
    /* 0x208 */ u8 unk_208[0x1A8];
    /* 0x3B0 */ u8 unk_3B0[0x4];
    /* 0x3B4 */ u8 unk_3B4[0x10];
};

/* Used by tyhrranoid_missile_trail_draw and tyhrranoid_missile_update. */
struct TyhrranoidMissileVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 unk_28[8];
    /* 0x30 */ vu0_v4 pts;
    /* 0x40 */ u8 unk_40[0x10];
    /* 0x50 */ u8 unk_50[0x10];
};

/* Used by tyhrranoid_path_or_attack and tyhrranoid_start_attack. */
struct Tyhrranoid3Vars {
    /* 0x000 */ u8 unk_00[0x380];
    /* 0x380 */ s32 unk_380;
    /* 0x384 */ u8 unk_384[0xc];
    /* 0x390 */ s32 area_index;
    /* 0x394 */ u8 unk_394[0x1a];
    /* 0x3AE */ u8 unk_3AE;
};

/* Used by tyhrranoid_path_or_engage and tyhrranoid_start_engage. */
struct Tyhrranoid2Vars {
    /* 0x000 */ u8 unk_00[0x380];
    /* 0x380 */ s32 unk_380;
    /* 0x384 */ u8 unk_384[8];
    /* 0x38C */ s32 unk_38C;
    /* 0x390 */ u8 unk_390[4];
    /* 0x394 */ s32 unk_394;
    /* 0x398 */ u8 unk_398[0x12];
    /* 0x3AA */ u8 unk_3AA;
    /* 0x3AB */ u8 unk_3AB;
};

/* Used by tyhrranoid_pick_spot. */
struct TyhrranoidPickSpotVars {
    /* 0x000 */ u8 unk_00[0x130];
    /* 0x130 */ vu0_v4 unk_130;
    /* 0x140 */ u8 unk_140[0x278];
    /* 0x3B8 */ void *unk_3B8;
};

/* Used by tyhrranoid_saucer_common_update, tyhrranoid_saucer_copy_settings and 6 more. */
struct TyhrranoidSaucerVars {
    /* 0x000 */ u8 unk_00[0x30];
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
    /* 0x0AC */ u8 unk_AC[0xb4];
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ vu0_v4 point;
    /* 0x230 */ u8 unk_230[4];
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0xa];
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ u8 unk_244[0xa];
    /* 0x24E */ u8 unk_24E;
    /* 0x24F */ u8 unk_24F;
    /* 0x250 */ u8 layer[0x80];
    /* 0x2D0 */ s32 zone_2D0;
    /* 0x2D4 */ f32 radius_2D4;
    /* 0x2D8 */ s32 zone_2D8;
    /* 0x2DC */ f32 radius_2DC;
    /* 0x2E0 */ s32 timer_2E0;
    /* 0x2E4 */ s16 timer_2E4;
    /* 0x2E6 */ s16 timer_2E6;
    /* 0x2E8 */ s32 unk_2E8;
    /* 0x2EC */ f32 phase;
    /* 0x2F0 */ u8 offset[4];
    /* 0x2F4 */ u8 phase2[4];
    /* 0x2F8 */ u8 turn[4];
    /* 0x2FC */ s32 map_path_index;
    /* 0x300 */ s32 unk_300;
    /* 0x304 */ s32 zone_304;
    /* 0x308 */ s32 goal;
    /* 0x30C */ s32 timer_30C;
    /* 0x310 */ s32 unk_310;
    /* 0x314 */ s32 unk_314;
    /* 0x318 */ s32 unk_318;
    /* 0x31C */ s32 unk_31C;
    /* 0x320 */ vu0_v4 point2;
    /* 0x330 */ vu0_v4 point4;
    /* 0x340 */ u8 unk_340[4];
    /* 0x344 */ s32 unk_344;
    /* 0x348 */ s32 drop_path_index_348;
    /* 0x34C */ s32 drop_path_index_34C;
    /* 0x350 */ s32 cuboid_index;
    /* 0x354 */ s32 cuboid_index2;
    /* 0x358 */ s32 timer_358;
    /* 0x35C */ s32 unk_35C;
    /* 0x360 */ u8 unk_360[0x28];
    /* 0x388 */ s32 counter;
    /* 0x38C */ s32 sound;
    /* 0x390 */ f32 unk_390;
    /* 0x394 */ s32 timer;
    /* 0x398 */ f32 unk_398;
    /* 0x39C */ s32 unk_39C;
    /* 0x3A0 */ s32 rec_index;
    /* 0x3A4 */ s32 group;
    /* 0x3A8 */ s32 unk_3A8;
    /* 0x3AC */ f32 rotation_z;
    /* 0x3B0 */ vu0_v4 point3;
    /* 0x3C0 */ s32 unk_3C0;
    /* 0x3C4 */ s32 unk_3C4;
};

/* Used by tyhrranoid_saucer_shot_spawn and tyhrranoid_saucer_shot_update. */
struct TyhrranoidSaucerShotVars {
    /* 0x00 */ vu0_v4 push;
    /* 0x10 */ void *parent;
    /* 0x14 */ f32 damage;
    /* 0x18 */ s32 counter;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ f32 angle;
};

/* Used by tyhrranoid_three_eyed_airborne, tyhrranoid_three_eyed_check_combat_start and 28 more. */
struct TyhrranoidThreeEyedVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x14];
    /* 0x098 */ f32 unk_98;
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ u8 unk_A4[4];
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ u8 unk_AC[0x10];
    /* 0x0BC */ void *basis;
    /* 0x0C0 */ vu0_v4 unk_C0;
    /* 0x0D0 */ u8 unk_D0[0x28];
    /* 0x0F8 */ s32 unk_F8;
    /* 0x0FC */ s32 unk_FC;
    /* 0x100 */ f32 position_z;
    /* 0x104 */ u8 unk_104[0xc];
    /* 0x110 */ vu0_v4 unk_110;
    /* 0x120 */ f32 leap_speed;
    /* 0x124 */ u8 unk_124[0x24];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ u8 unk_14C[0x14];
    /* 0x160 */ u8 unk_160[0x10];
    /* 0x170 */ u8 unk_170;
    /* 0x171 */ u8 unk_171;
    /* 0x172 */ u8 unk_172;
    /* 0x173 */ u8 unk_173[3];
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
    /* 0x1A9 */ u8 unk_1A9;
    /* 0x1AA */ s16 unk_1AA;
    /* 0x1AC */ u8 unk_1AC[0xc];
    /* 0x1B8 */ f32 unk_1B8;
    /* 0x1BC */ f32 unk_1BC;
    /* 0x1C0 */ u8 unk_1C0[0xc];
    /* 0x1CC */ u8 unk_1CC;
    /* 0x1CD */ u8 unk_1CD;
    /* 0x1CE */ u8 unk_1CE;
    /* 0x1CF */ u8 unk_1CF;
    /* 0x1D0 */ u8 unk_1D0[7];
    /* 0x1D7 */ u8 unk_1D7;
    /* 0x1D8 */ u8 unk_1D8;
    /* 0x1D9 */ u8 unk_1D9;
    /* 0x1DA */ u8 unk_1DA;
    /* 0x1DB */ u8 unk_1DB;
    /* 0x1DC */ s32 unk_1DC;
    /* 0x1E0 */ u8 unk_1E0[0x30];
    /* 0x210 */ f32 unk_210;
    /* 0x214 */ u8 unk_214[0xc];
    /* 0x220 */ vu0_v4 unk_220;
    /* 0x230 */ s32 unk_230;
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0xa];
    /* 0x240 */ void *unk_240;
    /* 0x244 */ u8 unk_244[0xc];
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ u8 unk_254[9];
    /* 0x25D */ u8 unk_25D;
    /* 0x25E */ u8 unk_25E;
    /* 0x25F */ u8 unk_25F;
    /* 0x260 */ u8 unk_260[0x80];
    /* 0x2E0 */ s32 unk_2E0;
    /* 0x2E4 */ f32 unk_2E4;
    /* 0x2E8 */ s32 unk_2E8;
    /* 0x2EC */ f32 unk_2EC;
    /* 0x2F0 */ s32 timer_2F0;
    /* 0x2F4 */ s16 timer_2F4;
    /* 0x2F6 */ s16 timer_2F6;
    /* 0x2F8 */ s32 unk_2F8;
    /* 0x2FC */ void *gun;
    /* 0x300 */ s32 unk_300;
    /* 0x304 */ s32 unk_304;
    /* 0x308 */ s32 unk_308;
    /* 0x30C */ s32 unk_30C;
    /* 0x310 */ s32 blocker_index;
    /* 0x314 */ s32 group;
    /* 0x318 */ s32 unk_318;
    /* 0x31C */ s32 zone;
    /* 0x320 */ vu0_v4 unk_320;
    /* 0x330 */ vu0_v4 unk_330;
    /* 0x340 */ vu0_v4 unk_340;
    /* 0x350 */ u8 unk_350[0x10];
    /* 0x360 */ s32 timer_360;
    /* 0x364 */ s32 unk_364;
    /* 0x368 */ s32 shot;
    /* 0x36C */ f32 yaw;
    /* 0x370 */ u8 unk_370[4];
    /* 0x374 */ s32 unk_374;
    /* 0x378 */ void *launcher;
    /* 0x37C */ f32 unk_37C;
    /* 0x380 */ s32 unk_380;
    /* 0x384 */ u8 unk_384[8];
    /* 0x38C */ s32 area_index_38C;
    /* 0x390 */ struct SpringJointLayer layer;
    /* 0x410 */ u8 unk_410[0x40];
    /* 0x450 */ s32 unk_450;
    /* 0x454 */ u8 unk_454[0x3c];
    /* 0x490 */ vu0_v4 unk_490;
    /* 0x4A0 */ s32 unk_4A0;
    /* 0x4A4 */ s32 unk_4A4;
    /* 0x4A8 */ u8 unk_4A8[0x28];
    /* 0x4D0 */ s32 unk_4D0;
    /* 0x4D4 */ s32 area_index_4D4;
    /* 0x4D8 */ s32 unk_4D8;
    /* 0x4DC */ s32 unk_4DC;
    /* 0x4E0 */ s32 unk_4E0;
    /* 0x4E4 */ s32 unk_4E4;
    /* 0x4E8 */ s32 unk_4E8;
    /* 0x4EC */ u8 unk_4EC[4];
    /* 0x4F0 */ s32 unk_4F0;
    /* 0x4F4 */ s32 unk_4F4;
    /* 0x4F8 */ s32 unk_4F8;
    /* 0x4FC */ u8 unk_4FC[4];
    /* 0x500 */ s32 unk_500;
    /* 0x504 */ s32 unk_504;
    /* 0x508 */ s32 unk_508;
    /* 0x50C */ s32 unk_50C;
    /* 0x510 */ s32 unk_510;
};

/* Used by tyhrranoid_three_eyed_burst_fire, tyhrranoid_three_eyed_chase and 3 more. */
struct TyhrranoidThreeEyed2Vars {
    /* 0x000 */ u8 unk_00[0x44];
    /* 0x044 */ u8 damage;
    /* 0x045 */ u8 unk_45[0x1a];
    /* 0x05F */ u8 unk_5F;
    /* 0x060 */ u8 unk_60[0x24];
    /* 0x084 */ f32 unk_84;
    /* 0x088 */ f32 unk_88;
    /* 0x08C */ f32 unk_8C;
    /* 0x090 */ u8 unk_90[8];
    /* 0x098 */ f32 unk_98;
    /* 0x09C */ u8 unk_9C[0x84];
    /* 0x120 */ f32 unk_120;
    /* 0x124 */ s32 goal;
    /* 0x128 */ u8 unk_128[0xf8];
    /* 0x220 */ vu0_v4 unk_220;
    /* 0x230 */ s32 target;
    /* 0x234 */ u8 unk_234[0xc8];
    /* 0x2FC */ void *unk_2FC;
    /* 0x300 */ u8 unk_300[0x110];
    /* 0x410 */ u8 goal2[0x40];
    /* 0x450 */ s32 unk_450;
    /* 0x454 */ u8 unk_454[0xc];
    /* 0x460 */ s32 unk_460;
    /* 0x464 */ u8 unk_464[0x48];
    /* 0x4AC */ s32 timer_4AC;
    /* 0x4B0 */ u8 unk_4B0[0x34];
    /* 0x4E4 */ s32 unk_4E4;
    /* 0x4E8 */ s32 timer_4E8;
};

/* Used by tyhrranoid_three_eyed_step_back_negative and tyhrranoid_three_eyed_step_back_positive. */
struct TyhrranoidThreeEyedStepBackVars {
    /* 0x000 */ u8 unk_00[0xa4];
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ u8 unk_A8[0x94];
    /* 0x13C */ f32 unk_13C;
    /* 0x140 */ u8 unk_140[0x1e0];
    /* 0x320 */ f32 target;
    /* 0x324 */ f32 unk_324;
    /* 0x328 */ u8 unk_328[0x44];
    /* 0x36C */ f32 yaw;
};

/* The settings that tyhrranoid_three_eyed_copy_settings reads from the moby that made the Tyhrranoid. */
struct TyhrranoidSourceVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 pad_30[0x38];
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ u8 pad_6C[0x8];
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ u8 pad_7C[0x4];
    /* 0x80 */ u8 unk_80;
    /* 0x81 */ u8 pad_81[0x7];
    /* 0x88 */ s32 unk_88;
};

#endif
