#ifndef PVARS_STARSHIP_PHOENIX_H
#define PVARS_STARSHIP_PHOENIX_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the starship phoenix code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by beam_draw_strands. */
struct BeamDrawStrandsVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ f32 angle;
    /* 0x34 */ u8 unk_34[8];
    /* 0x3C */ s32 unk_3C;
};

/* Used by challenge_enemy_death_burst. */
struct ChallengeEnemyDeathBurstVars {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ f32 unk_40;
};

/* Used by challenge_hud_open and challenge_l03_hud_update. */
struct ChallengeHudVars {
    /* 0x00 */ u8 unk_00[0xec];
    /* 0xEC */ s32 frames;
    /* 0xF0 */ u8 unk_F0;
    /* 0xF1 */ u8 unk_F1;
};

/* Used by challenge_menu_refresh and challenge_menu_update. */
struct ChallengeMenuVars {
    /* 0x000 */ u8 unk_00[0xff];
    /* 0x0FF */ u8 challenge;
    /* 0x100 */ f32 next_phase;
    /* 0x104 */ u8 unk_104[0xa];
    /* 0x10E */ s16 unk_10E;
    /* 0x110 */ s16 unk_110;
    /* 0x112 */ u8 unk_112;
};

/* Used by challenge_out_of_ammo, vr_course_camera_update and 3 more. */
struct VrCourseVars {
    /* 0x000 */ u8 unk_00[0xd0];
    /* 0x0D0 */ s32 unk_D0;
    /* 0x0D4 */ u8 unk_D4[4];
    /* 0x0D8 */ s32 unk_D8;
    /* 0x0DC */ u8 unk_DC[0xc];
    /* 0x0E8 */ void *volume;
    /* 0x0EC */ s32 frames_left;
    /* 0x0F0 */ u8 unk_F0[1];
    /* 0x0F1 */ u8 unk_F1;
    /* 0x0F2 */ u16 timer;
    /* 0x0F4 */ u8 mode;
    /* 0x0F5 */ u8 unk_F5;
    /* 0x0F6 */ u8 unk_F6[0xa];
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ s32 sound;
    /* 0x108 */ s32 unk_108;
    /* 0x10C */ s16 cnt;
};

/* Used by challenge_spawner_init. */
struct ChallengeSpawnerVars {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ f32 position_z;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ u8 unk_48[0x2c];
    /* 0x74 */ f32 angle;
    /* 0x78 */ u8 unk_78[7];
    /* 0x7F */ u8 unk_7F;
};

/* Used by challenge_spawner_load. */
struct ChallengeSpawnerLoadVars {
    /* 0x00 */ u8 unk_00[0x5c];
    /* 0x5C */ s32 sound;
    /* 0x60 */ u8 unk_60[0x1c];
    /* 0x7C */ u8 count_a;
    /* 0x7D */ u8 count_b;
    /* 0x7E */ u8 count_c;
};

/* Used by challenge_spawner_reset. */
struct ChallengeSpawnerResetVars {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ f32 position_z;
    /* 0x44 */ u8 unk_44[0x3b];
    /* 0x7F */ u8 unk_7F;
};

/* Used by challenge_target_zone. */
struct ChallengeTargetZoneVars {
    /* 0x00 */ u8 unk_00[0xc8];
    /* 0xC8 */ s32 unk_C8;
};

/* Used by crew_hide_absent_members. */
struct CrewHideAbsentMembersVars {
    /* 0x000 */ u8 unk_00[0x168];
    /* 0x168 */ s32 unk_168;
    /* 0x16C */ s32 unk_16C;
};

/* Used by crew_leader_follow_seat. */
struct CrewLeaderFollowSeatVars {
    /* 0x000 */ u8 unk_00[0x15c];
    /* 0x15C */ s32 unk_15C;
};

/* Used by crew_leader_queue_state4, crew_leader_queue_state6 and 3 more. */
struct CrewLeaderQueueVars {
    /* 0x000 */ u8 unk_00[0x13c];
    /* 0x13C */ s32 queued_state;
    /* 0x140 */ s32 unk_140;
    /* 0x144 */ u8 unk_144[0x1c8];
    /* 0x30C */ s32 unk_30C;
};

/* Used by crew_member3_set_look_target. */
struct CrewMember3SetLookTargetVars {
    /* 0x000 */ u8 unk_00[0x100];
    /* 0x100 */ vu0_v4 unk_100;
    /* 0x110 */ u8 unk_110[0x14];
    /* 0x124 */ s32 unk_124;
};

/* Used by crew_member_look_at. */
struct CrewMemberLookVars {
    /* 0x000 */ struct SpringJointLayer layer_0;
    /* 0x080 */ struct SpringJointLayer layer_80;
    /* 0x100 */ vu0_v4 target;
    /* 0x110 */ u8 unk_110[4];
    /* 0x114 */ s32 timer_114;
    /* 0x118 */ s32 timer_118;
    /* 0x11C */ u8 unk_11C[8];
    /* 0x124 */ s32 unk_124;
};

/* Used by fade_out_on_trigger_update. */
struct FadeOutOnTriggerVars {
    /* 0x00 */ f32 next_opacity;
};

/* Used by func_L03_003B0DC8. */
struct ClassL03_003b0dc8Vars {
    /* 0x000 */ u8 unk_00[0x128];
    /* 0x128 */ s32 unk_128;
    /* 0x12C */ s32 unk_12C;
};

/* Used by lobber_enemy_activate. */
struct LobberEnemyActivateVars {
    /* 0x000 */ u8 unk_00[0x240];
    /* 0x240 */ void *weapon_moby;
    /* 0x244 */ u8 unk_244[0xbc];
    /* 0x300 */ void *weapon;
};

/* Used by lobber_enemy_aim_landing. */
struct LobberEnemyAimLandingVars {
    /* 0x000 */ u8 unk_00[0x130];
    /* 0x130 */ vu0_v4 point;
    /* 0x140 */ u8 unk_140[0x1c0];
    /* 0x300 */ void *moby;
};

/* Used by lobber_enemy_approach. */
struct LobberEnemyApproachVars {
    /* 0x000 */ u8 unk_00[0x130];
    /* 0x130 */ vu0_v4 unk_130;
    /* 0x140 */ u8 unk_140[0x24];
    /* 0x164 */ f32 accel;
    /* 0x168 */ f32 top;
    /* 0x16C */ f32 mode;
    /* 0x170 */ u8 unk_170[0x18];
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ u8 unk_18C[0xc4];
    /* 0x250 */ void *unk_250;
    /* 0x254 */ u8 unk_254[0xc];
    /* 0x260 */ f32 angle;
    /* 0x264 */ f32 angle2;
};

/* Used by lobber_enemy_draw_marker. */
struct LobberEnemyDrawMarkerVars {
    /* 0x000 */ u8 unk_00[0x2f0];
    /* 0x2F0 */ vu0_v4 pos;
    /* 0x300 */ u8 unk_300[4];
    /* 0x304 */ f32 phase;
};

/* Used by lobber_enemy_draw_ring. */
struct LobberEnemyDrawRingVars {
    /* 0x000 */ u8 unk_00[0x308];
    /* 0x308 */ f32 scroll;
    /* 0x30C */ u8 unk_30C[6];
    /* 0x312 */ u8 unk_312;
};

/* Used by lobber_enemy_init and lobber_enemy_reset. */
struct LobberEnemyVars {
    /* 0x000 */ u8 unk_00[0x39];
    /* 0x039 */ u8 unk_39;
    /* 0x03A */ u8 unk_3A[6];
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44[0x14];
    /* 0x058 */ u8 unk_58;
    /* 0x059 */ u8 unk_59[1];
    /* 0x05A */ u8 unk_5A;
    /* 0x05B */ u8 unk_5B[0x25];
    /* 0x080 */ u8 unk_80;
    /* 0x081 */ u8 unk_81;
    /* 0x082 */ u8 unk_82;
    /* 0x083 */ u8 unk_83[3];
    /* 0x086 */ u8 unk_86;
    /* 0x087 */ u8 unk_87[5];
    /* 0x08C */ f32 unk_8C;
    /* 0x090 */ f32 unk_90;
    /* 0x094 */ f32 unk_94;
    /* 0x098 */ f32 unk_98;
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ u8 unk_A8[4];
    /* 0x0AC */ f32 unk_AC;
    /* 0x0B0 */ u8 unk_B0[8];
    /* 0x0B8 */ u8 unk_B8;
    /* 0x0B9 */ u8 unk_B9[0x2f];
    /* 0x0E8 */ u8 unk_E8;
    /* 0x0E9 */ u8 unk_E9;
    /* 0x0EA */ u8 unk_EA[1];
    /* 0x0EB */ u8 unk_EB;
    /* 0x0EC */ u8 unk_EC[0x64];
    /* 0x150 */ f32 unk_150;
    /* 0x154 */ f32 unk_154;
    /* 0x158 */ f32 unk_158;
    /* 0x15C */ f32 unk_15C;
    /* 0x160 */ f32 unk_160;
    /* 0x164 */ u8 unk_164[0x18];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ f32 unk_184;
    /* 0x188 */ u8 unk_188[0xb4];
    /* 0x23C */ s32 unk_23C;
    /* 0x240 */ u8 unk_240[0x14];
    /* 0x254 */ void *unk_254;
    /* 0x258 */ void *unk_258;
    /* 0x25C */ u8 unk_25C[0xe];
    /* 0x26A */ s16 unk_26A;
    /* 0x26C */ u8 unk_26C[1];
    /* 0x26D */ u8 unk_26D;
    /* 0x26E */ u8 unk_26E[0x92];
    /* 0x300 */ s32 weapon;
};

/* Used by lobber_enemy_set_state. */
struct LobberEnemyL03Vars {
    /* 0x000 */ u8 unk_00[0x188];
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ u8 unk_18C[0x178];
    /* 0x304 */ s32 unk_304;
    /* 0x308 */ u8 unk_308[8];
    /* 0x310 */ s16 unk_310;
};

/* Used by lunger_enemy_activate. */
struct LungerEnemyActivateVars {
    /* 0x000 */ u8 unk_00[0x240];
    /* 0x240 */ void *weapon_moby;
    /* 0x244 */ u8 unk_244[0x20c];
    /* 0x450 */ void *weapon;
};

/* Used by lunger_enemy_approach. */
struct LungerEnemyApproachVars {
    /* 0x000 */ u8 unk_00[0x130];
    /* 0x130 */ vu0_v4 unk_130;
    /* 0x140 */ u8 unk_140[0x24];
    /* 0x164 */ f32 accel;
    /* 0x168 */ f32 top;
    /* 0x16C */ f32 mode;
    /* 0x170 */ u8 unk_170[0x18];
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ u8 unk_18C[0x78];
    /* 0x204 */ u8 rate[0x4c];
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ u8 unk_254[0xc];
    /* 0x260 */ f32 angle;
    /* 0x264 */ f32 angle2;
    /* 0x268 */ u8 unk_268[0x1d8];
    /* 0x440 */ vu0_v4 heading;
};

/* Used by lunger_enemy_draw_ring. */
struct LungerEnemyDrawRingVars {
    /* 0x000 */ u8 unk_00[0x454];
    /* 0x454 */ f32 scroll;
    /* 0x458 */ u8 unk_458[3];
    /* 0x45B */ u8 unk_45B;
};

/* Used by lunger_enemy_init and lunger_enemy_reset. */
struct LungerEnemyVars {
    /* 0x000 */ u8 unk_00[0x39];
    /* 0x039 */ u8 unk_39;
    /* 0x03A */ u8 unk_3A[6];
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44[0x14];
    /* 0x058 */ u8 unk_58;
    /* 0x059 */ u8 unk_59[1];
    /* 0x05A */ u8 unk_5A;
    /* 0x05B */ u8 unk_5B[0x25];
    /* 0x080 */ u8 unk_80;
    /* 0x081 */ u8 unk_81;
    /* 0x082 */ u8 unk_82;
    /* 0x083 */ u8 unk_83[3];
    /* 0x086 */ u8 unk_86;
    /* 0x087 */ u8 unk_87[5];
    /* 0x08C */ f32 unk_8C;
    /* 0x090 */ f32 unk_90;
    /* 0x094 */ f32 unk_94;
    /* 0x098 */ f32 unk_98;
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ u8 unk_A8[4];
    /* 0x0AC */ f32 unk_AC;
    /* 0x0B0 */ u8 unk_B0[8];
    /* 0x0B8 */ u8 unk_B8;
    /* 0x0B9 */ u8 unk_B9[0x2f];
    /* 0x0E8 */ u8 unk_E8;
    /* 0x0E9 */ u8 unk_E9;
    /* 0x0EA */ u8 unk_EA[1];
    /* 0x0EB */ u8 unk_EB;
    /* 0x0EC */ u8 unk_EC[0x2c];
    /* 0x118 */ f32 unk_118;
    /* 0x11C */ u8 unk_11C[0x34];
    /* 0x150 */ f32 unk_150;
    /* 0x154 */ f32 unk_154;
    /* 0x158 */ f32 unk_158;
    /* 0x15C */ f32 unk_15C;
    /* 0x160 */ f32 unk_160;
    /* 0x164 */ u8 unk_164[0x18];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ f32 unk_184;
    /* 0x188 */ u8 unk_188[0xb4];
    /* 0x23C */ s32 unk_23C;
    /* 0x240 */ u8 unk_240[0x14];
    /* 0x254 */ void *unk_254;
    /* 0x258 */ void *unk_258;
    /* 0x25C */ u8 unk_25C[0xe];
    /* 0x26A */ s16 unk_26A;
    /* 0x26C */ u8 unk_26C[1];
    /* 0x26D */ u8 unk_26D;
    /* 0x26E */ u8 unk_26E[0x82];
    /* 0x2F0 */ u8 unk_2F0[0x160];
    /* 0x450 */ s32 weapon;
};

/* Used by lunger_enemy_lunge_damage. */
struct LungerEnemyLungeVars {
    /* 0x000 */ u8 unk_00[0x44];
    /* 0x044 */ u8 damage;
    /* 0x045 */ u8 unk_45[0x415];
    /* 0x45A */ u8 unk_45A;
};

/* Used by moby_motion_and_light_update. */
struct MobyMotionAndLightVars {
    /* 0x00 */ u8 unk_00[0xa0];
    /* 0xA0 */ vu0_v4 unk_A0;
    /* 0xB0 */ vu0_v4 rot;
    /* 0xC0 */ s32 group;
};

/* Used by moby_set_heading_target. */
struct MobySetHeadingTargetVars {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ vu0_v4 unk_10;
};

/* Used by patroller_init. */
struct PatrollerVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ f32 unk_34;
    /* 0x038 */ f32 unk_38;
    /* 0x03C */ f32 unk_3C;
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44[8];
    /* 0x04C */ f32 unk_4C;
    /* 0x050 */ f32 unk_50;
    /* 0x054 */ f32 unk_54;
    /* 0x058 */ f32 unk_58;
    /* 0x05C */ f32 unk_5C;
    /* 0x060 */ f32 unk_60;
    /* 0x064 */ f32 unk_64;
    /* 0x068 */ u8 unk_68[0xb8];
    /* 0x120 */ vu0_v4 unk_120;
    /* 0x130 */ u8 unk_130[0x10];
    /* 0x140 */ s32 unk_140;
    /* 0x144 */ u8 unk_144[8];
    /* 0x14C */ s32 path_index;
    /* 0x150 */ u8 unk_150[0xc];
    /* 0x15C */ s16 unk_15C;
    /* 0x15E */ s16 unk_15E;
    /* 0x160 */ u8 unk_160[0x10];
    /* 0x170 */ s32 unk_170;
    /* 0x174 */ u8 unk_174[8];
    /* 0x17C */ u8 unk_17C;
};

/* Used by phoenix_announcer_check_skill_points, phoenix_announcer_update and
   phoenix_announcer_update_state. */
struct PhoenixAnnouncerVars {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ s32 line_timer;
    /* 0x44 */ s32 quiet_cuboid;
    /* 0x48 */ s32 alarm_timer;
    /* 0x4C */ u8 unk_4C[0x30];
    /* 0x7C */ s32 goal_cuboid;
    /* 0x80 */ s32 played_mask;
    /* 0x84 */ s32 enabled_mask;
    /* 0x88 */ s32 cuboid_index;
    /* 0x8C */ s32 timing_cuboid;
    /* 0x90 */ s32 ticks_inside;
    /* 0x94 */ s32 advance_pending;
};

/* Used by phoenix_follower_idle_start, phoenix_follower_init and phoenix_follower_path_start. */
struct PhoenixFollowerVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ f32 unk_34;
    /* 0x038 */ f32 unk_38;
    /* 0x03C */ f32 unk_3C;
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44[8];
    /* 0x04C */ f32 unk_4C;
    /* 0x050 */ f32 unk_50;
    /* 0x054 */ f32 unk_54;
    /* 0x058 */ f32 unk_58;
    /* 0x05C */ f32 unk_5C;
    /* 0x060 */ f32 unk_60;
    /* 0x064 */ f32 unk_64;
    /* 0x068 */ u8 unk_68[0x78];
    /* 0x0E0 */ f32 unk_E0;
    /* 0x0E4 */ u8 unk_E4[0x3C];
    /* 0x120 */ u8 goal[0x1f4];
    /* 0x314 */ s32 map_path_index;
    /* 0x318 */ u8 unk_318[0x20];
    /* 0x338 */ s16 unk_338;
    /* 0x33A */ s16 unk_33A;
    /* 0x33C */ u8 unk_33C[4];
    /* 0x340 */ s32 unk_340;
    /* 0x344 */ u8 unk_344;
};

/* Used by phoenix_hinged_cover_init. */
struct PhoenixHingedCoverVars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
};

/* Used by phoenix_message_prompt_update. */
struct PhoenixMessagePromptVars {
    /* 0x00 */ s32 cuboid_index;
};

/* Used by phoenix_music_update and phoenix_story_update. */
struct PhoenixVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 moby_index;
    /* 0x28 */ s32 chosen_index_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 chosen_index_30;
    /* 0x34 */ s32 chosen_index_34;
    /* 0x38 */ s32 chosen_index_38;
    /* 0x3C */ s32 chosen_index_3C;
    /* 0x40 */ s32 chosen_index_40;
    /* 0x44 */ u8 unk_44[0x10];
    /* 0x54 */ s32 track_54;
    /* 0x58 */ s32 track_58;
    /* 0x5C */ s32 track_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ u8 unk_64[6];
    /* 0x6A */ s16 timer;
    /* 0x6C */ u8 unk_6C;
};

/* Used by phoenix_pacer_init and phoenix_pacer_update. */
struct PhoenixPacerVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ f32 unk_34;
    /* 0x038 */ f32 unk_38;
    /* 0x03C */ f32 unk_3C;
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44[0x18];
    /* 0x05C */ f32 unk_5C;
    /* 0x060 */ f32 unk_60;
    /* 0x064 */ f32 unk_64;
    /* 0x068 */ s32 yaw;
    /* 0x06C */ u8 unk_6C[0x64];
    /* 0x0D0 */ f32 unk_D0;
    /* 0x0D4 */ f32 unk_D4;
    /* 0x0D8 */ u8 unk_D8[0x48];
    /* 0x120 */ vu0_v4 target;
    /* 0x130 */ s32 unk_130;
    /* 0x134 */ s32 timer;
    /* 0x138 */ f32 unk_138;
    /* 0x13C */ u8 unk_13C[0x34];
    /* 0x170 */ struct SpringJointLayer layer;
};

/* Used by phoenix_path_walker_init, phoenix_path_walker_take_hit and phoenix_path_walker_update. */
struct PhoenixPathWalkerVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ f32 unk_34;
    /* 0x038 */ f32 unk_38;
    /* 0x03C */ f32 unk_3C;
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44[0x18];
    /* 0x05C */ f32 unk_5C;
    /* 0x060 */ f32 unk_60;
    /* 0x064 */ f32 unk_64;
    /* 0x068 */ s32 unk_68;
    /* 0x06C */ u8 unk_6C[0x64];
    /* 0x0D0 */ f32 unk_D0;
    /* 0x0D4 */ f32 unk_D4;
    /* 0x0D8 */ u8 unk_D8[0x1b8];
    /* 0x290 */ struct ColourPulse pulse;
    /* 0x2A0 */ s32 spline_index;
    /* 0x2A4 */ u8 unk_2A4[0x24];
    /* 0x2C8 */ s32 timer_2C8;
    /* 0x2CC */ s32 direction;
    /* 0x2D0 */ s32 timer_2D0;
    /* 0x2D4 */ s32 from_class_47;
    /* 0x2D8 */ s32 unk_2D8;
};

/* Used by phoenix_trigger_relay_update. */
struct PhoenixTriggerRelayVars {
    /* 0x00 */ s32 unk_00;
};

/* Used by sprayer_enemy_activate. */
struct SprayerEnemyActivateVars {
    /* 0x000 */ u8 unk_00[0x240];
    /* 0x240 */ void *weapon_moby;
    /* 0x244 */ u8 unk_244[0xbc];
    /* 0x300 */ void *weapon;
    /* 0x304 */ u8 unk_304[6];
    /* 0x30A */ s16 unk_30A;
};

/* Used by sprayer_enemy_approach. */
struct SprayerEnemyApproachVars {
    /* 0x000 */ u8 unk_00[0x130];
    /* 0x130 */ vu0_v4 unk_130;
    /* 0x140 */ u8 unk_140[0x24];
    /* 0x164 */ f32 accel;
    /* 0x168 */ f32 top;
    /* 0x16C */ f32 mode;
    /* 0x170 */ u8 unk_170[0x94];
    /* 0x204 */ u8 rate[0x4c];
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ u8 unk_254[0xc];
    /* 0x260 */ f32 angle;
    /* 0x264 */ f32 angle2;
    /* 0x268 */ u8 unk_268[0x88];
    /* 0x2F0 */ vu0_v4 heading;
};

/* Used by sprayer_enemy_draw_ring. */
struct SprayerEnemyDrawRingVars {
    /* 0x000 */ u8 unk_00[0x304];
    /* 0x304 */ f32 scroll;
    /* 0x308 */ u8 unk_308;
};

/* Used by sprayer_enemy_init and sprayer_enemy_reset. */
struct SprayerEnemyVars {
    /* 0x000 */ u8 unk_00[0x39];
    /* 0x039 */ u8 unk_39;
    /* 0x03A */ u8 unk_3A[6];
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44[0x14];
    /* 0x058 */ u8 unk_58;
    /* 0x059 */ u8 unk_59[1];
    /* 0x05A */ u8 unk_5A;
    /* 0x05B */ u8 unk_5B[0x25];
    /* 0x080 */ u8 unk_80;
    /* 0x081 */ u8 unk_81;
    /* 0x082 */ u8 unk_82;
    /* 0x083 */ u8 unk_83[3];
    /* 0x086 */ u8 unk_86;
    /* 0x087 */ u8 unk_87[5];
    /* 0x08C */ f32 unk_8C;
    /* 0x090 */ f32 unk_90;
    /* 0x094 */ f32 unk_94;
    /* 0x098 */ f32 unk_98;
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ u8 unk_A8[4];
    /* 0x0AC */ f32 unk_AC;
    /* 0x0B0 */ u8 unk_B0[8];
    /* 0x0B8 */ u8 unk_B8;
    /* 0x0B9 */ u8 unk_B9[0x2f];
    /* 0x0E8 */ u8 unk_E8;
    /* 0x0E9 */ u8 unk_E9;
    /* 0x0EA */ u8 unk_EA[1];
    /* 0x0EB */ u8 unk_EB;
    /* 0x0EC */ u8 unk_EC[0x64];
    /* 0x150 */ f32 unk_150;
    /* 0x154 */ f32 unk_154;
    /* 0x158 */ f32 unk_158;
    /* 0x15C */ f32 unk_15C;
    /* 0x160 */ f32 unk_160;
    /* 0x164 */ u8 unk_164[0x18];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ f32 unk_184;
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ u8 unk_18C[0xb0];
    /* 0x23C */ s32 unk_23C;
    /* 0x240 */ u8 unk_240[0x14];
    /* 0x254 */ void *unk_254;
    /* 0x258 */ void *unk_258;
    /* 0x25C */ u8 unk_25C[0x11];
    /* 0x26D */ u8 unk_26D;
    /* 0x26E */ u8 unk_26E[0x92];
    /* 0x300 */ s32 weapon;
    /* 0x304 */ u8 unk_304[4];
    /* 0x308 */ s8 unk_308;
};

/* Used by sprayer_enemy_set_state. */
struct SprayerEnemyL03Vars {
    /* 0x000 */ u8 unk_00[0x309];
    /* 0x309 */ u8 unk_309;
    /* 0x30A */ u8 unk_30A[6];
    /* 0x310 */ u8 unk_310;
};

/* Used by sprayer_enemy_spray. */
struct SprayerEnemySprayVars {
    /* 0x000 */ u8 unk_00[0x44];
    /* 0x044 */ u8 damage;
    /* 0x045 */ u8 unk_45[0x2bb];
    /* 0x300 */ void *moby;
    /* 0x304 */ u8 unk_304[5];
    /* 0x309 */ u8 unk_309;
};

/* Used by teleport_hero_to. */
struct TeleportHeroVars {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ f32 unk_0C;
};

/* Used by teleporter_pad_update. */
struct TeleporterPadL03Vars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 full;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 angle;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 timer;
};

/* Used by vidcomic_find_playable. */
struct VidcomicFindPlayableVars {
    /* 0x00 */ u8 unk_00[0x1d];
    /* 0x1D */ u8 unk_1D;
    /* 0x1E */ u8 counter;
};

/* Used by vidcomic_hero_can_use. */
struct VidcomicHeroCanUseVars {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s32 cuboid_index;
};

#endif
