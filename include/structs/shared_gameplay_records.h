#ifndef STRUCTS_SHARED_GAMEPLAY_RECORDS_H
#define STRUCTS_SHARED_GAMEPLAY_RECORDS_H

/* Records that the shared gameplay code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by PutByte, check_send_answer and 10 more. */
struct EventRecord {
    /* 0x00 */ u32 event;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u8 unk_08[0x48];
    /* 0x50 */ u32 client_byte;
    /* 0x54 */ u8 unk_54;
};

/* Used by actor_script_update, controller_check_conditions and 5 more. */
struct OrderActorVtable {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ void *unk_20;
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ void *unk_2C;
    /* 0x30 */ u8 unk_30[0x10];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ void *unk_5C;
    /* 0x60 */ void *unk_60;
    /* 0x64 */ void *unk_64;
    /* 0x68 */ void *unk_68;
    /* 0x6C */ void *unk_6C;
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ u8 unk_74[8];
    /* 0x7C */ void *unk_7C;
    /* 0x80 */ void *unk_80;
    /* 0x84 */ void *unk_84;
    /* 0x88 */ u8 unk_88[0xc];
    /* 0x94 */ void *unk_94;
};

/* Used by actor_script_update, actor_try_direct_waypoint and 11 more. */
struct OrderActorData {
    /* 0x000 */ u8 unk_00[0xb0];
    /* 0x0B0 */ vu0_v4 unk_B0;
    /* 0x0C0 */ s32 tobj;
    /* 0x0C4 */ s16 unk_C4;
    /* 0x0C6 */ u8 unk_C6[0xd2];
    /* 0x198 */ f32 unk_198;
    /* 0x19C */ u8 unk_19C[8];
    /* 0x1A4 */ f32 unk_1A4;
    /* 0x1A8 */ f32 unk_1A8;
    /* 0x1AC */ f32 unk_1AC;
    /* 0x1B0 */ u8 unk_1B0[0x18];
    /* 0x1C8 */ s32 unk_1C8;
    /* 0x1CC */ u8 unk_1CC[0x54];
    /* 0x220 */ f32 unk_220;
    /* 0x224 */ u8 unk_224[0x34];
    /* 0x258 */ s16 previous_point;
    /* 0x25A */ s16 unk_25A;
    /* 0x25C */ u8 unk_25C[0x194];
    /* 0x3F0 */ vu0_v4 goal;
    /* 0x400 */ vu0_v4 unk_400;
    /* 0x410 */ vu0_v4 unk_410;
    /* 0x420 */ u8 unk_420[0x10];
    /* 0x430 */ s32 unk_430;
    /* 0x434 */ u8 unk_434[0xc];
    /* 0x440 */ void *target;
    /* 0x444 */ u8 unk_444[0x3c];
    /* 0x480 */ f32 unk_480;
    /* 0x484 */ f32 yaw;
    /* 0x488 */ u8 unk_488[0x18];
    /* 0x4A0 */ vu0_v4 unk_4A0;
};

/* In story_flags. Used by aquatos_sewers_arrival_update, arena_boss_start and 11 more. */
struct StoryFlag {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[0x1b];
    /* 0x3C */ u8 unk_3C;
    /* 0x3D */ u8 unk_3D;
    /* 0x3E */ u8 unk_3E[0xd];
    /* 0x4B */ u8 unk_4B;
    /* 0x4C */ u8 unk_4C;
    /* 0x4D */ u8 unk_4D;
    /* 0x4E */ u8 unk_4E;
    /* 0x4F */ u8 unk_4F;
    /* 0x50 */ u8 current_level;
    /* 0x51 */ u8 unk_51;
    /* 0x52 */ u8 unk_52;
    /* 0x53 */ u8 unk_53[1];
    /* 0x54 */ u8 unk_54;
    /* 0x55 */ u8 unk_55;
    /* 0x56 */ u8 unk_56;
    /* 0x57 */ u8 unk_57;
    /* 0x58 */ u8 unk_58[0x1b];
    /* 0x73 */ u8 unk_73;
    /* 0x74 */ u8 unk_74;
    /* 0x75 */ u8 unk_75[0xc];
    /* 0x81 */ u8 counter;
    /* 0x82 */ u8 unk_82[1];
    /* 0x83 */ u8 unk_83;
    /* 0x84 */ u8 unk_84[1];
    /* 0x85 */ u8 unk_85;
    /* 0x86 */ u8 unk_86[9];
    /* 0x8F */ u8 unk_8F;
    /* 0x90 */ u8 unk_90[0x47];
    /* 0xD7 */ u8 unk_D7;
    /* 0xD8 */ u8 unk_D8[1];
    /* 0xD9 */ u8 unk_D9;
    /* 0xDA */ u8 unk_DA[9];
    /* 0xE3 */ u8 stashed;
};

/* Used by arc_burst_draw and arc_draw. */
struct ArcRecord {
    /* 0x00 */ vu0_v4 arc;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 position;
    /* 0x40 */ u8 unk_40[0x58];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ void *unk_9C;
    /* 0xA0 */ s32 unk_A0;
};

/* Used by arc_quad_init. */
struct ArcQuadRecord2 {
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

/* Used by arc_shot_impact_effect. */
struct ArcShotImpactSmoke {
    /* 0x00 */ u8 unk_00[3];
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[5];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 unk_0A;
};

/* Used by arc_shot_impact_effect. */
struct ArcShotImpactSmokeData {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ f32 unk_1C;
};

/* Used by ball_bot_spawner_handle_messages, func_L40_0040AB18 and 3 more. */
struct MsgRecord2 {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 state;
    /* 0x0C */ u8 unk_0C[0xc];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 unk_20[0x28];
    /* 0x48 */ s32 hop_frame;
    /* 0x4C */ u8 unk_4C[0x38];
    /* 0x84 */ void *msg;
};

/* Used by ball_bot_net_send_create, ball_bot_net_think and 21 more. */
struct MsgRecord {
    /* 0x00 */ s32 msg;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
};

/* Used by ball_bot_spawner_handle_messages. */
struct BallBotSpawnerBody {
    /* 0x00 */ s32 state;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* Used by ball_bot_spawner_net_create, droid_spawner_net_create and 4 more. */
struct MsgRecord3 {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[0x10];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 team;
};

/* Used by ball_bot_spawner_net_think_us. */
struct BallBotSpawnerRecord {
    /* 0x000 */ u8 unk_00[0x1a0];
    /* 0x1A0 */ s32 unk_1A0;
    /* 0x1A4 */ u8 unk_1A4[4];
    /* 0x1A8 */ void *unk_1A8;
    /* 0x1AC */ s32 uid;
    /* 0x1B0 */ u8 unk_1B0[4];
    /* 0x1B4 */ s32 state;
    /* 0x1B8 */ s32 counter;
    /* 0x1BC */ u8 unk_1BC[0xc];
    /* 0x1C8 */ f32 current_target;
    /* 0x1CC */ s32 unk_1CC;
    /* 0x1D0 */ s32 unk_1D0;
    /* 0x1D4 */ s32 counter2;
};

/* Used by beam_draw. */
struct BeamRecord {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[8];
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
};

/* Used by blitzer_duck_particles. */
struct BlitzerDuckParticlesParticle {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[6];
    /* 0x0A */ s16 unk_0A;
};

/* Used by bolt_coin_spawn. */
struct BoltCoinParent {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x8a];
    /* 0xAA */ u16 unk_AA;
    /* 0xAC */ u8 unk_AC[4];
    /* 0xB0 */ u8 unk_B0;
};

/* In help_slots. Used by bolt_crank_update, crate_drop and 11 more. */
struct HelpSlot {
    /* 0x0000 */ u8 unk_00[0x20];
    /* 0x0020 */ u32 unk_20;
    /* 0x0024 */ u8 unk_24[0x208];
    /* 0x022C */ u32 unk_22C;
    /* 0x0230 */ u8 unk_230[0x5dc];
    /* 0x080C */ s32 unk_80C;
    /* 0x0810 */ u8 unk_810[0x59cc];
    /* 0x61DC */ u32 unk_61DC;
};

/* Used by bolt_projectile_spawn. */
struct BoltProjectileParent {
    /* 0x00 */ u8 unk_00[0x32];
    /* 0x32 */ u16 draw_dist;
    /* 0x34 */ u8 unk_34[4];
    /* 0x38 */ long light;
    /* 0x40 */ u8 unk_40[0xb0];
    /* 0xF0 */ vu0_v4 rotation;
};

/* Used by bolt_shot_impact_effect. */
struct BoltShotImpactSmoke {
    /* 0x00 */ u8 unk_00[3];
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[5];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 unk_0A;
};

/* Used by bolt_shot_impact_effect. */
struct BoltShotImpactSmokeData {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ f32 unk_1C;
};

/* Used by bouncer_bomblet_update. */
struct BouncerBombletRecord {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 unk_04[2];
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ u8 unk_08[8];
    /* 0x10 */ f32 scale;
};

/* Used by bouncing_bomb_move. */
struct LobbedItem11ShotHit {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ long unk_30;
    /* 0x38 */ u8 unk_38[0x72];
    /* 0xAA */ u16 unk_AA;
};

/* Used by burst_effect_update. */
struct BurstEffectRecord {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s16 timer;
    /* 0x12 */ u8 unk_12[2];
    /* 0x14 */ u8 unk_14[2];
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ u8 unk_18[0x18];
    /* 0x30 */ s16 unk_30;
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ u8 unk_34[2];
    /* 0x36 */ s16 unk_36;
    /* 0x38 */ s32 platform;
    /* 0x3C */ s16 unk_3C;
    /* 0x3E */ u8 unk_3E[0x22];
    /* 0x60 */ u32 color;
};

/* Used by challenge_hud_update. */
struct ChallengeHudNodeVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x54];
    /* 0x58 */ void *node;
    /* 0x5C */ u8 unk_5C[0x64];
    /* 0xC0 */ s32 unk_C0;
    /* 0xC4 */ s32 unk_C4;
};

/* Used by challenge_message_update. */
struct ChallengeMessageRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[8];
    /* 0x10 */ s32 intro_text;
    /* 0x14 */ s32 reminder_text;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 text_or_period;
};

/* Used by challenge_track_member. */
struct ChallengeTrackMemberRecord {
    /* 0x00 */ u8 unk_00[0x50];
    /* 0x50 */ s32 rounds_50;
    /* 0x54 */ s32 rounds_54;
    /* 0x58 */ s32 head;
};

/* Used by check_cache_lookup_a, check_entry_resolve and check_value_lookup. */
struct CheckCacheLookupRecord {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ u8 unk_0A;
};

/* In mp_player_table. Used by check_update, flag_think_touch and 5 more. */
struct MpPlayerTableRecord {
    /* 0x0000 */ s32 unk_00;
    /* 0x0004 */ u8 unk_04[0x9c];
    /* 0x00A0 */ vu0_v4 unk_A0;
    /* 0x00B0 */ u8 unk_B0[0x21c];
    /* 0x02CC */ void *ridden_moby;
    /* 0x02D0 */ u8 unk_2D0[0x80];
    /* 0x0350 */ s32 unk_350;
    /* 0x0354 */ u8 unk_354[0x1690];
    /* 0x19E4 */ u8 unk_19E4[2];
    /* 0x19E6 */ u8 unk_19E6[0xA90];
    /* 0x2476 */ u8 unk_2476[0xB2];
    /* 0x2528 */ s32 unk_2528;
    /* 0x252C */ u8 unk_252C[4];
    /* 0x2530 */ void *unk_2530;
    /* 0x2534 */ u8 unk_2534[0x10];
    /* 0x2544 */ u8 player_index;
    /* 0x2545 */ u8 unk_2545[3];
    /* 0x2548 */ s32 unk_2548;
    /* 0x254C */ u8 unk_254C[0x8];
    /* 0x2554 */ u8 unk_2554[0x4];
    /* 0x2558 */ void *unk_2558;
};

/* Used by clamp_joint_angles. */
struct ClampJointAnglesRecord {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 angle_y;
    /* 0x08 */ f32 angle_z;
};

/* Used by clamp_joint_angles. */
struct ClampJointAnglesLimits {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ f32 limit_y_8;
    /* 0x0C */ f32 limit_y_C;
    /* 0x10 */ f32 limit_z_10;
    /* 0x14 */ f32 limit_z_14;
};

/* Used by clear_hero_moby_flag_bit0, coll_line_damage_skip_hero and 4 more. */
struct BodyRecord {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0xc];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0xd];
    /* 0x43 */ u8 unk_43;
    /* 0x44 */ u8 unk_44[0x54];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 unk_9C[0xe];
    /* 0xAA */ s16 unk_AA;
    /* 0xAC */ u8 unk_AC[0x14];
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ u8 unk_D0[0x28];
    /* 0xF8 */ f32 unk_F8;
};

/* Used by coil_arc_add. */
struct CoilArcAddRecord {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 position;
    /* 0x30 */ vu0_v4 position2;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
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
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ s32 ball;
    /* 0x90 */ void *target;
    /* 0x94 */ s32 duration_94;
    /* 0x98 */ s32 duration_98;
    /* 0x9C */ s32 unk_9C;
};

/* Used by coil_arc_strip_draw and coil_ball_arcs_draw. */
struct CoilArc {
    /* 0x00 */ vu0_v4 arc;
    /* 0x10 */ vu0_v4 control;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 position;
    /* 0x40 */ u8 unk_40[0x48];
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ void *unk_8C;
    /* 0x90 */ u8 unk_90[4];
    /* 0x94 */ s32 unk_94;
};

/* Used by coil_quad_init. */
struct CoilQuadRecord {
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

/* Used by controller_apply_pending_order and controller_scale_health_damage. */
struct ControllerOrders {
    /* 0x00 */ u8 unk_00[0x1a];
    /* 0x1A */ u8 unk_1A;
    /* 0x1B */ u8 unk_1B[0x51];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ u8 unk_70[8];
    /* 0x78 */ s32 line;
    /* 0x7C */ s32 timer_7C;
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ u8 unk_84[0xa];
    /* 0x8E */ s8 unk_8E;
    /* 0x8F */ u8 unk_8F;
    /* 0x90 */ u8 unk_90[5];
    /* 0x95 */ u8 unk_95;
    /* 0x96 */ u8 unk_96[2];
    /* 0x98 */ u8 unk_98;
    /* 0x99 */ u8 unk_99;
    /* 0x9A */ u8 unk_9A;
    /* 0x9B */ u8 unk_9B;
};

/* Used by controller_apply_pending_order and controller_scale_health_damage. */
struct ControllerActorData {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 scaled;
    /* 0x036 */ u8 unk_36[0xe];
    /* 0x044 */ u8 scaled_byte;
    /* 0x045 */ u8 unk_45[0x187];
    /* 0x1CC */ s32 unk_1CC;
    /* 0x1D0 */ u8 unk_1D0[0x60];
    /* 0x230 */ vu0_v4 unk_230;
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ s32 unk_244;
};

/* Used by controller_apply_pending_order. */
struct ControllerApplyPendingPreviousOrders {
    /* 0x00 */ u8 unk_00[0x78];
    /* 0x78 */ s32 line;
    /* 0x7C */ u8 unk_7C[0x14];
    /* 0x90 */ u8 unk_90;
    /* 0x91 */ u8 unk_91;
    /* 0x92 */ u8 unk_92[8];
    /* 0x9A */ u8 unk_9A;
    /* 0x9B */ u8 unk_9B;
};

/* Used by crate_update. */
struct CrateRecord2 {
    /* 0x00 */ u8 unk_00[0x1e];
    /* 0x1E */ u16 unk_1E;
    /* 0x20 */ void *unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 unk_28[4];
    /* 0x2C */ f32 unk_2C;
};

/* Used by crate_update_us. */
struct CrateRecord {
    /* 0x000 */ u8 unk_00[0xc0];
    /* 0x0C0 */ u8 unk_C0[0x10];
    /* 0x0D0 */ void *unk_D0;
    /* 0x0D4 */ void *unk_D4;
    /* 0x0D8 */ u8 unk_D8[4];
    /* 0x0DC */ s32 unk_DC;
    /* 0x0E0 */ u8 unk_E0[4];
    /* 0x0E4 */ s32 unk_E4;
    /* 0x0E8 */ long light;
    /* 0x0F0 */ u8 unk_F0[8];
    /* 0x0F8 */ u8 unk_F8;
    /* 0x0F9 */ u8 unk_F9;
    /* 0x0FA */ u8 counter;
    /* 0x0FB */ u8 unk_FB[0x35];
    /* 0x130 */ s32 counter2;
};

/* Used by cuboid_flame_bursts_update. */
struct CuboidFlameBurstsRecord {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 unk_04[0x10];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[0x10];
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 unk_2C[4];
    /* 0x30 */ vu0_v4 unk_30;
};

/* Used by damage_info_fill_unpushed. */
struct DamageInfoFillRecord {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ s32 attacker;
    /* 0x14 */ s32 flags;
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ f32 damage;
    /* 0x20 */ s32 unk_20;
};

/* Used by destructible_hit_get. */
struct DestructibleHitRecord {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ void *unk_20;
    /* 0x24 */ u8 unk_24[5];
    /* 0x29 */ u8 unk_29;
};

/* Used by elevator_update. */
struct ElevatorRecord {
    /* 0x00 */ u8 counter;
    /* 0x01 */ u8 unk_01[0xcf];
    /* 0xD0 */ u8 unk_D0;
    /* 0xD1 */ u8 unk_D1[0xb];
    /* 0xDC */ void *unk_DC;
};

/* Used by enemy_pair_fire_us and soldier_bot_fire_us. */
struct EnemyPairFireRecord {
    /* 0x000 */ u8 unk_00[0x44];
    /* 0x044 */ u8 scale;
    /* 0x045 */ u8 unk_45[0x1db];
    /* 0x220 */ vu0_v4 unk_220;
    /* 0x230 */ void *unk_230;
    /* 0x234 */ u8 unk_234[0x1b8];
    /* 0x3EC */ void *unk_3EC;
};

/* Used by enemy_pool_apply_stats. */
struct EnemyPoolApplyRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s16 health;
    /* 0x06 */ u8 unk_06[0xe];
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ u8 unk_16;
};

/* Used by enemy_pool_slot_for. */
struct EnemyPoolSlotDamage {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ u8 unk_06[0xe];
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ u8 unk_16;
};

/* Used by enemy_pools_update, mission_end and 2 more. */
struct MissionRecord {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[0x14];
    /* 0x30 */ struct Moby *terminal;
    /* 0x34 */ u8 unk_34[0xc];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 unk_44[0x28];
    /* 0x6C */ struct Moby *moby;
    /* 0x70 */ u8 unk_70[0x10];
    /* 0x80 */ u8 unk_80;
};

/* Used by evp_add_digest, gui_screen_get_state and 2 more. */
struct GuiScreenRecord3 {
    /* 0x00 */ s32 widget;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[0x20];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 unk_2C[4];
    /* 0x30 */ long tex;
};

/* Used by find_aim_target. */
struct FindAimTargetDamageRecord {
    /* 0x00 */ u8 unk_00[0xa];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B[3];
    /* 0x0E */ u8 unk_0E;
    /* 0x0F */ u8 unk_0F[1];
    /* 0x10 */ f32 scale;
};

/* Used by flag_net_event. */
struct FlagNetEventRecord {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ s32 mp_player_index;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ u8 unk_16[6];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ vu0_v4 unk_20;
};

/* Used by flag_net_event. */
struct FlagNetEventRecord2 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x48];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0x54];
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ vu0_v4 unk_D0;
    /* 0xE0 */ vu0_v4 unk_E0;
    /* 0xF0 */ vu0_v4 unk_F0;
};

/* Used by flux_rifle_shot and flux_scope_beam_spawn. */
struct FluxOwner {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x48];
    /* 0x68 */ void *pvars;
    /* 0x6C */ u8 unk_6C[0x54];
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ vu0_v4 unk_D0;
};

/* Used by flux_scope_beam_update. */
struct FluxScopeBeamRecord {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x14];
    /* 0x34 */ s32 counter;
    /* 0x38 */ u8 unk_38[4];
    /* 0x3C */ f32 damage;
    /* 0x40 */ s32 flags;
    /* 0x44 */ u8 unk_44[4];
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
};

/* Used by func_L01_00301F58 and func_L01_00302118. */
struct ClassL01_00301f58Hero {
    /* 0x0000 */ u8 unk_00[0x25e4];
    /* 0x25E4 */ u8 body_kind;
    /* 0x25E5 */ u8 unk_25E5[0x12];
    /* 0x25F7 */ u8 area;
    /* 0x25F8 */ u8 unk_25F8[0x258];
    /* 0x2850 */ s32 health;
};

/* Used by func_L01_00382E18 and ryno_missile_spawn. */
struct RynoMissileWeapon {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0xa0];
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ vu0_v4 unk_D0;
    /* 0xE0 */ vu0_v4 unk_E0;
};

/* Used by func_L01_003D8420. */
struct ClassL01_003d8420Record {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ f32 angle;
    /* 0x0C */ f32 angle2;
    /* 0x10 */ u8 unk_10[0x18];
    /* 0x28 */ void *target;
    /* 0x2C */ u8 unk_2C[4];
    /* 0x30 */ s32 light;
    /* 0x34 */ f32 phase;
    /* 0x38 */ u8 unk_38[4];
    /* 0x3C */ s32 unk_3C;
};

/* Used by func_L01_003DE4F0, infector_blob_update and 4 more. */
struct InfectorBlobRecord {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 unk_04[2];
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ u8 unk_08[0x27];
    /* 0x2F */ u8 unk_2F;
    /* 0x30 */ u8 unk_30[5];
    /* 0x35 */ u8 unk_35;
    /* 0x36 */ u8 unk_36[2];
    /* 0x38 */ s32 unk_38;
};

/* Used by func_L01_0045B908, func_L40_0040D678 and 26 more. */
struct WalkerRecord {
    /* 0x00 */ f32 walker;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 goal;
    /* 0x18 */ f32 slew;
    /* 0x1C */ f32 accel;
    /* 0x20 */ f32 max_length;
    /* 0x24 */ f32 max_length2;
    /* 0x28 */ f32 max_speed;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 stop_distance;
    /* 0x38 */ s32 flags;
    /* 0x3C */ s32 spline_index;
    /* 0x40 */ u8 unk_40[0x10];
    /* 0x50 */ vu0_v4 normal;
    /* 0x60 */ vu0_v4 position;
    /* 0x70 */ vu0_v4 unk_70;
    /* 0x80 */ s32 timer;
    /* 0x84 */ s32 unk_84;
    /* 0x88 */ s32 ground_moby;
    /* 0x8C */ s32 count;
    /* 0x90 */ f32 ground_z;
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ s32 unk_9C;
    /* 0xA0 */ vu0_v4 height;
    /* 0xB0 */ f32 moved;
    /* 0xB4 */ f32 top;
    /* 0xB8 */ u8 unk_B8[4];
    /* 0xBC */ s32 last_frame;
    /* 0xC0 */ s16 counter;
    /* 0xC2 */ s16 counter2;
    /* 0xC4 */ u8 unk_C4[8];
    /* 0xCC */ f32 goal_distance;
    /* 0xD0 */ u8 unk_D0[8];
    /* 0xD8 */ s32 unk_D8;
    /* 0xDC */ u8 unk_DC[0xe];
    /* 0xEA */ u8 unk_EA;
};

/* Used by func_L30_003A1210 and vidcomic_enemy_set_state. */
struct VidcomicEnemyBytes {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[0x22];
    /* 0x43 */ u8 unk_43;
    /* 0x44 */ u8 unk_44[4];
    /* 0x48 */ f32 unk_48;
};

/* Used by func_L39_0055EE28 and node_turret_aim. */
struct NodeTurretAimRecord {
    /* 0x000 */ u8 unk_00[0x210];
    /* 0x210 */ f32 angle;
    /* 0x214 */ f32 unk_214;
    /* 0x218 */ f32 unk_218;
    /* 0x21C */ u8 unk_21C[4];
    /* 0x220 */ struct Moby *moby;
    /* 0x224 */ u8 unk_224[8];
    /* 0x22C */ s32 unk_22C;
    /* 0x230 */ s32 unk_230;
};

/* In mp_view_context. Used by func_L39_00608730 and transition_scene_load_mp. */
struct MpViewContextRecord {
    /* 0x000 */ u8 unk_00[0x228];
    /* 0x228 */ f32 unk_228;
    /* 0x22C */ f32 unk_22C;
    /* 0x230 */ u8 unk_230[8];
    /* 0x238 */ f32 unk_238;
    /* 0x23C */ f32 unk_23C;
    /* 0x240 */ u8 unk_240[0x10];
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ s32 unk_254;
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ s32 red;
    /* 0x260 */ s32 green;
    /* 0x264 */ s32 blue;
};

/* Used by func_L39_00609BD8. */
struct ClassL39_00609bd8ViBuf {
    /* 0x00 */ u8 unk_00[0x1c];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
};

/* Used by func_L39_00642048, hero_hand_smooth_mp and hero_place_item_mobys_mp. */
struct HeroHandSmoothRecord {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[4];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0xc];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[2];
    /* 0x38 */ long light;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ u8 unk_48[0x10];
    /* 0x58 */ void *unk_58;
    /* 0x5C */ void *unk_5C;
};

/* Used by func_L40_004250A0. */
struct ClassL40_004250a0NetVars {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ s32 event_time;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* Used by func_L40_0053E1A8, hero_update_remote_mp and hero_vehicle_moby_mp. */
struct HeroRemoteVehicle {
    /* 0x000 */ u8 unk_00[0x2d0];
    /* 0x2D0 */ void *unk_2D0;
    /* 0x2D4 */ u8 unk_2D4[4];
    /* 0x2D8 */ void *unk_2D8;
    /* 0x2DC */ void *unk_2DC;
};

/* Used by func_L40_0053E760. */
struct ClassL40_0053e760Record {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ void *unk_1C;
    /* 0x20 */ u8 unk_20[0x11];
    /* 0x31 */ u8 unk_31;
};

/* Used by func_L40_0053E760. */
struct ClassL40_0053e760Player {
    /* 0x0000 */ u8 unk_00[0x19e4];
    /* 0x19E4 */ u8 unk_19E4[2];
    /* 0x19E6 */ u8 unk_19E6[0xa90];
    /* 0x2476 */ u8 unk_2476[0xae];
    /* 0x2524 */ void *unk_2524;
    /* 0x2528 */ void *vehicle;
    /* 0x252C */ u8 unk_252C[0x2c];
    /* 0x2558 */ void *unk_2558;
};

/* Used by func_U_L40_00413158 and swing_anchor_update_mp. */
struct SwingAnchorTargetRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[0x18];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
};

/* Used by fx_quad_init. */
struct FxQuadRecord2 {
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

/* Used by fx_quad_init_unit. */
struct FxQuadInitRecord3 {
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

/* Used by gadgebot_glow_update. */
struct GadgebotGlowRecord {
    /* 0x00 */ u8 unk_00[0x21];
    /* 0x21 */ u8 unk_21;
    /* 0x22 */ u8 unk_22[0xf];
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32[0x36];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0xc];
    /* 0x78 */ s32 color;
    /* 0x7C */ u8 unk_7C[0x19];
    /* 0x95 */ u8 state;
};

/* Used by gadgebot_idle. */
struct GadgebotIdleRecord {
    /* 0x000 */ u8 unk_00[0x294];
    /* 0x294 */ f32 unk_294;
    /* 0x298 */ f32 unk_298;
    /* 0x29C */ u8 unk_29C[0x78];
    /* 0x314 */ f32 unk_314;
    /* 0x318 */ f32 unk_318;
    /* 0x31C */ u8 unk_31C[0x58];
    /* 0x374 */ s32 unk_374;
    /* 0x378 */ f32 unk_378;
    /* 0x37C */ f32 unk_37C;
    /* 0x380 */ s32 unk_380;
};

/* Used by gadgebot_idle. */
struct GadgebotIdleRecord2 {
    /* 0x00 */ u8 unk_00[0x31];
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32[0x36];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0x29];
    /* 0x95 */ u8 unk_95;
};

/* Used by gadgebot_set_move_target. */
struct GadgebotSetMoveRedirectVars {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 cuboid_index2;
};

/* Used by gadgebot_update. */
struct GadgebotRatchet {
    /* 0x0000 */ u8 unk_00[0x80];
    /* 0x0080 */ f32 unk_80;
    /* 0x0084 */ f32 unk_84;
    /* 0x0088 */ u8 unk_88[0x2538];
    /* 0x25C0 */ void *unk_25C0;
};

/* Used by gatling_choose_target. */
struct GatlingChooseTargetVehicle {
    /* 0x000 */ s32 unk_00;
    /* 0x004 */ u8 unk_04[0x2d4];
    /* 0x2D8 */ void *unk_2D8;
    /* 0x2DC */ void *unk_2DC;
};

/* Used by gatling_choose_target. */
struct GatlingChooseTargetTargetGuber {
    /* 0x0000 */ u8 unk_00[3];
    /* 0x0003 */ u8 unk_03;
    /* 0x0004 */ u8 unk_04[0x2544];
    /* 0x2548 */ s32 unk_2548;
};

/* Used by glow_sprites_init. */
struct GlowSpritesRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
};

/* Used by hero_camera_publish_mp, mp_morph_creature_remove, 4 more and 2 more. */
struct PickupRecord {
    /* 0x000 */ u8 unk_00[0x10];
    /* 0x010 */ vu0_v4 dir;
    /* 0x020 */ s32 unk_20;
    /* 0x024 */ u32 unk_24;
    /* 0x028 */ u8 unk_28[0x4];
    /* 0x02C */ f32 unk_2C;
    /* 0x030 */ u8 unk_30[0x120];
    /* 0x150 */ vu0_v4 snapshot;
    /* 0x160 */ vu0_v4 unk_160;
    /* 0x170 */ vu0_v4 unk_170;
    /* 0x180 */ vu0_v4 unk_180;
    /* 0x190 */ vu0_v4 position;
    /* 0x1A0 */ vu0_v4 rotation;
    /* 0x1B0 */ vu0_v4 body_center;
    /* 0x1C0 */ vu0_v4 unk_1C0;
    /* 0x1D0 */ vu0_v4 gravity_dir;
    /* 0x1E0 */ vu0_v4 unk_1E0;
    /* 0x1F0 */ vu0_v4 unk_1F0;
    /* 0x200 */ u8 unk_200[0x30];
    /* 0x230 */ vu0_v4 unk_230;
    /* 0x240 */ u8 unk_240[0x3b];
    /* 0x27B */ u8 unk_27B;
};

/* Used by hero_equip_items_mp and hero_item_glow_mp. */
struct HeroEquipItemsRecord {
    /* 0x0000 */ void *collector_uid;
    /* 0x0004 */ u8 unk_04[0x324];
    /* 0x0328 */ f32 timer_328;
    /* 0x032C */ u8 unk_32C[0x124];
    /* 0x0450 */ void *item_moby;
    /* 0x0454 */ u8 unk_454[4];
    /* 0x0458 */ u8 unk_458;
    /* 0x0459 */ u8 unk_459[7];
    /* 0x0460 */ s32 fire_button;
    /* 0x0464 */ s32 unk_464;
    /* 0x0468 */ u8 unk_468;
    /* 0x0469 */ u8 unk_469[0xb];
    /* 0x0474 */ s32 unk_474;
    /* 0x0478 */ s32 item_in_hand;
    /* 0x047C */ u8 unk_47C[0x24];
    /* 0x04A0 */ void *item_moby_4A0;
    /* 0x04A4 */ void *item_moby_4A4;
    /* 0x04A8 */ u8 unk_4A8[0x1c];
    /* 0x04C4 */ s32 unk_4C4;
    /* 0x04C8 */ s32 item_on_feet;
    /* 0x04CC */ u8 unk_4CC[0x24];
    /* 0x04F0 */ void *unk_4F0;
    /* 0x04F4 */ u8 unk_4F4[0x13dc];
    /* 0x18D0 */ s32 unk_18D0;
    /* 0x18D4 */ s32 unk_18D4;
    /* 0x18D8 */ u8 unk_18D8[0x135];
    /* 0x1A0D */ u8 unk_1A0D;
    /* 0x1A0E */ u8 unk_1A0E[2];
    /* 0x1A10 */ u8 unk_1A10;
    /* 0x1A11 */ u8 unk_1A11[3];
    /* 0x1A14 */ u8 is_local;
    /* 0x1A15 */ u8 unk_1A15[2];
    /* 0x1A17 */ u8 unk_1A17[2];
    /* 0x1A19 */ u8 unk_1A19[6];
    /* 0x1A1F */ u8 unk_1A1F[0x21];
    /* 0x1A40 */ u8 unk_1A40[0x36c];
    /* 0x1DAC */ s16 unk_1DAC;
    /* 0x1DAE */ u8 unk_1DAE[0x776];
    /* 0x2524 */ void *body_moby;
    /* 0x2528 */ u8 unk_2528[0x1c];
    /* 0x2544 */ s32 player_index;
};

/* Used by hero_place_item_mobys_mp. */
struct HeroPlaceItemRecord {
    /* 0x000 */ u8 unk_00[0x430];
    /* 0x430 */ vu0_v4 unk_430;
    /* 0x440 */ u8 unk_440[0x10];
    /* 0x450 */ void *item_450;
    /* 0x454 */ void *item_454;
    /* 0x458 */ u8 unk_458[0x12];
    /* 0x46A */ u8 unk_46A;
    /* 0x46B */ u8 unk_46B[0xd];
    /* 0x478 */ s32 item_id;
};

/* Used by holo_link_add. */
struct HoloLinkAddRecord {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x30];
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
    /* 0x98 */ s32 frames_98;
    /* 0x9C */ s32 frames_9C;
    /* 0xA0 */ void *shield;
    /* 0xA4 */ s32 target;
};

/* Used by hydra_spit_strike. */
struct HydraSpitStrikeParticle {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[5];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 unk_0A;
};

/* Used by hydra_spit_strike. */
struct HydraSpitStrikeRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ f32 unk_1C;
};

/* Used by hydra_target_add. */
struct HydraTargetAddRecord {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[0x10];
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32[2];
    /* 0x34 */ u16 unk_34;
};

/* In hydra_target_list. Used by hydra_target_take and hydra_update. */
struct HydraTargetList {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[0x10];
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32[2];
    /* 0x34 */ u16 unk_34;
};

/* Used by item_machine_pose_item. */
struct ItemMachinePoseRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0xa0];
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ vu0_v4 unk_D0;
    /* 0xE0 */ vu0_v4 unk_E0;
};

/* Used by item_machine_spawn_helix_sparks_us. */
struct ItemMachineSpawnRecord {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ u8 unk_16;
};

/* Used by laser_beam_switch_off, laser_emitter_trace and segment_clip_positive. */
struct LaserBeam {
    /* 0x00 */ vu0_v4 from;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 frame;
};

/* Used by level_l01_sound_play. */
struct LevelSoundPlaySlotBase {
    /* 0x000 */ u8 unk_00[0xca];
    /* 0x0CA */ s16 sound_index;
    /* 0x0CC */ u8 unk_CC[0x10];
    /* 0x0DC */ s32 owner;
    /* 0x0E0 */ u8 unk_E0[0x34];
    /* 0x114 */ s32 unk_114;
};

/* In transition_load_started. Used by level_load_core. */
struct TransitionLoadStarted {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0x34];
    /* 0x48 */ s32 unk_48;
};

/* Used by level_load_resources. */
struct LevelLoadResourcesFileTable {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0x34];
    /* 0x48 */ s32 unk_48;
};

/* Used by lightning_bolt_draw and lightning_bolt_ribbon_draw. */
struct LightningBoltRecord2 {
    /* 0x00 */ s32 line_0;
    /* 0x04 */ s32 line_4;
    /* 0x08 */ u8 unk_08[0xc];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[0xc];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 unk_28[8];
    /* 0x30 */ vu0_v4 unk_30;
};

/* Used by lightning_bolt_init_us and lightning_bolt_spawn_us. */
struct LightningBoltRecord {
    /* 0x00 */ void *unk_00;
    /* 0x04 */ void *unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ s16 unk_1E;
    /* 0x20 */ void *owner;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 unk_28[8];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ void *parent;
    /* 0x44 */ s32 joint;
};

/* Used by lightning_bolt_init_us and lightning_bolt_spawn_us. */
struct LightningBoltObject {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[0xf];
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31[0x37];
    /* 0x68 */ void *unk_68;
};

/* Used by lob_velocity. */
struct LobVelocityThrower {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0xa0];
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ vu0_v4 unk_D0;
    /* 0xE0 */ vu0_v4 unk_E0;
};

/* Used by lobbed_item11_shot_update. */
struct LobbedItem11ShotRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
};

/* Used by megabot_can_see_target, megabot_init and 5 more. */
struct MegabotVars3 {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 damage_record;
    /* 0x034 */ u8 unk_34[0xa];
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 unk_3F[0x1f];
    /* 0x05E */ u8 unk_5E;
    /* 0x05F */ u8 unk_5F;
    /* 0x060 */ u8 unk_60[0xb0];
    /* 0x110 */ u8 push[0x50];
    /* 0x160 */ u8 pulse[0xc0];
    /* 0x220 */ vu0_v4 unk_220;
    /* 0x230 */ s32 unk_230;
    /* 0x234 */ u8 unk_234[8];
    /* 0x23C */ s16 unk_23C;
    /* 0x23E */ u8 unk_23E[0x12];
    /* 0x250 */ u8 pulse2[0x10];
    /* 0x260 */ struct Moby *part;
    /* 0x264 */ u8 unk_264[0x14];
    /* 0x278 */ s32 timer_278;
    /* 0x27C */ u8 unk_27C[0x8c];
    /* 0x308 */ f32 unk_308;
    /* 0x30C */ s32 cuboid_index;
    /* 0x310 */ f32 range;
    /* 0x314 */ u8 unk_314[8];
    /* 0x31C */ f32 unk_31C;
    /* 0x320 */ u8 unk_320[4];
    /* 0x324 */ u8 unk_324[4];
    /* 0x328 */ f32 unk_328;
    /* 0x32C */ u8 unk_32C[0x24];
    /* 0x350 */ s32 unk_350;
    /* 0x354 */ u8 unk_354[0x1c];
    /* 0x370 */ f32 angle;
    /* 0x374 */ u8 unk_374[4];
    /* 0x378 */ s32 zone;
    /* 0x37C */ u8 unk_37C[0xc];
    /* 0x388 */ u8 unk_388[0x10];
    /* 0x398 */ s32 timer_398;
};

/* Used by megabot_death_update, megabot_destroy and 2 more. */
struct MegabotRecord {
    /* 0x000 */ u8 unk_00[0x5e];
    /* 0x05E */ u8 unk_5E;
    /* 0x05F */ u8 unk_5F[0x45];
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ u8 unk_A8[0x68];
    /* 0x110 */ vu0_v4 unk_110;
    /* 0x120 */ u8 unk_120[0x140];
    /* 0x260 */ struct Moby *unk_260;
    /* 0x264 */ u8 unk_264[0xe0];
    /* 0x344 */ s32 segment;
    /* 0x348 */ u8 unk_348[8];
    /* 0x350 */ s32 unk_350;
    /* 0x354 */ f32 unk_354;
    /* 0x358 */ u8 unk_358[0x18];
    /* 0x370 */ f32 unk_370;
    /* 0x374 */ f32 unk_374;
    /* 0x378 */ u8 unk_378[0xc];
    /* 0x384 */ s32 unk_384;
    /* 0x388 */ u8 unk_388[0x18];
    /* 0x3A0 */ u8 unk_3A0[0x60];
    /* 0x400 */ vu0_v4 unk_400;
    /* 0x410 */ u8 unk_410[0x10];
    /* 0x420 */ u8 unk_420[0x60];
    /* 0x480 */ vu0_v4 unk_480;
};

/* Used by megaturret_turret_update. */
struct MegaturretTurretHit {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
};

/* Used by miniturret_quad_init. */
struct MiniturretQuadRecord {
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
    /* 0x40 */ u8 unk_40[0x10];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ long unk_70;
    /* 0x78 */ u8 unk_78[8];
    /* 0x80 */ long unk_80;
};

/* Used by mission_complete. */
struct MissionCompleteTableEntry {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ s32 story_flag_index;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ s32 story_flag_index2;
    /* 0x18 */ u8 unk_18[0x10];
    /* 0x28 */ s32 state;
    /* 0x2C */ s32 mission_id;
};

/* Used by mission_complete. */
struct MissionCompleteRecord {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 flag;
    /* 0x0C */ u8 unk_0C[0x38];
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ u8 unk_48[0xb];
    /* 0x53 */ u8 mission_index;
};

/* Used by mission_controller_update. */
struct MissionControllerRecord {
    /* 0x00 */ vu0_v4 view_dir;
    /* 0x10 */ u8 unk_10[0x20];
    /* 0x30 */ vu0_v4 position;
    /* 0x40 */ u8 unk_40[0x30];
    /* 0x70 */ vu0_v4 angles;
};

/* Used by mission_hud_update. */
struct MissionHudRecord {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x2c];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[0x2c];
    /* 0x60 */ s32 start_frame;
};

/* Used by mission_is_unlocked and mission_selected_row. */
struct MissionVars2 {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 flag_index;
    /* 0x08 */ u8 unk_08[0x4b];
    /* 0x53 */ u8 mission_index;
    /* 0x54 */ u8 unk_54[0x18];
    /* 0x6C */ void *mission;
};

/* Used by mission_list_build. */
struct MissionListBuildRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ void *node_moby;
    /* 0x08 */ u8 unk_08[0x14];
    /* 0x1C */ s32 group;
    /* 0x20 */ s32 counter;
};

/* Used by mission_menu_fill_list and mission_menu_update_details. */
struct MissionMenuVars2 {
    /* 0x00 */ u8 unk_00[0x1c];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 sprite;
    /* 0x2C */ u8 unk_2C[4];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[0x20];
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58[0x14];
    /* 0x6C */ void *mission;
};

/* Used by mission_menu_update_details. */
struct MissionMenuUpdateRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ void *mission_4;
    /* 0x08 */ void *mission_8;
    /* 0x0C */ u8 unk_0C[8];
    /* 0x14 */ s32 unk_14;
};

/* Used by mission_result_update. */
struct MissionResultMissionVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x4e];
    /* 0x52 */ u8 unk_52;
    /* 0x53 */ u8 unk_53[1];
    /* 0x54 */ s32 unk_54;
};

/* Used by mission_select_first. */
struct MissionSelectFirstRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ void *mission_4;
    /* 0x08 */ void *mission_8;
    /* 0x0C */ s32 row;
};

/* Used by moby_l03_spawn_at_moby. */
struct MobySpawnAtSource {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31[7];
    /* 0x38 */ long light;
    /* 0x40 */ u8 unk_40[0xb0];
    /* 0xF0 */ vu0_v4 rotation;
};

/* In fog_flash_view_settings. Used by model_viewer_draw and vendor_render. */
struct FogFlashViewSetting {
    /* 0x000 */ u8 unk_00[0xb0];
    /* 0x0B0 */ f32 old_tan;
    /* 0x0B4 */ u8 unk_B4[0x184];
    /* 0x238 */ f32 unk_238;
    /* 0x23C */ f32 unk_23C;
};

/* Used by morphed_critter_burst_mp. */
struct MorphedCritterBurstRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
};

/* Used by nav_goal_set_moby. */
struct NavGoalSetRecord {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ u8 unk_30[0x10];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 unk_44[0xc];
    /* 0x50 */ void *target;
    /* 0x54 */ u8 unk_54[0x1c];
    /* 0x70 */ vu0_v4 position;
};

/* Used by order_start_move, order_update_move and tyhrranoid_three_eyed_return_to_start. */
struct OrderActor {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ u8 unk_20[0x23];
    /* 0x43 */ u8 unk_43;
    /* 0x44 */ u8 unk_44[0x24];
    /* 0x68 */ void *unk_68;
};

/* Used by node_assign_defenders. */
struct NodeAssignDefendersDefenderPvar {
    /* 0x000 */ u8 unk_00[0x1a0];
    /* 0x1A0 */ s32 team_1A0;
    /* 0x1A4 */ u8 unk_1A4[0x1c];
    /* 0x1C0 */ s32 unk_1C0;
    /* 0x1C4 */ u8 unk_1C4[0xe8];
    /* 0x2AC */ s32 team_2AC;
    /* 0x2B0 */ u8 unk_2B0[8];
    /* 0x2B8 */ s32 team_2B8;
    /* 0x2BC */ u8 unk_2BC[0x2c];
    /* 0x2E8 */ s32 unk_2E8;
    /* 0x2EC */ u8 unk_2EC[0x1c];
    /* 0x308 */ s32 unk_308;
    /* 0x30C */ u8 unk_30C[0x40];
    /* 0x34C */ s32 unk_34C;
    /* 0x350 */ u8 unk_350[0x88];
    /* 0x3D8 */ s32 unk_3D8;
};

/* Used by node_assign_defenders. */
struct NodeAssignDefendersNodeVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ s32 ranger_count;
    /* 0x34 */ s32 droid_count;
    /* 0x38 */ s32 ball_bot_count;
};

/* Used by node_turret_choose_target. */
struct NodeTurretChooseGuber {
    /* 0x0000 */ u8 unk_00[3];
    /* 0x0003 */ u8 unk_03;
    /* 0x0004 */ u8 unk_04[0x2544];
    /* 0x2548 */ s32 unk_2548;
};

/* Used by open_rifts_repel_merge. */
struct OpenRiftsRepelRecord {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u8 unk_38[0x1c];
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ u8 unk_58[0x10];
    /* 0x68 */ f32 unk_68;
};

/* Used by path_critter_update. */
struct PathCritterRecord {
    /* 0x00 */ s32 spline;
    /* 0x04 */ u8 unk_04[0xc];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
};

/* Used by pool_init. */
struct PoolRecord2 {
    /* 0x00 */ s32 memory;
    /* 0x04 */ s32 size;
    /* 0x08 */ s32 element_size;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
};

/* Used by projectile_collide_step_mp. */
struct ProjectileCollideStepShot {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 sweep_end;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ void *moby;
    /* 0x34 */ void *unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 scale;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ u8 unk_48[4];
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ f32 unk_5C;
};

/* Used by quad_apply_settings. */
struct QuadApplySettingsRecord {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ long unk_70;
    /* 0x78 */ long tex0;
    /* 0x80 */ long unk_80;
    /* 0x88 */ long unk_88;
};

/* Used by quad_set_rect. */
struct QuadSetRectRecord {
    /* 0x00 */ f32 left_0;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ f32 top_8;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ f32 right_10;
    /* 0x14 */ u8 unk_14[4];
    /* 0x18 */ f32 top_18;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ f32 left_20;
    /* 0x24 */ u8 unk_24[4];
    /* 0x28 */ f32 bottom_28;
    /* 0x2C */ u8 unk_2C[4];
    /* 0x30 */ f32 right_30;
    /* 0x34 */ u8 unk_34[4];
    /* 0x38 */ f32 bottom_38;
    /* 0x3C */ u8 unk_3C[0x14];
    /* 0x50 */ f32 left_50;
    /* 0x54 */ f32 top_54;
    /* 0x58 */ f32 right_58;
    /* 0x5C */ f32 top_5C;
    /* 0x60 */ f32 left_60;
    /* 0x64 */ f32 bottom_64;
    /* 0x68 */ f32 right_68;
    /* 0x6C */ f32 bottom_6C;
};

/* Used by quad_settings_init. */
struct QuadSettingsRecord {
    /* 0x00 */ long unk_00;
    /* 0x08 */ long unk_08;
    /* 0x10 */ long unk_10;
    /* 0x18 */ long unk_18;
    /* 0x20 */ s32 unk_20;
};

/* Used by qwack_beam_reset and qwack_beam_update. */
struct QwackBeamWeapon {
    /* 0x00 */ u8 unk_00[0x68];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0x54];
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ vu0_v4 unk_D0;
};

/* Used by ranger_bot_net_think. */
struct RangerBotNetPlayer {
    /* 0x0000 */ u8 unk_00[0x2524];
    /* 0x2524 */ void *ratchet_moby;
    /* 0x2528 */ void *ride;
    /* 0x252C */ u8 unk_252C[0x2c];
    /* 0x2558 */ void *unk_2558;
};

/* Used by ranger_bot_net_think. */
struct RangerBotNetRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
};

/* Used by ranger_bot_squad_send_create. */
struct RangerBotSquadFirstWords {
    /* 0x00 */ s32 team_arg;
    /* 0x04 */ s32 group_uid;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
};

/* Used by ranger_net_think_us. */
struct RangerNetThinkRecord {
    /* 0x000 */ u8 unk_00[0x2a0];
    /* 0x2A0 */ void *height_limit;
    /* 0x2A4 */ u8 unk_2A4[0x10];
    /* 0x2B4 */ s32 uid;
    /* 0x2B8 */ u8 unk_2B8[8];
    /* 0x2C0 */ f32 current_target;
    /* 0x2C4 */ u8 unk_2C4[4];
    /* 0x2C8 */ s32 unk_2C8;
    /* 0x2CC */ u8 unk_2CC[0x24];
    /* 0x2F0 */ s32 team;
    /* 0x2F4 */ u8 unk_2F4[0x6c];
    /* 0x360 */ s32 state;
    /* 0x364 */ u8 unk_364[8];
    /* 0x36C */ s32 old;
    /* 0x370 */ s32 old2;
    /* 0x374 */ u8 unk_374[0x68];
    /* 0x3DC */ s32 unk_3DC;
};

/* Used by ranger_net_update. */
struct RangerNetTorso {
    /* 0x00 */ u8 unk_00[0x43];
    /* 0x43 */ u8 unk_43;
    /* 0x44 */ u8 unk_44[0x1c];
    /* 0x60 */ u8 unk_60;
    /* 0x61 */ u8 unk_61[0x37];
    /* 0x98 */ s32 unk_98;
};

/* Used by ranger_take_damage. */
struct RangerTakeTargetVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 state;
    /* 0x11 */ u8 unk_11[0x33];
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ u8 substate;
    /* 0x49 */ u8 unk_49[0xf];
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ u8 unk_5C[0x14];
    /* 0x70 */ s16 unk_70;
    /* 0x72 */ u8 unk_72[5];
    /* 0x77 */ u8 unk_77;
    /* 0x78 */ u8 unk_78[0x30];
    /* 0xA8 */ f32 unk_A8;
};

/* Used by ranger_walk_towards. */
struct RangerWalkTowardsWalkParams {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ f32 goal;
    /* 0x18 */ f32 slew;
    /* 0x1C */ f32 accel;
};

/* Used by ribbon_l07_quad_init. */
struct RibbonQuadPacket {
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

/* Used by ribbon_quad_init. */
struct RibbonQuadRecord {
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

/* Used by rider_carrier_update, rig_deploy_member and rig_pulse_update. */
struct RigSettings {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ void *group;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 unk_40;
};

/* Used by rig_deploy_member. */
struct RigDeployMemberAttach {
    /* 0x00 */ void *joint;
    /* 0x04 */ u8 unk_04[0xc];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ f32 angle;
};

/* Used by rig_destroy and rig_update_body. */
struct RigRecord {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ vu0_v4 unk_30;
    /* 0x040 */ u8 unk_40[4];
    /* 0x044 */ s16 unk_44;
    /* 0x046 */ u8 unk_46[0x1e];
    /* 0x064 */ struct Moby *object;
    /* 0x068 */ u8 unk_68[8];
    /* 0x070 */ vu0_v4 unk_70;
    /* 0x080 */ u8 unk_80[0xbb0];
    /* 0xC30 */ s32 zone;
    /* 0xC34 */ f32 position;
    /* 0xC38 */ u8 unk_C38[0x10];
    /* 0xC48 */ void *unk_C48;
    /* 0xC4C */ u8 unk_C4C[0xd4];
    /* 0xD20 */ s32 unk_D20;
};

/* Used by ryno_missile_v2_spawn. */
struct RynoMissileV2Owner {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0xa0];
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ vu0_v4 unk_D0;
    /* 0xE0 */ vu0_v4 unk_E0;
};

/* Used by ryno_muzzle_smoke. */
struct RynoMuzzleSmokeStreak {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 muzzle;
};

/* Used by scene_arc_update. */
struct SceneArcRecord {
    /* 0x00 */ vu0_v4 curve;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
};

/* Used by scene_arcs_init. */
struct SceneArcsArc {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ u32 unk_20;
    /* 0x24 */ u32 unk_24;
    /* 0x28 */ u32 unk_28;
    /* 0x2C */ u32 unk_2C;
};

/* Used by shock_bolt_impact_effects. */
struct ShockBoltImpactRecord {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[5];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 unk_0A;
};

/* Used by shock_bolt_impact_effects. */
struct ShockBoltImpactRecord2 {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ f32 unk_1C;
};

/* Used by sliding_door_silent_update_us. */
struct SlidingDoorSilentRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21;
    /* 0x22 */ u8 unk_22[0x74];
    /* 0x96 */ u16 counter;
    /* 0x98 */ u8 unk_98[0x24];
    /* 0xBC */ u8 unk_BC;
};

/* Used by sliding_door_sounded_update_us. */
struct SlidingDoorSoundedRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 group;
    /* 0x22 */ u8 unk_22[0x74];
    /* 0x96 */ u16 counter;
    /* 0x98 */ u8 unk_98[0x24];
    /* 0xBC */ u8 unk_BC;
};

/* Used by sliding_segments_place. */
struct SlidingSegmentsPlaceSegment {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x4];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0xc];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x62];
    /* 0x98 */ s32 unk_98;
};

/* Used by splash_emitter_init. */
struct SplashEmitterRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ u8 unk_08[1];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u8 unk_0A[6];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[0x18];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
};

/* Used by splash_emitter_init. */
struct SplashEmitterRecord2 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 pos_x;
    /* 0x14 */ f32 position_y;
    /* 0x18 */ f32 ground_z;
    /* 0x1C */ u8 unk_1C[0x14];
    /* 0x30 */ u8 draw_dist_30;
    /* 0x31 */ u8 unk_31[1];
    /* 0x32 */ s16 draw_dist_32;
};

/* Used by splash_emitter_random_point. */
struct SplashEmitterRandomRecord {
    /* 0x00 */ vu0_v4 unk_00;
};

/* Used by squad_bot_net_create. */
struct SquadBotNetBody {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ u8 unk_0D[3];
    /* 0x10 */ s32 team;
    /* 0x14 */ s32 map_path_index;
    /* 0x18 */ s32 moby;
};

/* Used by storm_arc_draw. */
struct StormArcRecord {
    /* 0x00 */ vu0_v4 control;
    /* 0x10 */ vu0_v4 control2;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ u8 unk_40[0x48];
    /* 0x88 */ s32 unk_88;
};

/* Used by storm_bolt_draw. */
struct StormBoltRecord {
    /* 0x00 */ vu0_v4 control;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ u8 unk_40[0x58];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ s32 unk_9C;
};

/* Used by storm_gun_arc_wobble. */
struct StormGunArcRecord {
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
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ u8 unk_48[8];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ u8 unk_5C[4];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
};

/* Used by storm_quad_init. */
struct StormQuadRecord {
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

/* Used by swingshot_claw_spawn. */
struct SwingshotClawWeapon {
    /* 0x00 */ u8 unk_00[0xc0];
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ vu0_v4 unk_D0;
    /* 0xE0 */ vu0_v4 unk_E0;
};

/* Used by titanium_bolt_update. */
struct TitaniumBoltRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 unk_20[0x4];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x9];
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32[0x36];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0x84];
    /* 0xF0 */ vu0_v4 rot;
};

/* Used by titanium_bolt_glow_init_us. */
struct TitaniumBoltGlowRecord {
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

/* Used by titanium_bolt_update. */
struct TitaniumBoltHeroBase {
    /* 0x0000 */ u8 unk_00[0x88];
    /* 0x0088 */ f32 unk_88;
    /* 0x008C */ u8 unk_8C[0x2538];
    /* 0x25C4 */ s32 unk_25C4;
    /* 0x25C8 */ u8 unk_25C8[0x1c];
    /* 0x25E4 */ u8 unk_25E4;
    /* 0x25E5 */ u8 unk_25E5[0x26b];
    /* 0x2850 */ s32 unk_2850;
};

/* Used by vendor_open. */
struct VendorOpenRecord {
    /* 0x00 */ u8 unk_00[0xc0];
    /* 0xC0 */ vu0_v4 mtx_forward;
    /* 0xD0 */ vu0_v4 mtx_side;
    /* 0xE0 */ vu0_v4 mtx_up;
};

/* Used by vendor_preview. */
struct VendorPreviewRecord {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 unk_28[0x18];
    /* 0x40 */ u8 unk_40;
    /* 0x41 */ u8 unk_41;
    /* 0x42 */ u8 unk_42;
    /* 0x43 */ u8 unk_43;
    /* 0x44 */ u8 unk_44[0x14];
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
};

/* Used by vendor_preview. */
struct VendorPreviewRecord2 {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
};

/* Used by vendor_preview. */
struct VendorPreviewRecord3 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11[2];
    /* 0x13 */ u8 unk_13;
    /* 0x14 */ u8 unk_14[8];
    /* 0x1C */ u32 unk_1C;
};

/* Used by vendor_render. */
struct VendorRenderRecord {
    /* 0x000 */ u8 unk_00[0x160];
    /* 0x160 */ f32 unk_160;
    /* 0x164 */ u8 unk_164[0x10];
    /* 0x174 */ f32 unk_174;
    /* 0x178 */ u8 unk_178[0x10];
    /* 0x188 */ f32 unk_188;
    /* 0x18C */ f32 unk_18C;
};

/* Used by vi_buf_begin_put_mp. */
struct ViBufBeginRecord {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[0x24];
    /* 0x40 */ s32 unk_40;
};

/* Used by vi_buf_count_mp. */
struct ViBufCountRecord3 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[0x28];
    /* 0x40 */ s32 unk_40;
};

/* Used by vi_buf_end_put_mp. */
struct ViBufEndRecord {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[0x28];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 unk_44[4];
    /* 0x48 */ long unk_48;
};

/* Used by vidcomic_attached_glow_update. */
struct VidcomicAttachedGlowParticle {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ s32 color;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09[1];
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ vu0_v4 unk_10;
};

/* Used by vidcomic_attached_glow_update. */
struct VidcomicAttachedGlowRecord {
    /* 0x00 */ void *owner;
    /* 0x04 */ s32 owner_valid;
    /* 0x08 */ s16 period;
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ u16 unk_0C;
    /* 0x0E */ u8 unk_0E;
};

/* Used by vidcomic_collect_token, vidcomic_collect_token_bundle and vidcomic_tokens_init. */
struct VidcomicCollectTokenRecord {
    /* 0x00 */ u8 unk_00[0xe0];
    /* 0xE0 */ s32 moby_group_index;
    /* 0xE4 */ s32 counter;
    /* 0xE8 */ s32 counter2;
};

/* Used by vidcomic_enemy_take_hits. */
struct VidcomicEnemyTakeHit {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ void *source;
    /* 0x24 */ u8 unk_24[8];
    /* 0x2C */ f32 unk_2C;
};

/* Used by vidcomic_fireball_particle_update. */
struct VidcomicFireballParticleRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 color;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09[1];
    /* 0x0A */ s16 life_left;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ vu0_v4 point;
};

/* Used by vidcomic_fireball_particle_update. */
struct VidcomicFireballParticleParams {
    /* 0x00 */ s32 owner;
    /* 0x04 */ s32 system;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
};

/* Used by vidcomic_iris_amount. */
struct VidcomicIrisAmountRecord {
    /* 0x00 */ u8 unk_00[0xd0];
    /* 0xD0 */ f32 unk_D0;
    /* 0xD4 */ u8 unk_D4[4];
    /* 0xD8 */ s32 duration;
    /* 0xDC */ s32 frames_left;
};

/* Used by vidcomic_light_update. */
struct VidcomicLightRecord {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ vu0_v4 unk_10;
};

/* Used by vidcomic_spawn_weapon. */
struct VidcomicSpawnWeaponRecord {
    /* 0x00 */ u8 unk_00[0x31];
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ u8 unk_34[4];
    /* 0x38 */ long light;
};

/* Used by water_surface_calc_fog_ramp. */
struct WaterSurfaceCalcRecord {
    /* 0x00 */ u8 unk_00[0x3d];
    /* 0x3D */ u8 unk_3D;
    /* 0x3E */ u8 unk_3E;
    /* 0x3F */ u8 unk_3F[1];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
};

/* In camera_view. Used by water_surface_draw. */
struct CameraView3 {
    /* 0x000 */ u8 unk_00[0x148];
    /* 0x148 */ f32 lim;
    /* 0x14C */ u8 unk_14C[0x14];
    /* 0x160 */ f32 unk_160;
    /* 0x164 */ f32 unk_164;
    /* 0x168 */ u8 unk_168[0x10];
    /* 0x178 */ f32 unk_178;
    /* 0x17C */ u8 unk_17C[0xc];
    /* 0x188 */ f32 unk_188;
};

/* In vif_packet_cursor_florana. Used by water_surface_draw. */
struct VifPacketCursorFlorana {
    /* 0x000 */ u8 unk_00[0x190];
    /* 0x190 */ u8 unk_190[0x90];
    /* 0x220 */ vu0_v4 unk_220;
    /* 0x230 */ vu0_v4 unk_230;
    /* 0x240 */ vu0_v4 unk_240;
    /* 0x250 */ u8 unk_250[0x70];
    /* 0x2C0 */ u32 unk_2C0;
};

/* Used by weapon_upgrade_setup. */
struct WeaponUpgradeSetupRow {
    /* 0x00 */ u8 unk_00[1];
    /* 0x01 */ u8 level;
    /* 0x02 */ u8 unk_02[6];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ s32 class_id;
};

/* Used by zap_impact_smoke. */
struct ZapImpactSmokeParticle {
    /* 0x00 */ u8 unk_00[3];
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[5];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 unk_0A;
};

/* Used by zap_impact_smoke. */
struct ZapImpactSmokeParticleData {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ f32 unk_1C;
};

/* Used by zap_paths_update. */
struct ZapPathsVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ u8 unk_50[0x10];
    /* 0x60 */ s32 unk_60;
};

/* Used by zap_update. */
struct ZapVars {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[8];
    /* 0x1C */ s32 joint;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ u8 unk_50[0x10];
    /* 0x60 */ s32 unk_60;
};

/* Used by ball_bot_spawner_net_think. */
struct BallBotSpawnerNetThinkBot {
    /* 0x00 */ u8 unk_00[0x1c];
    /* 0x1C */ void *unk_1C;
    /* 0x20 */ u8 unk_20[0x11];
    /* 0x31 */ u8 unk_31;
};

/* Used by ball_bot_spawner_net_think. */
struct BallBotSpawnerNetThinkTargetHero {
    /* 0x0000 */ u8 unk_00[0x3];
    /* 0x0003 */ u8 unk_03;
    /* 0x0004 */ u8 unk_04[0x2524];
    /* 0x2528 */ void *unk_2528;
};

/* Used by bolt_crank_copy_progress. */
struct BoltCrankCopyProgressSourcePvars {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[0x3c];
    /* 0x60 */ f32 progress;
};

/* Used by bolts_003DE4F0. */
struct Bolts003DE4F0Record {
    /* 0x00 */ u8 unk_00[0xb2];
    /* 0xB2 */ s16 uid;
    /* 0xB4 */ u8 unk_B4[0x2];
    /* 0xB6 */ u16 unk_B6;
};

/* Used by bolts_003E01B8. */
struct Bolts003E01B8Record {
    /* 0x00 */ u8 unk_00[0xb2];
    /* 0xB2 */ s16 uid;
    /* 0xB4 */ u8 unk_B4[0x2];
    /* 0xB6 */ u16 unk_B6;
};

/* Used by boltsh_003DE4F0. */
struct Boltsh003DE4F0Record {
    /* 0x00 */ u8 unk_00[0xb2];
    /* 0xB2 */ s16 uid;
    /* 0xB4 */ u8 unk_B4[0x2];
    /* 0xB6 */ u16 unk_B6;
};

/* Used by boltsh_003E01B8. */
struct Boltsh003E01B8Record {
    /* 0x00 */ u8 unk_00[0xb2];
    /* 0xB2 */ s16 uid;
    /* 0xB4 */ u8 unk_B4[0x2];
    /* 0xB6 */ u16 unk_B6;
};

/* Used by bomb_blast_damage. */
struct BombBlastDamageVars {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 mode;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ f32 type;
};

/* Used by challenge_teleport_hero. */
struct ChallengeTeleportHeroVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 record_index;
};

/* Used by checkpoint_reached. */
struct CheckpointReachedGate {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ s32 state;
    /* 0x34 */ s32 story_flag_index;
};

/* Used by enemy_pools_update. */
struct EnemyPoolsLink {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 moby;
    /* 0x08 */ void *owner;
};

/* Used by gadgebot_glow_update. */
struct GadgebotGlowRecord2 {
    /* 0x000 */ u8 unk_00[0x35c];
    /* 0x35C */ f32 angle;
    /* 0x360 */ u8 unk_360[0x8];
    /* 0x368 */ s32 unk_368;
};

/* Used by gadgebot_walk. */
struct GadgebotWalkVars2 {
    /* 0x000 */ u8 unk_00[0x1c4];
    /* 0x1C4 */ void *bumped;
    /* 0x1C8 */ void *bumped2;
    /* 0x1CC */ u8 unk_1CC[0x18c];
    /* 0x358 */ s32 unk_358;
    /* 0x35C */ u8 unk_35C[0x50];
    /* 0x3AC */ s32 unk_3AC;
    /* 0x3B0 */ u8 unk_3B0[0x10];
    /* 0x3C0 */ vu0_v4 unk_3C0;
};

/* Used by guise_talker_common_update. */
struct GuiseTalkerCommonMarker {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
};

/* Used by hazard_cuboids_update. */
struct HazardCuboidsHeroBlock {
    /* 0x0000 */ u8 unk_00[0x25c4];
    /* 0x25C4 */ s32 state;
    /* 0x25C8 */ u8 unk_25C8[0x1c];
    /* 0x25E4 */ u8 body_kind;
};

/* Used by holo_drain_update. */
struct HoloDrainRecord {
    /* 0x000 */ u8 unk_00[0x130];
    /* 0x130 */ struct Moby *unk_130;
    /* 0x134 */ struct Moby *target;
};

/* Used by level_data_load. */
struct LevelDataLoadRecord5 {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
};

/* Used by level_sound_play_at_object. */
struct LevelSoundPlayAtObjectSlotBase {
    /* 0x000 */ u8 unk_00[0xca];
    /* 0x0CA */ s16 sound_index;
    /* 0x0CC */ u8 unk_CC[0x34];
    /* 0x100 */ s32 unk_100;
};

/* Used by lobbed_item11_shot_update. */
struct LobbedItem11ShotRecord2 {
    /* 0x00 */ u8 unk_00[0x9];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 unk_0A;
};

/* Used by lobbed_item11_shot_update. */
struct LobbedItem11ShotSmoke {
    /* 0x00 */ u8 unk_00[0x9];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 unk_0A;
};

/* Used by megabot_init. */
struct MegabotVars4 {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[0x2];
    /* 0x038 */ u8 unk_38;
    /* 0x039 */ u8 unk_39;
    /* 0x03A */ u8 unk_3A;
    /* 0x03B */ u8 unk_3B[0x3];
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 unk_3F;
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44;
    /* 0x045 */ u8 unk_45;
    /* 0x046 */ u8 unk_46[0x12];
    /* 0x058 */ u8 unk_58;
    /* 0x059 */ u8 unk_59;
    /* 0x05A */ u8 unk_5A;
    /* 0x05B */ u8 unk_5B[0x15];
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x18];
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ u32 unk_A8;
    /* 0x0AC */ u8 unk_AC[0xac];
    /* 0x158 */ u8 unk_158;
    /* 0x159 */ u8 unk_159;
    /* 0x15A */ u8 unk_15A[0x17];
    /* 0x171 */ u8 unk_171;
    /* 0x172 */ u8 unk_172[0x36];
    /* 0x1A8 */ u8 unk_1A8;
    /* 0x1A9 */ u8 unk_1A9[0xf];
    /* 0x1B8 */ f32 unk_1B8;
    /* 0x1BC */ f32 unk_1BC;
    /* 0x1C0 */ u8 unk_1C0[0x17];
    /* 0x1D7 */ u8 unk_1D7;
    /* 0x1D8 */ u8 unk_1D8[0x48];
    /* 0x220 */ u8 unk_220[0x20];
    /* 0x240 */ void *unk_240;
    /* 0x244 */ u8 unk_244[0x1c];
    /* 0x260 */ void *unk_260;
    /* 0x264 */ u8 unk_264[0x8];
    /* 0x26C */ s32 unk_26C;
    /* 0x270 */ s32 unk_270;
    /* 0x274 */ u8 unk_274[0x8];
    /* 0x27C */ s32 unk_27C;
    /* 0x280 */ u8 unk_280[0x80];
    /* 0x300 */ s32 unk_300;
    /* 0x304 */ f32 unk_304;
    /* 0x308 */ u8 unk_308[0x8];
    /* 0x310 */ f32 unk_310;
    /* 0x314 */ f32 unk_314;
    /* 0x318 */ f32 unk_318;
    /* 0x31C */ f32 unk_31C;
    /* 0x320 */ u8 unk_320[0x4];
    /* 0x324 */ s32 unk_324;
    /* 0x328 */ u8 unk_328[0x8];
    /* 0x330 */ s32 unk_330;
    /* 0x334 */ s32 unk_334;
    /* 0x338 */ s32 unk_338;
    /* 0x33C */ u8 unk_33C[0x14];
    /* 0x350 */ s32 unk_350;
    /* 0x354 */ u8 unk_354[0x4];
    /* 0x358 */ void *unk_358;
    /* 0x35C */ u8 unk_35C[0x4];
    /* 0x360 */ s32 unk_360;
    /* 0x364 */ u8 unk_364[0x4];
    /* 0x368 */ u8 unk_368[0x8];
    /* 0x370 */ s32 unk_370;
    /* 0x374 */ s32 unk_374;
    /* 0x378 */ u8 unk_378[0xc];
    /* 0x384 */ s32 unk_384;
    /* 0x388 */ s32 unk_388;
    /* 0x38C */ u8 unk_38C[0x8];
    /* 0x394 */ s32 unk_394;
    /* 0x398 */ s32 unk_398;
    /* 0x39C */ u8 unk_39C[0x104];
    /* 0x4A0 */ u8 unk_4A0[0x10];
    /* 0x4B0 */ void *unk_4B0;
    /* 0x4B4 */ void *unk_4B4;
    /* 0x4B8 */ void *unk_4B8;
    /* 0x4BC */ u8 unk_4BC[0x8];
    /* 0x4C4 */ f32 unk_4C4;
    /* 0x4C8 */ f32 unk_4C8;
    /* 0x4CC */ f32 unk_4CC;
    /* 0x4D0 */ void *unk_4D0;
    /* 0x4D4 */ void *unk_4D4;
    /* 0x4D8 */ void *unk_4D8;
    /* 0x4DC */ u8 unk_4DC[0x8];
    /* 0x4E4 */ f32 unk_4E4;
    /* 0x4E8 */ f32 unk_4E8;
    /* 0x4EC */ f32 unk_4EC;
    /* 0x4F0 */ void *unk_4F0;
    /* 0x4F4 */ void *unk_4F4;
    /* 0x4F8 */ void *unk_4F8;
};

/* Used by mission_area_mobys_hide. */
struct MissionAreaMobysHideData {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ s32 zone;
    /* 0x28 */ u8 unk_28[0x44];
    /* 0x6C */ void *moby;
};

/* Used by mission_end. */
struct MissionEndMission {
    /* 0x00 */ u8 unk_00[0x2c];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ s32 unk_30;
};

/* Used by mission_linked_value_is. */
struct MissionLinkedValueIsData {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
};

/* Used by mission_result_update. */
struct MissionResultRecord {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31[0x3];
    /* 0x34 */ u16 unk_34;
};

/* Used by mission_selected_row. */
struct MissionSelectedRowData {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ void *mission;
    /* 0x08 */ void *unk_08;
};

/* Used by moby_random_volume_points. */
struct MobyRandomVolumePointsData {
    /* 0x00 */ u8 unk_00[0x2];
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ vu0_v4 center;
};

/* Used by nav_check_drop_ahead. */
struct NavCheckDropAheadGroundProbe {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 unk_10[0x80];
    /* 0x90 */ f32 unk_90;
};

/* Used by nav_check_drop_ahead. */
struct NavCheckDropAheadRecord {
    /* 0x00 */ u8 unk_00[0x4c];
    /* 0x4C */ f32 ground_z;
    /* 0x50 */ u8 unk_50[0xc];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ vu0_v4 unk_60;
};

/* Used by node_turret_missile_spawn. */
struct NodeTurretMissileSpawnTargetRecord {
    /* 0x00 */ u8 unk_00[0xb];
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[0x12];
    /* 0x1E */ u16 unk_1E;
};

/* Used by qwack_duck_v4_update. */
struct QwackDuckV4Record {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[0x4];
    /* 0x20 */ vu0_v4 position;
};

/* Used by rail_nearest. */
struct RailNearestRatchet {
    /* 0x0000 */ u8 unk_00[0x1f6];
    /* 0x01F6 */ s16 unk_1F6;
    /* 0x01F8 */ u8 unk_1F8[0x23d4];
    /* 0x25CC */ s32 state_type;
};

/* Used by ranger_net_messages. */
struct RangerNetMessagesMsg {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ s32 type;
    /* 0x0C */ u8 unk_0C[0xC];
    /* 0x18 */ s32 uid;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 unk_20[0x28];
    /* 0x48 */ s32 hop_frame;
    /* 0x4C */ u8 unk_4C[0x38];
    /* 0x84 */ void *msg;
};

/* Used by ranger_net_update. */
struct RangerNetRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 unk_14[0xa4];
    /* 0xB8 */ void *moby;
};

/* Used by ranger_walk_step_stop_short. */
struct RangerWalkStepStopShortWalker {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ s32 flags;
    /* 0x3C */ u8 unk_3C[0x44];
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ u8 unk_84[0x10];
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ s32 unk_9C;
    /* 0xA0 */ u8 unk_A0[0x8];
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ u8 unk_AC[0x8];
    /* 0xB4 */ f32 unk_B4;
    /* 0xB8 */ u8 unk_B8[0x4];
    /* 0xBC */ s32 last_frame;
    /* 0xC0 */ u8 unk_C0[0x2a];
    /* 0xEA */ u8 unk_EA;
};

/* Used by rig_copy_vars. */
struct RigCopyVarsSourceVars {
    /* 0x000 */ u8 unk_00[0x60];
    /* 0x060 */ s32 unk_60;
    /* 0x064 */ u8 unk_64[0x8];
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
    /* 0xC60 */ u8 unk_C60[0x4];
    /* 0xC64 */ f32 unk_C64;
    /* 0xC68 */ f32 unk_C68;
    /* 0xC6C */ u8 unk_C6C[0x74];
    /* 0xCE0 */ s32 unk_CE0;
    /* 0xCE4 */ s32 unk_CE4;
    /* 0xCE8 */ s32 unk_CE8;
    /* 0xCEC */ u8 unk_CEC[0x4];
    /* 0xCF0 */ f32 unk_CF0;
    /* 0xCF4 */ u8 unk_CF4[0x3c];
    /* 0xD30 */ vu0_v4 unk_D30;
    /* 0xD40 */ vu0_v4 unk_D40;
};

/* Used by rig_pulse_update. */
struct RigPulseEntry {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[0x18];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ void *unk_28;
};

/* Used by rig_pulse_stop. */
struct RigPulseStopVars {
    /* 0x000 */ u8 unk_00[0x64];
    /* 0x064 */ s32 moby;
    /* 0x068 */ void *unk_68;
    /* 0x06C */ u8 unk_6C[0xbd4];
    /* 0xC40 */ s32 unk_C40;
};

/* Used by rising_glows_update. */
struct RisingGlowsRatchet {
    /* 0x0000 */ u8 unk_00[0x1b8];
    /* 0x01B8 */ s32 state_timer;
    /* 0x01BC */ u8 unk_1BC[0x2408];
    /* 0x25C4 */ s32 state;
};

/* Used by shock_arcs_update. */
struct ShockArcsArc {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[0x4];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 unk_1C[0x4];
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ vu0_v4 unk_50;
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
    /* 0x98 */ f32 unk_98;
    /* 0x9C */ f32 unk_9C;
    /* 0xA0 */ f32 unk_A0;
    /* 0xA4 */ f32 unk_A4;
    /* 0xA8 */ u8 unk_A8[0x4];
    /* 0xAC */ void *unk_AC;
    /* 0xB0 */ void *moby;
    /* 0xB4 */ void *moby2;
    /* 0xB8 */ s32 unk_B8;
    /* 0xBC */ s32 unk_BC;
    /* 0xC0 */ s32 unk_C0;
    /* 0xC4 */ s32 unk_C4;
    /* 0xC8 */ f32 unk_C8;
    /* 0xCC */ void *unk_CC;
};

/* Used by soldier_bot_update. */
struct SoldierBotRecord3 {
    /* 0x00 */ u8 unk_00[0xc8];
    /* 0xC8 */ s16 unk_C8;
    /* 0xCA */ s16 unk_CA;
};

/* Used by squad_bot_handle_messages. */
struct SquadBotHandleMessagesData {
    /* 0x00 */ s32 target;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ u8 unk_08[0x8];
    /* 0x10 */ s32 unk_10;
};

/* Used by squad_bot_handle_messages. */
struct SquadBotHandleMessagesHdr {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 state;
};

/* Used by squad_leader_set_followers_value. */
struct SquadFollowerVars {
    /* 0x000 */ u8 unk_00[0x26c];
    /* 0x26C */ s32 unk_26C;
    /* 0x270 */ u8 unk_270[0xce];
    /* 0x33E */ s8 unk_33E;
};

/* Used by surface_sound_play. */
struct SurfaceSoundPlaySlotBase {
    /* 0x00 */ u8 unk_00[0xca];
    /* 0xCA */ s16 sound_index;
    /* 0xCC */ u8 unk_CC[0x10];
    /* 0xDC */ s32 owner;
};

/* Used by transport_l03_init. */
struct TransportL03Link {
    /* 0x00 */ u8 unk_00[0x48];
    /* 0x48 */ s16 unk_48;
    /* 0x4A */ u8 unk_4A[0x2];
    /* 0x4C */ u8 unk_4C;
};

/* Used by vendor_open. */
struct VendorOpenWeaponRow {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01[0x37];
    /* 0x38 */ u16 sprite;
};

/* Used by vendor_set_message. */
struct VendorSetMessageRecord {
    /* 0x00 */ u8 unk_00[0x3c];
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ u8 unk_40[0x24];
    /* 0x64 */ s32 unk_64;
};

/* Used by vi_buf_flush. */
struct ViBufFlushViBuf {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[0x28];
    /* 0x40 */ s32 unk_40;
};

/* Used by vidcomic_camera_update. */
struct VidcomicCameraData {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ s32 override_moby;
    /* 0x28 */ u8 unk_28[0xd4];
    /* 0xFC */ s32 unk_FC;
};

/* Used by vidcomic_crawler_spawn_flames. */
struct VidcomicCrawlerSpawnFlamesRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 unk_20;
};

/* Used by vidcomic_debris_particle_update. */
struct VidcomicDebrisParticleAnchor {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ vu0_v4 unk_10;
};

/* Used by vidcomic_l31_camera_update. */
struct VidcomicL31CameraCam {
    /* 0x00 */ u8 unk_00[0xb0];
    /* 0xB0 */ f32 unk_B0;
    /* 0xB4 */ f32 unk_B4;
};

/* Used by vidcomic_l31_shot_update. */
struct VidcomicL31ShotCarrierMotion {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 unk_1C[0x4];
    /* 0x20 */ vu0_v4 position;
};

/* Used by vidcomic_level31_init. */
struct VidcomicLevel31Vars {
    /* 0x00 */ u8 unk_00[0xa4];
    /* 0xA4 */ s32 unk_A4;
    /* 0xA8 */ u8 unk_A8[0x2c];
    /* 0xD4 */ s32 unk_D4;
};

/* Used by vidcomic_level32_update. */
struct VidcomicLevel32HeroData {
    /* 0x0000 */ u8 unk_00[0x1b04];
    /* 0x1B04 */ s32 vidcomic_weapon;
    /* 0x1B08 */ s32 vidcomic_ammo;
};

/* Used by vidcomic_level32_update. */
struct VidcomicLevel32Ratchet {
    /* 0x0000 */ u8 unk_00[0x25c0];
    /* 0x25C0 */ void *body_moby;
    /* 0x25C4 */ s32 state;
};

/* Used by vidcomic_level35_update. */
struct VidcomicLevel35Vars {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 moby_index;
    /* 0x08 */ u8 unk_08[0x38];
    /* 0x40 */ s32 cuboid_index;
};

/* Used by vidcomic_shot_spawn. */
struct VidcomicShotSpawnRecord {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
};

/* Used by water_surface_draw. */
struct WaterSurfaceCam {
    /* 0x000 */ u8 unk_00[0x148];
    /* 0x148 */ f32 unk_148;
    /* 0x14C */ u8 unk_14C[0x14];
    /* 0x160 */ f32 unk_160;
    /* 0x164 */ f32 unk_164;
    /* 0x168 */ u8 unk_168[8];
    /* 0x170 */ f32 unk_170;
    /* 0x174 */ f32 unk_174;
    /* 0x178 */ f32 unk_178;
    /* 0x17C */ u8 unk_17C[4];
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ f32 unk_184;
    /* 0x188 */ f32 unk_188;
};

/* Used by zap_update. */
struct ZapOther {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ u8 scale;
    /* 0x15 */ u8 unk_15[0x83];
    /* 0x98 */ s32 unk_98;
};

/* Used by zap_update. */
struct ZapTbl {
    /* 0x000 */ u8 unk_00[0x64];
    /* 0x064 */ void *unk_64;
    /* 0x068 */ u8 unk_68[0x138];
    /* 0x1A0 */ void *unk_1A0;
};

/* Used by actor_script_update. */
struct ActorScriptClassTable {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[0x8];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 unk_28[0x18];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ u8 unk_5C[0x10];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ s32 unk_70;
};

/* Used by arc_burst_update. */
struct ArcBurstHitList {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x74];
    /* 0xAA */ u16 unk_AA;
};

/* Used by arc_burst_update. */
struct ArcBurstRecord {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x74];
    /* 0xAA */ u16 unk_AA;
};

/* Used by blitzer_duck_spawn. */
struct BlitzerDuckSpawnOld {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ u8 unk_20[0x8a];
    /* 0xAA */ s16 unk_AA;
};

/* Used by blitzer_duck_spawn. */
struct BlitzerDuckSpawnRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 unk_14[0x10];
    /* 0x24 */ f32 unk_24;
};

/* Used by challenge_reset_rounds, challenge_terminal_enemy_total and 1 more. */
struct ChallengeResetRoundsVars {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s32 first_round;
    /* 0x1C */ u8 unk_1C[0x44];
    /* 0x60 */ s32 unk_60;
};

/* Used by destructible_hit_get. */
struct DestructibleHitGetRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x8a];
    /* 0xAA */ s16 unk_AA;
};

/* Used by enemy_pool_moby_challenge_check, enemy_pools_any_alive and 14 more. */
struct MissionControllerMoby {
    /* 0x00 */ u8 unk_00[0x68];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0x44];
    /* 0xB0 */ u8 unk_B0;
};

/* Used by flash_effect_update and hydra_fire_draw. */
struct FlashEffectVars2 {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ u8 unk_04[0xC];
    /* 0x10 */ u8 unk_10[0x2C];
    /* 0x3C */ s32 platform;
    /* 0x40 */ u8 unk_40[0x4];
    /* 0x44 */ s32 unk_44;
};

/* Used by gadgebot_glow_update, gadgebot_is_closest and 1 more. */
struct GadgebotGlowVars2 {
    /* 0x000 */ u8 unk_00[0x1c8];
    /* 0x1C8 */ s32 unk_1C8;
    /* 0x1CC */ u8 unk_1CC[0x18c];
    /* 0x358 */ s32 unk_358;
    /* 0x35C */ u8 unk_35C[0xc];
    /* 0x368 */ s32 unk_368;
};

/* Used by hero_restore_opacity. */
struct HeroRestoreOpacitySlot {
    /* 0x0000 */ u8 unk_00[0x1200];
    /* 0x1200 */ struct Moby *unk_1200;
    /* 0x1204 */ struct Moby *unk_1204;
    /* 0x1208 */ struct Moby *unk_1208;
};

/* Used by megabot_mortar_shell_update. */
struct MegabotMortarShellRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0x10];
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ void *unk_28;
    /* 0x2C */ u8 unk_2C[0x18];
    /* 0x44 */ u16 unk_44;
};

/* Used by megabot_mortar_shell_update. */
struct MegabotMortarShellRecord2 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x4];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x4];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 unk_30[0x4];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x32];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0x2c];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 unk_9C[0xe];
    /* 0xAA */ u16 unk_AA;
    /* 0xAC */ u8 unk_AC[0xc];
    /* 0xB8 */ void *unk_B8;
    /* 0xBC */ u8 unk_BC[0x34];
    /* 0xF0 */ f32 angle;
    /* 0xF4 */ f32 unk_F4;
    /* 0xF8 */ f32 angle2;
};

/* Used by megabot_init. */
struct MegabotRecord3 {
    /* 0x00 */ u8 unk_00[0x32];
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x2];
    /* 0x38 */ long light;
    /* 0x40 */ u8 unk_40[0x58];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 unk_9C[0x1c];
    /* 0xB8 */ struct Moby *unk_B8;
};

/* Used by mission_has_second_objective, mission_is_unlocked and 1 more. */
struct MissionHasSecondObjectiveEntry {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ s32 story_flag;
    /* 0x0C */ u8 unk_0C[0x4];
    /* 0x10 */ s32 story_flag2;
};

/* Used by mission_hud_elements_release and mission_request_consume. */
struct MissionHudElementsReleaseVars {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s32 chain_index;
    /* 0x1C */ u8 unk_1C[0x14];
    /* 0x30 */ s32 unk_30;
};

/* Used by moby_pool_link and moby_target_info. */
struct MobyPoolLinkVars2 {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u8 unk_10[0x1c];
    /* 0x2C */ s32 unk_2C;
};

/* Used by n90_bullet_spawn and ryno_missile_v1_puffs. */
struct N90BulletSpawnVars {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ f32 flight_speed;
    /* 0x1C */ u8 unk_1C[0x3e];
    /* 0x5A */ s16 slot;
};

/* Used by nanotech_holder_fall. */
struct NanotechHolderFallObject {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 anchor_x;
    /* 0x14 */ f32 anchor_y;
};

/* Used by path_node_nearest and path_node_next. */
struct PathNodeNearestNode {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10[0x8];
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 unk_1C[0x4c];
    /* 0x68 */ void *unk_68;
};

/* Used by phoenix_collectible_b6_update. */
struct PhoenixCollectibleB6Record {
    /* 0x00 */ u8 unk_00[0x76];
    /* 0x76 */ s16 unk_76;
    /* 0x78 */ u8 unk_78[0x20];
    /* 0x98 */ s16 unk_98;
    /* 0x9A */ u8 unk_9A[0x4];
    /* 0x9E */ s16 unk_9E;
};

/* Used by phoenix_collectible_b6_update. */
struct PhoenixCollectibleB6Record2 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 unk_14[0x30];
    /* 0x44 */ u16 unk_44;
};

/* Used by qwack_beam_update. */
struct QwackBeamHits {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x70];
    /* 0x98 */ s32 unk_98;
};

/* Used by ranger_bot_check_players_near. */
struct RangerBotCheckPlayersNearRecord {
    /* 0x00 */ u8 unk_00[0x38];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u8 unk_3C[0x4];
    /* 0x40 */ s32 unk_40;
};

/* Used by ranger_bot_net_think. */
struct RangerBotNetThinkEnt {
    /* 0x00 */ u8 unk_00[0x38];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u8 unk_3C[0x4];
    /* 0x40 */ s32 unk_40;
};

/* Used by ranger_net_messages and ranger_take_damage. */
struct RangerNetMessagesGuber {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ void *unk_14;
    /* 0x18 */ u8 unk_18[0x20];
    /* 0x38 */ void *msg;
};

/* Used by ranger_state0_init. */
struct RangerState0Record {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 unk_14[0x30];
    /* 0x44 */ u16 unk_44;
};

/* Used by rig_fire_muzzles. */
struct RigFireMuzzlesRecord {
    /* 0x00 */ u8 unk_00[0x32];
    /* 0x32 */ s16 draw_distance;
    /* 0x34 */ u8 unk_34[0x76];
    /* 0xAA */ s16 unk_AA;
};

/* Used by rider_carrier_update and rig_pulse_start. */
struct RigPulseStartSettings {
    /* 0x00 */ u8 unk_00[0x44];
    /* 0x44 */ s32 sound;
    /* 0x48 */ u8 unk_48[0x1c];
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ f32 anim_speed;
};

/* Used by shock_arcs_update. */
struct ShockArcsRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x78];
    /* 0x98 */ s32 unk_98;
};

/* Used by soldier_bot_alert_group, soldier_bot_clear_deployer and 2 more. */
struct SoldierBotAlertGroupVars2 {
    /* 0x000 */ u8 unk_00[0x39c];
    /* 0x39C */ s32 counter;
    /* 0x3A0 */ u8 unk_3A0[0x38];
    /* 0x3D8 */ s16 unk_3D8;
    /* 0x3DA */ s16 unk_3DA;
    /* 0x3DC */ u8 unk_3DC[0x14];
    /* 0x3F0 */ s32 unk_3F0;
    /* 0x3F4 */ u8 unk_3F4[0x4e4];
    /* 0x8D8 */ s32 unk_8D8;
};

/* Used by soldier_bot_deploy. */
struct SoldierBotDeployRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 unk_14[0x10];
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ u8 unk_28[0x1c];
    /* 0x44 */ u16 unk_44;
};

/* Used by squad_controller_update. */
struct SquadControllerPlayer {
    /* 0x0000 */ u8 unk_00[0x1a4];
    /* 0x01A4 */ f32 yaw_rate;
    /* 0x01A8 */ u8 unk_1A8[0xa8];
    /* 0x0250 */ vu0_v4 wall_contact_normal;
    /* 0x0260 */ u8 unk_260[0x78];
    /* 0x02D8 */ s16 unk_2D8;
    /* 0x02DA */ u8 unk_2DA[0x224a];
    /* 0x2524 */ void *unk_2524;
    /* 0x2528 */ u8 unk_2528[0x30];
    /* 0x2558 */ void *unk_2558;
};

/* Used by squad_update_ground_height. */
struct SquadUpdateGroundHeightRecord {
    /* 0x0000 */ u8 unk_00[0x2a8];
    /* 0x02A8 */ f32 height;
    /* 0x02AC */ u8 unk_2AC[0x120c];
    /* 0x14B8 */ f32 unk_14B8;
    /* 0x14BC */ u8 unk_14BC[0x1068];
    /* 0x2524 */ void *unk_2524;
};

/* Used by strip_shot_spawn. */
struct StripShotSpawnDirection {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
};

/* Used by strip_shot_spawn. */
struct StripShotSpawnVelocity {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
};

/* Used by target_find. */
struct TargetFindRecord {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 unk_1C[0x4c];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0x3e];
    /* 0xAA */ s16 unk_AA;
};

/* Used by target_find. */
struct TargetFindTeamCodeTable {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ s32 computer_slot;
    /* 0x44 */ s32 computer_slot2;
};

/* Used by target_resolve. */
struct TargetResolveRecord {
    /* 0x00 */ u8 unk_00[0x98];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 unk_9C[0xe];
    /* 0xAA */ s16 unk_AA;
};

/* Used by target_resolve. */
struct TargetResolveVehicle {
    /* 0x000 */ u8 unk_00[0x2d0];
    /* 0x2D0 */ void *unk_2D0;
    /* 0x2D4 */ u8 unk_2D4[0x34];
    /* 0x308 */ f32 unk_308;
};

/* Used by teleporter_pad_l02_update. */
struct TeleporterPadL02Data {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0x30];
    /* 0x44 */ u16 unk_44;
};

/* Used by titanium_bolt_update. */
struct TitaniumBoltHeroBase2 {
    /* 0x0000 */ u8 unk_00[0x88];
    /* 0x0088 */ f32 unk_88;
    /* 0x008C */ u8 unk_8C[0x2538];
    /* 0x25C4 */ s32 unk_25C4;
    /* 0x25C8 */ u8 unk_25C8[0x288];
    /* 0x2850 */ s32 unk_2850;
};

/* Used by titanium_bolt_update. */
struct TitaniumBoltRecord2 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x4];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0xc8];
    /* 0xF0 */ vu0_v4 unk_F0;
};

/* Used by transport_show_first_set and transport_show_second_set. */
struct TransportShowFirstSetRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0x30];
    /* 0x44 */ u16 unk_44;
};

/* Used by vidcomic_arc_hazard_init. */
struct VidcomicArcHazardRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x4];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x4];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 unk_30[0x2];
    /* 0x32 */ s16 unk_32;
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x32];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0x8c];
    /* 0xF8 */ f32 unk_F8;
};

/* Used by vidcomic_enemy_left_area and vidcomic_enemy_reset_turn_rate. */
struct VidcomicEnemyLeftAreaVars2 {
    /* 0x000 */ u8 unk_00[0x1b4];
    /* 0x1B4 */ s32 cuboid;
    /* 0x1B8 */ u8 unk_1B8[0xc];
    /* 0x1C4 */ s32 unk_1C4;
};

/* Used by vidcomic_level33_init and vidcomic_level33_update. */
struct VidcomicLevel33Vars {
    /* 0x00 */ u8 unk_00[0x58];
    /* 0x58 */ s32 cuboid_index;
    /* 0x5C */ u8 unk_5C[0x44];
    /* 0xA0 */ u8 unk_A0[0x34];
    /* 0xD4 */ s32 unk_D4;
};

/* Used by enemy_pool_moby_challenge_check, mission_count_unlocked and 2 more. */
struct EnemyPoolMobyChallengeCheckRecord {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ void *mission;
    /* 0x08 */ u8 unk_08[0x28];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[0xc];
    /* 0x40 */ s32 unk_40;
};

/* Used by mission_area_contains_hero, mission_area_contains_point and 1 more. */
struct MissionAreaContainsHeroVars {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[0xc];
    /* 0x24 */ s32 unk_24;
};

/* Used by hero_camera_update, mp_hero_target_apply and 1 more. */
struct SquadBotHandleMessagesRecord {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ s32 team;
    /* 0x44 */ u8 unk_44[0xc];
    /* 0x50 */ u32 unk_50;
    /* 0x54 */ u8 unk_54[0x32];
    /* 0x86 */ u16 unk_86;
};

/* Used by challenge_member_check and challenge_round_cuboid_position. */
struct ChallengeMemberCheckVars {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ s32 cuboid;
};

/* Used by phoenix_collectible_b6_update. */
struct PhoenixCollectibleB6Record7 {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ f32 position_z;
    /* 0x0C */ u8 unk_0C[0x20];
    /* 0x2C */ f32 rotation_z;
};

#endif
