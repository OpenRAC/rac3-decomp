#ifndef PVARS_HOLOSTAR_STUDIOS_CLANK_H
#define PVARS_HOLOSTAR_STUDIOS_CLANK_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the holostar studios clank code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by blade_enemy_blades_draw. */
struct BladeEnemyBladesVars {
    /* 0x000 */ u8 unk_00[0x220];
    /* 0x220 */ s32 unk_220;
    /* 0x224 */ u8 unk_224[0x14];
    /* 0x238 */ f32 texture_scroll;
    /* 0x23C */ u8 unk_23C[0x80];
    /* 0x2BC */ s32 trail_head;
};

/* Used by blade_enemy_die and blade_enemy_init. */
struct BladeEnemyVars {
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
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ u8 unk_A8[0x168];
    /* 0x210 */ s32 unk_210;
    /* 0x214 */ u8 unk_214[4];
    /* 0x218 */ s32 unk_218;
    /* 0x21C */ s32 unk_21C;
    /* 0x220 */ s32 unk_220;
    /* 0x224 */ u8 unk_224[4];
    /* 0x228 */ s32 unk_228;
    /* 0x22C */ u8 unk_22C[0x14];
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ s32 unk_244;
    /* 0x248 */ u8 unk_248[4];
    /* 0x24C */ f32 rotation_z;
    /* 0x250 */ vu0_v4 unk_250;
    /* 0x260 */ u8 unk_260[0x30];
    /* 0x290 */ vu0_v4 unk_290;
    /* 0x2A0 */ u8 unk_2A0[0x10];
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ f32 angle;
    /* 0x2B8 */ f32 unk_2B8;
    /* 0x2BC */ s32 unk_2BC;
};

/* Used by blade_enemy_walk. */
struct BladeEnemyWalkVars {
    /* 0x000 */ u8 unk_00[0x23c];
    /* 0x23C */ s32 area_index;
    /* 0x240 */ u8 unk_240[8];
    /* 0x248 */ u8 current_node_out[0x38];
    /* 0x280 */ u8 waypoint_out[1];
};

/* Used by bobbing_platform_twin_update_holostar. */
struct BobbingPlatformTwinUpdateHolostarVars {
    /* 0x00 */ u8 unk_00[0x6c];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ u8 unk_7C[4];
    /* 0x80 */ vu0_v4 new_pos;
};

/* Used by breakable_prop_b_draw_glows. */
struct BreakablePropBDrawGlowsVars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ f32 scale;
};

/* Used by breakable_prop_draw_glow. */
struct BreakablePropDrawGlowVars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ f32 scale;
};

/* Used by breakable_scenery_glow_draw. */
struct BreakableSceneryGlowVars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ f32 scale;
};

/* Used by breakable_scenery_proxy_update and breakable_scenery_update. */
struct BreakableSceneryVars {
    /* 0x00 */ s32 group;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ f32 unk_08;
};

/* Used by breakable_shrubs_draw, breakable_shrubs_init and breakable_shrubs_update. */
struct BreakableShrubsVars {
    /* 0x00 */ s32 group_db6;
    /* 0x04 */ s32 group_d9d;
};

/* Used by charge_shot_cancel, charge_shot_hold and 2 more. */
struct ChargeShotVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ s32 charge_frames;
    /* 0x14 */ s32 flight_frames;
    /* 0x18 */ u8 unk_18[0x14];
    /* 0x2C */ s16 light;
    /* 0x2E */ s16 charge_requested;
    /* 0x30 */ u8 unk_30[0x10];
    /* 0x40 */ s16 variant;
};

/* Used by enemy_1be3_attack_damage. */
struct Enemy1be3AttackVars {
    /* 0x000 */ u8 unk_00[0x2cc];
    /* 0x2CC */ s32 unk_2CC;
    /* 0x2D0 */ u8 unk_2D0[0x34];
    /* 0x304 */ s32 unk_304;
};

/* Used by enemy_1be3_die. */
struct Enemy1be3L23Vars {
    /* 0x000 */ u8 unk_00[0x2f8];
    /* 0x2F8 */ f32 angle;
    /* 0x2FC */ f32 unk_2FC;
};

/* Used by enemy_1be3_move. */
struct Enemy1be3Vars {
    /* 0x000 */ u8 unk_00[0xa8];
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ u8 unk_AC[0x21c];
    /* 0x2C8 */ s32 mode;
    /* 0x2CC */ u8 unk_2CC[0x44];
    /* 0x310 */ vu0_v4 position;
    /* 0x320 */ vu0_v4 unk_320;
};

/* Used by falling_prop_b_update. */
struct FallingPropBVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 height;
    /* 0x08 */ s32 sound;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 links[1];
};

/* Used by fight_hud_update. */
struct FightHudVars {
    /* 0x000 */ u8 unk_00[0xc];
    /* 0x00C */ s32 unk_0C;
    /* 0x010 */ u8 unk_10[0x10];
    /* 0x020 */ f32 unk_20;
    /* 0x024 */ f32 unk_24;
    /* 0x028 */ u8 unk_28[0x148];
    /* 0x170 */ f32 unk_170;
    /* 0x174 */ f32 unk_174;
};

/* Used by fight_hud_update. */
struct FightHudL23Vars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ u8 unk_34[0x354];
    /* 0x388 */ s32 unk_388;
};

/* Used by fight_moby_set_destination. */
struct FightMobySetDestinationVars {
    /* 0x000 */ u8 unk_00[0x3b8];
    /* 0x3B8 */ s16 unk_3B8;
    /* 0x3BA */ u8 unk_3BA[0x1a];
    /* 0x3D4 */ s32 unk_3D4;
    /* 0x3D8 */ u8 unk_3D8[0x178];
    /* 0x550 */ vu0_v4 unk_550;
};

/* Used by flap_lower_update. */
struct FlapLowerVars {
    /* 0x00 */ s32 rate;
};

/* Used by floor_switch_pressed. */
struct FloorSwitchPressedVars {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[0xc];
    /* 0x30 */ s32 level_visited_index;
};

/* Used by giant_clank_shot_spawn. */
struct GiantClankVars {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ void *parent;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 target;
    /* 0x2C */ f32 unk_2C;
};

/* Used by hanging_prop_dust_draw. */
struct HangingPropDustVars {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[0x18];
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ vu0_v4 unk_30;
};

/* Used by hero_update_state_holostar. */
struct HeroUpdateStateHolostarVars {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ s32 unk_34;
};

/* Used by holostar_boss_advance_stage and holostar_boss_upkeep. */
struct HolostarBossL23Vars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[0x12a];
    /* 0x160 */ struct ColourPulse pulse;
    /* 0x170 */ u8 unk_170[0x10];
    /* 0x180 */ void *target;
    /* 0x184 */ s16 unk_184;
    /* 0x186 */ u8 unk_186[0xa];
    /* 0x190 */ vu0_v4 look;
    /* 0x1A0 */ u8 unk_1A0[0x160];
    /* 0x300 */ s32 unk_300;
    /* 0x304 */ u8 unk_304[0x34];
    /* 0x338 */ f32 unk_338;
    /* 0x33C */ s32 unk_33C;
    /* 0x340 */ u8 unk_340[0x40];
    /* 0x380 */ f32 length;
    /* 0x384 */ f32 angle;
    /* 0x388 */ s32 unk_388;
    /* 0x38C */ u8 unk_38C[4];
    /* 0x390 */ u32 stage;
    /* 0x394 */ u8 unk_394[4];
    /* 0x398 */ s32 unk_398;
};

/* Used by holostar_boss_debug_lines_draw. */
struct HolostarBossDebugLinesVars {
    /* 0x000 */ u8 unk_00[0x170];
    /* 0x170 */ vu0_v4 unk_170;
    /* 0x180 */ u8 unk_180[4];
    /* 0x184 */ s16 unk_184;
    /* 0x186 */ u8 unk_186[0x1da];
    /* 0x360 */ vu0_v4 unk_360;
    /* 0x370 */ u8 unk_370[0x10];
    /* 0x380 */ f32 unk_380;
    /* 0x384 */ f32 angle;
};

/* Used by holostar_boss_init. */
struct HolostarBossVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x24];
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ u8 unk_AC[0x1f8];
    /* 0x2A4 */ f32 unk_2A4;
    /* 0x2A8 */ u8 unk_2A8[0x10];
    /* 0x2B8 */ f32 unk_2B8;
    /* 0x2BC */ u8 unk_2BC[0x20];
    /* 0x2DC */ s32 unk_2DC;
    /* 0x2E0 */ s32 unk_2E0;
    /* 0x2E4 */ s32 unk_2E4;
    /* 0x2E8 */ u8 unk_2E8[0x18];
    /* 0x300 */ s32 unk_300;
    /* 0x304 */ s32 unk_304;
    /* 0x308 */ f32 rotation_z;
    /* 0x30C */ s32 unk_30C;
    /* 0x310 */ u8 unk_310[4];
    /* 0x314 */ s32 unk_314;
    /* 0x318 */ s32 unk_318;
    /* 0x31C */ s32 unk_31C;
    /* 0x320 */ u8 unk_320[4];
    /* 0x324 */ s32 unk_324;
    /* 0x328 */ s32 unk_328;
    /* 0x32C */ s32 unk_32C;
    /* 0x330 */ s32 unk_330;
    /* 0x334 */ s32 unk_334;
    /* 0x338 */ f32 max_health;
    /* 0x33C */ s32 unk_33C;
    /* 0x340 */ s32 unk_340;
    /* 0x344 */ s32 unk_344;
    /* 0x348 */ s32 unk_348;
    /* 0x34C */ s32 unk_34C;
    /* 0x350 */ vu0_v4 unk_350;
    /* 0x360 */ vu0_v4 unk_360;
    /* 0x370 */ vu0_v4 pos;
    /* 0x380 */ s32 unk_380;
    /* 0x384 */ s32 unk_384;
    /* 0x388 */ s32 unk_388;
    /* 0x38C */ s32 unk_38C;
    /* 0x390 */ s32 unk_390;
    /* 0x394 */ u8 unk_394[4];
    /* 0x398 */ s32 unk_398;
};

/* Used by holostar_boss_pick_point_off_hero. */
struct HolostarBossPickPointOffHeroVars {
    /* 0x000 */ u8 unk_00[0x378];
    /* 0x378 */ f32 unk_378;
};

/* Used by holostar_boss_reset_stage. */
struct HolostarBossResetStageVars {
    /* 0x000 */ u8 unk_00[0x390];
    /* 0x390 */ s32 unk_390;
};

/* Used by holostar_boss_tick. */
struct HolostarBossTickVars {
    /* 0x000 */ u8 unk_00[0x31c];
    /* 0x31C */ s32 unk_31C;
    /* 0x320 */ u8 unk_320[0x10];
    /* 0x330 */ u8 unk_330[1];
};

/* Used by holostar_fight_camera_update, holostar_fight_enter_body1 and 7 more. */
struct HolostarFightVars {
    /* 0x000 */ s32 unk_00;
    /* 0x004 */ s32 unk_04;
    /* 0x008 */ s32 moby_index;
    /* 0x00C */ s32 unk_0C;
    /* 0x010 */ struct Moby *owner;
    /* 0x014 */ s32 flag;
    /* 0x018 */ s32 flag2;
    /* 0x01C */ s32 unk_1C;
    /* 0x020 */ f32 hero_health_ratio;
    /* 0x024 */ f32 opponent_health_ratio;
    /* 0x028 */ s32 unk_28;
    /* 0x02C */ s32 unk_2C;
    /* 0x030 */ s32 unk_30;
    /* 0x034 */ s32 unk_34;
    /* 0x038 */ s32 unk_38;
    /* 0x03C */ s32 unk_3C;
    /* 0x040 */ u8 unk_40[4];
    /* 0x044 */ s32 unk_44;
    /* 0x048 */ s32 unk_48;
    /* 0x04C */ s32 unk_4C;
    /* 0x050 */ s32 unk_50;
    /* 0x054 */ s32 unk_54;
    /* 0x058 */ s32 unk_58;
    /* 0x05C */ s32 unk_5C;
    /* 0x060 */ u8 unk_60[4];
    /* 0x064 */ s32 hold_timer;
    /* 0x068 */ s32 idle_line_timer;
    /* 0x06C */ u8 unk_6C[4];
    /* 0x070 */ vu0_v4 last_hero_position;
    /* 0x080 */ s32 moby_index2;
    /* 0x084 */ s32 unk_84;
    /* 0x088 */ s32 group_88;
    /* 0x08C */ s32 cuboid_index;
    /* 0x090 */ s32 group_90;
    /* 0x094 */ s32 group_94;
    /* 0x098 */ s32 group_98;
    /* 0x09C */ u8 unk_9C[4];
    /* 0x0A0 */ s32 unk_A0;
    /* 0x0A4 */ s32 unk_A4;
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ s32 unk_AC;
    /* 0x0B0 */ s32 target;
    /* 0x0B4 */ s32 zone;
    /* 0x0B8 */ s32 cuboid_index2;
    /* 0x0BC */ u8 unk_BC[4];
    /* 0x0C0 */ s32 cuboid_index3;
    /* 0x0C4 */ s32 unk_C4;
    /* 0x0C8 */ s32 unk_C8;
    /* 0x0CC */ s32 unk_CC;
    /* 0x0D0 */ u8 unk_D0[0x90];
    /* 0x160 */ s32 queued_line;
    /* 0x164 */ s32 finished_line;
    /* 0x168 */ s32 current_line;
    /* 0x16C */ s32 unk_16C;
    /* 0x170 */ s32 unk_170;
    /* 0x174 */ f32 unk_174;
    /* 0x178 */ u8 unk_178[4];
    /* 0x17C */ s32 track;
};

/* Used by holostar_fight_camera_update. */
struct HolostarFightCameraVars {
    /* 0x000 */ u8 unk_00[0x300];
    /* 0x300 */ s32 unk_300;
};

/* Used by holostar_projectile_draw and holostar_projectile_spawn. */
struct HolostarProjectileVars {
    /* 0x00 */ s32 target_moby;
    /* 0x04 */ s32 owner;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 homing;
    /* 0x10 */ vu0_v4 velocity;
};

/* Used by homing_shooter_check_destroy, homing_shooter_fire and homing_shooter_update. */
struct HomingShooterVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 top;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ vu0_v4 position;
};

/* Used by homing_shooter_init. */
struct HomingShooterL23Vars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ vu0_v4 position;
};

/* Used by moby_spin_update_holostar. */
struct MobySpinUpdateHolostarVars {
    /* 0x00 */ f32 angle;
    /* 0x04 */ f32 unk_04;
};

/* Used by projectile_draw_holostar. */
struct ProjectileDrawHolostarVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ f32 tex;
    /* 0x18 */ f32 unk_18;
};

/* Used by projectile_hit_test_holostar. */
struct ProjectileHitTestHolostarVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[8];
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 damage;
};

/* Used by projectile_spawn. */
struct ProjectileL23Vars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ f32 unk_1C;
};

/* Used by shrub_debris_spawn. */
struct ShrubDebrisVars {
    /* 0x00 */ u8 unk_00[0x54];
    /* 0x54 */ s32 unk_54;
};

/* Used by straight_shooter_check_destroy, straight_shooter_fire and straight_shooter_update. */
struct StraightShooterVars {
    /* 0x00 */ s32 cooldown;
    /* 0x04 */ f32 yaw_speed;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ vu0_v4 home_position;
};

/* Used by straight_shooter_init. */
struct StraightShooterL23Vars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ vu0_v4 unk_10;
};

/* Used by swing_gate_negative_update and swing_gate_positive_update. */
struct SwingGateVars {
    /* 0x00 */ s32 rate;
};

/* Used by vec_add_ba_q. */
struct VecAddBaQVars {
    /* 0x00 */ vu0_v4 unk_00;
};

/* Used by wave_enemy_init, wave_enemy_post_update and 3 more. */
struct WaveEnemyVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[0x3a];
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x14];
    /* 0x098 */ f32 unk_98;
    /* 0x09C */ s32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ u8 unk_AC[0xb4];
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ u8 unk_220[0x20];
    /* 0x240 */ s32 timer;
    /* 0x244 */ f32 unk_244;
    /* 0x248 */ s32 path_index2;
    /* 0x24C */ s32 unk_24C;
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ f32 heading;
    /* 0x258 */ f32 unk_258;
    /* 0x25C */ f32 angle;
    /* 0x260 */ struct JointLayer layer;
    /* 0x2A0 */ s32 unk_2A0;
    /* 0x2A4 */ s32 unk_2A4;
    /* 0x2A8 */ s32 path_index;
    /* 0x2AC */ s32 current_node;
    /* 0x2B0 */ vu0_v4 unk_2B0;
    /* 0x2C0 */ vu0_v4 target;
};

#endif
