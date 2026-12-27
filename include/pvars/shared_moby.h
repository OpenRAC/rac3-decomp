#ifndef PVARS_SHARED_MOBY_H
#define PVARS_SHARED_MOBY_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the shared moby code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by ball_bot_spawner_moby_update. */
struct BallBotSpawnerMobyVars {
    /* 0x000 */ u8 unk_00[0x1a0];
    /* 0x1A0 */ s32 unk_1A0;
    /* 0x1A4 */ u8 unk_1A4[0xc];
    /* 0x1B0 */ s32 unk_1B0;
    /* 0x1B4 */ s32 unk_1B4;
    /* 0x1B8 */ u8 unk_1B8[8];
    /* 0x1C0 */ s32 counter;
    /* 0x1C4 */ u8 unk_1C4[0xc];
    /* 0x1D0 */ s32 unit_index;
    /* 0x1D4 */ u8 unk_1D4[4];
    /* 0x1D8 */ s32 unk_1D8;
};

/* Used by controller_queue_line. */
struct ControllerQueueLineVars {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ s32 line;
};

/* Used by controller_spawn_actor. */
struct ControllerSpawnActorVars {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ s32 class_id;
    /* 0x44 */ u8 unk_44[4];
    /* 0x48 */ s32 moby_group_index;
};

/* Used by dissolve_streaks_draw. */
struct DissolveStreaksVars {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ f32 progress;
};

/* Used by enemy_record_ground_material. */
struct EnemyRecordGroundMaterialVars {
    /* 0x00 */ u8 unk_00[0x1c];
    /* 0x1C */ void *unk_1C;
};

/* Used by enemy_take_hit_from_pvars. */
struct EnemyTakeHitFromVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
};

/* Used by floating_attachment_moby_update. */
struct FloatingAttachmentMobyVars {
    /* 0x00 */ long tie_group;
    /* 0x08 */ s32 flags;
    /* 0x0C */ s16 level;
    /* 0x0E */ s16 active;
    /* 0x10 */ f32 angles_10;
    /* 0x14 */ f32 angles_14;
    /* 0x18 */ f32 angles_18;
    /* 0x1C */ s32 mode;
    /* 0x20 */ f32 first_angle;
    /* 0x24 */ f32 first_velocity;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ u8 unk_2C[4];
    /* 0x30 */ f32 first_speed;
    /* 0x34 */ f32 first_step;
    /* 0x38 */ f32 second_speed;
    /* 0x3C */ f32 second_step;
    /* 0x40 */ u8 unk_40[0x4a];
    /* 0x8A */ u8 present;
    /* 0x8B */ u8 unk_8B[2];
    /* 0x8D */ u8 update;
};

/* Used by func_L01_0034F5F0 and moby_fade_effect_update. */
struct MobyFadeEffectVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ s32 color;
    /* 0x08 */ struct Moby *target;
    /* 0x0C */ u8 no_particles;
    /* 0x0D */ u8 fade_out;
    /* 0x0E */ s8 unk_0E;
    /* 0x0F */ u8 unk_0F;
};

/* Used by func_L01_0044FCD0. */
struct ClassL01_0044fcd0Vars {
    /* 0x00 */ void *health;
    /* 0x04 */ u8 unk_04[0x1c];
    /* 0x20 */ void *callback;
};

/* Used by func_L01_0044FCD0. */
struct ClassL01_0044fcd02Vars {
    /* 0x00 */ void *unk_00;
};

/* Used by func_L01_00452FB0. */
struct ClassL01_00452fb0Vars {
    /* 0x00 */ void *health;
    /* 0x04 */ u8 unk_04[0x1c];
    /* 0x20 */ void *callback;
};

/* Used by func_L01_00452FB0. */
struct ClassL01_00452fb02Vars {
    /* 0x00 */ void *unk_00;
};

/* Used by func_L03_003B03A8. */
struct ClassL03_003b03a8Vars {
    /* 0x000 */ u8 unk_00[0x114];
    /* 0x114 */ s32 unk_114;
    /* 0x118 */ u8 unk_118[8];
    /* 0x120 */ s32 unk_120;
    /* 0x124 */ u8 unk_124[8];
    /* 0x12C */ s32 unk_12C;
};

/* Used by func_L13_003AF9E0. */
struct ClassL13_003af9e0Vars {
    /* 0x000 */ u8 unk_00[0x3d8];
    /* 0x3D8 */ s32 unk_3D8;
};

/* Used by func_L17_003B8B18. */
struct ClassL17_003b8b18Vars {
    /* 0x00 */ u8 unk_00[0x2c];
    /* 0x2C */ s32 count;
    /* 0x30 */ u8 unk_30[8];
    /* 0x38 */ s32 unk_38;
};

/* Used by gatling_turret_think and moby_guber_event_write_value. */
struct MobyGuberEventWriteValueVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[0x1ea];
    /* 0x220 */ u32 target;
    /* 0x224 */ u8 unk_224[4];
    /* 0x228 */ s32 unk_228;
    /* 0x22C */ u8 unk_22C[4];
    /* 0x230 */ s32 unk_230;
    /* 0x234 */ s32 unk_234;
    /* 0x238 */ s32 unk_238;
    /* 0x23C */ u8 unk_23C[0x40];
    /* 0x27C */ s32 unk_27C;
    /* 0x280 */ u8 unk_280[0x20];
    /* 0x2A0 */ s32 unk_2A0;
};

/* Used by joint_layer_hook and moby_counter_spin_update. */
struct MobyCounterSpinVars {
    /* 0x00 */ struct SpringJointLayer layer;
};

/* Used by megabot_gun_ready and megabot_gun_volley_tick. */
struct MegabotGunVars {
    /* 0x000 */ u8 unk_00[0x260];
    /* 0x260 */ void *unk_260;
    /* 0x264 */ u8 unk_264[0xf8];
    /* 0x35C */ s32 unk_35C;
    /* 0x360 */ u8 unk_360[0x20];
    /* 0x380 */ s32 unk_380;
    /* 0x384 */ u8 unk_384[4];
    /* 0x388 */ s32 unk_388;
};

/* Used by megabot_reset_volley. */
struct MegabotResetVolleyVars {
    /* 0x000 */ u8 unk_00[0x35c];
    /* 0x35C */ s32 unk_35C;
    /* 0x360 */ u8 unk_360[0x20];
    /* 0x380 */ s32 unk_380;
    /* 0x384 */ u8 unk_384[8];
    /* 0x38C */ s32 unk_38C;
};

/* Used by megabot_set_gun_cooldown. */
struct MegabotSetGunCooldownVars {
    /* 0x000 */ u8 unk_00[0x388];
    /* 0x388 */ s32 unk_388;
};

/* Used by megabot_start_gun_volley. */
struct MegabotStartGunVolleyVars {
    /* 0x000 */ u8 unk_00[0x35c];
    /* 0x35C */ s32 shots_35C;
    /* 0x360 */ u8 unk_360[0x20];
    /* 0x380 */ s32 unk_380;
    /* 0x384 */ u8 unk_384[8];
    /* 0x38C */ s32 shots_38C;
};

/* Used by megabot_wake_anim_done. */
struct MegabotWakeAnimDoneVars {
    /* 0x000 */ u8 unk_00[0x338];
    /* 0x338 */ f32 unk_338;
    /* 0x33C */ s32 unk_33C;
};

/* Used by moby_anim_blend_with_part. */
struct MobyAnimBlendWithPartVars {
    /* 0x000 */ u8 unk_00[0x260];
    /* 0x260 */ void *moby;
};

/* Used by moby_colour_pulse_update and vidcomic_spitter_take_hits. */
struct MobyColourPulseVars {
    /* 0x00 */ struct ColourPulse pulse;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 unk_14[0x4c];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ u8 unk_64[4];
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ u8 unk_6C[8];
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ u8 unk_78[0x24];
    /* 0x9C */ s32 unk_9C;
};

/* Used by moby_copy_visibility_from_parent. */
struct MobyCopyVisibilityFromParentVars {
    /* 0x00 */ void *parent;
};

/* Used by moby_dissolve_ghosts_update, moby_dissolve_init and moby_dissolve_update. */
struct MobyDissolveVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x30];
    /* 0x34 */ s32 spawn_timer;
    /* 0x38 */ s32 total;
    /* 0x3C */ s32 frames_left;
    /* 0x40 */ f32 progress;
    /* 0x44 */ s32 active;
    /* 0x48 */ u8 unk_48[4];
    /* 0x4C */ s32 colour;
    /* 0x50 */ f32 streak_pos;
};

/* Used by moby_enabled_in_game_mode. */
struct MobyEnabledInGameModeVars {
    /* 0x00 */ u8 unk_00[0x8c];
    /* 0x8C */ s32 filter;
};

/* Used by moby_ghost_create. */
struct MobyGhostCreateVars {
    /* 0x00 */ u8 unk_00[0x44];
    /* 0x44 */ s32 unk_44;
};

/* Used by moby_hero_scene_start. */
struct MobyHeroSceneVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ f32 angle;
    /* 0x14 */ s16 unk_14;
};

/* Used by moby_knockback_step. */
struct MobyKnockbackStepVars {
    /* 0x00 */ u8 unk_00[0x1c];
    /* 0x1C */ void *unk_1C;
};

/* Used by moby_look_at_hero. */
struct MobyLookAtHeroVars {
    /* 0x000 */ struct SpringJointLayer layer_0;
    /* 0x080 */ struct SpringJointLayer layer_80;
    /* 0x100 */ vu0_v4 unk_100;
    /* 0x110 */ u8 unk_110[4];
    /* 0x114 */ s32 timer;
    /* 0x118 */ u8 unk_118[0x10];
    /* 0x128 */ s32 unk_128;
};

/* Used by moby_motion_record_update. */
struct MobyMotionRecordVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ u8 unk_30[0x40];
    /* 0x70 */ vu0_v4 position;
    /* 0x80 */ vu0_v4 rot;
};

/* Used by moby_pick_end_point. */
struct MobyPickEndPointVars {
    /* 0x00 */ u8 unk_00[0x74];
    /* 0x74 */ u32 moby_index;
};

/* Used by moby_restore_with_holder. */
struct MobyRestoreWithHolderVars {
    /* 0x000 */ u8 unk_00[0x12c];
    /* 0x12C */ s32 unk_12C;
    /* 0x130 */ s32 unk_130;
    /* 0x134 */ s32 unk_134;
    /* 0x138 */ s32 unk_138;
    /* 0x13C */ s32 unk_13C;
};

/* Used by moby_revive_to_idle and moby_try_revive. */
struct MobyReviveToIdleVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 unk_34[0x3c];
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ u8 unk_74[0x10];
    /* 0x84 */ s32 unk_84;
};

/* Used by moby_smoke_and_sound_timed_update. */
struct MobySmokeAndSoundTimedVars {
    /* 0x00 */ s32 sound;
};

/* Used by moby_spawn_death_copy. */
struct MobySpawnDeathCopyVars {
    /* 0x00 */ struct Moby *source;
    /* 0x04 */ u8 unk_04[0x30];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 duration;
    /* 0x3C */ s32 duration2;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 oclass;
};

/* Used by moby_spawn_linked_effect. */
struct MobySpawnLinkedEffectVars {
    /* 0x00 */ u8 unk_00[0x43];
    /* 0x43 */ u8 unk_43;
};

/* Used by moby_target_record. */
struct MobyTargetRecordVars {
    /* 0x00 */ s32 unk_00;
};

/* Used by moby_trigger_once. */
struct MobyTriggerOnceVars {
    /* 0x000 */ u8 unk_00[0x14c];
    /* 0x14C */ u8 unk_14C;
    /* 0x14D */ u8 unk_14D[1];
    /* 0x14E */ s16 unk_14E;
};

/* Used by morphed_player_end_mp and morphed_player_spawn_mp. */
struct MorphedPlayerVars {
    /* 0x00 */ u8 unk_00[0x74];
    /* 0x74 */ s16 unk_74;
    /* 0x76 */ s16 unk_76;
    /* 0x78 */ u8 unk_78[4];
    /* 0x7C */ s32 unk_7C;
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ u8 unk_84[4];
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ u8 unk_8C[4];
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ s32 player_index;
};

/* Used by mp_moby_draw_gated. */
struct MpMobyDrawGatedVars {
    /* 0x00 */ u8 unk_00[0x50];
    /* 0x50 */ s32 unk_50;
};

/* Used by mp_node_rebuilt_three_times. */
struct MpNodeRebuiltThreeTimesVars {
    /* 0x00 */ u8 unk_00[0xb8];
    /* 0xB8 */ s32 unk_B8;
};

/* Used by mp_node_send_event_1. */
struct MpNodeSendEventVars {
    /* 0x00 */ u8 unk_00[0x1c];
    /* 0x1C */ s32 unk_1C;
};

/* Used by node_update. */
struct NodeVars {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u8 unk_38[4];
    /* 0x3C */ s32 unk_3C;
};

/* Used by target_arrow_draw, target_arrow_target_in_view and target_arrow_update. */
struct TargetArrowVars {
    /* 0x00 */ vu0_v4 target;
    /* 0x10 */ f32 fade;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ f32 blend;
};

/* Used by thrown_explosive_move. */
struct ThrownExplosiveVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[8];
    /* 0x18 */ u8 unk_18[8];
    /* 0x20 */ f32 damage;
    /* 0x24 */ u8 unk_24[4];
    /* 0x28 */ f32 unk_28;
};

/* Used by thrown_explosive_tint. */
struct ThrownExplosiveTintVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 timer;
};

/* Used by tyhrranoid_one_eyed_clear_leap_source. */
struct TyhrranoidOneEyedClearLeapSourceVars {
    /* 0x000 */ u8 unk_00[0x348];
    /* 0x348 */ s32 unk_348;
};

/* Used by tyhrranoid_one_eyed_copy_settings, tyhrranoid_one_eyed_end_frame and 2 more. */
struct TyhrranoidOneEyedVars {
    /* 0x000 */ u8 unk_00[0x10];
    /* 0x010 */ f32 unk_10;
    /* 0x014 */ u8 unk_14[0x4];
    /* 0x018 */ f32 unk_18;
    /* 0x01C */ u8 unk_1C[0x14];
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
    /* 0x0A4 */ u8 unk_A4[0x4];
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ u8 unk_AC[0x64];
    /* 0x110 */ f32 unk_110;
    /* 0x114 */ f32 unk_114;
    /* 0x118 */ f32 unk_118;
    /* 0x11C */ u8 unk_11C[0x4];
    /* 0x120 */ f32 unk_120;
    /* 0x124 */ u8 unk_124[0x4C];
    /* 0x170 */ u8 unk_170;
    /* 0x171 */ u8 unk_171[5];
    /* 0x176 */ u8 unk_176;
    /* 0x177 */ u8 unk_177[0x19];
    /* 0x190 */ f32 unk_190;
    /* 0x194 */ f32 unk_194;
    /* 0x198 */ u8 unk_198[4];
    /* 0x19C */ f32 unk_19C;
    /* 0x1A0 */ u8 unk_1A0[8];
    /* 0x1A8 */ u8 unk_1A8;
    /* 0x1A9 */ u8 unk_1A9[0x29];
    /* 0x1D2 */ u8 unk_1D2;
    /* 0x1D3 */ u8 unk_1D3;
    /* 0x1D4 */ u8 unk_1D4[3];
    /* 0x1D7 */ u8 unk_1D7;
    /* 0x1D8 */ u8 unk_1D8[0x48];
    /* 0x220 */ f32 unk_220;
    /* 0x224 */ f32 unk_224;
    /* 0x228 */ f32 unk_228;
    /* 0x22C */ u8 unk_22C[0x4];
    /* 0x230 */ u8 *unk_230;
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0xA];
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ u8 unk_244[0x4];
    /* 0x248 */ void *unk_248;
    /* 0x24C */ u8 unk_24C[0x2];
    /* 0x24E */ u8 unk_24E;
    /* 0x24F */ u8 unk_24F;
    /* 0x250 */ u8 layer[0x80];
    /* 0x2D0 */ s32 unk_2D0;
    /* 0x2D4 */ f32 unk_2D4;
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ f32 unk_2DC;
    /* 0x2E0 */ s32 timer_2E0;
    /* 0x2E4 */ s16 timer_2E4;
    /* 0x2E6 */ s16 unk_2E6;
    /* 0x2E8 */ s32 unk_2E8;
    /* 0x2EC */ u8 unk_2EC[4];
    /* 0x2F0 */ vu0_v4 position;
    /* 0x300 */ f32 unk_300;
    /* 0x304 */ u8 unk_304[0x4];
    /* 0x308 */ f32 unk_308;
    /* 0x30C */ u8 unk_30C[4];
    /* 0x310 */ vu0_v4 position2;
    /* 0x320 */ vu0_v4 unk_320;
    /* 0x330 */ s32 unk_330;
    /* 0x334 */ s32 unk_334;
    /* 0x338 */ s32 unk_338;
    /* 0x33C */ s32 unk_33C;
    /* 0x340 */ s32 unk_340;
    /* 0x344 */ s16 unk_344;
    /* 0x346 */ s16 unk_346;
    /* 0x348 */ u8 *unk_348;
    /* 0x34C */ f32 unk_34C;
    /* 0x350 */ f32 unk_350;
    /* 0x354 */ u8 unk_354[0x4C];
    /* 0x3A0 */ s32 unk_3A0;
    /* 0x3A4 */ u8 unk_3A4[0xC];
    /* 0x3B0 */ u8 *unk_3B0;
    /* 0x3B4 */ u8 unk_3B4[0x2C];
    /* 0x3E0 */ s32 unk_3E0;
    /* 0x3E4 */ u8 unk_3E4[0x4];
    /* 0x3E8 */ s32 path_slot;
    /* 0x3EC */ u8 *unk_3EC;
    /* 0x3F0 */ u8 unk_3F0[0x80];
    /* 0x470 */ s32 unk_470;
    /* 0x474 */ s32 unk_474;
    /* 0x478 */ s32 unk_478;
    /* 0x47C */ s32 unk_47C;
    /* 0x480 */ u8 unk_480[0x150];
    /* 0x5D0 */ s32 unk_5D0;
    /* 0x5D4 */ f32 unk_5D4;
    /* 0x5D8 */ s32 unk_5D8;
    /* 0x5DC */ s16 unk_5DC;
    /* 0x5DE */ s16 unk_5DE;
    /* 0x5E0 */ s32 unk_5E0;
    /* 0x5E4 */ s32 unk_5E4;
    /* 0x5E8 */ s32 unk_5E8;
    /* 0x5EC */ s32 unk_5EC;
};

/* Used by unit_take_hit_mp. */
struct UnitTakeHitVars {
    /* 0x00 */ void *health_block;
    /* 0x04 */ u8 unk_04[0x1c];
    /* 0x20 */ void *bangle_block;
};

/* Used by vendor_draw and vendor_update. */
struct VendorVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ void *child;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ u8 unk_20[0x40];
    /* 0x60 */ u8 unk_60[0x30];
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ s32 kind;
    /* 0x98 */ s32 unk_98;
};

/* Used by wrench_sparks. */
struct WrenchSparksVars {
    /* 0x00 */ u8 unk_00[0x78];
    /* 0x78 */ s16 unk_78;
};

/* Used by wrench_trail_draw. */
struct WrenchTrailVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 position;
    /* 0x40 */ u8 unk_40[0x30];
    /* 0x70 */ f32 age;
    /* 0x74 */ u8 unk_74[4];
    /* 0x78 */ s16 state;
};

#endif
