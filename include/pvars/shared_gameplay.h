#ifndef PVARS_SHARED_GAMEPLAY_H
#define PVARS_SHARED_GAMEPLAY_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the shared gameplay code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by ammo_pickup_draw_sparkles, ammo_pickup_net_event and 2 more. */
struct AmmoPickup2Vars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 player_uid;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 weapon_id;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
};

/* Used by ammo_pickup_spawn and ammo_pickup_update. */
struct AmmoPickupVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x28];
    /* 0x48 */ f32 move_limit_sq;
    /* 0x4C */ u8 unk_4C[0x10];
    /* 0x5C */ u8 unk_5C;
    /* 0x5D */ u8 unk_5D[3];
    /* 0x60 */ s32 rounds;
    /* 0x64 */ u8 unk_64[4];
    /* 0x68 */ s32 item;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ f32 position_z;
    /* 0x78 */ u8 unk_78[1];
    /* 0x79 */ u8 unk_79;
};

/* Used by arc_burst_spawn_effects and arc_burst_update. */
struct ArcBurstSpawnEffectsVars {
    /* 0x00 */ s32 timer;
    /* 0x04 */ s32 gun;
    /* 0x08 */ s32 unk_08;
};

/* Used by arc_shot_draw. */
struct ArcShot2Vars {
    /* 0x00 */ u8 unk_00[0xc0];
    /* 0xC0 */ s32 params;
    /* 0xC4 */ u8 unk_C4[8];
    /* 0xCC */ f32 phase;
};

/* Used by arc_shot_update_curve. */
struct ArcShotVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 unk_30[0x80];
    /* 0xB0 */ vu0_v4 unk_B0;
    /* 0xC0 */ void *unk_C0;
    /* 0xC4 */ s32 kind;
    /* 0xC8 */ s32 unk_C8;
    /* 0xCC */ s32 unk_CC;
    /* 0xD0 */ s32 owner;
    /* 0xD4 */ f32 scale;
};

/* Used by area_l04_switch_update. */
struct AreaSwitchVars {
    /* 0x00 */ u8 unk_00[0x7e];
    /* 0x7E */ s8 unk_7E;
};

/* Used by bait_creature_step_measure. */
struct BaitCreatureStepMeasureVars {
    /* 0x000 */ u8 unk_00[0x514];
    /* 0x514 */ f32 unk_514;
    /* 0x518 */ f32 unk_518;
    /* 0x51C */ s32 unk_51C;
    /* 0x520 */ vu0_v4 offset;
};

/* Used by ball_bot_spawner_net_think, ball_bot_spawner_net_update and ball_bot_spawner_tick. */
struct BallBotSpawnerNetVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 saved_health;
    /* 0x034 */ s16 saved_health2;
    /* 0x036 */ u8 unk_36[0x8];
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 unk_3F[0xa1];
    /* 0x0E0 */ struct HitReaction reaction;
    /* 0x1A0 */ s32 team;
    /* 0x1A4 */ u8 unk_1A4[4];
    /* 0x1A8 */ s32 bot;
    /* 0x1AC */ s32 bot_uid;
    /* 0x1B0 */ s32 unk_1B0;
    /* 0x1B4 */ s32 state;
    /* 0x1B8 */ s32 counter;
    /* 0x1BC */ u8 unk_1BC[0x4];
    /* 0x1C0 */ s32 unk_1C0;
    /* 0x1C4 */ f32 saved_health3;
    /* 0x1C8 */ f32 current_target;
    /* 0x1CC */ s32 saved_spawn_delay;
    /* 0x1D0 */ s32 unk_1D0;
    /* 0x1D4 */ s32 counter2;
};

/* Used by bangle_break_off, koros_vent_break_side_bangle and 3 more. */
struct KorosVentVars {
    /* 0x00 */ f32 health_left;
    /* 0x04 */ u16 health_left3;
    /* 0x06 */ u8 unk_06[0x30];
    /* 0x36 */ u16 bangle_count;
    /* 0x38 */ u8 unk_38[8];
    /* 0x40 */ s32 health_left2;
    /* 0x44 */ s32 vent_frames;
    /* 0x48 */ s32 vent_side;
};

/* Used by base_core_think and damage_event_add. */
struct BaseCoreThinkVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ s16 unk_34;
    /* 0x36 */ u8 unk_36[0x3a];
    /* 0x70 */ struct ColourPulse pulse;
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ u8 unk_84[4];
    /* 0x88 */ s32 unk_88;
};

/* Used by base_structure_destroyed_effects, base_structure_take_hit and base_structure_update. */
struct BaseStructureVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ s16 unk_34;
    /* 0x36 */ u8 unk_36[2];
    /* 0x38 */ u8 team2;
    /* 0x39 */ u8 unk_39[5];
    /* 0x3E */ u8 unk_3E;
    /* 0x3F */ u8 unk_3F[0x31];
    /* 0x70 */ struct ColourPulse pulse;
    /* 0x80 */ u8 unk_80[4];
    /* 0x84 */ s32 timer;
    /* 0x88 */ s32 team;
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ s32 hum_slot;
};

/* Used by battledrone_init. */
struct BattledroneVars {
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
    /* 0x0AC */ u8 unk_AC[0xc4];
    /* 0x170 */ u8 unk_170;
    /* 0x171 */ u8 unk_171[0x1f];
    /* 0x190 */ f32 unk_190;
    /* 0x194 */ f32 unk_194;
    /* 0x198 */ u8 unk_198[4];
    /* 0x19C */ f32 unk_19C;
    /* 0x1A0 */ u8 unk_1A0[8];
    /* 0x1A8 */ u8 unk_1A8;
    /* 0x1A9 */ u8 unk_1A9[0x2e];
    /* 0x1D7 */ u8 unk_1D7;
    /* 0x1D8 */ u8 unk_1D8[0xf8];
    /* 0x2D0 */ s32 unk_2D0;
    /* 0x2D4 */ u8 unk_2D4[0x10];
    /* 0x2E4 */ s32 unk_2E4;
    /* 0x2E8 */ u8 unk_2E8[0x14];
    /* 0x2FC */ s32 unk_2FC;
    /* 0x300 */ u8 unk_300[0x20];
    /* 0x320 */ s32 unk_320;
    /* 0x324 */ s32 unk_324;
    /* 0x328 */ s32 unk_328;
    /* 0x32C */ u8 unk_32C[4];
    /* 0x330 */ s32 unk_330;
};

/* Used by battledrone_perceive. */
struct BattledronePerceiveVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ u8 unk_70[0xf0];
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ u8 unk_220[0xa0];
    /* 0x2C0 */ s32 zone_2C0;
    /* 0x2C4 */ f32 scale_2C4;
    /* 0x2C8 */ s32 zone_2C8;
    /* 0x2CC */ f32 scale_2CC;
    /* 0x2D0 */ u8 unk_2D0[0x54];
    /* 0x324 */ s32 unk_324;
    /* 0x328 */ u8 unk_328[8];
    /* 0x330 */ s32 unk_330;
};

/* Used by battledrone_release_reserve. */
struct BattledroneReleaseReserveVars {
    /* 0x000 */ u8 unk_00[0x328];
    /* 0x328 */ s32 unk_328;
    /* 0x32C */ void *moby;
};

/* Used by battledrone_shot_update. */
struct BattledroneShotVars {
    /* 0x00 */ vu0_v4 push;
    /* 0x10 */ void *unk_10;
    /* 0x14 */ f32 damage;
    /* 0x18 */ u8 unk_18[0xc];
    /* 0x24 */ s32 counter;
};

/* Used by beam_draw. */
struct Beam2Vars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[8];
    /* 0x28 */ f32 scroll;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
};

/* Used by beam_l13_hit_sparks and beam_update. */
struct BeamVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ s32 flags;
    /* 0x24 */ u8 damage;
    /* 0x25 */ u8 unk_25;
    /* 0x26 */ u8 unk_26[6];
    /* 0x2C */ f32 width;
    /* 0x30 */ f32 length;
    /* 0x34 */ s32 unk_34;
};

/* Used by blast_shot_update and shot_blast_damage. */
struct BlastShotVars {
    /* 0x00 */ vu0_v4 shot_vars;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 length;
    /* 0x1C */ u8 unk_1C[0xa];
    /* 0x26 */ u8 unk_26[6];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ s32 unk_34;
};

/* Used by blitzer_duck_spawn. */
struct BlitzerDuckVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[0x14];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 unk_2C[4];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[8];
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ u8 unk_40[8];
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
};

/* Used by bolt_coin_spawn, bolt_coin_start_collect and bolt_coin_update_pose. */
struct BoltCoinVars {
    /* 0x00 */ vu0_v4 pin_position;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ vu0_v4 direction;
    /* 0x50 */ u8 unk_50[0x10];
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ void *parent;
    /* 0x68 */ void *target;
    /* 0x6C */ u8 unk_6C[1];
    /* 0x6D */ u8 unk_6D;
    /* 0x6E */ u8 unk_6E[2];
    /* 0x70 */ f32 curve_pitch;
    /* 0x74 */ f32 curve_yaw;
    /* 0x78 */ f32 position_z;
};

/* Used by bolt_crank_update. */
struct BoltCrankVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[0xa];
    /* 0x3E */ u8 unk_3E;
    /* 0x3F */ u8 unk_3F[1];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ u8 unk_44[0x10];
    /* 0x54 */ u32 counter;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ f32 position_z;
    /* 0x80 */ vu0_v4 unk_80;
    /* 0x90 */ s32 unk_90;
};

/* Used by bolt_draw_mp and bolt_update_mp. */
struct BoltVars {
    /* 0x00 */ vu0_v4 position2;
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ u8 unk_30[4];
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 age;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 unk_40[4];
    /* 0x44 */ s32 color;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ f32 unk_4C;
};

/* Used by bolt_pickup_collect. */
struct BoltPickupCollectVars {
    /* 0x00 */ u8 unk_00[0x6d];
    /* 0x6D */ u8 unk_6D;
};

/* Used by bolt_projectile_draw. */
struct BoltProjectile2Vars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0xc];
    /* 0x1C */ f32 scroll;
};

/* Used by bolt_projectile_spawn and bolt_projectile_update. */
struct BoltProjectileVars {
    /* 0x00 */ vu0_v4 push;
    /* 0x10 */ void *parent;
    /* 0x14 */ f32 damage;
    /* 0x18 */ s32 counter;
};

/* Used by bolt_shot_draw. */
struct BoltShotVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ f32 tex;
    /* 0x18 */ f32 unk_18;
};

/* Used by bolt_shot_spawn. */
struct BoltShot2Vars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
};

/* Used by bolt_spawn_mp. */
struct Bolt2Vars {
    /* 0x00 */ vu0_v4 position;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ u8 unk_30[4];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ f32 damage;
    /* 0x40 */ u8 unk_40[4];
    /* 0x44 */ s32 ember_color;
    /* 0x48 */ s32 impact_color;
    /* 0x4C */ f32 speed;
};

/* Used by bomb_blast_damage, bomb_blink and 5 more. */
struct Bomb3Vars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ s32 timer_10;
    /* 0x14 */ s32 timer_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 unk_24;
};

/* Used by bomb_explode and bomb_explode_underwater. */
struct BombExplodeVars {
    /* 0x00 */ s32 unk_00;
};

/* Used by bomb_launcher_marker_draw and bomb_launcher_update. */
struct BombLauncherVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 direction[0x10];
    /* 0x20 */ s32 timer;
    /* 0x24 */ s32 unk_24;
};

/* Used by bomb_spawn, bomb_spawn_trail and 5 more. */
struct BombVars {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ s32 bounces;
    /* 0x14 */ s32 landed;
    /* 0x18 */ s32 countdown;
    /* 0x1C */ s32 shadow;
};

/* Used by bouncer_bomblet_spawn and bouncer_bomblet_update. */
struct BouncerBombletVars {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ u8 quat[0x10];
    /* 0x20 */ s16 life;
    /* 0x22 */ s16 arm_frames;
    /* 0x24 */ s32 heavy;
    /* 0x28 */ s32 trail;
    /* 0x2C */ s32 annihilator;
};

/* Used by bouncing_bomb_move. */
struct BouncingBombVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ f32 burst_color;
};

/* Used by bouncing_bomb_tint. */
struct BouncingBombTintVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
};

/* Used by camera_volume_fill. */
struct CameraVolumeFillVars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ f32 distance;
    /* 0x08 */ f32 height;
    /* 0x0C */ f32 look_height;
    /* 0x10 */ f32 tilt;
    /* 0x14 */ f32 fov;
    /* 0x18 */ f32 drag;
    /* 0x1C */ s16 stiff_look;
    /* 0x1E */ s16 stick_lock;
    /* 0x20 */ u8 priority;
    /* 0x21 */ u8 in_use;
    /* 0x22 */ u8 steer;
    /* 0x23 */ u8 steer_idle;
    /* 0x24 */ s16 rest_timer;
    /* 0x26 */ s16 rest_frames;
    /* 0x28 */ u8 unk_28[8];
    /* 0x30 */ vu0_v4 unk_30;
};

/* Used by camera_volume_update. */
struct CameraVolumeVars {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ u8 unk_04[0x24];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 volume;
    /* 0x30 */ u8 unk_30[0x10];
    /* 0x40 */ s32 group;
};

/* Used by camera_zone_update. */
struct CameraZone2Vars {
    /* 0x00 */ s32 shape_group;
    /* 0x04 */ f32 distance;
    /* 0x08 */ f32 tilt_degrees;
    /* 0x0C */ s32 stick_lock;
};

/* Used by challenge_hud_build, challenge_next_round and 5 more. */
struct ChallengeVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ s32 moby_group_index;
    /* 0x10 */ u8 unk_10[0x14];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 unk_30[0x3c];
    /* 0x6C */ u8 reset;
};

/* Used by challenge_round_failed. */
struct ChallengeRoundFailedVars {
    /* 0x00 */ u8 unk_00[0x58];
    /* 0x58 */ struct Moby *next;
};

/* Used by challenge_terminal_reset. */
struct ChallengeTerminalResetVars {
    /* 0x00 */ u8 unk_00[0x60];
    /* 0x60 */ s32 unk_60;
};

/* Used by check_event_handler. */
struct CheckEventHandlerVars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 stamp;
    /* 0x08 */ s32 last;
    /* 0x0C */ s32 player;
};

/* Used by check_moby_update. */
struct CheckMobyVars {
    /* 0x00 */ u8 unk_00[0x1c];
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ s16 unk_1E;
};

/* Used by check_send_request and timed_spawn_think. */
struct CheckSendRequestVars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[8];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
};

/* Used by check_update. */
struct CheckVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
};

/* Used by checkpoint_reached, mission_challenge_bolts_setup and mission_linked_list_build. */
struct Mission3Vars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x14];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[0x14];
    /* 0x30 */ s32 reached;
    /* 0x34 */ u8 unk_34[0x1f];
    /* 0x53 */ u8 gate;
    /* 0x54 */ u8 unk_54[4];
    /* 0x58 */ f32 factor;
};

/* Used by coil_arc_add, coil_arcs_update and 5 more. */
struct StormVars {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ u8 unk_30[4];
    /* 0x34 */ s32 timer;
    /* 0x38 */ u8 unk_38[0x14];
    /* 0x4C */ f32 radius;
    /* 0x50 */ s32 curve;
    /* 0x54 */ s32 timer2;
    /* 0x58 */ s32 bolt_count;
    /* 0x5C */ s32 light;
};

/* Used by coil_ball_arcs_send, coil_ball_arcs_update and 3 more. */
struct CoilBallVars {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ s32 life;
    /* 0x14 */ s32 slot;
    /* 0x18 */ f32 radius;
    /* 0x1C */ s32 timer;
    /* 0x20 */ s32 sound_slot;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 unk_28[8];
    /* 0x30 */ s32 sound;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ struct Moby *cand;
    /* 0x3C */ s32 level;
    /* 0x40 */ s32 gun_class;
    /* 0x44 */ s32 shadow;
};

/* Used by coil_ball_spawn and plasma_coil_update. */
struct CoilBall2Vars {
    /* 0x00 */ f32 timer;
    /* 0x04 */ s32 handle;
    /* 0x08 */ s32 buf;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 angle;
    /* 0x18 */ u8 unk_18[8];
    /* 0x20 */ struct SpringJointLayer layer;
};

/* Used by collectable_update. */
struct CollectableVars {
    /* 0x00 */ f32 scale;
    /* 0x04 */ void *source;
};

/* Used by container_release_contents and container_update. */
struct ContainerVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u16 unk_36;
    /* 0x038 */ u8 unk_38[0x118];
    /* 0x150 */ u16 unk_150;
    /* 0x152 */ u16 unk_152;
    /* 0x154 */ s32 first_class;
    /* 0x158 */ s32 second_class;
    /* 0x15C */ void *unk_15C;
};

/* Used by corkscrew_shot_l18_update and func_L18_003206C0. */
struct CorkscrewShotVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ void *owner;
    /* 0x34 */ s32 timer;
    /* 0x38 */ f32 length;
    /* 0x3C */ s32 target_3C;
    /* 0x40 */ s32 target_40;
    /* 0x44 */ f32 radius;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ u8 unk_58[4];
    /* 0x5C */ f32 damage;
    /* 0x60 */ s32 unk_60;
};

/* Used by crank_event_send_progress and crank_release_player. */
struct CrankVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 progress[0x10];
    /* 0x14 */ s32 counter;
    /* 0x18 */ u8 unk_18[0x1c];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u8 unk_3C[0x14];
    /* 0x50 */ s32 mp_player_index;
};

/* Used by crank_platform_update. */
struct CrankPlatformVars {
    /* 0x00 */ u8 unk_00[0x80];
    /* 0x80 */ s32 turn_left;
    /* 0x84 */ u8 unk_84[4];
    /* 0x88 */ f32 travel;
    /* 0x8C */ s32 crank_index;
    /* 0x90 */ vu0_v4 from;
    /* 0xA0 */ vu0_v4 start_point;
    /* 0xB0 */ f32 acceleration;
    /* 0xB4 */ f32 velocity;
    /* 0xB8 */ f32 max_speed;
    /* 0xBC */ f32 length;
    /* 0xC0 */ s32 sound;
};

/* Used by crate_deactivate. */
struct CrateDeactivateVars {
    /* 0x000 */ u8 unk_00[0xf8];
    /* 0x0F8 */ u8 unk_F8;
    /* 0x0F9 */ u8 unk_F9;
    /* 0x0FA */ u8 unk_FA[0x32];
    /* 0x12C */ struct Moby *linked;
};

/* Used by crate_drop, crate_init and 2 more. */
struct CrateVars {
    /* 0x000 */ u8 unk_00[0xb0];
    /* 0x0B0 */ s32 unk_B0;
    /* 0x0B4 */ u8 unk_B4[0xa];
    /* 0x0BE */ u8 unk_BE;
    /* 0x0BF */ u8 unk_BF[1];
    /* 0x0C0 */ vu0_v4 unk_C0;
    /* 0x0D0 */ void *moby;
    /* 0x0D4 */ s32 member;
    /* 0x0D8 */ s32 unk_D8;
    /* 0x0DC */ s32 unk_DC;
    /* 0x0E0 */ f32 unk_E0;
    /* 0x0E4 */ s32 unk_E4;
    /* 0x0E8 */ long light;
    /* 0x0F0 */ u8 unk_F0[6];
    /* 0x0F6 */ s16 unk_F6;
    /* 0x0F8 */ u8 unk_F8;
    /* 0x0F9 */ u8 unk_F9;
    /* 0x0FA */ u8 counter;
    /* 0x0FB */ u8 state;
    /* 0x0FC */ s32 unk_FC;
    /* 0x100 */ u8 unk_100[0x20];
    /* 0x120 */ s32 unk_120;
    /* 0x124 */ s32 unk_124;
    /* 0x128 */ u8 unk_128[4];
    /* 0x12C */ struct Moby *linked;
    /* 0x130 */ s32 counter2;
    /* 0x134 */ s32 unk_134;
    /* 0x138 */ s32 unk_138;
    /* 0x13C */ s32 unk_13C;
};

/* Used by crew_member3_attach, crew_member3_update and 2 more. */
struct CrewVars {
    /* 0x000 */ struct SpringJointLayer layer_0;
    /* 0x080 */ struct SpringJointLayer layer_80;
    /* 0x100 */ vu0_v4 unk_100;
    /* 0x110 */ u8 unk_110[4];
    /* 0x114 */ s32 timer_114;
    /* 0x118 */ s32 timer_118;
    /* 0x11C */ s32 timer_11C;
    /* 0x120 */ s32 unk_120;
    /* 0x124 */ s32 unk_124;
    /* 0x128 */ s32 timer_128;
};

/* Used by cuboid_flame_bursts_update. */
struct CuboidFlameBurstsVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
};

/* Used by death_volume_update. */
struct DeathVolumeVars {
    /* 0x00 */ s32 zone_0;
    /* 0x04 */ s32 zone_4;
    /* 0x08 */ s32 zone_8;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ s32 unk_10;
};

/* Used by debris_piece_spawn and debris_piece_update. */
struct DebrisPieceVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ f32 angle;
    /* 0x14 */ f32 angle2;
    /* 0x18 */ s16 life_18;
    /* 0x1A */ s16 life_1A;
    /* 0x1C */ f32 scale;
    /* 0x20 */ s32 mode;
    /* 0x24 */ s32 bounces;
};

/* Used by deploy_canister_spawn_mp. */
struct DeployCanisterVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ f32 spin_x;
    /* 0x14 */ f32 spin_y;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[0x14];
    /* 0x30 */ s32 owner;
    /* 0x34 */ s32 gravity;
    /* 0x38 */ s32 shot_id;
    /* 0x3C */ s32 thrower_moby;
    /* 0x40 */ s32 ratchet;
};

/* Used by deployable_10a9_draw_dying_mp, deployable_10a9_draw_mp and
   deployable_10a9_draw_state4_mp. */
struct Deployable10a92Vars {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[0x1c];
    /* 0x34 */ f32 texture_turn_34;
    /* 0x38 */ f32 push;
    /* 0x3C */ f32 texture_turn_3C;
    /* 0x40 */ f32 ring_size;
    /* 0x44 */ f32 roll_44;
    /* 0x48 */ f32 roll_48;
    /* 0x4C */ f32 roll_4C;
};

/* Used by deployable_10a9_spawn_mp. */
struct Deployable10a93Vars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ f32 angle;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ u8 unk_20[4];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ void *ratchet;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[0x2c];
    /* 0x60 */ vu0_v4 unk_60;
    /* 0x70 */ u8 unk_70;
};

/* Used by destructible_l04_remove. */
struct Destructible2Vars {
    /* 0x000 */ u8 unk_00[0x150];
    /* 0x150 */ s32 unk_150;
};

/* Used by droid_spawner_handle_messages, droid_spawner_net_update and 2 more. */
struct DroidSpawnerVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 old_health;
    /* 0x034 */ u8 unk_34[0xa];
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 unk_3F[0xa1];
    /* 0x0E0 */ struct HitReaction reaction;
    /* 0x1A0 */ u8 unk_1A0[0x90];
    /* 0x230 */ f32 unk_230;
    /* 0x234 */ u8 unk_234[0x5c];
    /* 0x290 */ s32 unk_290;
    /* 0x294 */ u8 unk_294[4];
    /* 0x298 */ s32 unk_298;
    /* 0x29C */ u8 unk_29C[4];
    /* 0x2A0 */ s32 unk_2A0;
    /* 0x2A4 */ s32 unk_2A4;
    /* 0x2A8 */ u8 unk_2A8[4];
    /* 0x2AC */ s32 unk_2AC;
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ f32 unk_2B4;
    /* 0x2B8 */ u8 unk_2B8[0x18];
    /* 0x2D0 */ f32 unk_2D0;
    /* 0x2D4 */ f32 unk_2D4;
    /* 0x2D8 */ u8 unk_2D8[0x1c];
    /* 0x2F4 */ f32 unk_2F4;
    /* 0x2F8 */ f32 unk_2F8;
    /* 0x2FC */ f32 unk_2FC;
    /* 0x300 */ u8 unk_300[4];
    /* 0x304 */ f32 unk_304;
    /* 0x308 */ f32 unk_308;
    /* 0x30C */ f32 unk_30C;
    /* 0x310 */ u8 unk_310[0x38];
    /* 0x348 */ f32 unk_348;
    /* 0x34C */ u8 unk_34C[0x104];
    /* 0x450 */ s32 unk_450;
    /* 0x454 */ s32 unk_454;
    /* 0x458 */ u8 unk_458[8];
    /* 0x460 */ s32 unk_460;
    /* 0x464 */ s32 moby_group_index;
};

/* Used by droid_spawner_net_create. */
struct DroidSpawnerNetCreateVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 max_health2;
    /* 0x034 */ s16 max_health22;
    /* 0x036 */ u8 unk_36[0x172];
    /* 0x1A8 */ f32 unk_1A8;
    /* 0x1AC */ f32 unk_1AC;
    /* 0x1B0 */ f32 unk_1B0;
    /* 0x1B4 */ u8 unk_1B4[0xe0];
    /* 0x294 */ u8 unk_294[0xc];
    /* 0x2A0 */ s32 unk_2A0;
    /* 0x2A4 */ s32 unk_2A4;
    /* 0x2A8 */ u8 unk_2A8[8];
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ f32 max_health;
    /* 0x2B8 */ f32 unk_2B8;
    /* 0x2BC */ u8 unk_2BC[4];
    /* 0x2C0 */ s32 unk_2C0;
    /* 0x2C4 */ u8 unk_2C4[0x188];
    /* 0x44C */ s32 spawn_count;
    /* 0x450 */ u8 unk_450[4];
    /* 0x454 */ s32 path_index;
    /* 0x458 */ u8 unk_458[0xc];
    /* 0x464 */ s32 group_index;
    /* 0x468 */ s32 unk_468;
};

/* Used by energy_bolt_draw and energy_bolt_draw_trail. */
struct EnergyBolt2Vars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0x18];
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 unk_2C[8];
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 unk_35[3];
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ u8 unk_3C[4];
    /* 0x40 */ s32 color_head;
    /* 0x44 */ s32 color_tail;
};

/* Used by energy_bolt_spawn, energy_bolt_update and energy_l04_bolt_spawn. */
struct EnergyBoltVars {
    /* 0x00 */ vu0_v4 push;
    /* 0x10 */ s32 source;
    /* 0x14 */ f32 damage;
    /* 0x18 */ u8 unk_18[8];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s32 counter;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ s32 damage_flags;
    /* 0x30 */ u32 skip_source;
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 unk_35[3];
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 phase_step;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 spin;
    /* 0x4C */ s32 extra;
};

/* Used by explosion_draw. */
struct Explosion3Vars {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ u8 unk_06[2];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 unk_10[8];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
};

/* Used by flag_is_at_home and flag_think_touch. */
struct FlagVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ u8 unk_16[6];
    /* 0x1C */ s32 unk_1C;
};

/* Used by flag_net_event. */
struct FlagNetEventVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ s32 player_slot;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ u8 unk_16[6];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ vu0_v4 rotation_or_position;
};

/* Used by flame_enemy_upkeep. */
struct FlameEnemyUpkeepVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ s32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x18];
    /* 0x09C */ s32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ u8 unk_A4[4];
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ u8 unk_AC[0xb4];
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ u8 unk_220[0x40];
    /* 0x260 */ vu0_v4 unk_260;
    /* 0x270 */ vu0_v4 unk_270;
    /* 0x280 */ u8 unk_280[0x10];
    /* 0x290 */ s32 zone_290;
    /* 0x294 */ f32 position;
    /* 0x298 */ u8 unk_298[8];
    /* 0x2A0 */ s32 unk_2A0;
    /* 0x2A4 */ u8 unk_2A4[0x10c];
    /* 0x3B0 */ s32 zone_3B0;
    /* 0x3B4 */ s32 unk_3B4;
    /* 0x3B8 */ f32 position_z;
    /* 0x3BC */ u8 unk_3BC[0x84];
    /* 0x440 */ f32 unk_440;
};

/* Used by flash_effect_draw. */
struct FlashEffectVars {
    /* 0x00 */ s16 frames_left;
    /* 0x02 */ s16 duration;
    /* 0x04 */ s16 flare_frames;
    /* 0x06 */ u8 unk_06[2];
    /* 0x08 */ f32 size_start;
    /* 0x0C */ f32 size_end;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 unk_14[4];
    /* 0x18 */ s32 glow;
    /* 0x1C */ s32 background;
    /* 0x20 */ u8 unk_20[0x18];
    /* 0x38 */ s32 show_flare;
};

/* Used by flux_scope_beam_spawn. */
struct FluxScopeBeamVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 alt_velocity;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ f32 spin_phase;
    /* 0x34 */ s32 age;
    /* 0x38 */ void *owner;
    /* 0x3C */ f32 damage;
    /* 0x40 */ s32 damage_flags;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 scoped;
    /* 0x4C */ s32 unk_4C;
};

/* Used by flying_enemy_damage_step. */
struct FlyingEnemyDamageStepVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ u8 unk_70[0xf0];
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ u8 unk_220[0xa0];
    /* 0x2C0 */ s32 zone_2C0;
    /* 0x2C4 */ f32 position_2C4;
    /* 0x2C8 */ s32 zone_2C8;
    /* 0x2CC */ f32 position_2CC;
    /* 0x2D0 */ u8 unk_2D0[0x10];
    /* 0x2E0 */ u8 unk_2E0[1];
};

/* Used by force_field_init and force_field_update. */
struct ForceFieldVars {
    /* 0x00 */ s32 cuboid;
    /* 0x04 */ f32 strength;
    /* 0x08 */ s32 charge_frames;
    /* 0x0C */ s32 triggered;
    /* 0x10 */ f32 phase;
    /* 0x14 */ s32 sound_slot;
    /* 0x18 */ s32 charge_time;
    /* 0x1C */ u8 unk_1C[3];
    /* 0x1F */ u8 silent;
};

/* Used by func_L01_002FC8E8, func_L01_002FC910 and 2 more. */
struct ThrusterPackEmitSmokeVars {
    /* 0x00 */ s32 timer;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ void *owner;
    /* 0x0C */ s32 active;
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ f32 cone_scale;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 flame_scale;
    /* 0x30 */ f32 cone_scale_step;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 flame_scale_step;
};

/* Used by func_L01_00301798. */
struct ClassL01_00301798Vars {
    /* 0x00 */ u8 unk_00[0x57];
    /* 0x57 */ u8 variant;
    /* 0x58 */ u8 unk_58[0x28];
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ s32 unk_84;
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ s32 unk_8C;
};

/* Used by func_L01_00301F58, func_L01_00302118 and 4 more. */
struct NanotechVars {
    /* 0x00 */ f32 bob_height;
    /* 0x04 */ f32 bob_angle;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ u8 unk_0A[1];
    /* 0x0B */ u8 holders_collecting;
    /* 0x0C */ void *platform;
    /* 0x10 */ vu0_v4 anchor;
    /* 0x20 */ vu0_v4 axis;
    /* 0x30 */ void *orbs_30;
    /* 0x34 */ void *orbs_34;
    /* 0x38 */ void *orbs_38;
    /* 0x3C */ void *orbs_3C;
    /* 0x40 */ void *orbs_40;
    /* 0x44 */ void *orbs_44;
    /* 0x48 */ void *orbs_48;
    /* 0x4C */ void *orbs_4C;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ s16 frames_left;
    /* 0x56 */ u8 collected;
    /* 0x57 */ u8 variant;
    /* 0x58 */ u8 unk_58[0x18];
    /* 0x70 */ u8 pin_position[8];
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ u8 unk_7C[4];
    /* 0x80 */ s32 amount_1;
    /* 0x84 */ s32 amount_2;
    /* 0x88 */ s32 amount_3;
    /* 0x8C */ s32 custom_amounts;
    /* 0x90 */ u8 unk_90[0x43];
    /* 0xD3 */ u8 unk_D3;
    /* 0xD4 */ u8 unk_D4;
};

/* Used by func_L01_0030F1F8. */
struct ClassL01_0030f1f8Vars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0x50];
    /* 0x60 */ s32 rounds;
    /* 0x64 */ u8 unk_64[4];
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ u8 unk_6C[4];
    /* 0x70 */ f32 unk_70;
};

/* Used by func_L01_0030F4E8. */
struct ClassL01_0030f4e8Vars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0x50];
    /* 0x60 */ s32 rounds;
    /* 0x64 */ u8 unk_64[4];
    /* 0x68 */ s32 item;
    /* 0x6C */ u8 unk_6C[4];
    /* 0x70 */ f32 fly_speed;
};

/* Used by func_L01_00382A08. */
struct ClassL01_00382a08Vars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ s32 unk_30;
};

/* Used by func_L01_00382E18. */
struct ClassL01_00382e18Vars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ void *owner;
    /* 0x10 */ void *target;
    /* 0x14 */ u8 unk_14[4];
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 unk_26;
    /* 0x27 */ u8 unk_27;
    /* 0x28 */ f32 angle;
    /* 0x2C */ u8 unk_2C[4];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 curve;
};

/* Used by func_L01_003D8420, func_L01_003D9FD0 and qwack_duck_v5_explode. */
struct QwackDuckV5ExplodeVars {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ f32 angle;
    /* 0x0C */ f32 angle2;
    /* 0x10 */ u8 unk_10[0x18];
    /* 0x28 */ void *target;
    /* 0x2C */ u8 unk_2C[4];
    /* 0x30 */ s32 slot;
    /* 0x34 */ f32 phase;
    /* 0x38 */ u8 unk_38[4];
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ u8 unk_40[0xc];
    /* 0x4C */ u8 unk_4C[1];
};

/* Used by func_L01_003DE4F0. */
struct ClassL01_003de4f0Vars {
    /* 0x00 */ vu0_v4 vel;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ s16 unk_20;
    /* 0x22 */ u8 unk_22[6];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
};

/* Used by func_L01_003F5830. */
struct ClassL01_003f5830Vars {
    /* 0x00 */ u8 unk_00[0x54];
    /* 0x54 */ void *parent;
};

/* Used by func_L01_003F79D8. */
struct ClassL01_003f79d8Vars {
    /* 0x00 */ u8 unk_00[0x54];
    /* 0x54 */ void *parent;
};

/* Used by func_L02_00426140. */
struct ClassL02_00426140Vars {
    /* 0x00 */ u8 unk_00[0x50];
    /* 0x50 */ u32 packed;
};

/* Used by func_L04_00314F68. */
struct ClassL04_00314f68Vars {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ f32 progress;
    /* 0x44 */ u8 unk_44[0x1c];
    /* 0x60 */ s32 unk_60;
};

/* Used by func_L09_003ECB60 and intermittent_emitter_update. */
struct IntermittentEmitterVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 timer;
};

/* Used by func_L30_00358310. */
struct ClassL30_00358310Vars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[0x3c];
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ u8 unk_4C[0x54];
    /* 0xA0 */ s32 counter;
    /* 0xA4 */ u8 unk_A4[0x18];
    /* 0xBC */ s32 sound;
};

/* Used by func_L30_003B1FD0, vidcomic_explosion_draw and vidcomic_explosion_update. */
struct VidcomicExplosionVars {
    /* 0x00 */ s16 frames_left;
    /* 0x02 */ u8 unk_02[2];
    /* 0x04 */ f32 spin;
    /* 0x08 */ f32 shrink;
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ u8 unk_0D;
    /* 0x0E */ u8 unk_0E;
    /* 0x0F */ u8 unk_0F;
};

/* Used by func_L40_0040AB18, func_L40_0040B1D0 and 11 more. */
struct RangerVars {
    /* 0x000 */ void *health;
    /* 0x004 */ u8 unk_04[0x1c];
    /* 0x020 */ void *hit_block;
    /* 0x024 */ u8 unk_24[0xc];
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
    /* 0x0A8 */ s32 walker_flags;
    /* 0x0AC */ s32 unk_AC;
    /* 0x0B0 */ u8 unk_B0[0x60];
    /* 0x110 */ vu0_v4 unk_110;
    /* 0x120 */ u8 unk_120[4];
    /* 0x124 */ u8 top[8];
    /* 0x12C */ s32 unk_12C;
    /* 0x130 */ u8 unk_130[0x30];
    /* 0x160 */ struct ColourPulse pulse;
    /* 0x170 */ u8 unk_170;
    /* 0x171 */ u8 unk_171[0x1f];
    /* 0x190 */ f32 unk_190;
    /* 0x194 */ f32 unk_194;
    /* 0x198 */ u8 unk_198[4];
    /* 0x19C */ f32 unk_19C;
    /* 0x1A0 */ u8 unk_1A0[8];
    /* 0x1A8 */ u8 unk_1A8;
    /* 0x1A9 */ u8 unk_1A9[0x2e];
    /* 0x1D7 */ u8 unk_1D7;
    /* 0x1D8 */ u8 unk_1D8[4];
    /* 0x1DC */ s32 unk_1DC;
    /* 0x1E0 */ u8 unk_1E0[0x40];
    /* 0x220 */ vu0_v4 target_pos;
    /* 0x230 */ s32 moby;
    /* 0x234 */ s16 in_sight;
    /* 0x236 */ u8 unk_236[0xa];
    /* 0x240 */ vu0_v4 position2;
    /* 0x250 */ u8 unk_250[4];
    /* 0x254 */ u8 rate[4];
    /* 0x258 */ f32 yaw_258;
    /* 0x25C */ s32 timer;
    /* 0x260 */ u8 unk_260[0x10];
    /* 0x270 */ void *torso;
    /* 0x274 */ u8 unk_274[4];
    /* 0x278 */ f32 angle_a;
    /* 0x27C */ u8 unk_27C[8];
    /* 0x284 */ u8 direction[4];
    /* 0x288 */ f32 rotation_z;
    /* 0x28C */ s32 counter;
    /* 0x290 */ s32 unk_290;
    /* 0x294 */ s32 unk_294;
    /* 0x298 */ s32 unk_298;
    /* 0x29C */ u8 unk_29C[4];
    /* 0x2A0 */ void *attacker;
    /* 0x2A4 */ s32 unk_2A4;
    /* 0x2A8 */ s32 unk_2A8;
    /* 0x2AC */ s32 player_uid;
    /* 0x2B0 */ u8 unk_2B0[8];
    /* 0x2B8 */ s32 unk_2B8;
    /* 0x2BC */ u8 unk_2BC[4];
    /* 0x2C0 */ f32 unk_2C0;
    /* 0x2C4 */ s32 hop_frame;
    /* 0x2C8 */ s32 map_path_index;
    /* 0x2CC */ s32 counter2;
    /* 0x2D0 */ u8 unk_2D0;
    /* 0x2D1 */ u8 unk_2D1[0x13];
    /* 0x2E4 */ f32 yaw_2E4;
    /* 0x2E8 */ u8 unk_2E8[4];
    /* 0x2EC */ s32 unk_2EC;
    /* 0x2F0 */ s32 team_code;
    /* 0x2F4 */ u8 unk_2F4[0xc];
    /* 0x300 */ vu0_v4 position;
    /* 0x310 */ vu0_v4 target;
    /* 0x320 */ u8 unk_320[0x10];
    /* 0x330 */ vu0_v4 unk_330;
    /* 0x340 */ s32 unk_340;
    /* 0x344 */ u8 unk_344[0xc];
    /* 0x350 */ vu0_v4 position22;
    /* 0x360 */ u8 unk_360[8];
    /* 0x368 */ s32 uid;
    /* 0x36C */ u8 unk_36C[8];
    /* 0x374 */ s32 unk_374;
    /* 0x378 */ s32 unk_378;
    /* 0x37C */ s32 unk_37C;
    /* 0x380 */ vu0_v4 unk_380;
    /* 0x390 */ vu0_v4 rotation;
    /* 0x3A0 */ u8 unk_3A0[0x34];
    /* 0x3D4 */ f32 damage_3D4;
};

/* Used by func_L40_004250A0. */
struct ClassL40_004250a0Vars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 new_health;
    /* 0x034 */ s16 max_health;
    /* 0x036 */ u8 unk_36[0x1ca];
    /* 0x200 */ vu0_v4 position;
    /* 0x210 */ vu0_v4 position2;
    /* 0x220 */ u32 unk_220;
    /* 0x224 */ u8 unk_224[0xc];
    /* 0x230 */ s32 target_moby;
    /* 0x234 */ u8 unk_234[0x50];
    /* 0x284 */ s32 part_index_284;
    /* 0x288 */ s32 part_index_288;
    /* 0x28C */ s32 part_index_28C;
    /* 0x290 */ s32 group_290;
    /* 0x294 */ s32 group_294;
    /* 0x298 */ s32 group_298;
    /* 0x29C */ u8 unk_29C[4];
    /* 0x2A0 */ s32 unk_2A0;
};

/* Used by func_U_L06_003582D8. */
struct ClassU_l06_003582d8Vars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ u8 unk_30[8];
    /* 0x38 */ s16 unk_38;
    /* 0x3A */ s16 unk_3A;
};

/* Used by func_U_L19_00334958 and gadgebot_dismount. */
struct GadgebotDismountVars {
    /* 0x000 */ u8 unk_00[0x140];
    /* 0x140 */ f32 unk_140;
    /* 0x144 */ f32 unk_144;
    /* 0x148 */ u8 unk_148[0x210];
    /* 0x358 */ struct Moby *moby;
    /* 0x35C */ u8 unk_35C[0x64];
    /* 0x3C0 */ vu0_v4 exit_point;
};

/* Used by func_U_L40_00413158, moby_link_position_get and swing_anchor_update_mp. */
struct MobyLinkPositionVars {
    /* 0x00 */ s32 target;
    /* 0x04 */ s32 path;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ s32 sound;
};

/* Used by gadgebot_find_device, gadgebot_find_enemy and 4 more. */
struct GadgebotFindVars {
    /* 0x000 */ u8 unk_00[0x354];
    /* 0x354 */ void *target;
};

/* Used by gadgebot_frame_end. */
struct GadgebotFrameEndVars {
    /* 0x000 */ u8 unk_00[0x70];
    /* 0x070 */ struct HitReaction reaction;
    /* 0x130 */ u8 unk_130[0x100];
    /* 0x230 */ struct SpringJointLayer layer_230;
    /* 0x2B0 */ struct SpringJointLayer layer_2B0;
    /* 0x330 */ u8 unk_330[0x30];
    /* 0x360 */ u8 unk_360[1];
};

/* Used by gadgebot_glow_update. */
struct GadgebotGlowVars {
    /* 0x000 */ u8 unk_00[0x35c];
    /* 0x35C */ f32 angle;
    /* 0x360 */ u8 unk_360[8];
    /* 0x368 */ s32 unk_368;
};

/* Used by gadgebot_idle. */
struct GadgebotIdleVars {
    /* 0x000 */ u8 unk_00[0x294];
    /* 0x294 */ f32 pitch_294;
    /* 0x298 */ f32 yaw_298;
    /* 0x29C */ u8 unk_29C[0x78];
    /* 0x314 */ f32 pitch_314;
    /* 0x318 */ f32 yaw_318;
    /* 0x31C */ u8 unk_31C[0x58];
    /* 0x374 */ s32 timer;
    /* 0x378 */ f32 yaw_378;
    /* 0x37C */ f32 pitch_37C;
    /* 0x380 */ s32 unk_380;
};

/* Used by gadgebot_is_closest. */
struct GadgebotIsClosestVars {
    /* 0x000 */ u8 unk_00[0x358];
    /* 0x358 */ s32 unk_358;
};

/* Used by gadgebot_liftable_update. */
struct GadgebotLiftableVars {
    /* 0x00 */ u8 unk_00[0x6c];
    /* 0x6C */ u32 unk_6C;
    /* 0x70 */ u8 unk_70[0x30];
    /* 0xA0 */ vu0_v4 position;
    /* 0xB0 */ f32 unk_B0;
    /* 0xB4 */ u8 vel[1];
};

/* Used by gadgebot_look_at. */
struct GadgebotLookVars {
    /* 0x000 */ u8 unk_00[0x294];
    /* 0x294 */ f32 pitch_294;
    /* 0x298 */ f32 yaw_298;
    /* 0x29C */ u8 unk_29C[0x78];
    /* 0x314 */ f32 pitch_314;
    /* 0x318 */ f32 yaw_318;
};

/* Used by gadgebot_push_aside. */
struct GadgebotPushAsideVars {
    /* 0x000 */ u8 unk_00[0x364];
    /* 0x364 */ f32 heading;
};

/* Used by gadgebot_set_move_target. */
struct GadgebotSetMoveTargetVars {
    /* 0x000 */ u8 unk_00[0x390];
    /* 0x390 */ s32 group;
    /* 0x394 */ u8 unk_394[0x2c];
    /* 0x3C0 */ vu0_v4 point;
};

/* Used by gadgebot_set_target_height. */
struct GadgebotSetTargetHeightVars {
    /* 0x00 */ u8 unk_00[0xb0];
    /* 0xB0 */ f32 height;
};

/* Used by gadgebot_socket_bots_needed. */
struct GadgebotSocketBotsNeededVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
};

/* Used by gadgebot_spawn_attachment. */
struct GadgebotSpawnAttachmentVars {
    /* 0x000 */ u8 unk_00[0x354];
    /* 0x354 */ void *child;
    /* 0x358 */ u8 unk_358[0x60];
    /* 0x3B8 */ s32 unk_3B8;
};

/* Used by gadgebot_status_update. */
struct GadgebotStatusVars {
    /* 0x000 */ u8 unk_00[0x1e0];
    /* 0x1E0 */ u8 base_velocity[0x1dc];
    /* 0x3BC */ f32 unk_3BC;
};

/* Used by gadgebot_target_occupied. */
struct GadgebotTargetOccupiedVars {
    /* 0x000 */ u8 unk_00[0x358];
    /* 0x358 */ s32 unk_358;
};

/* Used by gadgebot_walk. */
struct GadgebotWalkVars {
    /* 0x000 */ u8 unk_00[0x1c4];
    /* 0x1C4 */ struct Moby *bumped_1C4;
    /* 0x1C8 */ struct Moby *bumped_1C8;
    /* 0x1CC */ u8 unk_1CC[0x18c];
    /* 0x358 */ s32 ignore_moby;
    /* 0x35C */ u8 unk_35C[0x4c];
    /* 0x3A8 */ u8 unk_3A8[4];
    /* 0x3AC */ s32 set_index;
    /* 0x3B0 */ u8 unk_3B0[0x10];
    /* 0x3C0 */ vu0_v4 target;
    /* 0x3D0 */ u8 unk_3D0[1];
};

/* Used by game_mode_6_quarter_turn_update. */
struct GameMode6QuarterTurnVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ f32 unk_08;
};

/* Used by gatling_aim_step. */
struct GatlingAimStepVars {
    /* 0x000 */ u8 unk_00[0xe0];
    /* 0x0E0 */ vu0_v4 unk_E0;
    /* 0x0F0 */ u8 unk_F0[0x110];
    /* 0x200 */ vu0_v4 aim_point;
    /* 0x210 */ vu0_v4 unsmoothed_point;
    /* 0x220 */ u8 unk_220[0x10];
    /* 0x230 */ struct Moby *unk_230;
    /* 0x234 */ u8 unk_234[0x40];
    /* 0x274 */ f32 unk_274;
    /* 0x278 */ f32 damping;
    /* 0x27C */ s32 unk_27C;
    /* 0x280 */ u8 unk_280[0x20];
    /* 0x2A0 */ s32 unk_2A0;
};

/* Used by glint_pieces_spawn. */
struct GlintPiecesVars {
    /* 0x00 */ u8 unk_00[0x50];
    /* 0x50 */ u32 packed;
};

/* Used by glow_collectible_florana_sequence_start and glow_collectible_florana_update. */
struct GlowCollectibleFloranaVars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ u8 offset[4];
    /* 0x08 */ f32 position_z;
    /* 0x0C */ u8 unk_0C[0x14];
    /* 0x20 */ vu0_v4 position;
    /* 0x30 */ u8 unk_30[0x4c];
    /* 0x7C */ s32 timer;
};

/* Used by glow_sprites_draw and glow_sprites_init. */
struct GlowSpritesVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 step;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ f32 size;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
};

/* Used by gravity_up, holo_glove_marker_draw and landing_marker_draw. */
struct HoloGloveMarkerVars {
    /* 0x00 */ vu0_v4 position;
    /* 0x10 */ u8 unk_10[0x14];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 unk_2C[4];
    /* 0x30 */ f32 sprite_spin;
};

/* Used by guise_talk_gui_update, guise_talk_set_active and 5 more. */
struct GuiseTalkerVars {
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
    /* 0x0A8 */ u8 unk_A8[0xB8];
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
    /* 0x1A9 */ u8 unk_1A9;
    /* 0x1AA */ u8 unk_1AA[0x28];
    /* 0x1D2 */ u8 unk_1D2;
    /* 0x1D3 */ u8 unk_1D3;
    /* 0x1D4 */ u8 unk_1D4[3];
    /* 0x1D7 */ u8 unk_1D7;
    /* 0x1D8 */ u8 unk_1D8;
    /* 0x1D9 */ u8 unk_1D9;
    /* 0x1DA */ u8 unk_1DA;
    /* 0x1DB */ u8 unk_1DB;
    /* 0x1DC */ u8 unk_1DC[0x44];
    /* 0x220 */ vu0_v4 unk_220;
    /* 0x230 */ s32 unk_230;
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0xa];
    /* 0x240 */ u8 unk_240[0x114];
    /* 0x354 */ f32 unk_354;
    /* 0x358 */ f32 unk_358;
    /* 0x35C */ f32 unk_35C;
    /* 0x360 */ u8 unk_360[0x30];
    /* 0x390 */ s32 unk_390;
    /* 0x394 */ s32 unk_394;
    /* 0x398 */ u8 unk_398[0x18];
    /* 0x3B0 */ u8 unk_3B0[0x80];
    /* 0x430 */ s32 zone_430;
    /* 0x434 */ f32 scale_434;
    /* 0x438 */ s32 zone_438;
    /* 0x43C */ f32 scale_43C;
    /* 0x440 */ u8 unk_440[8];
    /* 0x448 */ f32 unk_448;
    /* 0x44C */ u8 unk_44C[4];
    /* 0x450 */ s32 timer_450;
    /* 0x454 */ s32 timer_454;
    /* 0x458 */ s32 unk_458;
    /* 0x45C */ s32 unk_45C;
    /* 0x460 */ s32 unk_460;
    /* 0x464 */ s32 unk_464;
    /* 0x468 */ u8 unk_468[8];
    /* 0x470 */ s32 unk_470;
    /* 0x474 */ u8 unk_474[8];
    /* 0x47C */ s32 unk_47C;
    /* 0x480 */ s32 unk_480;
    /* 0x484 */ s32 unk_484;
    /* 0x488 */ s32 unk_488;
    /* 0x48C */ struct Moby *child;
    /* 0x490 */ s32 unk_490;
    /* 0x494 */ s32 unk_494;
    /* 0x498 */ s32 unk_498;
    /* 0x49C */ s32 unk_49C;
    /* 0x4A0 */ s32 unk_4A0;
    /* 0x4A4 */ s32 unk_4A4;
    /* 0x4A8 */ u8 unk_4A8[4];
    /* 0x4AC */ s32 unk_4AC;
    /* 0x4B0 */ u8 unk_4B0[4];
    /* 0x4B4 */ s32 unk_4B4;
    /* 0x4B8 */ s32 unk_4B8;
    /* 0x4BC */ s32 unk_4BC;
    /* 0x4C0 */ s32 unk_4C0;
    /* 0x4C4 */ u8 unk_4C4[0x1c];
    /* 0x4E0 */ vu0_v4 unk_4E0;
    /* 0x4F0 */ vu0_v4 unk_4F0;
    /* 0x500 */ u8 unk_500[0x10];
    /* 0x510 */ vu0_v4 dest;
    /* 0x520 */ u8 unk_520[8];
    /* 0x528 */ f32 yaw;
    /* 0x52C */ u8 unk_52C[4];
    /* 0x530 */ s32 unk_530;
    /* 0x534 */ u8 unk_534[8];
    /* 0x53C */ s32 unk_53C;
};

/* Used by guise_talker_prompt_icon_draw. */
struct GuiseTalkerPromptIconVars {
    /* 0x000 */ u8 unk_00[0x46c];
    /* 0x46C */ s32 unk_46C;
};

/* Used by hinge_flap_init. */
struct HingeFlapVars {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 unk_08;
};

/* Used by hinge_flap_trigger_occupied. */
struct HingeFlapTriggerOccupiedVars {
    /* 0x00 */ s32 cuboid;
    /* 0x04 */ s32 moby_group;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ u8 check_side;
};

/* Used by holo_drain_update. */
struct HoloDrainVars {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 heal_timer;
    /* 0x24 */ u8 unk_24[2];
    /* 0x26 */ s16 hits;
    /* 0x28 */ u8 unk_28[0x2c];
    /* 0x54 */ s32 heal;
    /* 0x58 */ u8 unk_58[0xc];
    /* 0x64 */ s32 drain_timer;
};

/* Used by holo_link_add, holo_links_update and 2 more. */
struct HoloVars {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ s32 n_c;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ u8 unk_20[4];
    /* 0x24 */ u16 unk_24;
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ s32 slot;
    /* 0x2C */ f32 length;
    /* 0x30 */ s32 timer;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 link_count;
    /* 0x54 */ u16 unk_54;
    /* 0x56 */ u8 unk_56[2];
    /* 0x58 */ void *unk_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ void *unk_60;
    /* 0x64 */ u8 unk_64[4];
    /* 0x68 */ f32 angle;
    /* 0x6C */ void *moby;
    /* 0x70 */ vu0_v4 unk_70;
    /* 0x80 */ vu0_v4 position;
};

/* Used by holo_shield_fold, infector_blob_remove and 2 more. */
struct N90BulletVars {
    /* 0x00 */ s32 slot;
    /* 0x04 */ u8 unk_04[0xc];
    /* 0x10 */ s32 points;
    /* 0x14 */ s32 key_b;
    /* 0x18 */ s32 key_a;
    /* 0x1C */ u8 unk_1C[0xc];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 unk_2C[4];
    /* 0x30 */ s32 glow;
    /* 0x34 */ s32 unk_34;
};

/* Used by homing_shot_particles, homing_shot_steer and homing_shot_update. */
struct HomingShotVars {
    /* 0x00 */ vu0_v4 push;
    /* 0x10 */ f32 damage;
    /* 0x14 */ s32 ticks;
    /* 0x18 */ s32 target_moby;
    /* 0x1C */ s32 trail_handle;
    /* 0x20 */ f32 length;
    /* 0x24 */ s32 owns_sound;
    /* 0x28 */ s32 sound_slot;
};

/* Used by id_lists_publish. */
struct IdListsPublishVars {
    /* 0x00 */ u8 unk_00[0x60];
    /* 0x60 */ s32 unk_60;
};

/* Used by infector_blob_update. */
struct InfectorBlobVars {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ u8 axis[0x10];
    /* 0x20 */ s16 timer_20;
    /* 0x22 */ u8 unk_22[6];
    /* 0x28 */ s32 curve;
    /* 0x2C */ s32 timer_2C;
};

/* Used by int_approach. */
struct IntApproachVars {
    /* 0x00 */ s32 unk_00;
};

/* Used by item_machine_draw_helix_ribbon and item_machine_spawn_helix_sparks. */
struct ItemMachineVars {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ f32 progress;
    /* 0x0C */ f32 helix_tighten;
    /* 0x10 */ f32 helix_angle;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 green;
    /* 0x16 */ u8 blue;
};

/* Used by item_pickup_hero_in_range. */
struct ItemPickupHeroInRangeVars {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s32 cuboid;
    /* 0x18 */ f32 unk_18;
};

/* Used by item_pickup_start. */
struct ItemPickupVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ f32 angle;
    /* 0x14 */ u8 unk_14[8];
    /* 0x1C */ s16 unk_1C;
};

/* Used by landing_marker_draw. */
struct LandingMarkerVars {
    /* 0x00 */ vu0_v4 unk_00;
};

/* Used by laser_l19_beam_draw. */
struct LaserBeamVars {
    /* 0x00 */ u8 unk_00[0x60];
    /* 0x60 */ vu0_v4 position;
};

/* Used by lens_l01_flare_draw. */
struct LensFlare2Vars {
    /* 0x00 */ vu0_v4 unk_00;
};

/* Used by lift_l13_update. */
struct LiftVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ u8 unk_30[0x40];
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ s32 target;
    /* 0x7C */ s32 unk_7C;
    /* 0x80 */ vu0_v4 position;
    /* 0x90 */ vu0_v4 position2;
    /* 0xA0 */ s32 unk_A0;
    /* 0xA4 */ s32 timer2;
    /* 0xA8 */ s32 timer;
};

/* Used by lightning_bolt_init and lightning_bolt_spawn. */
struct LightningBolt2Vars {
    /* 0x00 */ void *unk_00;
    /* 0x04 */ void *unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ s16 unk_1E;
    /* 0x20 */ void *target;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 unk_28[8];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ void *parent;
    /* 0x44 */ s32 joint;
};

/* Used by lightning_bolt_step and lightning_bolt_update. */
struct LightningBoltStepVars {
    /* 0x00 */ void *unk_00;
    /* 0x04 */ void *unk_04;
    /* 0x08 */ f32 angle;
    /* 0x0C */ f32 angle2;
    /* 0x10 */ f32 angle3;
    /* 0x14 */ u8 unk_14[4];
    /* 0x18 */ s32 sound_slot;
    /* 0x1C */ s16 timer;
    /* 0x1E */ u8 unk_1E[2];
    /* 0x20 */ struct Moby *struck_moby;
    /* 0x24 */ u32 unk_24;
    /* 0x28 */ u8 unk_28[8];
    /* 0x30 */ vu0_v4 end_point;
    /* 0x40 */ void *source;
    /* 0x44 */ s32 joint;
};

/* Used by linked_hidden_object_axis_rings_draw and linked_hidden_object_ring_draw. */
struct LinkedHiddenObject2Vars {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ f32 phase;
};

/* Used by linked_hidden_object_update. */
struct LinkedHiddenObjectVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ s32 flag_index;
    /* 0x34 */ u8 unk_34[8];
    /* 0x3C */ s32 linked_index;
};

/* Used by lobbed_item11_shot_update and projectile_impact_burst. */
struct LobbedItem11ShotVars {
    /* 0x00 */ vu0_v4 roll;
    /* 0x10 */ vu0_v4 phase;
    /* 0x20 */ u8 unk_20[0x30];
    /* 0x50 */ vu0_v4 roll2;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ f32 angle;
    /* 0x68 */ f32 angle2;
    /* 0x6C */ u8 unk_6C[4];
    /* 0x70 */ s32 slot;
    /* 0x74 */ s32 class_id;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ s32 unk_7C;
};

/* Used by megabot_aim_update and megabot_set_gun_cooldown_short. */
struct Megabot5Vars {
    /* 0x000 */ u8 unk_00[0x220];
    /* 0x220 */ u8 unk_220[0x13c];
    /* 0x35C */ s32 unk_35C;
    /* 0x360 */ u8 unk_360[0x24];
    /* 0x384 */ s32 unk_384;
    /* 0x388 */ s32 unk_388;
};

/* Used by megabot_attack_wait_update. */
struct MegabotAttackWaitVars {
    /* 0x000 */ u8 unk_00[0x330];
    /* 0x330 */ s32 timer;
};

/* Used by megabot_center_guns_update. */
struct MegabotCenterGunsVars {
    /* 0x000 */ u8 unk_00[0x384];
    /* 0x384 */ s32 unk_384;
};

/* Used by megabot_choose_attack. */
struct MegabotChooseAttackVars {
    /* 0x000 */ u8 unk_00[0x220];
    /* 0x220 */ vu0_v4 unk_220;
};

/* Used by megabot_choose_gun_position, megabot_choose_mortar_position and 4 more. */
struct MegabotVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[0x1ea];
    /* 0x220 */ vu0_v4 unk_220;
    /* 0x230 */ u8 unk_230[0xc];
    /* 0x23C */ s16 unk_23C;
    /* 0x23E */ u8 unk_23E[0x22];
    /* 0x260 */ void *part;
    /* 0x264 */ u8 unk_264[0xc];
    /* 0x270 */ s32 unk_270;
    /* 0x274 */ u8 unk_274[0x90];
    /* 0x304 */ f32 unk_304;
    /* 0x308 */ u8 unk_308[0xc];
    /* 0x314 */ f32 unk_314;
    /* 0x318 */ f32 unk_318;
    /* 0x31C */ f32 unk_31C;
    /* 0x320 */ u8 unk_320[4];
    /* 0x324 */ s32 unk_324;
    /* 0x328 */ f32 unk_328;
    /* 0x32C */ f32 unk_32C;
    /* 0x330 */ s32 timer_330;
    /* 0x334 */ s32 timer_334;
    /* 0x338 */ u8 unk_338[0xc];
    /* 0x344 */ s32 segment;
    /* 0x348 */ f32 offset;
    /* 0x34C */ u8 unk_34C[0xc];
    /* 0x358 */ void *path;
    /* 0x35C */ s32 unk_35C;
    /* 0x360 */ u8 unk_360[4];
    /* 0x364 */ s32 best_segment;
    /* 0x368 */ f32 best_dist;
    /* 0x36C */ s32 queued_state;
    /* 0x370 */ u8 unk_370[0x14];
    /* 0x384 */ s32 unk_384;
    /* 0x388 */ u8 unk_388[0x118];
    /* 0x4A0 */ vu0_v4 best_pos;
    /* 0x4B0 */ u8 unk_4B0[0xc];
    /* 0x4BC */ s32 target_segment_4BC;
    /* 0x4C0 */ s32 target_point_4C0;
    /* 0x4C4 */ f32 unk_4C4;
    /* 0x4C8 */ f32 unk_4C8;
    /* 0x4CC */ u8 unk_4CC[4];
    /* 0x4D0 */ u8 unk_4D0[0xc];
    /* 0x4DC */ s32 target_segment_4DC;
    /* 0x4E0 */ s32 target_point_4E0;
    /* 0x4E4 */ u8 unk_4E4[0xc];
    /* 0x4F0 */ u8 unk_4F0[1];
};

/* Used by megabot_death_update and megabot_destroy. */
struct Megabot3Vars {
    /* 0x000 */ u8 unk_00[0x5e];
    /* 0x05E */ u8 unk_5E;
    /* 0x05F */ u8 unk_5F[0xb1];
    /* 0x110 */ vu0_v4 unk_110;
    /* 0x120 */ u8 unk_120[0x140];
    /* 0x260 */ struct Moby *parent;
    /* 0x264 */ u8 unk_264[0x120];
    /* 0x384 */ s32 unk_384;
};

/* Used by megabot_deploy_guns_in_place_update and megabot_deploy_guns_update. */
struct MegabotDeployGunsVars {
    /* 0x000 */ u8 unk_00[0x220];
    /* 0x220 */ u8 target[0x164];
    /* 0x384 */ s32 unk_384;
};

/* Used by megabot_disarm_stopped_update and megabot_disarm_update. */
struct MegabotDisarmVars {
    /* 0x000 */ u8 unk_00[0x110];
    /* 0x110 */ vu0_v4 unk_110;
    /* 0x120 */ u8 unk_120[0x208];
    /* 0x328 */ f32 unk_328;
    /* 0x32C */ u8 unk_32C[0x20];
    /* 0x34C */ f32 unk_34C;
    /* 0x350 */ u8 unk_350[0x34];
    /* 0x384 */ s32 unk_384;
};

/* Used by megabot_engage_range_after_anim. */
struct MegabotEngageRangeAfterAnimVars {
    /* 0x000 */ u8 unk_00[0x268];
    /* 0x268 */ f32 mid_range;
    /* 0x26C */ u8 unk_26C[0xa8];
    /* 0x314 */ f32 unk_314;
    /* 0x318 */ u8 unk_318[4];
    /* 0x31C */ f32 unk_31C;
};

/* Used by megabot_fire_update. */
struct MegabotFireVars {
    /* 0x000 */ u8 unk_00[0x220];
    /* 0x220 */ u8 target[0x13c];
    /* 0x35C */ s32 unk_35C;
};

/* Used by megabot_fly_path_update. */
struct MegabotFlyPathVars {
    /* 0x000 */ u8 unk_00[0x84];
    /* 0x084 */ f32 slew;
    /* 0x088 */ f32 accel;
    /* 0x08C */ f32 top;
    /* 0x090 */ u8 unk_90[0x14];
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ u8 unk_A8[0x7c];
    /* 0x124 */ u8 angle[0x18];
    /* 0x13C */ f32 unk_13C;
    /* 0x140 */ u8 unk_140[0x200];
    /* 0x340 */ s32 distance;
    /* 0x344 */ s32 key;
    /* 0x348 */ f32 segment_dist;
    /* 0x34C */ f32 distance_left;
    /* 0x350 */ u8 unk_350[4];
    /* 0x354 */ f32 unk_354;
    /* 0x358 */ void *spline;
    /* 0x35C */ u8 unk_35C[0x144];
    /* 0x4A0 */ vu0_v4 ahead_pos;
};

/* Used by megabot_halt_update. */
struct MegabotHaltVars {
    /* 0x000 */ u8 unk_00[0x110];
    /* 0x110 */ vu0_v4 unk_110;
};

/* Used by megabot_idle_update. */
struct MegabotIdleVars {
    /* 0x000 */ u8 unk_00[0x26c];
    /* 0x26C */ s32 unk_26C;
    /* 0x270 */ u8 unk_270[0xc8];
    /* 0x338 */ f32 unk_338;
    /* 0x33C */ s32 unk_33C;
};

/* Used by megabot_jump_takeoff_update and megabot_jump_update. */
struct MegabotJumpVars {
    /* 0x000 */ u8 unk_00[0x84];
    /* 0x084 */ f32 slew;
    /* 0x088 */ f32 accel;
    /* 0x08C */ f32 top;
    /* 0x090 */ f32 max_length;
    /* 0x094 */ f32 max_length2;
    /* 0x098 */ f32 unk_98;
    /* 0x09C */ u8 unk_9C[8];
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ u8 unk_A8[0x68];
    /* 0x110 */ vu0_v4 unk_110;
    /* 0x120 */ f32 length;
    /* 0x124 */ u8 goal[0x18];
    /* 0x13C */ f32 distance2;
    /* 0x140 */ u8 unk_140[0x200];
    /* 0x340 */ s32 distance;
    /* 0x344 */ s32 key;
    /* 0x348 */ f32 offset_x;
    /* 0x34C */ f32 step;
    /* 0x350 */ s32 unk_350;
    /* 0x354 */ f32 unk_354;
    /* 0x358 */ void *path;
    /* 0x35C */ u8 unk_35C[8];
    /* 0x364 */ s32 from_offset;
    /* 0x368 */ f32 to_offset;
    /* 0x36C */ s32 unk_36C;
    /* 0x370 */ u8 unk_370[0x14];
    /* 0x384 */ s32 unk_384;
    /* 0x388 */ u8 unk_388[0x118];
    /* 0x4A0 */ vu0_v4 ahead_pos;
};

/* Used by megabot_land_update. */
struct MegabotLandVars {
    /* 0x000 */ u8 unk_00[0xa4];
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ u8 unk_A8[0x58];
    /* 0x100 */ f32 unk_100;
    /* 0x104 */ u8 unk_104[0x24c];
    /* 0x350 */ s32 unk_350;
};

/* Used by megabot_mortar_aim_update and megabot_start_mortar_volley. */
struct Megabot2Vars {
    /* 0x000 */ u8 unk_00[0x330];
    /* 0x330 */ s32 unk_330;
    /* 0x334 */ u8 unk_334[0x28];
    /* 0x35C */ s32 unk_35C;
    /* 0x360 */ u8 unk_360[0x20];
    /* 0x380 */ s32 unk_380;
    /* 0x384 */ u8 unk_384[8];
    /* 0x38C */ s32 unk_38C;
};

/* Used by megabot_mortar_exhaust, megabot_mortar_pick_landing and megabot_mortar_shell_update. */
struct MegabotMortarVars {
    /* 0x00 */ s32 timer;
    /* 0x04 */ f32 damage;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ vu0_v4 push;
    /* 0x20 */ vu0_v4 spot;
    /* 0x30 */ u8 config[8];
    /* 0x38 */ s16 unk_38;
    /* 0x3A */ s16 unk_3A;
};

/* Used by megabot_mortar_finish_update and megabot_mortar_update. */
struct MegabotMortar2Vars {
    /* 0x000 */ u8 unk_00[0x324];
    /* 0x324 */ s32 unk_324;
    /* 0x328 */ u8 unk_328[8];
    /* 0x330 */ s32 unk_330;
    /* 0x334 */ u8 unk_334[0x28];
    /* 0x35C */ s32 unk_35C;
};

/* Used by megabot_mortar_start_update. */
struct MegabotMortar3Vars {
    /* 0x000 */ u8 unk_00[0x220];
    /* 0x220 */ vu0_v4 target;
    /* 0x230 */ u8 unk_230[0xc];
    /* 0x23C */ s16 unk_23C;
    /* 0x23E */ u8 unk_23E[0x146];
    /* 0x384 */ s32 unk_384;
};

/* Used by megabot_path_decide. */
struct MegabotPathDecideVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[0x6e];
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ u8 unk_A8[0x260];
    /* 0x308 */ f32 unk_308;
    /* 0x30C */ u8 unk_30C[0x38];
    /* 0x344 */ s32 segment;
    /* 0x348 */ f32 to_segment;
    /* 0x34C */ f32 unk_34C;
    /* 0x350 */ s32 unk_350;
    /* 0x354 */ u8 unk_354[4];
    /* 0x358 */ void *path;
    /* 0x35C */ u8 unk_35C[0x10];
    /* 0x36C */ s32 unk_36C;
    /* 0x370 */ u8 unk_370[0x14];
    /* 0x384 */ s32 unk_384;
    /* 0x388 */ u8 unk_388[0x118];
    /* 0x4A0 */ vu0_v4 unk_4A0;
};

/* Used by megabot_path_marker_value and megabot_takeoff_update. */
struct Megabot4Vars {
    /* 0x000 */ u8 unk_00[0xa4];
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ u8 unk_A8[0x29c];
    /* 0x344 */ s32 segment;
    /* 0x348 */ u8 unk_348[8];
    /* 0x350 */ s32 unk_350;
    /* 0x354 */ f32 unk_354;
};

/* Used by megabot_patrol_check. */
struct MegabotPatrolVars {
    /* 0x000 */ u8 unk_00[0x27c];
    /* 0x27C */ s32 limit;
    /* 0x280 */ u8 unk_280[0xc4];
    /* 0x344 */ s32 segment;
    /* 0x348 */ f32 unk_348;
    /* 0x34C */ f32 unk_34C;
    /* 0x350 */ s32 unk_350;
    /* 0x354 */ u8 unk_354[4];
    /* 0x358 */ void *spline;
};

/* Used by megabot_shot_draw and megabot_shot_update. */
struct MegabotShotVars {
    /* 0x00 */ vu0_v4 push;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 damage;
    /* 0x18 */ void *owner;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ f32 min_size;
};

/* Used by megabot_spawn_mortar_shell. */
struct MegabotSpawnMortarShellVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 damage;
    /* 0x08 */ f32 length;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ u8 unk_30[1];
};

/* Used by megabot_spawn_shot. */
struct MegabotSpawnShotVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ f32 damage;
    /* 0x18 */ void *owner;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 texture;
    /* 0x24 */ f32 start_scale;
    /* 0x28 */ s32 size;
    /* 0x2C */ f32 unk_2C;
};

/* Used by megabot_start_queued_walk. */
struct MegabotStartQueuedWalkVars {
    /* 0x000 */ u8 unk_00[0x338];
    /* 0x338 */ f32 moby;
};

/* Used by megabot_stow_guns_update. */
struct MegabotStowGunsVars {
    /* 0x000 */ u8 unk_00[0x384];
    /* 0x384 */ s32 unk_384;
};

/* Used by megabot_turn_around_update. */
struct MegabotTurnAroundVars {
    /* 0x000 */ u8 unk_00[0x27c];
    /* 0x27C */ s32 unk_27C;
};

/* Used by megaturret_ground_below, megaturret_ride_moby and 4 more. */
struct MegaturretVars {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ u8 unk_40[4];
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s16 unk_4C;
    /* 0x4E */ s8 slot_index;
    /* 0x4F */ s8 curve;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58[4];
    /* 0x5C */ s32 timer_5C;
    /* 0x60 */ u8 unk_60[4];
    /* 0x64 */ void *target;
    /* 0x68 */ u8 unk_68[4];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ s32 hit;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ u8 position[0x10];
    /* 0x90 */ s16 timer_90;
    /* 0x92 */ u8 unk_92[0xa];
    /* 0x9C */ s16 timer_9C;
    /* 0x9E */ s16 phase;
};

/* Used by megaturret_missile_fire. */
struct MegaturretMissileFireVars {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ u8 unk_48[8];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ u8 unk_54[8];
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ s32 timer;
    /* 0x64 */ void *damage;
    /* 0x68 */ s32 parent;
};

/* Used by megaturret_turn_step. */
struct MegaturretTurnStepVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ u8 unk_20[0x2c];
    /* 0x4C */ s16 unk_4C;
    /* 0x4E */ u8 unk_4E[2];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
};

/* Used by megaturret_turret_spawn. */
struct MegaturretTurretVars {
    /* 0x00 */ vu0_v4 bsphere;
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ vu0_v4 position2;
    /* 0x30 */ vu0_v4 position22;
    /* 0x40 */ s32 idle_frames;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s16 unk_4C;
    /* 0x4E */ s8 unk_4E;
    /* 0x4F */ s8 curve;
    /* 0x50 */ void *anim_layer;
    /* 0x54 */ u8 unk_54[4];
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ u8 unk_5C[4];
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ void *update;
    /* 0x68 */ void *pvar;
    /* 0x6C */ u8 unk_6C[4];
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ u8 unk_74[0x1e];
    /* 0x92 */ s16 unk_92;
};

/* Used by miniturret_ride_moby, miniturret_shot_hit and 5 more. */
struct MiniturretVars {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ vu0_v4 forward2;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 forward;
    /* 0x40 */ u8 unk_40[4];
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s16 unk_4C;
    /* 0x4E */ u8 unk_4E;
    /* 0x4F */ s8 curve;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58[4];
    /* 0x5C */ s32 timer;
    /* 0x60 */ void *target_60;
    /* 0x64 */ u8 unk_64[2];
    /* 0x66 */ u16 timer2;
    /* 0x68 */ void *target_68;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ s32 hit;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ f32 unk_7C;
};

/* Used by miniturret_turn_step. */
struct MiniturretTurnStepVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ u8 unk_20[0x2c];
    /* 0x4C */ s16 unk_4C;
    /* 0x4E */ u8 unk_4E[2];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
};

/* Used by miniturret_turret_spawn. */
struct MiniturretTurretVars {
    /* 0x00 */ vu0_v4 bsphere;
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ vu0_v4 position2;
    /* 0x30 */ vu0_v4 position22;
    /* 0x40 */ s32 idle_frames;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s16 unk_4C;
    /* 0x4E */ s8 unk_4E;
    /* 0x4F */ s8 curve;
    /* 0x50 */ void *anim_layer;
    /* 0x54 */ u8 unk_54[4];
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ u8 unk_5C[8];
    /* 0x64 */ u16 ammo;
    /* 0x66 */ s16 unk_66;
    /* 0x68 */ void *pvar;
    /* 0x6C */ u8 unk_6C[4];
    /* 0x70 */ s32 unk_70;
};

/* Used by mission_area_mobys_hide. */
struct MissionAreaMobysHideVars {
    /* 0x000 */ u8 unk_00[0xb0];
    /* 0x0B0 */ s32 unk_B0;
    /* 0x0B4 */ u8 unk_B4[0xa];
    /* 0x0BE */ u8 unk_BE;
    /* 0x0BF */ u8 unk_BF[0x41];
    /* 0x100 */ vu0_v4 position;
    /* 0x110 */ vu0_v4 rotation;
};

/* Used by mission_challenge_start, mission_controller_init and 6 more. */
struct MissionVars {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ struct Moby *mission;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ s32 cuboid_index;
    /* 0x14 */ s32 linked_index;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[8];
    /* 0x24 */ s32 zone;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 moby;
    /* 0x34 */ u8 unk_34[8];
    /* 0x3C */ s32 counter;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ u8 unk_48[0xc];
    /* 0x54 */ s32 triggered;
    /* 0x58 */ u8 unk_58[4];
    /* 0x5C */ s32 table_index;
    /* 0x60 */ u8 unk_60[4];
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ u8 unk_6C[0x14];
    /* 0x80 */ u8 unk_80;
};

/* Used by mission_hidden_mobys_restore. */
struct MissionHiddenMobysRestoreVars {
    /* 0x000 */ u8 unk_00[0x100];
    /* 0x100 */ vu0_v4 position;
    /* 0x110 */ vu0_v4 rotation;
};

/* Used by mission_list_build and mission_table_find. */
struct Mission2Vars {
    /* 0x00 */ s32 mission_id;
    /* 0x04 */ u8 unk_04[0x4f];
    /* 0x53 */ u8 table_index;
    /* 0x54 */ u8 unk_54[0x14];
    /* 0x68 */ void *prev;
    /* 0x6C */ void *next;
};

/* Used by mission_menu_confirm_pressed, mission_menu_input and mission_menu_option_pressed. */
struct MissionMenuVars {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s32 unk_14;
};

/* Used by mission_request_consume. */
struct MissionRequestConsumeVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x14];
    /* 0x18 */ s32 target;
};

/* Used by mission_result_update. */
struct MissionResultVars {
    /* 0x00 */ struct Moby *mission;
    /* 0x04 */ s32 teleport_after;
    /* 0x08 */ s32 cuboid;
    /* 0x0C */ s32 succeeded;
    /* 0x10 */ s32 silent;
    /* 0x14 */ s32 timer;
    /* 0x18 */ s32 linked_moby;
    /* 0x1C */ s32 bolt_reward;
    /* 0x20 */ s32 item_reward;
    /* 0x24 */ s32 all_missions_done;
};

/* Used by moby_cuboid_has_point. */
struct MobyCuboidHasPointVars {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ s32 unk_70;
};

/* Used by moby_has_attachment. */
struct MobyHasAttachmentVars {
    /* 0x00 */ u8 unk_00[0x7c];
    /* 0x7C */ s32 unk_7C;
};

/* Used by moby_linked_moby_ref. */
struct MobyLinkedMobyRefVars {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s32 unk_14;
};

/* Used by moby_pool_link. */
struct MobyPoolLinkVars {
    /* 0x00 */ u8 unk_00[0x2c];
    /* 0x2C */ s32 unk_2C;
};

/* Used by moby_remove_attached. */
struct MobyRemoveAttachedVars {
    /* 0x00 */ u8 unk_00[0x78];
    /* 0x78 */ struct Moby *child;
};

/* Used by moby_reset_heading and two_heading_swivel_update. */
struct TwoHeadingSwivelVars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ f32 rate_8;
    /* 0x0C */ f32 rate_C;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
};

/* Used by moby_set_facing_target, tipping_l03_platform_update and tipping_platform_tilt. */
struct TippingPlatformVars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ f32 velocity;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
};

/* Used by moby_target_info. */
struct MobyTargetInfoVars {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ s32 unk_0C;
};

/* Used by morphed_critter_spawn_mp. */
struct MorphedCritterVars {
    /* 0x000 */ u8 unk_00[0x1c];
    /* 0x01C */ void *unk_1C;
    /* 0x020 */ u8 unk_20[0x10];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ f32 unk_34;
    /* 0x038 */ f32 unk_38;
    /* 0x03C */ f32 unk_3C;
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44[0x18];
    /* 0x05C */ f32 unk_5C;
    /* 0x060 */ f32 unk_60;
    /* 0x064 */ f32 unk_64;
    /* 0x068 */ u8 unk_68[0xfc];
    /* 0x164 */ s16 unk_164;
    /* 0x166 */ s16 unk_166;
    /* 0x168 */ u8 unk_168[4];
    /* 0x16C */ s32 unk_16C;
    /* 0x170 */ s32 unk_170;
    /* 0x174 */ u8 unk_174[4];
    /* 0x178 */ f32 unk_178;
    /* 0x17C */ u8 unk_17C[4];
    /* 0x180 */ s32 unk_180;
    /* 0x184 */ s32 unk_184;
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ s32 owner;
};

/* Used by moving_l30_platform_update, platform_apply_transform and 10 more. */
struct VidcomicVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ u8 unk_30[0x3c];
    /* 0x06C */ s32 unk_6C;
    /* 0x070 */ vu0_v4 wobble;
    /* 0x080 */ vu0_v4 unk_80;
    /* 0x090 */ u8 unk_90[0xa0];
    /* 0x130 */ vu0_v4 position;
    /* 0x140 */ vu0_v4 position2;
    /* 0x150 */ vu0_v4 end;
    /* 0x160 */ f32 progress;
    /* 0x164 */ f32 unk_164;
    /* 0x168 */ u32 state;
    /* 0x16C */ s32 unk_16C;
    /* 0x170 */ f32 acceleration;
    /* 0x174 */ f32 decel;
    /* 0x178 */ f32 max_speed;
    /* 0x17C */ s32 total_17C;
    /* 0x180 */ s32 timer;
    /* 0x184 */ u8 unk_184[4];
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ s32 total_18C;
    /* 0x190 */ s32 total_190;
    /* 0x194 */ s32 saved_side;
    /* 0x198 */ s32 unk_198;
    /* 0x19C */ s32 unk_19C;
    /* 0x1A0 */ s32 sound;
    /* 0x1A4 */ f32 progress2;
    /* 0x1A8 */ f32 progress22;
    /* 0x1AC */ f32 scale;
    /* 0x1B0 */ u8 unk_1B0;
    /* 0x1B1 */ u8 unk_1B1;
    /* 0x1B2 */ u8 unk_1B2;
    /* 0x1B3 */ u8 unk_1B3;
    /* 0x1B4 */ u8 unk_1B4;
    /* 0x1B5 */ u8 hero_on;
    /* 0x1B6 */ u8 saved_side2;
    /* 0x1B7 */ u8 unk_1B7;
    /* 0x1B8 */ u8 unk_1B8;
};

/* Used by mp_node_handle_event. */
struct MpNodeHandleEventVars {
    /* 0x00 */ u8 unk_00[0x1c];
    /* 0x1C */ s32 node_index;
    /* 0x20 */ u8 unk_20[0x20];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 unk_44[0x24];
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ u8 unk_6C[0x40];
    /* 0xAC */ s32 turret_group;
    /* 0xB0 */ u8 unk_B0[8];
    /* 0xB8 */ s32 rebuild_count;
    /* 0xBC */ s32 turrets_down_frames;
};

/* Used by n60_bullet_ember_trail, n60_bullet_remove and 3 more. */
struct N60BulletVars {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ f32 roll;
    /* 0x14 */ s32 age;
    /* 0x18 */ s32 gun;
    /* 0x1C */ f32 damage;
    /* 0x20 */ s32 life;
    /* 0x24 */ s32 tracer;
    /* 0x28 */ f32 flown;
    /* 0x2C */ s32 curve_slot;
};

/* Used by nanotech_holder_draw. */
struct NanotechHolderVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 unk_04[0xc];
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ u8 unk_20[0x37];
    /* 0x57 */ u8 unk_57;
};

/* Used by nav_find_waypoint. */
struct NavFindWaypointVars {
    /* 0x00 */ u8 unk_00[0x1c];
    /* 0x1C */ void *profile;
};

/* Used by nav_network_setup_update. */
struct NavNetworkSetupVars {
    /* 0x00 */ s32 path_set;
    /* 0x04 */ s32 spawn_set;
    /* 0x08 */ s32 zone_set;
};

/* Used by ninjabot_projectile_update. */
struct NinjabotProjectileVars {
    /* 0x00 */ vu0_v4 knockback;
    /* 0x10 */ void *unk_10;
    /* 0x14 */ f32 damage;
    /* 0x18 */ u8 unk_18[0xc];
    /* 0x24 */ s32 counter;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ s32 push_strength;
    /* 0x30 */ s32 slot;
    /* 0x34 */ u8 unk_34;
};

/* Used by ninjabot_throw. */
struct NinjabotThrowVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ void *owner;
    /* 0x14 */ f32 damage;
    /* 0x18 */ u8 unk_18[8];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ s32 damage_flags;
    /* 0x30 */ s32 sound;
    /* 0x34 */ s32 damage_kind;
};

/* Used by node_crank_poll. */
struct NodeCrankPollVars {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[8];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 unk_30[0xc];
    /* 0x3C */ s32 crank_index;
};

/* Used by node_find_linked_unit. */
struct NodeFindLinkedUnitVars {
    /* 0x00 */ s32 moby_group_index;
};

/* Used by node_find_linked_unit. */
struct NodeFindLinkedUnit2Vars {
    /* 0x000 */ u8 unk_00[0x2b8];
    /* 0x2B8 */ s32 unk_2B8;
};

/* Used by node_net_event_capture. */
struct NodeNetEventCaptureVars {
    /* 0x00 */ u8 unk_00[0x2c];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 unk_30[4];
    /* 0x34 */ s32 group;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
};

/* Used by node_notify_linked_mobys. */
struct NodeNotifyLinkedMobysVars {
    /* 0x00 */ s32 unk_00;
};

/* Used by node_owner_arm_update. */
struct NodeOwnerArmVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
};

/* Used by node_release_linked_units. */
struct NodeReleaseLinkedUnitsVars {
    /* 0x00 */ s32 moby_group_index;
};

/* Used by node_turret_missile_spawn. */
struct NodeTurretMissileVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u16 unk_10;
    /* 0x12 */ u16 unk_12;
    /* 0x14 */ s32 owner;
    /* 0x18 */ s32 damage;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ f32 trail_scale;
    /* 0x24 */ s32 target;
    /* 0x28 */ f32 turn_limit;
    /* 0x2C */ f32 blast_radius;
};

/* Used by particle_spawn_sparkle, vidcomic_shot_emit_particles and 2 more. */
struct VidcomicShot3Vars {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ void *unk_14;
    /* 0x18 */ f32 damage;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 light_handle;
    /* 0x2C */ f32 unk_2C;
};

/* Used by path_critter_update. */
struct PathCritterVars {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ s32 path;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ f32 wrap;
    /* 0x80 */ vu0_v4 unk_80;
    /* 0x90 */ s32 flag;
    /* 0x94 */ f32 unk_94;
    /* 0x98 */ s32 timer;
};

/* Used by phoenix_collectible_b2_pickup_start, phoenix_collectible_b2_update and 12 more. */
struct PhoenixCollectibleVars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ u8 offset[4];
    /* 0x08 */ f32 position_z;
    /* 0x0C */ u8 unk_0C[0x14];
    /* 0x20 */ vu0_v4 position;
    /* 0x30 */ u8 unk_30[0x4c];
    /* 0x7C */ s32 timer;
};

/* Used by phoenix_collectible_b6_pickup_start and phoenix_collectible_b6_update. */
struct PhoenixCollectibleB6Vars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ u8 offset[4];
    /* 0x08 */ f32 position_z;
    /* 0x0C */ u8 unk_0C[0x14];
    /* 0x20 */ vu0_v4 position;
    /* 0x30 */ u8 unk_30[0x4c];
    /* 0x7C */ s32 timer;
};

/* Used by phoenix_flythrough_station_update. */
struct PhoenixFlythroughStationVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 timer;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 phase[4];
    /* 0x1C */ s32 hand_item_request_;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 sound_slot;
    /* 0x28 */ s32 skin;
};

/* Used by phoenix_spray_station_update and phoenix_station_glints_update. */
struct Phoenix2Vars {
    /* 0x00 */ s32 timer;
    /* 0x04 */ u8 phase[1];
};

/* Used by pickup_check_collect. */
struct PickupCheckCollectVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u8 unk_08[0xc];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
};

/* Used by pickup_drop_to_ground, pickup_give_to_player and 2 more. */
struct PickupVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 unk_34[0x3c];
    /* 0x70 */ s32 respawn_delay;
    /* 0x74 */ s32 taken_frame;
    /* 0x78 */ struct Moby *held_model;
    /* 0x7C */ s32 weapon_id_7C;
    /* 0x80 */ s32 weapon_id_80;
    /* 0x84 */ s32 unk_84;
    /* 0x88 */ s32 collector_uid;
};

/* Used by pickup_offers_new_weapon. */
struct PickupOffersNewWeaponVars {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u16 unk_0A;
};

/* Used by pickup_send_contents_event and weapon_pickup_update. */
struct WeaponPickupVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u16 payload_8;
    /* 0x0A */ u16 payload_A;
    /* 0x0C */ s32 unk_0C;
};

/* Used by pickup_spawn_allowed_l46. */
struct PickupSpawnAllowedVars {
    /* 0x00 */ u8 unk_00[0x8c];
    /* 0x8C */ s32 unk_8C;
};

/* Used by plasma_storm_update. */
struct PlasmaStormVars {
    /* 0x00 */ f32 cooldown;
    /* 0x04 */ s32 level;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 spin_speed;
    /* 0x10 */ f32 spin_angle;
    /* 0x14 */ u8 unk_14[0x1c];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 unk_34[8];
    /* 0x3C */ f32 unk_3C;
};

/* Used by progress_mover_init and progress_mover_update. */
struct ProgressMoverVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 moby_group;
    /* 0x08 */ s32 tie_group;
    /* 0x0C */ f32 new_progress;
    /* 0x10 */ f32 scale;
    /* 0x14 */ f32 scale2;
    /* 0x18 */ f32 scale3;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ u8 unk_28[8];
    /* 0x30 */ vu0_v4 position;
    /* 0x40 */ vu0_v4 start_angles;
    /* 0x50 */ u8 links[1];
};

/* Used by projectile_gravity. */
struct ProjectileGravityVars {
    /* 0x00 */ vu0_v4 unk_00;
};

/* Used by qwack_duck_v4_egg_lay, qwack_duck_v4_spawn and qwack_duck_v4_update. */
struct QwackDuckV4Vars {
    /* 0x00 */ void *unk_00;
    /* 0x04 */ u8 unk_04[0x35];
    /* 0x39 */ u8 unk_39;
    /* 0x3A */ u8 unk_3A[0x3a];
    /* 0x74 */ s16 unk_74;
    /* 0x76 */ s16 unk_76;
    /* 0x78 */ u8 accel[4];
    /* 0x7C */ s32 unk_7C;
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ u8 unk_84[4];
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ u8 unk_8C[4];
    /* 0x90 */ s32 timer_90;
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ s32 counter;
    /* 0x9C */ void *target;
    /* 0xA0 */ s32 timer_A0;
    /* 0xA4 */ s32 unk_A4;
    /* 0xA8 */ s32 timer_A8;
};

/* Used by ranger_bot_check_players_near, ranger_bot_height_spring and 13 more. */
struct SquadVars {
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
    /* 0x0A8 */ s32 saved_flags;
    /* 0x0AC */ s32 unk_AC;
    /* 0x0B0 */ u8 unk_B0[0x50];
    /* 0x100 */ f32 unk_100;
    /* 0x104 */ u8 unk_104[0xc];
    /* 0x110 */ vu0_v4 unk_110;
    /* 0x120 */ u8 unk_120[0xc];
    /* 0x12C */ s32 unk_12C;
    /* 0x130 */ u8 unk_130[0x30];
    /* 0x160 */ u8 unk_160[7];
    /* 0x167 */ u8 unk_167;
    /* 0x168 */ u8 unk_168;
    /* 0x169 */ u8 unk_169;
    /* 0x16A */ u8 unk_16A[2];
    /* 0x16C */ s16 unk_16C;
    /* 0x16E */ s16 unk_16E;
    /* 0x170 */ u8 unk_170;
    /* 0x171 */ u8 unk_171[0x1f];
    /* 0x190 */ f32 unk_190;
    /* 0x194 */ f32 unk_194;
    /* 0x198 */ u8 unk_198[4];
    /* 0x19C */ f32 unk_19C;
    /* 0x1A0 */ u8 unk_1A0[8];
    /* 0x1A8 */ u8 unk_1A8;
    /* 0x1A9 */ u8 unk_1A9[0x2e];
    /* 0x1D7 */ u8 unk_1D7;
    /* 0x1D8 */ u8 unk_1D8[4];
    /* 0x1DC */ s32 unk_1DC;
    /* 0x1E0 */ u8 unk_1E0[0x40];
    /* 0x220 */ vu0_v4 unk_220;
    /* 0x230 */ void *moby;
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0xa];
    /* 0x240 */ f32 rotation_z;
    /* 0x244 */ u8 unk_244[0x10];
    /* 0x254 */ s16 unk_254;
    /* 0x256 */ u8 unk_256[0xa];
    /* 0x260 */ f32 floor_z;
    /* 0x264 */ s32 unk_264;
    /* 0x268 */ u8 rate2[4];
    /* 0x26C */ s32 unk_26C;
    /* 0x270 */ u8 unk_270[4];
    /* 0x274 */ u8 direction[4];
    /* 0x278 */ f32 rotation2_z;
    /* 0x27C */ u8 unk_27C[4];
    /* 0x280 */ s32 unk_280;
    /* 0x284 */ s32 unk_284;
    /* 0x288 */ s32 unk_288;
    /* 0x28C */ u8 unk_28C[8];
    /* 0x294 */ s32 unk_294;
    /* 0x298 */ s32 unk_298;
    /* 0x29C */ s32 unk_29C;
    /* 0x2A0 */ u8 unk_2A0[0xc];
    /* 0x2AC */ s32 group_id;
    /* 0x2B0 */ u8 unk_2B0[4];
    /* 0x2B4 */ s32 now;
    /* 0x2B8 */ s32 map_path_index;
    /* 0x2BC */ u8 unk_2BC[4];
    /* 0x2C0 */ s32 team;
    /* 0x2C4 */ u8 unk_2C4[8];
    /* 0x2CC */ s32 unk_2CC;
    /* 0x2D0 */ vu0_v4 position;
    /* 0x2E0 */ u8 unk_2E0[8];
    /* 0x2E8 */ f32 target;
    /* 0x2EC */ u8 unk_2EC[0x10];
    /* 0x2FC */ s32 count;
    /* 0x300 */ s32 unk_300;
    /* 0x304 */ s32 unk_304;
    /* 0x308 */ s32 new_target;
    /* 0x30C */ u8 unk_30C[0x24];
    /* 0x330 */ s32 unk_330;
    /* 0x334 */ u8 unk_334[8];
    /* 0x33C */ u8 unk_33C;
    /* 0x33D */ u8 unk_33D;
    /* 0x33E */ u8 unk_33E;
    /* 0x33F */ u8 unk_33F[1];
    /* 0x340 */ vu0_v4 position2;
    /* 0x350 */ f32 rate;
    /* 0x354 */ s32 unk_354;
    /* 0x358 */ u8 unk_358[8];
    /* 0x360 */ vu0_v4 position3;
    /* 0x370 */ vu0_v4 rotation;
    /* 0x380 */ vu0_v4 unk_380;
    /* 0x390 */ vu0_v4 goal;
};

/* Used by ranger_bot_net_think, squad_bot_hop_target and 2 more. */
struct SquadBotVars {
    /* 0x000 */ void *unk_00;
    /* 0x004 */ u8 unk_04[8];
    /* 0x00C */ void *unk_0C;
    /* 0x010 */ void *unk_10;
    /* 0x014 */ u8 unk_14[8];
    /* 0x01C */ void *half_width2;
    /* 0x020 */ u8 unk_20[0x50];
    /* 0x070 */ f32 half_width;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ u8 unk_78[0xa0];
    /* 0x118 */ f32 unk_118;
    /* 0x11C */ u8 unk_11C[0x134];
    /* 0x250 */ s32 count;
    /* 0x254 */ u8 unk_254[0x10];
    /* 0x264 */ s32 unk_264;
    /* 0x268 */ u8 unk_268[4];
    /* 0x26C */ s32 unk_26C;
    /* 0x270 */ u8 unk_270[0x10];
    /* 0x280 */ s32 unk_280;
    /* 0x284 */ u8 unk_284[0x20];
    /* 0x2A4 */ s32 unk_2A4;
    /* 0x2A8 */ s32 unk_2A8;
    /* 0x2AC */ s32 unk_2AC;
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ u8 unk_2B4[4];
    /* 0x2B8 */ s32 map_path_index;
    /* 0x2BC */ u8 unk_2BC[4];
    /* 0x2C0 */ s32 team;
    /* 0x2C4 */ s32 map_path_index2;
    /* 0x2C8 */ u8 unk_2C8[0x28];
    /* 0x2F0 */ s32 counter;
    /* 0x2F4 */ u8 unk_2F4[4];
    /* 0x2F8 */ s32 counter2;
    /* 0x2FC */ u8 unk_2FC[4];
    /* 0x300 */ s32 state;
    /* 0x304 */ s32 unk_304;
    /* 0x308 */ s32 unk_308;
    /* 0x30C */ s32 best_index;
    /* 0x310 */ u8 unk_310[0x2d];
    /* 0x33D */ u8 unk_33D;
    /* 0x33E */ u8 unk_33E[0x22];
    /* 0x360 */ vu0_v4 unk_360;
    /* 0x370 */ u8 unk_370[0x20];
    /* 0x390 */ vu0_v4 scratch_pos;
};

/* Used by ranger_legs_update. */
struct RangerLegsVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[0x23a];
    /* 0x270 */ void *torso;
    /* 0x274 */ u8 unk_274[0x44];
    /* 0x2B8 */ s32 unk_2B8;
    /* 0x2BC */ u8 unk_2BC[0x10];
    /* 0x2CC */ s32 unk_2CC;
    /* 0x2D0 */ u8 unk_2D0[0x20];
    /* 0x2F0 */ s32 team_color;
    /* 0x2F4 */ u8 unk_2F4[0x54];
    /* 0x348 */ s32 unk_348;
    /* 0x34C */ s32 counter;
    /* 0x350 */ u8 unk_350[0x10];
    /* 0x360 */ s32 unk_360;
    /* 0x364 */ u8 unk_364[0x6c];
    /* 0x3D0 */ f32 unk_3D0;
    /* 0x3D4 */ u8 unk_3D4[4];
    /* 0x3D8 */ s32 unk_3D8;
};

/* Used by ranger_net_create and ranger_net_think. */
struct RangerNetVars {
    /* 0x000 */ void *unk_00;
    /* 0x004 */ u8 unk_04[8];
    /* 0x00C */ void *unk_0C;
    /* 0x010 */ void *unk_10;
    /* 0x014 */ u8 unk_14[8];
    /* 0x01C */ void *unk_1C;
    /* 0x020 */ u8 unk_20[0x10];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[8];
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 unk_3F[0x231];
    /* 0x270 */ void *unk_270;
    /* 0x274 */ u8 unk_274[0x1c];
    /* 0x290 */ s32 unk_290;
    /* 0x294 */ u8 unk_294[0xc];
    /* 0x2A0 */ void *height_limit;
    /* 0x2A4 */ u8 unk_2A4[0x10];
    /* 0x2B4 */ s32 target;
    /* 0x2B8 */ s32 team_2B8;
    /* 0x2BC */ u8 unk_2BC[4];
    /* 0x2C0 */ f32 current_target;
    /* 0x2C4 */ u8 unk_2C4[4];
    /* 0x2C8 */ s32 map_path_index;
    /* 0x2CC */ s32 unk_2CC;
    /* 0x2D0 */ u8 unk_2D0[0x20];
    /* 0x2F0 */ s32 team_2F0;
    /* 0x2F4 */ u8 unk_2F4[0x58];
    /* 0x34C */ s32 unk_34C;
    /* 0x350 */ u8 unk_350[0x10];
    /* 0x360 */ s32 state;
    /* 0x364 */ u8 unk_364[8];
    /* 0x36C */ s32 next_point;
    /* 0x370 */ s32 old_point;
    /* 0x374 */ u8 unk_374[0x5c];
    /* 0x3D0 */ f32 unk_3D0;
    /* 0x3D4 */ u8 unk_3D4[8];
    /* 0x3DC */ s32 unk_3DC;
};

/* Used by recharge_station_draw. */
struct RechargeStationVars {
    /* 0x00 */ f32 unk_00;
};

/* Used by recharge_station_update and trigger_linked_light_enabled. */
struct TriggerLinkedLightEnabledVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 angle;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ void *player;
    /* 0x10 */ struct JointLayer layer;
    /* 0x50 */ s32 light_index;
};

/* Used by retarget and thrower_projectile_update. */
struct ThrowerProjectileVars {
    /* 0x00 */ vu0_v4 from;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ struct Moby *child_18;
    /* 0x1C */ struct Moby *child_1C;
    /* 0x20 */ s32 moby;
    /* 0x24 */ s32 sound;
    /* 0x28 */ u8 unk_28[8];
    /* 0x30 */ vu0_v4 position;
};

/* Used by rig_copy_vars. */
struct RigCopyVars {
    /* 0x000 */ u8 unk_00[0x60];
    /* 0x060 */ s32 unk_60;
    /* 0x064 */ u8 unk_64[8];
    /* 0x06C */ s32 unk_6C;
    /* 0x070 */ u8 unk_70[0xbb0];
    /* 0xC20 */ s32 unk_C20;
    /* 0xC24 */ s32 unk_C24;
    /* 0xC28 */ s32 unk_C28;
    /* 0xC2C */ s32 unk_C2C;
    /* 0xC30 */ s32 unk_C30;
    /* 0xC34 */ f32 unk_C34;
    /* 0xC38 */ u8 unk_C38[0x14];
    /* 0xC4C */ s32 unk_C4C;
    /* 0xC50 */ s32 unk_C50;
    /* 0xC54 */ s32 unk_C54;
    /* 0xC58 */ s32 unk_C58;
    /* 0xC5C */ s32 unk_C5C;
    /* 0xC60 */ u8 unk_C60[4];
    /* 0xC64 */ f32 unk_C64;
    /* 0xC68 */ f32 unk_C68;
    /* 0xC6C */ u8 unk_C6C[0x74];
    /* 0xCE0 */ s32 unk_CE0;
    /* 0xCE4 */ s32 unk_CE4;
    /* 0xCE8 */ s32 unk_CE8;
    /* 0xCEC */ u8 unk_CEC[4];
    /* 0xCF0 */ f32 unk_CF0;
    /* 0xCF4 */ u8 unk_CF4[0x3c];
    /* 0xD30 */ vu0_v4 unk_D30;
    /* 0xD40 */ vu0_v4 unk_D40;
};

/* Used by rig_reset_pose. */
struct RigResetPoseVars {
    /* 0x000 */ u8 unk_00[0xd30];
    /* 0xD30 */ vu0_v4 unk_D30;
    /* 0xD40 */ vu0_v4 unk_D40;
};

/* Used by rig_setup. */
struct RigSetupVars {
    /* 0x000 */ u8 unk_00[0x50];
    /* 0x050 */ s32 unk_50;
    /* 0x054 */ u8 unk_54[0xcb8];
    /* 0xD0C */ s32 cur;
    /* 0xD10 */ u8 unk_D10[0x10];
    /* 0xD20 */ s32 unk_D20;
};

/* Used by rising_block_update. */
struct RisingBlockVars {
    /* 0x00 */ s32 group;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 vel;
    /* 0x10 */ s32 sound;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ vu0_v4 position;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
};

/* Used by rising_glows_update. */
struct RisingGlowsVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 pulse;
};

/* Used by route_graph_build, route_network_init and route_node_set_enabled. */
struct RouteVars {
    /* 0x000 */ u8 unk_00[0x80];
    /* 0x080 */ u8 unk_80[0x400];
    /* 0x480 */ s32 count;
};

/* Used by ryno_missile_spawn. */
struct RynoMissileVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ void *weapon;
    /* 0x10 */ void *target;
    /* 0x14 */ u8 unk_14[4];
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 unk_26;
    /* 0x27 */ u8 unk_27;
    /* 0x28 */ f32 angle;
    /* 0x2C */ u8 unk_2C[4];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 curve;
};

/* Used by ryno_missile_v2_draw and ryno_missile_v2_spawn. */
struct RynoMissileV2Vars {
    /* 0x00 */ f32 pos_0;
    /* 0x04 */ f32 pos_4;
    /* 0x08 */ f32 pos_8;
    /* 0x0C */ void *owner;
    /* 0x10 */ u8 points[0x40];
    /* 0x50 */ vu0_v4 sun_point;
    /* 0x60 */ void *target;
    /* 0x64 */ f32 aim_height;
    /* 0x68 */ f32 speed;
    /* 0x6C */ f32 turn;
    /* 0x70 */ f32 spin_rate;
    /* 0x74 */ u16 timer;
    /* 0x76 */ u8 unk_76;
    /* 0x77 */ u8 unk_77;
    /* 0x78 */ f32 spin;
    /* 0x7C */ u8 unk_7C[4];
    /* 0x80 */ vu0_v4 basis;
    /* 0x90 */ vu0_v4 dir;
    /* 0xA0 */ s32 sound;
    /* 0xA4 */ s32 handle;
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ s32 unk_AC;
    /* 0xB0 */ u8 unk_B0[0xc];
    /* 0xBC */ s32 sun_pending;
};

/* Used by ryno_sun_spawn and ryno_sun_update. */
struct RynoSunVars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 timer_8;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 timer_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[0xc];
    /* 0x28 */ s32 unk_28;
};

/* Used by ryno_update. */
struct RynoVars {
    /* 0x00 */ f32 rate;
    /* 0x04 */ u8 unk_04[0xc];
    /* 0x10 */ void *target;
    /* 0x14 */ u8 unk_14[8];
    /* 0x1C */ s16 light;
    /* 0x1E */ s16 glow;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 sound;
    /* 0x28 */ f32 spin;
};

/* Used by scoutbot_zap. */
struct ScoutbotZapVars {
    /* 0x00 */ f32 angle;
    /* 0x04 */ f32 angle2;
    /* 0x08 */ f32 angle3;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ s32 frames;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ s32 joint;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ u8 unk_40[0x20];
    /* 0x60 */ s32 slot;
};

/* Used by sharpshooter_fire. */
struct SharpshooterFireVars {
    /* 0x00 */ vu0_v4 position;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ u8 unk_30[4];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ f32 damage;
};

/* Used by shield_l12_remove. */
struct Shield7Vars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ s32 unk_30;
};

/* Used by shield_l12_update. */
struct Shield2Vars {
    /* 0x00 */ u8 unk_00[0x54];
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 off_switch;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ u8 unk_60;
    /* 0x61 */ u8 unk_61;
    /* 0x62 */ u8 unk_62;
};

/* Used by shield_spawn_mp. */
struct Shield4Vars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 unk_04[8];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[0x28];
    /* 0x40 */ void *player;
};

/* Used by shield_spawn_mp. */
struct Shield6Vars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 unk_04[8];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[0x28];
    /* 0x40 */ void *unk_40;
};

/* Used by shiny_drop_piece_update. */
struct ShinyDropPieceVars {
    /* 0x00 */ u8 unk_00[0x50];
    /* 0x50 */ u32 base_color;
};

/* Used by shock_bolt_update. */
struct ShockBoltVars {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ f32 damage;
    /* 0x10 */ s32 timer;
    /* 0x14 */ u8 unk_14[4];
    /* 0x18 */ s32 slot;
    /* 0x1C */ u8 unk_1C[0x14];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ vu0_v4 unk_40;
};

/* Used by shockwave_update. */
struct ShockwaveVars {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ u8 pos[0x24];
    /* 0x44 */ s32 platform;
    /* 0x48 */ u8 unk_48[4];
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ u8 unk_50[8];
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 max_step;
};

/* Used by sliding_segments_init, sliding_segments_place and 2 more. */
struct SlidingSegmentsVars {
    /* 0x00 */ s32 done;
    /* 0x04 */ s32 progress;
    /* 0x08 */ s32 duration;
    /* 0x0C */ s32 count;
    /* 0x10 */ s32 sound_slot;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[8];
    /* 0x20 */ s32 ids;
    /* 0x24 */ u8 unk_24[0x1c];
    /* 0x40 */ vu0_v4 positions;
    /* 0x50 */ vu0_v4 unk_50;
};

/* Used by soldier_bot_alert_group. */
struct SoldierBotAlertGroupVars {
    /* 0x000 */ u8 unk_00[0x3d8];
    /* 0x3D8 */ s16 unk_3D8;
};

/* Used by soldier_bot_can_fire, soldier_bot_clear_deployer and 7 more. */
struct SoldierBot2Vars {
    /* 0x000 */ u8 unk_00[0x44];
    /* 0x044 */ u8 damage;
    /* 0x045 */ u8 unk_45[0x1a];
    /* 0x05F */ u8 unk_5F;
    /* 0x060 */ u8 unk_60[0x60];
    /* 0x0C0 */ vu0_v4 unk_C0;
    /* 0x0D0 */ u8 unk_D0[0x28];
    /* 0x0F8 */ s32 unk_F8;
    /* 0x0FC */ s32 unk_FC;
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ u8 unk_104[0xc];
    /* 0x110 */ vu0_v4 unk_110;
    /* 0x120 */ u8 unk_120[0x28];
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ u8 unk_14C[0xd4];
    /* 0x220 */ vu0_v4 target_220;
    /* 0x230 */ void *target_230;
    /* 0x234 */ u8 unk_234[0x9c];
    /* 0x2D0 */ u8 layer[0xe0];
    /* 0x3B0 */ f32 unk_3B0;
    /* 0x3B4 */ u8 unk_3B4[0x1c];
    /* 0x3D0 */ u8 unk_3D0[4];
    /* 0x3D4 */ u8 unk_3D4[0x18];
    /* 0x3EC */ struct Moby *moby;
    /* 0x3F0 */ s32 deployer;
};

/* Used by soldier_bot_destroy. */
struct SoldierBotDestroyVars {
    /* 0x000 */ u8 unk_00[0x3e];
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 unk_3F[8];
    /* 0x047 */ u8 unk_47;
    /* 0x048 */ u8 unk_48[0x16];
    /* 0x05E */ u8 unk_5E;
    /* 0x05F */ u8 unk_5F[1];
    /* 0x060 */ u8 unk_60;
    /* 0x061 */ u8 unk_61[0x38b];
    /* 0x3EC */ void *moby;
    /* 0x3F0 */ u8 unk_3F0[4];
    /* 0x3F4 */ s16 legs_and_torso;
};

/* Used by soldier_bot_destroy. */
struct SoldierBotDestroy2Vars {
    /* 0x000 */ u8 unk_00[0x39c];
    /* 0x39C */ s32 unk_39C;
};

/* Used by soldier_bot_face_point and soldier_bot_point_distance. */
struct SoldierBot3Vars {
    /* 0x000 */ u8 unk_00[0x3da];
    /* 0x3DA */ s16 unk_3DA;
};

/* Used by squad_bot_hop_velocity. */
struct SquadBotHopVelocityVars {
    /* 0x000 */ u8 unk_00[0x110];
    /* 0x110 */ vu0_v4 unk_110;
    /* 0x120 */ u8 unk_120[0x130];
    /* 0x250 */ s32 timer;
    /* 0x254 */ u8 unk_254[0x60];
    /* 0x2B4 */ s32 unk_2B4;
    /* 0x2B8 */ u8 unk_2B8[0x18];
    /* 0x2D0 */ vu0_v4 goal;
};

/* Used by squad_bot_set_team_colour. */
struct SquadBotSetTeamColourVars {
    /* 0x000 */ u8 unk_00[0x160];
    /* 0x160 */ s16 unk_160;
};

/* Used by squad_bot_steer_to. */
struct SquadBotSteerVars {
    /* 0x000 */ u8 unk_00[0x110];
    /* 0x110 */ vu0_v4 movement;
    /* 0x120 */ u8 unk_120[0x144];
    /* 0x264 */ s32 unk_264;
    /* 0x268 */ u8 unk_268[0x28];
    /* 0x290 */ s32 counter;
    /* 0x294 */ u8 unk_294[0x4c];
    /* 0x2E0 */ vu0_v4 position;
    /* 0x2F0 */ u8 unk_2F0[0x50];
    /* 0x340 */ vu0_v4 unk_340;
};

/* Used by squad_hide_overlapping_members. */
struct SquadHideOverlappingMembersVars {
    /* 0x000 */ u8 unk_00[0x110];
    /* 0x110 */ u8 unk_110[0x19c];
    /* 0x2AC */ s32 group_id;
};

/* Used by squad_leader_number_followers. */
struct SquadLeaderNumberFollowersVars {
    /* 0x000 */ u8 unk_00[0x330];
    /* 0x330 */ s32 unk_330;
};

/* Used by squad_restore_members. */
struct SquadRestoreMembersVars {
    /* 0x000 */ u8 unk_00[0x2ac];
    /* 0x2AC */ s32 group_id;
};

/* Used by storm_ball_spawn. */
struct StormBallVars {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ vu0_v4 start_velocity;
    /* 0x30 */ u8 unk_30[4];
    /* 0x34 */ s32 fly_ticks;
    /* 0x38 */ u8 unk_38[8];
    /* 0x40 */ s32 level;
    /* 0x44 */ s32 gun_class;
    /* 0x48 */ u8 unk_48[4];
    /* 0x4C */ f32 radius;
    /* 0x50 */ s32 curve;
    /* 0x54 */ s32 arc_count;
    /* 0x58 */ s32 bolt_count;
    /* 0x5C */ s32 light;
};

/* Used by storm_gun_glow_draw. */
struct StormGunGlowVars {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ f32 unk_0C;
};

/* Used by strand_obstacle_build_points. */
struct StrandObstacleBuildPointsVars {
    /* 0x00 */ u8 unk_00[0x38];
    /* 0x38 */ s32 count;
    /* 0x3C */ s32 flags;
    /* 0x40 */ u8 unk_40[0x44];
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ u8 unk_8C[4];
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ f32 unk_94;
    /* 0x98 */ f32 unk_98;
    /* 0x9C */ u8 unk_9C[4];
    /* 0xA0 */ f32 unk_A0;
    /* 0xA4 */ f32 unk_A4;
    /* 0xA8 */ f32 unk_A8;
    /* 0xAC */ u8 unk_AC[0x28];
    /* 0xD4 */ f32 unk_D4;
    /* 0xD8 */ u8 unk_D8[4];
    /* 0xDC */ s32 strand_row;
    /* 0xE0 */ vu0_v4 unk_E0;
};

/* Used by strand_obstacle_init, strand_obstacle_update and strand_paths_recenter. */
struct StrandObstacleVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ s32 moby_index;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 timer2;
    /* 0x1C */ s32 timer22;
    /* 0x20 */ s32 timer3;
    /* 0x24 */ s32 timer;
    /* 0x28 */ u8 unk_28[0x10];
    /* 0x38 */ s32 count;
    /* 0x3C */ s32 flags;
    /* 0x40 */ u8 unk_40[0x20];
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 update;
    /* 0x68 */ s32 pvar;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ u8 unk_70[0x10];
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ u8 unk_84[0x10];
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ u8 unk_98[4];
    /* 0x9C */ s32 ray_coll;
    /* 0xA0 */ f32 unk_A0;
    /* 0xA4 */ f32 unk_A4;
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ u8 unk_AC[0x10];
    /* 0xBC */ s32 unk_BC;
    /* 0xC0 */ s32 unk_C0;
    /* 0xC4 */ u8 unk_C4[0x14];
    /* 0xD8 */ s32 sound_slot;
    /* 0xDC */ s32 unk_DC;
    /* 0xE0 */ vu0_v4 matrix;
};

/* Used by strip_shot_spawn. */
struct StripShotVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ f32 damage;
    /* 0x18 */ s32 life_timer;
    /* 0x1C */ s32 shrink_delay;
    /* 0x20 */ f32 intensity;
    /* 0x24 */ f32 size_share;
    /* 0x28 */ s32 color0;
    /* 0x2C */ s32 color1;
};

/* Used by swingshot_claw_spawn. */
struct SwingshotClawVars {
    /* 0x00 */ void *weapon;
    /* 0x04 */ f32 unk_04;
};

/* Used by teleporter_l03_show_prompt and teleporter_update. */
struct TeleporterVars {
    /* 0x00 */ s32 destination;
    /* 0x04 */ s32 alt_destination;
    /* 0x08 */ s32 unlock_flag;
    /* 0x0C */ s32 alt_flag;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0xc];
    /* 0x20 */ f32 pos_x;
    /* 0x24 */ f32 pos2_x;
    /* 0x28 */ f32 vel_x;
    /* 0x2C */ f32 vel2_x;
    /* 0x30 */ u8 unk_30[4];
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 walk_timer;
};

/* Used by teleporter_pad_hero_sparks and teleporter_pad_l02_update. */
struct TeleporterPadVars {
    /* 0x00 */ s32 target; /* number of the pad that the hero goes to; -1: none */
    /* 0x04 */ s32 other_target; /* used in place of target once closing_flag is set; -1: none */
    /* 0x08 */ s32 opening_flag; /* progress flag that has to be set before the pad shows; negative: none */
    /* 0x0C */ s32 closing_flag; /* progress flag that hides the pad when there is no other_target; negative: none */
    /* 0x10 */ u8 unk_10[0x4];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ u8 unk_20[0x4];
    /* 0x24 */ f32 arrival_height; /* goes from 0 to 1.95 while the hero arrives */
    /* 0x28 */ s32 chunk; /* level chunk to load first; negative: the target is in this one */
    /* 0x2C */ f32 screen_fade; /* of the change to another chunk */
    /* 0x30 */ s32 chunk_option; /* second argument of level_chunk_load; negative: 0 */
    /* 0x34 */ u8 unk_34[0x4];
    /* 0x38 */ s32 pulse_timer; /* frames left of one pulse of the colour */
    /* 0x3C */ u8 unk_3C[0x4];
    /* 0x40 */ f32 arrival_fade;
    /* 0x44 */ f32 spin_angle; /* random at the start */
    /* 0x48 */ f32 spin_step;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ s32 gravity_point; /* 1 or 2: which point the hero falls to after the jump; 0: none */
    /* 0x54 */ f32 hero_fade;
    /* 0x58 */ u8 unk_58[0x8];
};

/* Used by teleporter_update. */
struct Teleporter2Vars {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 unk_30[4];
    /* 0x34 */ s32 unk_34;
};

/* Used by tether_beam_draw. */
struct TetherBeamVars {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ f32 wave_phase;
    /* 0x1C */ f32 wave_length;
    /* 0x20 */ f32 wave_amplitude;
    /* 0x24 */ f32 uv_scroll;
};

/* Used by titanium_bolt_collect_start and titanium_bolt_update. */
struct TitaniumBoltVars {
    /* 0x00 */ s32 index;
    /* 0x04 */ u8 unk_04[8];
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ u8 unk_0E[2];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 unk_20[0x40];
    /* 0x60 */ f32 spin_z;
    /* 0x64 */ f32 spin_y;
    /* 0x68 */ f32 spin_x;
    /* 0x6C */ s32 timer;
    /* 0x70 */ u8 unk_70[8];
    /* 0x78 */ s32 unk_78;
};

/* Used by titanium_bolt_glow_init. */
struct TitaniumBoltGlowVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 unk_40[0x10];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
};

/* Used by transport_fold_parts, transport_hide_first_set and 7 more. */
struct Transport2Vars {
    /* 0x000 */ u8 unk_00[0x4c0];
    /* 0x4C0 */ s32 tie_group;
    /* 0x4C4 */ s32 moby_group;
    /* 0x4C8 */ s32 unk_4C8;
    /* 0x4CC */ s32 unk_4CC;
    /* 0x4D0 */ f32 target;
    /* 0x4D4 */ f32 rate;
    /* 0x4D8 */ s32 cuboid;
    /* 0x4DC */ u8 unk_4DC[4];
    /* 0x4E0 */ f32 start_y;
    /* 0x4E4 */ s32 timer;
    /* 0x4E8 */ s32 sound_slot;
    /* 0x4EC */ s16 part;
};

/* Used by transport_l03_init. */
struct Transport4Vars {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
};

/* Used by travel_trigger_update. */
struct TravelTriggerVars {
    /* 0x00 */ s32 trigger_cuboid;
    /* 0x04 */ s32 dest_cuboid;
    /* 0x08 */ s32 destination;
    /* 0x0C */ s32 prompt_kind;
    /* 0x10 */ s32 flythrough;
    /* 0x14 */ s32 walk_cuboid;
};

/* Used by tyhrranoid_missile_spawn. */
struct TyhrranoidMissile2Vars {
    /* 0x00 */ vu0_v4 velocity_0;
    /* 0x10 */ vu0_v4 velocity_10;
};

/* Used by uv_scroll_update. */
struct UvScrollVars {
    /* 0x00 */ s32 index;
    /* 0x04 */ f32 speed_u;
    /* 0x08 */ f32 speed_v;
};

/* Used by vidcomic_arc_hazard_cycle, vidcomic_arc_hazard_init and 2 more. */
struct VidcomicArcHazardVars {
    /* 0x00 */ vu0_v4 position;
    /* 0x10 */ vu0_v4 position2;
    /* 0x20 */ s32 vidcomic_cuboid_index;
    /* 0x24 */ u8 unk_24[4];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 travel_frames;
    /* 0x3C */ s32 wait_frames;
    /* 0x40 */ s32 light_handle;
    /* 0x44 */ s32 unk_44;
};

/* Used by vidcomic_body_move. */
struct VidcomicBodyVars {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ void *unk_08;
};

/* Used by vidcomic_bomb_move and vidcomic_bomb_steer. */
struct VidcomicBombVars {
    /* 0x00 */ vu0_v4 vector;
    /* 0x10 */ s32 counter;
    /* 0x14 */ f32 angle;
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ f32 angle2;
};

/* Used by vidcomic_camera_moby_update. */
struct VidcomicCameraMobyVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
};

/* Used by vidcomic_camera_position. */
struct VidcomicCameraPositionVars {
    /* 0x00 */ vu0_v4 pos;
    /* 0x10 */ vu0_v4 target;
    /* 0x20 */ f32 vel_20;
    /* 0x24 */ f32 vel_24;
    /* 0x28 */ f32 vel_28;
    /* 0x2C */ f32 total_weight;
};

/* Used by vidcomic_collect_token and vidcomic_level_check_pickups. */
struct Vidcomic3Vars {
    /* 0x00 */ u8 number;
    /* 0x01 */ u8 unk_01[3];
    /* 0x04 */ s32 reached;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ s32 cuboid;
    /* 0x10 */ s32 token_id;
};

/* Used by vidcomic_crawler_crawl, vidcomic_crawler_effects and 5 more. */
struct VidcomicCrawlerVars {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ f32 radius;
    /* 0x44 */ f32 margin;
    /* 0x48 */ f32 angle;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ f32 speed;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 phase[0xc];
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ s32 unk_6C;
};

/* Used by vidcomic_damage_volume_update. */
struct VidcomicDamageVolumeVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 damage;
    /* 0x08 */ s32 unk_08;
};

/* Used by vidcomic_debris_burst, vidcomic_debris_fly and 3 more. */
struct VidcomicDebrisVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ s32 damage_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ f32 gravity;
    /* 0x1C */ s32 arm_delay;
    /* 0x20 */ s32 owner;
    /* 0x24 */ f32 radius_24;
    /* 0x28 */ f32 spin;
    /* 0x2C */ f32 bounce;
    /* 0x30 */ s32 damage_30;
    /* 0x34 */ s32 max_count;
    /* 0x38 */ s32 min_count;
    /* 0x3C */ s32 fragment_class;
    /* 0x40 */ f32 radius_40;
    /* 0x44 */ f32 scale;
    /* 0x48 */ f32 spread;
};

/* Used by vidcomic_electric_arc_animate, vidcomic_electric_arc_damage and 5 more. */
struct VidcomicElectricArcVars {
    /* 0x000 */ vu0_v4 curve_0;
    /* 0x010 */ vu0_v4 point;
    /* 0x020 */ s32 unk_20;
    /* 0x024 */ s32 unk_24;
    /* 0x028 */ s32 hit_moby;
    /* 0x02C */ s32 frame_counter_3_af340;
    /* 0x030 */ vu0_v4 curve_30;
    /* 0x040 */ vu0_v4 unk_40;
    /* 0x050 */ s32 unk_50;
    /* 0x054 */ s32 unk_54;
    /* 0x058 */ s32 unk_58;
    /* 0x05C */ s32 unk_5C;
    /* 0x060 */ u8 unk_60[0x80];
    /* 0x0E0 */ f32 unk_E0;
    /* 0x0E4 */ f32 unk_E4;
    /* 0x0E8 */ f32 unk_E8;
    /* 0x0EC */ f32 unk_EC;
    /* 0x0F0 */ u8 window_start[0x20];
    /* 0x110 */ s32 unk_110;
    /* 0x114 */ s32 unk_114;
    /* 0x118 */ s32 unk_118;
    /* 0x11C */ s32 sound_slot;
};

/* Used by vidcomic_enemy_has_ground_ahead. */
struct VidcomicEnemyHasGroundAheadVars {
    /* 0x000 */ u8 unk_00[0x180];
    /* 0x180 */ f32 unk_180;
};

/* Used by vidcomic_enemy_init_patrol. */
struct VidcomicEnemyInitPatrolVars {
    /* 0x000 */ u8 unk_00[0x150];
    /* 0x150 */ u8 motion[0x30];
    /* 0x180 */ vu0_v4 position;
    /* 0x190 */ vu0_v4 point;
    /* 0x1A0 */ vu0_v4 point2;
    /* 0x1B0 */ s32 unk_1B0;
    /* 0x1B4 */ void *cuboid;
    /* 0x1B8 */ s32 unk_1B8;
    /* 0x1BC */ void *unk_1BC;
    /* 0x1C0 */ u8 unk_1C0[4];
    /* 0x1C4 */ s32 unk_1C4;
};

/* Used by vidcomic_enemy_left_area. */
struct VidcomicEnemyLeftAreaVars {
    /* 0x000 */ u8 unk_00[0x1b4];
    /* 0x1B4 */ s32 cuboid;
};

/* Used by vidcomic_enemy_patrol_x. */
struct VidcomicEnemyPatrolXVars {
    /* 0x00 */ u8 unk_00[0xc0];
    /* 0xC0 */ s32 cuboid;
};

/* Used by vidcomic_enemy_reset_turn_rate. */
struct VidcomicEnemyResetTurnRateVars {
    /* 0x000 */ u8 unk_00[0x1c4];
    /* 0x1C4 */ s32 unk_1C4;
};

/* Used by vidcomic_enemy_resume_behavior. */
struct VidcomicEnemyResumeBehaviorVars {
    /* 0x000 */ u8 unk_00[0x1c8];
    /* 0x1C8 */ s32 unk_1C8;
};

/* Used by vidcomic_enemy_run_to_target. */
struct VidcomicEnemyRunToTargetVars {
    /* 0x000 */ u8 unk_00[0x160];
    /* 0x160 */ u8 vel[0x20];
    /* 0x180 */ f32 goal_x;
};

/* Used by vidcomic_enemy_shot_spawn. */
struct VidcomicEnemyShotVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ void *owner;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
};

/* Used by vidcomic_enemy_switch_patrol_end. */
struct VidcomicEnemySwitchPatrolEndVars {
    /* 0x000 */ u8 unk_00[0x180];
    /* 0x180 */ vu0_v4 unk_180;
    /* 0x190 */ vu0_v4 unk_190;
    /* 0x1A0 */ vu0_v4 unk_1A0;
};

/* Used by vidcomic_enemy_take_hits. */
struct VidcomicEnemyTakeHitsVars {
    /* 0x000 */ f32 unk_00;
    /* 0x004 */ u8 unk_04[0x3c];
    /* 0x040 */ struct HitReaction reaction;
    /* 0x100 */ u8 unk_100[0x60];
    /* 0x160 */ vu0_v4 unk_160;
    /* 0x170 */ u8 unk_170[4];
    /* 0x174 */ s32 timer;
};

/* Used by vidcomic_exit_child_spawn. */
struct VidcomicExitChildVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 duration;
    /* 0x14 */ s32 unk_14;
};

/* Used by vidcomic_exit_init, vidcomic_exit_wait_after_fade and vidcomic_exit_wait_hero. */
struct VidcomicExitWaitVars {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ f32 ground_z;
    /* 0x08 */ s32 light_handle;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
};

/* Used by vidcomic_fireball_explode, vidcomic_fireball_init and 3 more. */
struct VidcomicFireballVars {
    /* 0x00 */ s32 timer;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[0x78];
    /* 0x80 */ vu0_v4 unk_80;
    /* 0x90 */ vu0_v4 velocity;
    /* 0xA0 */ f32 angle;
    /* 0xA4 */ s32 unk_A4;
};

/* Used by vidcomic_flamethrower_remove. */
struct VidcomicFlamethrowerVars {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 sound_slot;
};

/* Used by vidcomic_hero_start_update. */
struct VidcomicHeroVars {
    /* 0x00 */ s32 unk_00;
};

/* Used by vidcomic_iris_start, vidcomic_iris_stop and 2 more. */
struct Vidcomic2Vars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 moby_index;
    /* 0x10 */ s32 moby_index2;
    /* 0x14 */ u8 unk_14[0x2c];
    /* 0x40 */ s32 cuboid_index;
    /* 0x44 */ s32 cuboid_index2;
    /* 0x48 */ u8 unk_48[0x5c];
    /* 0xA4 */ s32 first_event;
    /* 0xA8 */ s32 second_event;
    /* 0xAC */ s32 unk_AC;
    /* 0xB0 */ u8 unk_B0[0x10];
    /* 0xC0 */ vu0_v4 iris_point;
    /* 0xD0 */ f32 iris_amount;
    /* 0xD4 */ u8 unk_D4[4];
    /* 0xD8 */ s32 iris_duration;
    /* 0xDC */ s32 iris_frames_left;
};

/* Used by vidcomic_l31_shot_spawn, vidcomic_l31_shot_update and 3 more. */
struct VidcomicShotVars {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ vu0_v4 vel;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ s32 lifetime;
    /* 0x2C */ f32 damage;
    /* 0x30 */ void *source;
    /* 0x34 */ s32 sound_slot;
    /* 0x38 */ f32 fragment_speed;
    /* 0x3C */ s32 is_primary;
    /* 0x40 */ s32 hit_moby;
    /* 0x44 */ s32 color_a0;
    /* 0x48 */ s32 color_a1;
    /* 0x4C */ s32 color_b0;
    /* 0x50 */ s32 color_b1;
    /* 0x54 */ s32 light_handle;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 scale;
};

/* Used by vidcomic_missile_spawn. */
struct VidcomicMissileVars {
    /* 0x00 */ f32 angle;
    /* 0x04 */ u8 unk_04[0xc];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0x1c];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ f32 velocity_z;
};

/* Used by vidcomic_path_nearest_point. */
struct VidcomicPathNearestPointVars {
    /* 0x000 */ u8 unk_00[0x20];
    /* 0x020 */ vu0_v4 axis;
    /* 0x030 */ vu0_v4 unk_30;
    /* 0x040 */ u8 unk_40[0xc];
    /* 0x04C */ s32 point_index;
    /* 0x050 */ u8 unk_50[0x130];
    /* 0x180 */ s32 same_point_frames;
};

/* Used by vidcomic_pickup_color, vidcomic_pickup_glow_point and 2 more. */
struct VidcomicPickupVars {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s32 unk_14;
};

/* Used by vidcomic_piece_group_spawn. */
struct VidcomicPieceGroupVars {
    /* 0x00 */ u8 unk_00[0x3c];
    /* 0x3C */ s16 count;
    /* 0x3E */ u8 unk_3E[2];
    /* 0x40 */ f32 setting_40;
    /* 0x44 */ f32 setting_44;
    /* 0x48 */ u8 setting_48;
    /* 0x49 */ u8 setting_49;
    /* 0x4A */ u8 unk_4A;
    /* 0x4B */ u8 unk_4B;
};

/* Used by vidcomic_platform_glow_draw and vidcomic_platform_particle_update. */
struct VidcomicPlatformVars {
    /* 0x000 */ u8 unk_00[0x130];
    /* 0x130 */ vu0_v4 center;
    /* 0x140 */ u8 unk_140[0x20];
    /* 0x160 */ f32 progress;
};

/* Used by vidcomic_platforms_set_solid. */
struct VidcomicPlatformsSetSolidVars {
    /* 0x000 */ u8 unk_00[0x130];
    /* 0x130 */ f32 platform_x;
    /* 0x134 */ u8 unk_134[4];
    /* 0x138 */ f32 unk_138;
    /* 0x13C */ u8 unk_13C[0x5c];
    /* 0x198 */ s32 unk_198;
    /* 0x19C */ u8 unk_19C[0x17];
    /* 0x1B3 */ u8 unk_1B3;
    /* 0x1B4 */ u8 unk_1B4;
};

/* Used by vidcomic_projectile_spawn and vidcomic_projectile_update. */
struct VidcomicProjectileVars {
    /* 0x00 */ vu0_v4 joint;
    /* 0x10 */ s32 unk_10;
};

/* Used by vidcomic_shot_spawn. */
struct VidcomicShot2Vars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ void *shooter;
    /* 0x18 */ f32 damage;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 color_a;
    /* 0x24 */ s32 color_b;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
};

/* Used by vidcomic_spawner_update. */
struct VidcomicSpawnerVars {
    /* 0x000 */ u8 unk_00[0x198];
    /* 0x198 */ s32 unk_198;
    /* 0x19C */ s32 zone;
    /* 0x1A0 */ s32 period;
    /* 0x1A4 */ u8 unk_1A4[1];
    /* 0x1A5 */ u8 unk_1A5;
    /* 0x1A6 */ u8 unk_1A6[1];
    /* 0x1A7 */ u8 unk_1A7;
    /* 0x1A8 */ u8 unk_1A8;
    /* 0x1A9 */ u8 unk_1A9;
    /* 0x1AA */ u8 unk_1AA[2];
    /* 0x1AC */ s32 unk_1AC;
    /* 0x1B0 */ s32 unk_1B0;
};

/* Used by vidcomic_thrower_spawn_projectile. */
struct VidcomicThrowerSpawnProjectileVars {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ u8 damage;
    /* 0x15 */ u8 unk_15[0x6b];
    /* 0x80 */ s32 projectile;
    /* 0x84 */ f32 fragment_speed;
    /* 0x88 */ u8 unk_88[8];
    /* 0x90 */ f32 speed_x;
    /* 0x94 */ f32 unk_94;
};

/* Used by vidcomic_thrown_bomb_explode and vidcomic_thrown_bomb_update. */
struct VidcomicThrownBombVars {
    /* 0x00 */ s32 timer;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 counter;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 sound_slot;
    /* 0x14 */ s32 unk_14;
};

/* Used by vidcomic_titanium_bolt_update. */
struct VidcomicTitaniumBoltVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
};

/* Used by vidcomic_token_collected. */
struct VidcomicTokenCollectedVars {
    /* 0x00 */ s32 pvar;
    /* 0x04 */ u8 unk_04[0xc];
    /* 0x10 */ s32 token_id;
};

/* Used by vidcomic_tokens_init. */
struct VidcomicTokensVars {
    /* 0x00 */ s32 pvar;
    /* 0x04 */ u8 unk_04[0xc];
    /* 0x10 */ s32 unk_10;
};

/* Used by vidcomic_trail_shot_clear_state. */
struct VidcomicTrailShotClearVars {
    /* 0x00 */ u8 unk_00[0x1c];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
};

/* Used by vidcomic_trail_shot_emit_trail. */
struct VidcomicTrailShotEmitTrailVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0xc];
    /* 0x1C */ f32 unk_1C;
};

/* Used by vidcomic_trail_shot_step. */
struct VidcomicTrailShotStepVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ f32 unk_08;
};

/* Used by vidcomic_triggered_emitter_update. */
struct VidcomicTriggeredEmitterVars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
};

/* Used by vidcomic_weapon_pickup_init and vidcomic_weapon_pickup_update. */
struct VidcomicWeaponPickupVars {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ s32 type;
    /* 0x18 */ s32 vidcomic_ammo;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 timer;
    /* 0x24 */ s32 timer2;
    /* 0x28 */ s32 unk_28;
};

/* Used by water_surface_calc_fog_ramp, water_surface_draw and water_surface_init. */
struct WaterSurfaceVars {
    /* 0x00 */ s32 surface;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[0x1c];
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32;
    /* 0x33 */ u8 unk_33;
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 unk_35;
    /* 0x36 */ u8 unk_36;
    /* 0x37 */ u8 unk_37[0x15];
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ u8 unk_50[0x14];
    /* 0x64 */ s8 unk_64;
    /* 0x65 */ s8 unk_65;
    /* 0x66 */ s8 unk_66;
    /* 0x67 */ s8 unk_67;
    /* 0x68 */ s8 unk_68;
    /* 0x69 */ s8 unk_69;
};

/* Used by water_surface_update. */
struct WaterSurface2Vars {
    /* 0x00 */ u8 unk_00[0x50];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 cuboid_index;
    /* 0x58 */ s32 cuboid_index2;
    /* 0x5C */ s32 cuboid_index3;
};

/* Used by weak. */
struct WeakVars {
    /* 0x00 */ u8 unk_00[0xe4];
    /* 0xE4 */ s32 unk_E4;
    /* 0xE8 */ s32 unk_E8;
};

/* Used by whip_rope_ends, whip_rope_lag and whip_rope_spawn. */
struct WhipRope2Vars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ f32 unk_1C;
};

/* Used by wrench_blade_draw and wrench_blade_record_trail. */
struct WrenchBladeVars {
    /* 0x000 */ u8 unk_00[0x200];
    /* 0x200 */ u8 rotations[0x200];
    /* 0x400 */ vu0_v4 unk_400;
    /* 0x410 */ vu0_v4 unk_410;
    /* 0x420 */ u8 unk_420[0x1e0];
    /* 0x600 */ f32 phase;
    /* 0x604 */ f32 unk_604;
    /* 0x608 */ f32 unk_608;
    /* 0x60C */ s32 unk_60C;
    /* 0x610 */ s32 color1;
    /* 0x614 */ s32 tex;
    /* 0x618 */ f32 color0;
    /* 0x61C */ s32 steps;
    /* 0x620 */ s32 unk_620;
};

#endif
