#ifndef PVARS_TYHRRANOSIS_H
#define PVARS_TYHRRANOSIS_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the tyhrranosis code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by boss_advance_stage. */
struct BossAdvanceStageVars {
    /* 0x000 */ u8 unk_00[0xcd0];
    /* 0xCD0 */ s32 weapon_index;
    /* 0xCD4 */ u8 unk_CD4[0x6c];
    /* 0xD40 */ u8 unk_D40;
};

/* Used by boss_attach_weapon, boss_common_update and boss_init. */
struct BossVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ u8 unk_70[0x60];
    /* 0x0D0 */ u8 unk_D0[0x10];
    /* 0x0E0 */ u8 unk_E0;
    /* 0x0E1 */ u8 unk_E1;
    /* 0x0E2 */ u8 unk_E2;
    /* 0x0E3 */ u8 unk_E3[3];
    /* 0x0E6 */ u8 unk_E6;
    /* 0x0E7 */ u8 unk_E7[5];
    /* 0x0EC */ s32 unk_EC;
    /* 0x0F0 */ s32 unk_F0;
    /* 0x0F4 */ s32 unk_F4;
    /* 0x0F8 */ s32 unk_F8;
    /* 0x0FC */ s32 unk_FC;
    /* 0x100 */ f32 unk_100;
    /* 0x104 */ f32 unk_104;
    /* 0x108 */ s16 unk_108;
    /* 0x10A */ u8 unk_10A[2];
    /* 0x10C */ f32 unk_10C;
    /* 0x110 */ u8 unk_110[8];
    /* 0x118 */ u8 unk_118;
    /* 0x119 */ u8 unk_119[0x13];
    /* 0x12C */ f32 unk_12C;
    /* 0x130 */ u8 unk_130[0x12];
    /* 0x142 */ u8 unk_142;
    /* 0x143 */ u8 unk_143;
    /* 0x144 */ u8 unk_144[3];
    /* 0x147 */ u8 unk_147;
    /* 0x148 */ u8 unk_148;
    /* 0x149 */ u8 unk_149;
    /* 0x14A */ u8 unk_14A;
    /* 0x14B */ u8 unk_14B;
    /* 0x14C */ u8 unk_14C[0x44];
    /* 0x190 */ f32 unk_190;
    /* 0x194 */ f32 unk_194;
    /* 0x198 */ f32 unk_198;
    /* 0x19C */ f32 unk_19C;
    /* 0x1A0 */ f32 unk_1A0;
    /* 0x1A4 */ u8 unk_1A4[0x18];
    /* 0x1BC */ f32 unk_1BC;
    /* 0x1C0 */ f32 unk_1C0;
    /* 0x1C4 */ f32 unk_1C4;
    /* 0x1C8 */ s32 unk_1C8;
    /* 0x1CC */ u8 unk_1CC[0xb4];
    /* 0x280 */ u8 unk_280[0x900];
    /* 0xB80 */ struct SpringJointLayer layer_B80;
    /* 0xC00 */ struct SpringJointLayer layer_C00;
    /* 0xC80 */ u8 unk_C80[0x50];
    /* 0xCD0 */ s32 unk_CD0;
    /* 0xCD4 */ u8 unk_CD4[0x54];
    /* 0xD28 */ s32 unk_D28;
    /* 0xD2C */ u8 unk_D2C;
    /* 0xD2D */ u8 unk_D2D[5];
    /* 0xD32 */ s16 timer;
    /* 0xD34 */ u8 unk_D34[0xc];
    /* 0xD40 */ u8 unk_D40;
    /* 0xD41 */ u8 unk_D41;
    /* 0xD42 */ u8 unk_D42[1];
    /* 0xD43 */ u8 unk_D43;
    /* 0xD44 */ u8 unk_D44[8];
    /* 0xD4C */ f32 unk_D4C;
};

/* Used by boss_attack_states, boss_chase_update and 2 more. */
struct BossL09Vars {
    /* 0x000 */ u8 unk_00[0xd2d];
    /* 0xD2D */ u8 unk_D2D;
    /* 0xD2E */ u8 unk_D2E;
    /* 0xD2F */ u8 unk_D2F[5];
    /* 0xD34 */ s16 unk_D34;
    /* 0xD36 */ u8 unk_D36[2];
    /* 0xD38 */ u8 unk_D38[0xa];
    /* 0xD42 */ u8 unk_D42;
    /* 0xD43 */ u8 unk_D43[0x15];
    /* 0xD58 */ s16 unk_D58;
    /* 0xD5A */ s16 unk_D5A;
};

/* Used by boss_chase_camera_update. */
struct BossChaseCameraVars {
    /* 0x000 */ u8 unk_00[0xcd0];
    /* 0xCD0 */ s32 unk_CD0;
    /* 0xCD4 */ u8 unk_CD4[0x8c];
    /* 0xD60 */ f32 angles;
    /* 0xD64 */ u8 unk_D64[4];
    /* 0xD68 */ f32 unk_D68;
    /* 0xD6C */ f32 unk_D6C;
    /* 0xD70 */ u8 unk_D70[4];
    /* 0xD74 */ u8 unk_D74[4];
    /* 0xD78 */ u8 unk_D78[1];
};

/* Used by boss_defeat. */
struct BossDefeatVars {
    /* 0x000 */ u8 unk_00[0xcd0];
    /* 0xCD0 */ s32 unk_CD0;
    /* 0xCD4 */ u8 unk_CD4[0x50];
    /* 0xD24 */ s32 unk_D24;
    /* 0xD28 */ u8 unk_D28[0x34];
    /* 0xD5C */ s32 unk_D5C;
};

/* Used by boss_enter_aim_pose. */
struct BossEnterAimPoseVars {
    /* 0x000 */ u8 unk_00[0xc30];
    /* 0xC30 */ vu0_v4 unk_C30;
    /* 0xC40 */ u8 unk_C40[0x10];
    /* 0xC50 */ u8 unk_C50[0xea];
    /* 0xD3A */ s16 timer;
    /* 0xD3C */ f32 unk_D3C;
    /* 0xD40 */ u8 unk_D40[1];
    /* 0xD41 */ u8 unk_D41;
};

/* Used by boss_fire_homing_shot. */
struct BossFireHomingShotVars {
    /* 0x000 */ u8 unk_00[0x45];
    /* 0x045 */ u8 damage;
    /* 0x046 */ u8 unk_46[0xc8a];
    /* 0xCD0 */ s32 unk_CD0;
    /* 0xCD4 */ u8 unk_CD4[0x59];
    /* 0xD2D */ u8 unk_D2D;
    /* 0xD2E */ u8 unk_D2E[8];
    /* 0xD36 */ s16 timer;
};

/* Used by boss_front_damage. */
struct BossFrontVars {
    /* 0x00 */ u8 unk_00[0x44];
    /* 0x44 */ u8 damage;
};

/* Used by boss_front_damage_push. */
struct BossFrontDamagePushVars {
    /* 0x00 */ u8 unk_00[0x44];
    /* 0x44 */ u8 damage;
};

/* Used by boss_leave_aim_pose. */
struct BossLeaveAimPoseVars {
    /* 0x000 */ u8 unk_00[0xc30];
    /* 0xC30 */ vu0_v4 unk_C30;
    /* 0xC40 */ u8 unk_C40[0x10];
    /* 0xC50 */ u8 unk_C50[0x88];
    /* 0xCD8 */ u8 unk_CD8[4];
    /* 0xCDC */ f32 unk_CDC;
    /* 0xCE0 */ u8 unk_CE0[0x5a];
    /* 0xD3A */ s16 timer;
    /* 0xD3C */ f32 unk_D3C;
    /* 0xD40 */ u8 unk_D40[1];
    /* 0xD41 */ u8 unk_D41;
};

/* Used by boss_redirect_walker and route_seed_open_list. */
struct RouteSeedOpenListVars {
    /* 0x000 */ u8 unk_00[0x1c4];
    /* 0x1C4 */ f32 unk_1C4;
    /* 0x1C8 */ u8 unk_1C8[0x90];
    /* 0x258 */ s16 start_point;
    /* 0x25A */ s16 point;
    /* 0x25C */ f32 unk_25C;
};

/* Used by boss_replan_to_hero. */
struct BossReplanToHeroVars {
    /* 0x000 */ u8 unk_00[0xd38];
    /* 0xD38 */ s16 unk_D38;
};

/* Used by boss_stomp_damage. */
struct BossStompVars {
    /* 0x00 */ u8 unk_00[0x44];
    /* 0x44 */ u8 damage;
};

/* Used by boss_sweep_aim. */
struct BossSweepAimVars {
    /* 0x000 */ u8 unk_00[0xc50];
    /* 0xC50 */ u8 unk_C50[0x80];
    /* 0xCD0 */ s32 unk_CD0;
    /* 0xCD4 */ u8 unk_CD4[4];
    /* 0xCD8 */ u8 goal[4];
    /* 0xCDC */ f32 unk_CDC;
    /* 0xCE0 */ u8 unk_CE0[0x4e];
    /* 0xD2E */ u8 unk_D2E;
    /* 0xD2F */ s8 old_direction;
};

/* Used by breakable_prop_small_update. */
struct BreakablePropSmallVars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ f32 unk_04;
};

/* Used by collapsing_l09_platform_update, collapsing_platform_take_damage and
   collapsing_platform_trigger. */
struct CollapsingPlatformVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ struct ColourPulse pulse;
    /* 0x40 */ u8 unk_40[0x10];
    /* 0x50 */ vu0_v4 position;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s16 unk_64;
    /* 0x66 */ s16 unk_66;
    /* 0x68 */ s32 timer;
    /* 0x6C */ f32 fall_speed;
    /* 0x70 */ s32 delay;
    /* 0x74 */ f32 angle;
    /* 0x78 */ f32 angle2;
};

/* Used by destructible_l09_update and destructible_take_damage. */
struct DestructibleVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ f32 health_30;
    /* 0x34 */ u16 health_34;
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
    /* 0x65 */ u8 unk_65[0xb];
    /* 0x70 */ struct ColourPulse pulse;
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ s32 unk_84;
    /* 0x88 */ s16 health_88;
    /* 0x8A */ s16 health_8A;
    /* 0x8C */ s16 timer;
    /* 0x8E */ s16 award_index;
    /* 0x90 */ u8 phase[4];
    /* 0x94 */ f32 angle;
    /* 0x98 */ f32 angle2;
};

/* Used by destructible_l09_update and turret_trigger_destruction. */
struct TurretTriggerDestructionVars {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ s32 unk_20;
};

/* Used by destructible_turret_update. */
struct DestructibleTurretVars {
    /* 0x00 */ void *record_index;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s16 timer_8;
    /* 0x0A */ s16 timer_A;
    /* 0x0C */ s32 checkpoint_cuboid;
    /* 0x10 */ f32 rotation_z;
    /* 0x14 */ f32 goal;
    /* 0x18 */ u8 rate[4];
    /* 0x1C */ s32 timer_1C;
    /* 0x20 */ s32 save_offset;
};

/* Used by enemy_l09_hatch_update. */
struct EnemyHatchVars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 timer;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 moby_group_index;
    /* 0x14 */ s32 cuboid_index;
    /* 0x18 */ s32 cuboid_index2;
    /* 0x1C */ s32 unk_1C;
};

/* Used by exploding_structure_update. */
struct ExplodingStructureVars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 trigger_index;
    /* 0x08 */ s32 timer;
};

/* Used by fade_out_with_sound_update. */
struct FadeOutWithSoundVars {
    /* 0x000 */ u8 unk_00[0xd30];
    /* 0xD30 */ s16 timer;
    /* 0xD32 */ u8 unk_D32[2];
    /* 0xD34 */ u8 unk_D34[1];
};

/* Used by hero_update_state_tyhrranosis. */
struct HeroUpdateStateTyhrranosisVars {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ s32 unk_34;
};

/* Used by homing_l09_shot_spawn, homing_l09_shot_update and homing_shot_trail. */
struct HomingShotL09Vars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ void *target;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ s16 damage;
    /* 0x2E */ u8 no_turn;
    /* 0x2F */ u8 unk_2F;
};

/* Used by lift_l09_init and lift_l09_update. */
struct LiftL09Vars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ u8 unk_30[0x40];
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ s16 timer;
    /* 0x76 */ s16 unk_76;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ f32 position_z;
    /* 0x80 */ vu0_v4 position;
};

/* Used by objective_count_add. */
struct ObjectiveCountAddVars {
    /* 0x00 */ u8 counter;
};

/* Used by objective_report. */
struct ObjectiveReportVars {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ s8 unk_01;
    /* 0x02 */ u8 unk_02[0x6a];
    /* 0x6C */ s32 progress_flag;
    /* 0x70 */ s32 checkpoint_cuboid;
    /* 0x74 */ s32 save_offset;
};

/* Used by one_health_enemy_init. */
struct OneHealthEnemyVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ s16 unk_34;
    /* 0x36 */ u8 unk_36[8];
    /* 0x3E */ s8 unk_3E;
    /* 0x3F */ s8 unk_3F;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 unk_44[0x14];
    /* 0x58 */ s8 unk_58;
    /* 0x59 */ u8 unk_59[1];
    /* 0x5A */ s8 unk_5A;
    /* 0x5B */ u8 unk_5B[9];
    /* 0x64 */ s8 unk_64;
};

/* Used by radar_queue_draw and tyhrranosis_objective_update. */
struct RadarQueueVars {
    /* 0x00 */ u8 objectives_done;
    /* 0x01 */ u8 report_pending;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 radar_created;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 flythrough;
    /* 0x10 */ u8 unk_10[8];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 unk_20[4];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 intro_timer;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 music_track_a;
    /* 0x58 */ s32 music_track_b;
    /* 0x5C */ s32 zone;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ u8 unk_64;
    /* 0x65 */ u8 unk_65[7];
    /* 0x6C */ s32 report_progress_flag;
    /* 0x70 */ s32 report_checkpoint_cuboid;
    /* 0x74 */ s32 report_save_offset;
};

/* Used by rising_platform_update. */
struct RisingPlatformVars {
    /* 0x00 */ s32 timer;
    /* 0x04 */ f32 rate;
    /* 0x08 */ s32 cuboid;
    /* 0x0C */ f32 range;
    /* 0x10 */ f32 home_z;
    /* 0x14 */ s32 sound_slot;
    /* 0x18 */ s32 progress_flag;
};

/* Used by shootable_blast_prop_update. */
struct ShootableBlastPropVars {
    /* 0x00 */ s32 timer;
};

/* Used by slide_into_place_update. */
struct SlideIntoPlaceVars {
    /* 0x00 */ s16 other_side;
    /* 0x02 */ s16 stay_put;
    /* 0x04 */ s32 timer;
    /* 0x08 */ f32 rate;
    /* 0x0C */ s32 watched_index;
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ vu0_v4 from;
};

/* Used by tyhrranosis_boss_group_activate. */
struct TyhrranosisBossGroupActivateVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 moby_group_index;
};

#endif
