#ifndef STRUCTS_TYHRRANOSIS_RECORDS_H
#define STRUCTS_TYHRRANOSIS_RECORDS_H

/* Records that the tyhrranosis code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* In camera_transform_tyhrranosis. Used by boss_advance_stage, boss_common_update and 3 more. */
struct CameraTransformTyhrranosi {
    /* 0x000 */ u8 unk_00[0x20];
    /* 0x020 */ f32 unk_20;
    /* 0x024 */ u8 unk_24[4];
    /* 0x028 */ s32 unk_28;
    /* 0x02C */ s32 unk_2C;
    /* 0x030 */ u8 unk_30[0x114];
    /* 0x144 */ void *boss;
    /* 0x148 */ s32 unk_148;
};

/* Used by boss_chase_camera_update. */
struct BossChaseCameraWeapon {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x14];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0xc2];
    /* 0xF8 */ f32 unk_F8;
};

/* Used by boss_chase_update, boss_replan_to_hero and boss_retreat_update. */
struct BossRecord {
    /* 0x000 */ u8 unk_00[0xd34];
    /* 0xD34 */ s16 unk_D34;
    /* 0xD36 */ u8 unk_D36[2];
    /* 0xD38 */ s16 unk_D38;
    /* 0xD3A */ u8 unk_D3A[8];
    /* 0xD42 */ u8 unk_D42;
};

/* Used by boss_defeat. */
struct BossDefeatRecord {
    /* 0x000 */ u8 unk_00[0xcd0];
    /* 0xCD0 */ s32 unk_CD0;
    /* 0xCD4 */ u8 unk_CD4[0x50];
    /* 0xD24 */ s32 unk_D24;
    /* 0xD28 */ u8 unk_D28[0x34];
    /* 0xD5C */ s32 unk_D5C;
};

/* Used by boss_fire_bolts. */
struct BossFireBoltsVars {
    /* 0x000 */ u8 unk_00[0x46];
    /* 0x046 */ u8 damage;
    /* 0x047 */ u8 unk_47[0xc89];
    /* 0xCD0 */ s32 unk_CD0;
    /* 0xCD4 */ u8 unk_CD4[0x62];
    /* 0xD36 */ s16 timer;
    /* 0xD38 */ u8 unk_D38[0x22];
    /* 0xD5A */ s16 unk_D5A;
};

/* Used by boss_start_chase. */
struct BossStartChaseVars {
    /* 0x000 */ u8 unk_00[0xcd0];
    /* 0xCD0 */ s32 unk_CD0;
    /* 0xCD4 */ u8 unk_CD4[0x5c];
    /* 0xD30 */ s16 unk_D30;
    /* 0xD32 */ u8 unk_D32[2];
    /* 0xD34 */ s16 unk_D34;
    /* 0xD36 */ u8 unk_D36[2];
    /* 0xD38 */ s16 unk_D38;
    /* 0xD3A */ u8 unk_D3A[6];
    /* 0xD40 */ u8 unk_D40;
    /* 0xD41 */ u8 unk_D41[1];
    /* 0xD42 */ u8 unk_D42;
};

/* Used by boss_start_retreat. */
struct BossStartRetreatVars {
    /* 0x000 */ u8 unk_00[0xcd0];
    /* 0xCD0 */ s32 unk_CD0;
    /* 0xCD4 */ u8 unk_CD4[0x5c];
    /* 0xD30 */ s16 unk_D30;
    /* 0xD32 */ u8 unk_D32[2];
    /* 0xD34 */ s16 unk_D34;
    /* 0xD36 */ u8 unk_D36[2];
    /* 0xD38 */ s16 unk_D38;
    /* 0xD3A */ u8 unk_D3A[6];
    /* 0xD40 */ u8 unk_D40;
    /* 0xD41 */ u8 unk_D41[1];
    /* 0xD42 */ u8 unk_D42;
};

/* Used by hero_change_state_tyhrranosis. */
struct HeroChangeStateTargetVars2 {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ f32 swing_rest_length;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[0xc];
    /* 0x24 */ f32 swing_rope_spring_k;
    /* 0x28 */ f32 damping;
    /* 0x2C */ f32 swing_rope_max_speed;
};

/* Used by hero_update_state_tyhrranosis. */
struct HeroUpdateStateIdleBody2 {
    /* 0x00 */ u8 unk_00[0x41];
    /* 0x41 */ u8 unk_41;
    /* 0x42 */ u8 unk_42;
    /* 0x43 */ u8 unk_43;
};

/* Used by hero_update_state_tyhrranosis_us. */
struct HeroUpdateStateRecord2 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[0x2b];
    /* 0x43 */ u8 unk_43;
};

/* Used by boss_common_update. */
struct BossCommonBoss {
    /* 0x00 */ u8 unk_00[0x31];
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32[0x2];
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 unk_35[0x3];
    /* 0x38 */ long light;
    /* 0x40 */ u8 unk_40[0x28];
    /* 0x68 */ void *pvars;
    /* 0x6C */ u8 unk_6C[0x3];
    /* 0x6F */ u8 unk_6F;
    /* 0x70 */ u8 unk_70[0x24];
    /* 0x94 */ u8 saved_previous_state;
};

/* Used by boss_sweep_aim. */
struct BossSweepAimRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
};

/* Used by collapsing_platform_take_damage. */
struct CollapsingPlatformTakeDamageHit {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ void *unk_20;
    /* 0x24 */ u8 unk_24[0x8];
    /* 0x2C */ f32 damage;
};

/* Used by destructible_take_damage. */
struct DestructibleTakeDamageHit {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ void *attacker;
    /* 0x24 */ u8 unk_24[0x8];
    /* 0x2C */ f32 unk_2C;
};

/* Used by enemy_l09_hatch_update. */
struct EnemyL09HatchRecord {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ s16 unk_32;
};

/* Used by hero_ground_probe_tyhrranosis. */
struct HeroGroundProbeTyhrranosisInfo {
    /* 0x00 */ u8 unk_00[0x1e];
    /* 0x1E */ u16 unk_1E;
    /* 0x20 */ u8 unk_20[0x1c];
    /* 0x3C */ s32 unk_3C;
};

/* Used by hero_l09_ground_probe. */
struct HeroL09GroundProbeInfo {
    /* 0x00 */ u8 unk_00[0x1e];
    /* 0x1E */ u16 unk_1E;
    /* 0x20 */ u8 unk_20[0x1c];
    /* 0x3C */ s32 unk_3C;
};

/* Used by radar_l09_draw. */
struct RadarL09Vars {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 moby_group_index;
    /* 0x08 */ u8 unk_08[0x60];
    /* 0x68 */ s32 moby_index;
};

/* Used by route_estimate_cost. */
struct RouteEstimateCostFrom {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
};

/* Used by tyhrranosis_objective_update. */
struct TyhrranosisObjectiveRecord {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ u8 unk_40[0x30];
    /* 0x70 */ vu0_v4 unk_70;
};

/* Used by destructible_turret_update. */
struct DestructibleTurretVel {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
};

/* Used by ride_held_moby_place and ship_set_pose_tyhrranosis. */
struct ShipSetPoseTyhrranosisRecord {
    /* 0x000 */ u8 unk_00[0x10];
    /* 0x010 */ vu0_v4 unk_10;
    /* 0x020 */ u8 unk_20[0x20];
    /* 0x040 */ s32 unk_40;
    /* 0x044 */ s32 unk_44;
    /* 0x048 */ s32 unk_48;
    /* 0x04C */ u8 unk_4C[0xa4];
    /* 0x0F0 */ vu0_v4 unk_F0;
    /* 0x100 */ vu0_v4 unk_100;
};

/* Used by tyhrranosis_objective_update. */
struct TyhrranosisObjectiveDL09 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0xd0];
    /* 0xF0 */ vu0_v4 unk_F0;
};

#endif
