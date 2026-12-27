#ifndef STRUCTS_SHARED_ENEMIES_RECORDS_H
#define STRUCTS_SHARED_ENEMIES_RECORDS_H

/* Records that the shared enemies code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by enemy_reset_to_start. */
struct EnemyResetHitData {
    /* 0x00 */ u8 unk_00[7];
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u8 unk_0A[0x2e];
    /* 0x38 */ s16 unk_38;
};

/* Used by enemy_spawner_create_moby, enemy_spawner_spawn_class_1ab4 and 3 more. */
struct EnemySpawnerRecord {
    /* 0x000 */ s32 spawner;
    /* 0x004 */ u8 unk_04[0x20];
    /* 0x024 */ s32 unk_24;
    /* 0x028 */ s32 unk_28;
    /* 0x02C */ u8 unk_2C[0x4c];
    /* 0x078 */ s32 unk_78;
    /* 0x07C */ u8 unk_7C[0x44];
    /* 0x0C0 */ s32 counter;
    /* 0x0C4 */ u8 unk_C4[0x54];
    /* 0x118 */ s32 unk_118;
    /* 0x11C */ s32 moby;
    /* 0x120 */ s32 unk_120;
    /* 0x124 */ s32 rider_slot;
};

/* Used by enemy_spawner_despawn_moby, enemy_spawner_on_death and enemy_spawner_set_mark. */
struct EnemySpawnerRecord2 {
    /* 0x000 */ s32 unk_00;
    /* 0x004 */ u8 unk_04[0x48];
    /* 0x04C */ s32 timer;
    /* 0x050 */ u8 unk_50[0x1c];
    /* 0x06C */ s32 carrier_index;
    /* 0x070 */ u8 unk_70[0x14];
    /* 0x084 */ s32 unk_84;
    /* 0x088 */ u8 unk_88[4];
    /* 0x08C */ s32 counter;
    /* 0x090 */ u8 unk_90[0x30];
    /* 0x0C0 */ s32 timer2;
    /* 0x0C4 */ s32 counter2;
    /* 0x0C8 */ u8 unk_C8[0x54];
    /* 0x11C */ void *unk_11C;
};

/* Used by enemy_spawner_forget_moby. */
struct EnemySpawnerForgetRecord {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x68];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ u8 unk_70[0x14];
    /* 0x84 */ s32 unk_84;
    /* 0x88 */ u8 unk_88[0x38];
    /* 0xC0 */ s32 timer;
    /* 0xC4 */ s32 counter;
};

/* Used by enemy_spawner_spawn_carrier. */
struct EnemySpawnerSpawnRecord {
    /* 0x00 */ s32 class_id;
    /* 0x04 */ u8 unk_04[0x68];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ u8 unk_70[0x50];
    /* 0xC0 */ s32 counter;
};

/* Used by flying_enemy_end_frame_us and moby_bank_to_velocity_us. */
struct FlyingEnemyEndRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x11];
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32[0x36];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[3];
    /* 0x6F */ u8 unk_6F;
    /* 0x70 */ u8 unk_70[0x26];
    /* 0x96 */ u16 unk_96;
    /* 0x98 */ u8 unk_98[0x38];
    /* 0xD0 */ u8 unk_D0[0x20];
    /* 0xF0 */ f32 unk_F0;
};

/* Used by mecha_tyhrranoid_copy_spawn_settings. */
struct MechaTyhrranoidCopySourceVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[4];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 unk_30[0x2c];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ u8 unk_60[8];
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ u8 unk_6C[8];
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ u8 unk_7C[0xc];
    /* 0x88 */ s32 unk_88;
};

/* Used by moby_mover_run. */
struct MobyMoverRunObject {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ u8 unk_20[0xa0];
    /* 0xC0 */ u8 unk_C0[0x30];
    /* 0xF0 */ vu0_v4 rotation;
};

/* Used by muzzle_flash_spawn. */
struct MuzzleFlashRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[0xf];
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x32];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0x4c];
    /* 0xB8 */ void *parent;
    /* 0xBC */ u8 unk_BC[4];
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ vu0_v4 unk_D0;
    /* 0xE0 */ vu0_v4 unk_E0;
};

/* Used by muzzle_flash_spawn. */
struct MuzzleFlashParent {
    /* 0x00 */ u8 unk_00[0xc0];
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ vu0_v4 unk_D0;
    /* 0xE0 */ vu0_v4 unk_E0;
};

/* Used by nav_check_drop_ahead, nav_find_waypoint and 8 more. */
struct GoalRecord {
    /* 0x00 */ vu0_v4 goal;
    /* 0x10 */ vu0_v4 goal_point;
    /* 0x20 */ vu0_v4 goal_point2;
    /* 0x30 */ vu0_v4 goal2;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ f32 temp_f0_7;
    /* 0x48 */ u8 unk_48[8];
    /* 0x50 */ s32 temp_a0_2;
    /* 0x54 */ u8 unk_54[4];
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ u8 unk_5C[0x14];
    /* 0x70 */ vu0_v4 position;
};

/* Used by rider_carrier_attach, rider_carrier_attach_from_group and rider_carrier_place_rider. */
struct RiderCarrierAttachRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ u8 update_dist;
    /* 0x31 */ u8 unk_31[1];
    /* 0x32 */ u16 draw_dist;
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0xba];
    /* 0xF0 */ vu0_v4 unk_F0;
};

/* Used by rider_carrier_move. */
struct RiderCarrierCuboid {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ vu0_v4 unk_70;
};

/* Used by steer. */
struct SteerRecord {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ s32 unk_20;
};

/* Used by target. */
struct TargetVars {
    /* 0x000 */ u8 unk_00[0x2e0];
    /* 0x2E0 */ vu0_v4 unk_2E0;
    /* 0x2F0 */ u8 unk_2F0[0x20];
    /* 0x310 */ vu0_v4 unk_310;
};

/* Used by tyhrranoid_copy_settings. */
struct TyhrranoidCopySettingsRecord {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 radius;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 radius_2;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[0x10];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31[7];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u8 unk_3C[0x2c];
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ u8 unk_6C[0xc];
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ u8 unk_7C[4];
    /* 0x80 */ u8 unk_80;
    /* 0x81 */ u8 unk_81[3];
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ u16 unk_8C;
};

/* Used by tyhrranoid_four_eyed_volley_fire_us. */
struct TyhrranoidFourEyedRecord {
    /* 0x000 */ u8 unk_00[0x44];
    /* 0x044 */ u8 type;
    /* 0x045 */ u8 unk_45[0x1a];
    /* 0x05F */ u8 unk_5F;
    /* 0x060 */ u8 unk_60[0xd0];
    /* 0x130 */ vu0_v4 unk_130;
};

/* Used by tyhrranoid_saucer_copy_settings. */
struct TyhrranoidSaucerCopySourceVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 radius_2DC;
    /* 0x10 */ s32 map_path_index;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[0xc];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 drop_path_index_34_c;
    /* 0x3C */ u8 unk_3C[4];
    /* 0x40 */ s32 cuboid_index;
    /* 0x44 */ s32 cuboid_index2;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ u8 unk_4C[0x1c];
    /* 0x68 */ s32 rec_index;
    /* 0x6C */ u8 unk_6C[0x1c];
    /* 0x88 */ s32 unk_88;
};

/* Used by tyhrranoid_saucer_park. */
struct TyhrranoidSaucerParkRecord {
    /* 0x00 */ u8 unk_00[7];
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u8 unk_0A[0x2e];
    /* 0x38 */ s16 unk_38;
};

/* Used by tyhrranoid_three_eyed_volley, tyhrranoid_three_eyed_check_knockback,
   tyhrranoid_three_eyed_melee and 4 more. */
struct TyhrranoidThreeEyedRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10[0x11];
    /* 0x21 */ u8 group;
    /* 0x22 */ u8 unk_22;
    /* 0x23 */ u8 opacity;
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x4];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 unk_30[0x4];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0xc];
    /* 0x42 */ u8 unk_42;
    /* 0x43 */ u8 unk_43;
    /* 0x44 */ u8 unk_44[0x4];
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ u8 unk_4C[0x14];
    /* 0x60 */ u8 unk_60;
    /* 0x61 */ u8 unk_61[0x7];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0x29];
    /* 0x95 */ u8 unk_95;
    /* 0x96 */ u16 unk_96;
};

/* Used by tyhrranoid_three_eyed_go_dormant. */
struct TyhrranoidThreeEyedTargetInfo {
    /* 0x00 */ u8 unk_00[7];
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u8 unk_0A[0x2e];
    /* 0x38 */ s16 unk_38;
};

/* Used by enemy_spawner_spawn_saucers. */
struct EnemySpawnerSpawnSaucersPointVars {
    /* 0x00 */ u8 unk_00[0x3c];
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ u8 unk_40[0xc];
    /* 0x4C */ s32 unk_4C;
};

/* Used by mecha_beam_draw. */
struct MechaBeamVars2 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ f32 unk_30;
};

/* Used by rider_carrier_update. */
struct RiderCarrierVars2 {
    /* 0x000 */ u8 unk_00[0x64];
    /* 0x064 */ void *unk_64;
    /* 0x068 */ void *unk_68;
    /* 0x06C */ s32 unk_6C;
    /* 0x070 */ u8 unk_70[0x10];
    /* 0x080 */ vu0_v4 unk_80;
    /* 0x090 */ vu0_v4 unk_90;
    /* 0x0A0 */ u8 unk_A0[0xbbc];
    /* 0xC5C */ s32 unk_C5C;
    /* 0xC60 */ u8 unk_C60[0x94];
    /* 0xCF4 */ s32 unk_CF4;
    /* 0xCF8 */ s32 unk_CF8;
    /* 0xCFC */ u8 unk_CFC[0x10];
    /* 0xD0C */ s32 unk_D0C;
    /* 0xD10 */ u8 unk_D10[0x8];
    /* 0xD18 */ s32 unk_D18;
    /* 0xD1C */ s32 unk_D1C;
};

/* Used by tyhrranoid_pick_spot. */
struct TyhrranoidPickSpotArea {
    /* 0x00 */ u8 unk_00[0x12];
    /* 0x12 */ s16 count;
    /* 0x14 */ u8 unk_14[0xc];
    /* 0x20 */ s32 *unk_20;
};

/* Used by tyhrranoid_start_attack. */
struct TyhrranoidStartAttackChild {
    /* 0x000 */ u8 unk_00[0x390];
    /* 0x390 */ s32 state;
    /* 0x394 */ u8 unk_394[0x1a];
    /* 0x3AE */ u8 unk_3AE;
};

/* Used by tyhrranoid_three_eyed_move_to_point. */
struct TyhrranoidThreeEyedMoveToPointArea {
    /* 0x00 */ u8 unk_00[0x32];
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ u8 unk_34[0xc];
    /* 0x40 */ s32 *unk_40;
};

/* Used by tyhrranoid_three_eyed_perceive. */
struct TyhrranoidThreeEyedPerceiveHero {
    /* 0x0000 */ u8 unk_00[0xd0];
    /* 0x00D0 */ vu0_v4 unk_D0;
    /* 0x00E0 */ u8 unk_E0[0x24e0];
    /* 0x25C0 */ s32 unk_25C0;
};

/* Used by enemy_group_alert. */
struct EnemyGroupAlertVars {
    /* 0x000 */ u8 unk_00[0x27c];
    /* 0x27C */ s32 unk_27C;
    /* 0x280 */ u8 unk_280[0x24];
    /* 0x2A4 */ s32 unk_2A4;
};

/* Used by enemy_spawner_is_mark_objective, enemy_spawner_kill_count and 1 more. */
struct EnemySpawnerIsMarkObjectiveVars {
    /* 0x00 */ u8 unk_00[0x44];
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ u8 unk_48[0x4];
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ u8 unk_50[0x74];
    /* 0xC4 */ s32 unk_C4;
};

/* Used by mecha_tyhrranoid_perceive. */
struct MechaTyhrranoidPerceiveRatchet {
    /* 0x0000 */ u8 unk_00[0xd0];
    /* 0x00D0 */ vu0_v4 unk_D0;
    /* 0x00E0 */ u8 unk_E0[0x24e0];
    /* 0x25C0 */ s32 unk_25C0;
};

/* Used by moby_group_flag_pvar_2d8, moby_group_flag_pvar_2e0 and 1 more. */
struct MobyGroupFlagPvar2d8Vars {
    /* 0x000 */ u8 unk_00[0x2d8];
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ u8 unk_2DC[0x4];
    /* 0x2E0 */ s32 unk_2E0;
    /* 0x2E4 */ u8 unk_2E4[0x4];
    /* 0x2E8 */ s32 unk_2E8;
};

/* Used by rider_carrier_next_waypoint. */
struct RiderCarrierNextWaypointPath {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
};

/* Used by rider_carrier_update. */
struct RiderCarrierRecord {
    /* 0x00 */ u8 unk_00[0x64];
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ f32 unk_7C;
};

/* Used by find_open_move_point, hover_vehicle_corner_collide and 5 more. */
struct Trace003A9978CollResult {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ void *moby;
    /* 0x1C */ u8 unk_1C[0x4];
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ u8 unk_30[0x10];
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ u8 unk_50[0x5a];
    /* 0xAA */ s16 unk_AA;
};

/* Used by tyhrranoid_l04_group_alert and tyhrranoid_three_eyed_clear_deploy_value. */
struct TyhrranoidL04GroupAlertVars {
    /* 0x000 */ u8 unk_00[0x2e8];
    /* 0x2E8 */ s32 unk_2E8;
    /* 0x2EC */ u8 unk_2EC[0xc];
    /* 0x2F8 */ s32 unk_2F8;
    /* 0x2FC */ u8 unk_2FC[0x7c];
    /* 0x378 */ s32 unk_378;
    /* 0x37C */ u8 unk_37C[0x68];
    /* 0x3E4 */ s32 unk_3E4;
};

/* Used by tyhrranoid_three_eyed_perceive. */
struct TyhrranoidThreeEyedPerceiveRecord {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x70];
    /* 0x98 */ s32 unk_98;
};

/* Used by tyhrranoid_three_eyed_init. */
struct TyhrranoidThreeEyedRecord2 {
    /* 0x00 */ u8 unk_00[0x32];
    /* 0x32 */ u16 draw_dist;
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x62];
    /* 0x98 */ s32 unk_98;
};

/* Used by tyhrranoid_three_eyed_init. */
struct TyhrranoidThreeEyedRecord3 {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ u8 unk_40[0x38];
    /* 0x78 */ f32 rotation_z;
    /* 0x7C */ u8 unk_7C[0x1c];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 unk_9C[0xe];
    /* 0xAA */ s16 unk_AA;
};

#endif
