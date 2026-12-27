#ifndef PVARS_ANNIHILATION_NATION_H
#define PVARS_ANNIHILATION_NATION_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the annihilation nation code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by agent_of_doom_go_straight. */
struct AgentOfDoomGoStraightVars {
    /* 0x000 */ u8 unk_00[0x38];
    /* 0x038 */ f32 unk_38;
    /* 0x03C */ u8 unk_3C[0x144];
    /* 0x180 */ vu0_v4 unk_180;
    /* 0x190 */ vu0_v4 unk_190;
    /* 0x1A0 */ vu0_v4 unk_1A0;
    /* 0x1B0 */ u8 unk_1B0[0x20];
    /* 0x1D0 */ s32 unk_1D0;
};

/* Used by arena_announcer_damage_line, arena_announcer_one_off_line and 4 more. */
struct ArenaAnnouncerVars {
    /* 0x00 */ u8 unk_00[0x48];
    /* 0x48 */ s32 cuboid_index;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ u8 cuboid_id[0x40];
    /* 0x90 */ s32 track;
    /* 0x94 */ f32 last_health;
    /* 0x98 */ f32 furthest_progress;
    /* 0x9C */ f32 health;
    /* 0xA0 */ s16 new_areas;
    /* 0xA2 */ s16 unk_A2;
    /* 0xA4 */ u16 flags;
    /* 0xA6 */ s16 timer_a6;
    /* 0xA8 */ s16 timer_a8;
    /* 0xAA */ s16 timer_aa;
    /* 0xAC */ s16 count;
    /* 0xAE */ u8 unk_AE;
    /* 0xAF */ u8 unk_AF;
    /* 0xB0 */ u8 unk_B0;
    /* 0xB1 */ u8 unk_B1[0xb];
    /* 0xBC */ s32 cuboid_index2;
};

/* Used by arena_announcer_update, arena_boss_spawn and 16 more. */
struct ArenaVars {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s32 spawners;
    /* 0x1C */ u8 unk_1C[0x18];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u8 unk_38[0x38];
    /* 0x70 */ void *unk_70;
    /* 0x74 */ s32 camera_index;
    /* 0x78 */ u8 unk_78[4];
    /* 0x7C */ u16 unk_7C;
    /* 0x7E */ u8 unk_7E[2];
    /* 0x80 */ u8 order;
    /* 0x81 */ u8 unk_81[0x1d];
    /* 0x9E */ u8 mode;
    /* 0x9F */ u8 index;
    /* 0xA0 */ s32 unk_A0;
    /* 0xA4 */ s16 time;
    /* 0xA6 */ u8 unk_A6[2];
    /* 0xA8 */ u8 result;
    /* 0xA9 */ u8 unk_A9[1];
    /* 0xAA */ u8 unk_AA;
    /* 0xAB */ u8 health_drained;
    /* 0xAC */ f32 drain_progress;
    /* 0xB0 */ u8 current;
    /* 0xB1 */ u8 next;
    /* 0xB2 */ s16 saved_ammo;
    /* 0xB4 */ s16 shots_left;
    /* 0xB6 */ s16 timer;
    /* 0xB8 */ f32 blink_phase;
    /* 0xBC */ u8 unk_BC[2];
    /* 0xBE */ u8 new_rule_mask;
    /* 0xBF */ u8 ammo_saved;
    /* 0xC0 */ f32 damage_since_line;
    /* 0xC4 */ f32 recent_damage;
    /* 0xC8 */ s32 kills_since_line;
    /* 0xCC */ f32 recent_kills;
    /* 0xD0 */ s16 big_total_cooldown;
    /* 0xD2 */ s16 damage_cooldown;
    /* 0xD4 */ s16 streak_cooldown;
    /* 0xD6 */ s16 hurt_cooldown;
    /* 0xD8 */ s16 idle_cooldown;
    /* 0xDA */ u8 unk_DA[2];
    /* 0xDC */ u8 refund_left;
    /* 0xDD */ u8 refund_timer;
    /* 0xDE */ u8 highest_health;
    /* 0xDF */ u8 previous_health;
    /* 0xE0 */ s32 said_lines;
};

/* Used by arena_beam_enemy_aim_arm, arena_beam_enemy_approach and 5 more. */
struct ArenaBeamEnemyVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ struct HitReaction reaction;
    /* 0x130 */ vu0_v4 unk_130;
    /* 0x140 */ void *target;
    /* 0x144 */ s16 unk_144;
    /* 0x146 */ u8 unk_146[0xa];
    /* 0x150 */ f32 unk_150;
    /* 0x154 */ f32 unk_154;
    /* 0x158 */ f32 unk_158;
    /* 0x15C */ f32 unk_15C;
    /* 0x160 */ f32 unk_160;
    /* 0x164 */ f32 accel;
    /* 0x168 */ f32 top;
    /* 0x16C */ f32 unk_16C;
    /* 0x170 */ u8 unk_170[0xc];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ u8 unk_184[4];
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ u8 unk_18C[0x78];
    /* 0x204 */ u8 unk_204[0x24];
    /* 0x228 */ s32 unk_228;
    /* 0x22C */ u8 unk_22C[0x10];
    /* 0x23C */ s32 unk_23C;
    /* 0x240 */ void *controller;
    /* 0x244 */ void *unk_244;
    /* 0x248 */ void *unk_248;
    /* 0x24C */ s16 unk_24C;
    /* 0x24E */ u8 unk_24E[2];
    /* 0x250 */ f32 unk_250;
    /* 0x254 */ f32 unk_254;
    /* 0x258 */ f32 yaw;
    /* 0x25C */ u8 unk_25C[1];
    /* 0x25D */ u8 unk_25D;
    /* 0x25E */ u8 unk_25E;
    /* 0x25F */ u8 unk_25F;
    /* 0x260 */ struct SpringJointLayer layer_260;
    /* 0x2E0 */ struct SpringJointLayer layer_2E0;
    /* 0x360 */ struct SpringJointLayer layer_360;
    /* 0x3E0 */ struct SpringJointLayer layer_3E0;
    /* 0x460 */ struct SpringJointLayer layer_460;
    /* 0x4E0 */ u8 unk_4E0[0x40];
    /* 0x520 */ vu0_v4 unk_520;
    /* 0x530 */ s16 timer;
    /* 0x532 */ u8 unk_532;
    /* 0x533 */ u8 unk_533;
    /* 0x534 */ f32 unk_534;
    /* 0x538 */ f32 unk_538;
    /* 0x53C */ f32 target_y;
};

/* Used by arena_beam_enemy_beam_draw, arena_beam_enemy_beam_hit and 2 more. */
struct ArenaBeamEnemy2Vars {
    /* 0x000 */ u8 unk_00[0x44];
    /* 0x044 */ u8 damage;
    /* 0x045 */ u8 unk_45[0xeb];
    /* 0x130 */ vu0_v4 unk_130;
    /* 0x140 */ u8 unk_140[0x100];
    /* 0x240 */ void *unk_240;
    /* 0x244 */ u8 unk_244[0x64];
    /* 0x2A8 */ f32 unk_2A8;
    /* 0x2AC */ u8 unk_2AC[0x274];
    /* 0x520 */ vu0_v4 unk_520;
    /* 0x530 */ s16 unk_530;
    /* 0x532 */ u8 unk_532;
    /* 0x533 */ u8 unk_533;
    /* 0x534 */ f32 unk_534;
    /* 0x538 */ f32 fraction;
};

/* Used by arena_beam_enemy_reset and arena_beam_enemy_set_state. */
struct ArenaBeamEnemyL07Vars {
    /* 0x000 */ u8 unk_00[0x170];
    /* 0x170 */ f32 accel;
    /* 0x174 */ f32 decel;
    /* 0x178 */ f32 top_speed;
    /* 0x17C */ u8 unk_17C[0xc];
    /* 0x188 */ s32 walk_flags;
    /* 0x18C */ u8 unk_18C[0x3a4];
    /* 0x530 */ s16 attack_timer;
    /* 0x532 */ u8 beam_hit_hero;
    /* 0x533 */ u8 firing_arm;
    /* 0x534 */ s32 beam_scroll;
    /* 0x538 */ s32 beam_extent;
    /* 0x53C */ s32 unk_53C;
};

/* Used by arena_blade_enemy_attack_run, arena_blade_enemy_begin and 11 more. */
struct ArenaBladeEnemyVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ struct HitReaction reaction;
    /* 0x130 */ vu0_v4 point;
    /* 0x140 */ u8 unk_140[0x10];
    /* 0x150 */ f32 unk_150;
    /* 0x154 */ f32 unk_154;
    /* 0x158 */ f32 unk_158;
    /* 0x15C */ f32 unk_15C;
    /* 0x160 */ f32 unk_160;
    /* 0x164 */ f32 accel;
    /* 0x168 */ f32 top;
    /* 0x16C */ f32 mode;
    /* 0x170 */ u8 unk_170[0xc];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ f32 unk_184;
    /* 0x188 */ u32 unk_188;
    /* 0x18C */ u8 unk_18C[0x78];
    /* 0x204 */ u8 rate[0x10];
    /* 0x214 */ void *unk_214;
    /* 0x218 */ s16 unk_218;
    /* 0x21A */ s16 unk_21A;
    /* 0x21C */ u8 unk_21C[0xc];
    /* 0x228 */ s32 unk_228;
    /* 0x22C */ u8 unk_22C[0x10];
    /* 0x23C */ s32 unk_23C;
    /* 0x240 */ struct SpringJointLayer layer;
    /* 0x2C0 */ u8 unk_2C0[0x10];
    /* 0x2D0 */ u8 unk_2D0[0x30];
    /* 0x300 */ u8 unk_300[0x40];
    /* 0x340 */ vu0_v4 position;
    /* 0x350 */ vu0_v4 rotation;
    /* 0x360 */ vu0_v4 point2;
    /* 0x370 */ u8 unk_370[0x10];
    /* 0x380 */ s32 unk_380;
    /* 0x384 */ f32 unk_384;
    /* 0x388 */ s32 unk_388;
    /* 0x38C */ f32 unk_38C;
    /* 0x390 */ u8 unk_390[8];
    /* 0x398 */ s32 unk_398;
    /* 0x39C */ s32 unk_39C;
    /* 0x3A0 */ s32 path;
    /* 0x3A4 */ s32 unk_3A4;
    /* 0x3A8 */ f32 unk_3A8;
    /* 0x3AC */ s32 unk_3AC;
    /* 0x3B0 */ u8 unk_3B0[0x144];
    /* 0x4F4 */ s16 unk_4F4;
    /* 0x4F6 */ u16 timer_4F6;
    /* 0x4F8 */ s16 timer_4F8;
    /* 0x4FA */ u8 unk_4FA;
    /* 0x4FB */ u8 unk_4FB;
    /* 0x4FC */ u8 unk_4FC;
};

/* Used by arena_blade_enemy_may_engage. */
struct ArenaBladeEnemyMayEngageVars {
    /* 0x000 */ u8 unk_00[0x144];
    /* 0x144 */ s16 unk_144;
    /* 0x146 */ u8 unk_146[0x24a];
    /* 0x390 */ s32 unk_390;
    /* 0x394 */ s32 group;
};

/* Used by arena_blade_enemy_start, arena_enemy_161e_revive and 12 more. */
struct ArenaL07Vars {
    /* 0x000 */ s32 kind;
    /* 0x004 */ s32 unk_04;
    /* 0x008 */ f32 extra;
    /* 0x00C */ u8 unk_0C;
    /* 0x00D */ u8 unk_0D[3];
    /* 0x010 */ s32 unk_10;
    /* 0x014 */ u8 unk_14[0x5c];
    /* 0x070 */ s32 index1;
    /* 0x074 */ s32 index3;
    /* 0x078 */ s32 index2;
    /* 0x07C */ s32 slot;
    /* 0x080 */ s32 target;
    /* 0x084 */ u8 unk_84[0x24];
    /* 0x0A8 */ u8 unk_A8;
    /* 0x0A9 */ u8 unk_A9[0x17];
    /* 0x0C0 */ s32 unk_C0;
    /* 0x0C4 */ s16 unk_C4;
    /* 0x0C6 */ s16 pattern;
    /* 0x0C8 */ s32 controller;
    /* 0x0CC */ u8 unk_CC[4];
    /* 0x0D0 */ vu0_v4 unk_D0;
    /* 0x0E0 */ u8 unk_E0[0x64];
    /* 0x144 */ s16 unk_144;
    /* 0x146 */ u8 unk_146[0xea];
    /* 0x230 */ vu0_v4 unk_230;
    /* 0x240 */ vu0_v4 unk_240;
    /* 0x250 */ vu0_v4 unk_250;
    /* 0x260 */ u8 unk_260[0x20];
    /* 0x280 */ u8 unk_280;
    /* 0x281 */ u8 unk_281[0x17];
    /* 0x298 */ s32 unk_298;
    /* 0x29C */ u8 unk_29C[0xc];
    /* 0x2A8 */ f32 angle;
    /* 0x2AC */ u8 unk_2AC[0x94];
    /* 0x340 */ vu0_v4 unk_340;
    /* 0x350 */ vu0_v4 unk_350;
    /* 0x360 */ u8 unk_360[0x4c];
    /* 0x3AC */ s32 unk_3AC;
    /* 0x3B0 */ u8 unk_3B0[0x90];
    /* 0x440 */ vu0_v4 unk_440;
    /* 0x450 */ vu0_v4 unk_450;
    /* 0x460 */ u8 unk_460[0x40];
    /* 0x4A0 */ s32 link_4A0;
    /* 0x4A4 */ s32 link_4A4;
    /* 0x4A8 */ u8 unk_4A8[4];
    /* 0x4AC */ s32 unk_4AC;
    /* 0x4B0 */ s32 unk_4B0;
    /* 0x4B4 */ u8 unk_4B4[4];
    /* 0x4B8 */ s32 unk_4B8;
    /* 0x4BC */ u8 unk_4BC[4];
    /* 0x4C0 */ s32 unk_4C0;
    /* 0x4C4 */ u8 unk_4C4[0x10];
    /* 0x4D4 */ s16 unk_4D4;
    /* 0x4D6 */ u8 unk_4D6[7];
    /* 0x4DD */ u8 unk_4DD;
    /* 0x4DE */ u8 unk_4DE[0x1a];
    /* 0x4F8 */ s16 unk_4F8;
};

/* Used by arena_boss_drive_joints, arena_boss_face_target and 9 more. */
struct ArenaBossVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ vu0_v4 look_point;
    /* 0x080 */ u8 unk_80[0x10];
    /* 0x090 */ f32 unk_90;
    /* 0x094 */ f32 unk_94;
    /* 0x098 */ f32 unk_98;
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ f32 accel;
    /* 0x0A8 */ f32 top;
    /* 0x0AC */ f32 mode;
    /* 0x0B0 */ u8 unk_B0[0xc];
    /* 0x0BC */ f32 unk_BC;
    /* 0x0C0 */ f32 unk_C0;
    /* 0x0C4 */ f32 unk_C4;
    /* 0x0C8 */ s32 unk_C8;
    /* 0x0CC */ u8 unk_CC[0x6c];
    /* 0x138 */ f32 unk_138;
    /* 0x13C */ u8 unk_13C[8];
    /* 0x144 */ u8 rate[0x3c];
    /* 0x180 */ struct ColourPulse pulse;
    /* 0x190 */ void *target;
    /* 0x194 */ void *unk_194;
    /* 0x198 */ void *unk_198;
    /* 0x19C */ s16 unk_19C;
    /* 0x19E */ u8 unk_19E[0xf];
    /* 0x1AD */ u8 unk_1AD;
    /* 0x1AE */ u8 unk_1AE;
    /* 0x1AF */ u8 unk_1AF[1];
    /* 0x1B0 */ struct SpringJointLayer layer;
    /* 0x230 */ u8 node[0x40];
    /* 0x270 */ vu0_v4 point;
    /* 0x280 */ s32 unk_280;
    /* 0x284 */ s32 unk_284;
    /* 0x288 */ s32 effect_moby;
    /* 0x28C */ f32 distance;
    /* 0x290 */ void *unk_290;
    /* 0x294 */ s16 timer_294;
    /* 0x296 */ u8 unk_296;
    /* 0x297 */ u8 next_state;
    /* 0x298 */ u8 flag;
    /* 0x299 */ u8 unk_299;
    /* 0x29A */ u8 counter;
    /* 0x29B */ u8 unk_29B;
    /* 0x29C */ s16 timer_29C;
    /* 0x29E */ s16 unk_29E;
    /* 0x2A0 */ s16 max_health2;
    /* 0x2A2 */ u16 max_health;
    /* 0x2A4 */ s32 colour;
};

/* Used by arena_boss_leap_near_target. */
struct ArenaBossLeapNearTargetVars {
    /* 0x000 */ u8 unk_00[0x190];
    /* 0x190 */ void *unk_190;
    /* 0x194 */ u8 unk_194[0xdc];
    /* 0x270 */ vu0_v4 unk_270;
    /* 0x280 */ u8 unk_280[0x10];
    /* 0x290 */ s32 unk_290;
    /* 0x294 */ u8 unk_294[3];
    /* 0x297 */ u8 unk_297;
    /* 0x298 */ u8 unk_298;
    /* 0x299 */ u8 unk_299;
};

/* Used by arena_boss_update_leap_destination. */
struct ArenaBossUpdateLeapDestinationVars {
    /* 0x000 */ u8 unk_00[0x70];
    /* 0x070 */ vu0_v4 unk_70;
    /* 0x080 */ u8 unk_80[0x110];
    /* 0x190 */ void *unk_190;
    /* 0x194 */ u8 unk_194[0xdc];
    /* 0x270 */ vu0_v4 unk_270;
    /* 0x280 */ u8 unk_280[0xc];
    /* 0x28C */ f32 unk_28C;
};

/* Used by arena_challenge_start. */
struct ArenaChallengeL07Vars {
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

/* Used by arena_controller_hero_in_area. */
struct ArenaControllerHeroInAreaVars {
    /* 0x00 */ u8 unk_00[0xaf];
    /* 0xAF */ u8 unk_AF;
};

/* Used by arena_controller_target_zone. */
struct ArenaControllerTargetZoneVars {
    /* 0x00 */ u8 unk_00[0x78];
    /* 0x78 */ s32 unk_78;
};

/* Used by arena_entry_hints, arena_next_round and 3 more. */
struct Arena2Vars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ s32 cuboid_index;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 track;
    /* 0x20 */ u8 unk_20[0xc];
    /* 0x2C */ void *unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s16 timer_34;
    /* 0x36 */ s16 timer_36;
    /* 0x38 */ u8 challenge;
};

/* Used by arena_homing_shot_animate, arena_homing_shot_draw and 3 more. */
struct ArenaHomingShotVars {
    /* 0x00 */ struct Moby *segment;
    /* 0x04 */ void *target;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ s16 timer;
    /* 0x0E */ u8 unk_0E;
    /* 0x0F */ u8 push_strength;
    /* 0x10 */ f32 phase;
};

/* Used by arena_homing_shot_spawn. */
struct ArenaHomingShotL07Vars {
    /* 0x00 */ void *unk_00;
    /* 0x04 */ s32 target;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ u16 unk_0C;
    /* 0x0E */ u8 unk_0E;
    /* 0x0F */ u8 damage;
    /* 0x10 */ s32 unk_10;
};

/* Used by arena_homing_shot_update. */
struct ArenaHomingShot2Vars {
    /* 0x000 */ u8 unk_00[0x66e];
    /* 0x66E */ s16 unk_66E;
};

/* Used by arena_hover_enemy_apply_bob, arena_hover_enemy_bob and 9 more. */
struct ArenaHoverEnemyVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ u8 unk_34[0x9c];
    /* 0x0D0 */ vu0_v4 velocity;
    /* 0x0E0 */ u8 unk_E0[4];
    /* 0x0E4 */ f32 unk_E4;
    /* 0x0E8 */ u8 unk_E8[0x38];
    /* 0x120 */ struct DamageRecord damage;
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ vu0_v4 point;
    /* 0x230 */ u8 unk_230[4];
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0xa];
    /* 0x240 */ vu0_v4 position;
    /* 0x250 */ vu0_v4 rotation;
    /* 0x260 */ s16 slot;
    /* 0x262 */ s16 unk_262;
    /* 0x264 */ u8 unk_264[0x14];
    /* 0x278 */ s32 unk_278;
    /* 0x27C */ s32 group;
    /* 0x280 */ s32 unk_280;
    /* 0x284 */ f32 unk_284;
    /* 0x288 */ s32 unk_288;
    /* 0x28C */ f32 unk_28C;
    /* 0x290 */ s32 spline_index;
    /* 0x294 */ s32 unk_294;
    /* 0x298 */ s32 unk_298;
    /* 0x29C */ s16 timer2;
    /* 0x29E */ s16 timer;
    /* 0x2A0 */ f32 unk_2A0;
    /* 0x2A4 */ f32 unk_2A4;
    /* 0x2A8 */ f32 phase;
    /* 0x2AC */ f32 offset;
};

/* Used by arena_hover_enemy_ball_hit, arena_hover_enemy_check_token and 5 more. */
struct ArenaHoverEnemyL07Vars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ f32 unk_34;
    /* 0x038 */ u8 unk_38[8];
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ f32 accel;
    /* 0x048 */ f32 top;
    /* 0x04C */ f32 mode;
    /* 0x050 */ u8 unk_50[0xc];
    /* 0x05C */ f32 unk_5C;
    /* 0x060 */ f32 unk_60;
    /* 0x064 */ u8 unk_64[0x6c];
    /* 0x0D0 */ vu0_v4 velocity;
    /* 0x0E0 */ u8 unk_E0[4];
    /* 0x0E4 */ f32 turn_speed;
    /* 0x0E8 */ u8 unk_E8[0x20];
    /* 0x108 */ s32 unk_108;
    /* 0x10C */ u8 unk_10C[0x10];
    /* 0x11C */ s32 unk_11C;
    /* 0x120 */ f32 health_before;
    /* 0x124 */ s16 life;
    /* 0x126 */ u8 unk_126[8];
    /* 0x12E */ u8 unk_12E;
    /* 0x12F */ u8 unk_12F[5];
    /* 0x134 */ u8 unk_134;
    /* 0x135 */ u8 damage;
    /* 0x136 */ u8 unk_136;
    /* 0x137 */ u8 unk_137[0x17];
    /* 0x14E */ u8 unk_14E;
    /* 0x14F */ u8 unk_14F;
    /* 0x150 */ u8 unk_150;
    /* 0x151 */ u8 unk_151[0xf];
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ vu0_v4 point;
    /* 0x230 */ u8 unk_230[0x10];
    /* 0x240 */ s32 controller;
    /* 0x244 */ void *unk_244;
    /* 0x248 */ void *unk_248;
    /* 0x24C */ s16 unk_24C;
    /* 0x24E */ u8 unk_24E[6];
    /* 0x254 */ f32 angle;
    /* 0x258 */ u8 unk_258[5];
    /* 0x25D */ u8 unk_25D;
    /* 0x25E */ u8 unk_25E;
    /* 0x25F */ u8 unk_25F;
    /* 0x260 */ f32 goal;
    /* 0x264 */ f32 unk_264;
    /* 0x268 */ f32 unk_268;
    /* 0x26C */ u8 unk_26C[0xc];
    /* 0x278 */ f32 angle2;
    /* 0x27C */ f32 unk_27C;
    /* 0x280 */ f32 unk_280;
    /* 0x284 */ s16 timer;
};

/* Used by arena_hover_enemy_set_state. */
struct ArenaHoverEnemy2Vars {
    /* 0x000 */ u8 unk_00[0x50];
    /* 0x050 */ f32 unk_50;
    /* 0x054 */ f32 unk_54;
    /* 0x058 */ f32 unk_58;
    /* 0x05C */ u8 unk_5C[0xc];
    /* 0x068 */ s32 unk_68;
    /* 0x06C */ u8 unk_6C[0x1d4];
    /* 0x240 */ void *unk_240;
    /* 0x244 */ u8 unk_244[0x1c];
    /* 0x260 */ vu0_v4 unk_260;
    /* 0x270 */ u8 unk_270[0x14];
    /* 0x284 */ s16 unk_284;
};

/* Used by arena_l07_challenge_start. */
struct ArenaChallengeVars {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ s32 group;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ u8 unk_48[4];
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ u8 unk_50[0x44];
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ s32 collision;
    /* 0x9C */ u8 unk_9C[4];
    /* 0xA0 */ s16 free_until;
    /* 0xA2 */ s16 unk_A2;
    /* 0xA4 */ s16 unk_A4;
    /* 0xA6 */ s16 unk_A6;
    /* 0xA8 */ s16 unk_A8;
    /* 0xAA */ s16 oclass;
    /* 0xAC */ s16 pose_key;
    /* 0xAE */ u8 challenge;
};

/* Used by arena_menu_input, arena_menu_open and arena_menu_refresh. */
struct ArenaMenuVars {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 done_mask_out;
    /* 0x24 */ s32 open_mask_out;
    /* 0x28 */ f32 next_phase;
    /* 0x2C */ u8 unk_2C[0xc];
    /* 0x38 */ u8 challenge;
    /* 0x39 */ u8 done_count_out;
    /* 0x3A */ u8 open_count_out;
};

/* Used by arena_result_draw. */
struct ArenaResultVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ s32 state;
    /* 0x34 */ u8 unk_34[7];
    /* 0x3B */ u8 unk_3B;
};

/* Used by arena_round_setup. */
struct ArenaRoundSetupVars {
    /* 0x00 */ u8 unk_00[0x9e];
    /* 0x9E */ u8 challenge;
    /* 0x9F */ u8 round;
    /* 0xA0 */ u8 unk_A0[4];
    /* 0xA4 */ s16 unk_A4;
    /* 0xA6 */ u8 unk_A6[4];
    /* 0xAA */ u8 unk_AA;
    /* 0xAB */ u8 drained;
    /* 0xAC */ s32 unk_AC;
    /* 0xB0 */ u8 unk_B0[8];
    /* 0xB8 */ s32 unk_B8;
    /* 0xBC */ s16 unk_BC;
    /* 0xBE */ u8 unk_BE;
    /* 0xBF */ u8 unk_BF[0x1d];
    /* 0xDC */ u8 refund;
    /* 0xDD */ u8 unk_DD;
    /* 0xDE */ u8 unk_DE[6];
    /* 0xE4 */ s32 track_E4;
    /* 0xE8 */ s32 track_E8;
};

/* Used by arena_sliding_block_update. */
struct ArenaSlidingBlockVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ u8 unk_30[0x3c];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ u8 unk_70[0x50];
    /* 0xC0 */ f32 unk_C0;
    /* 0xC4 */ u16 frames;
    /* 0xC6 */ s16 pattern;
    /* 0xC8 */ void *controller;
    /* 0xCC */ s32 release_id;
    /* 0xD0 */ vu0_v4 unk_D0;
};

/* Used by arena_start_course_challenge and arena_start_selected_challenge. */
struct Arena3Vars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x2c];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[4];
    /* 0x38 */ u8 unk_38;
    /* 0x39 */ u8 unk_39[2];
    /* 0x3B */ u8 unk_3B;
};

/* Used by arena_trail_enemy_approach. */
struct ArenaTrailEnemyApproachVars {
    /* 0x000 */ u8 unk_00[0x130];
    /* 0x130 */ vu0_v4 unk_130;
    /* 0x140 */ u8 unk_140[0x24];
    /* 0x164 */ f32 accel;
    /* 0x168 */ f32 top;
    /* 0x16C */ f32 unk_16C;
    /* 0x170 */ u8 unk_170[0x18];
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ u8 unk_18C[0x78];
    /* 0x204 */ u8 unk_204[0x3c];
    /* 0x240 */ void *controller;
    /* 0x244 */ u8 unk_244[0xc];
    /* 0x250 */ f32 unk_250;
    /* 0x254 */ f32 unk_254;
    /* 0x258 */ f32 yaw;
    /* 0x25C */ u8 unk_25C[0x310];
    /* 0x56C */ f32 unk_56C;
};

/* Used by arena_trail_enemy_draw_trails, arena_trail_enemy_init and 5 more. */
struct ArenaTrailEnemyVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ struct HitReaction reaction;
    /* 0x130 */ vu0_v4 unk_130;
    /* 0x140 */ u8 unk_140[0x10];
    /* 0x150 */ f32 unk_150;
    /* 0x154 */ f32 unk_154;
    /* 0x158 */ f32 unk_158;
    /* 0x15C */ f32 unk_15C;
    /* 0x160 */ f32 unk_160;
    /* 0x164 */ u8 unk_164[0xc];
    /* 0x170 */ f32 unk_170;
    /* 0x174 */ f32 unk_174;
    /* 0x178 */ f32 unk_178;
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ u8 unk_184[4];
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
    /* 0x564 */ s16 timer;
    /* 0x566 */ u8 unk_566;
    /* 0x567 */ u8 unk_567;
    /* 0x568 */ u8 unk_568;
    /* 0x569 */ u8 unk_569[3];
    /* 0x56C */ s32 unk_56C;
};

/* Used by arena_turret_should_fire, arena_turret_spin and 4 more. */
struct ArenaTurretVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ vu0_v4 target;
    /* 0x40 */ u8 unk_40[4];
    /* 0x44 */ s16 unk_44;
    /* 0x46 */ u8 unk_46[0x1e];
    /* 0x64 */ u8 damage;
    /* 0x65 */ u8 unk_65[0x3b];
    /* 0xA0 */ u8 unk_A0[0x30];
    /* 0xD0 */ s32 exclude_hero;
    /* 0xD4 */ f32 unk_D4;
    /* 0xD8 */ u8 direction[4];
    /* 0xDC */ u8 direction2[0xc];
    /* 0xE8 */ s16 timer;
};

/* Used by attack_queue_is_first, attack_queue_join and 17 more. */
struct BladeBotVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ struct HitReaction reaction;
    /* 0x130 */ vu0_v4 centre;
    /* 0x140 */ void *tgt;
    /* 0x144 */ s16 unk_144;
    /* 0x146 */ u8 unk_146[0x1e];
    /* 0x164 */ f32 accel;
    /* 0x168 */ f32 top;
    /* 0x16C */ f32 unk_16C;
    /* 0x170 */ u8 unk_170[0x94];
    /* 0x204 */ u8 unk_204[0x24];
    /* 0x228 */ s32 unk_228;
    /* 0x22C */ u8 unk_22C[0x14];
    /* 0x240 */ u8 unk_240[0x40];
    /* 0x280 */ vu0_v4 unk_280;
    /* 0x290 */ vu0_v4 unk_290;
    /* 0x2A0 */ u8 unk_2A0[0x10];
    /* 0x2B0 */ s32 zone_2B0;
    /* 0x2B4 */ f32 scale_2B4;
    /* 0x2B8 */ s32 zone_2B8;
    /* 0x2BC */ f32 scale_2BC;
    /* 0x2C0 */ u8 unk_2C0[0x140];
    /* 0x400 */ f32 scroll;
    /* 0x404 */ u8 attack;
    /* 0x405 */ u8 unk_405;
    /* 0x406 */ u8 unk_406;
    /* 0x407 */ u8 unk_407;
    /* 0x408 */ u8 unk_408;
    /* 0x409 */ u8 unk_409;
    /* 0x40A */ u8 unk_40A[2];
    /* 0x40C */ s32 unk_40C;
    /* 0x410 */ f32 unk_410;
    /* 0x414 */ f32 unk_414;
    /* 0x418 */ s32 unk_418;
    /* 0x41C */ u8 unk_41C;
    /* 0x41D */ u8 unk_41D[3];
    /* 0x420 */ s32 link_420;
    /* 0x424 */ s32 link_424;
    /* 0x428 */ s32 unk_428;
    /* 0x42C */ s16 unk_42C;
    /* 0x42E */ s16 timer;
    /* 0x430 */ u8 unk_430;
};

/* Used by attack_spread_angle. */
struct AttackSpreadAngleVars {
    /* 0x000 */ u8 unk_00[0x414];
    /* 0x414 */ f32 unk_414;
};

/* Used by beam_segment_draw, ribbon_chain_draw and whip_draw. */
struct BeamSegmentVars {
    /* 0x000 */ vu0_v4 points;
    /* 0x010 */ vu0_v4 unk_10;
    /* 0x020 */ u8 unk_20[0x290];
    /* 0x2B0 */ f32 unk_2B0;
};

/* Used by beam_shot_draw, beam_shot_update and beam_shot_update_blast. */
struct BeamShotVars {
    /* 0x00 */ vu0_v4 pos;
    /* 0x10 */ f32 scale;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 angle;
    /* 0x1C */ f32 radius;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 unk_24;
    /* 0x25 */ u8 unk_25[1];
    /* 0x26 */ u8 damage;
};

/* Used by beam_shot_spawn. */
struct BeamShotL07Vars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[4];
    /* 0x18 */ f32 angle;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 unk_24[2];
    /* 0x26 */ u8 damage;
};

/* Used by beam_turret_charge_sparks, beam_turret_deactivate and 4 more. */
struct BeamTurretVars {
    /* 0x00 */ u8 unk_00[0x44];
    /* 0x44 */ u8 damage;
    /* 0x45 */ u8 unk_45[0x37];
    /* 0x7C */ s32 unk_7C;
    /* 0x80 */ s32 zone_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ s32 zone_88;
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ u8 unk_98[8];
    /* 0xA0 */ s32 timer;
    /* 0xA4 */ u8 unk_A4[4];
    /* 0xA8 */ u8 unk_A8;
};

/* Used by blade_bot_blades_draw, blade_bot_set_state and 2 more. */
struct BladeVars {
    /* 0x000 */ u8 unk_00[0x170];
    /* 0x170 */ f32 unk_170;
    /* 0x174 */ f32 unk_174;
    /* 0x178 */ f32 unk_178;
    /* 0x17C */ u8 unk_17C[0x144];
    /* 0x2C0 */ u8 edge_a[0xa0];
    /* 0x360 */ u8 edge_b[0xa0];
    /* 0x400 */ f32 unk_400;
    /* 0x404 */ u8 unk_404[3];
    /* 0x407 */ u8 unk_407;
    /* 0x408 */ u8 unk_408;
    /* 0x409 */ u8 count;
    /* 0x40A */ u8 unk_40A;
    /* 0x40B */ u8 unk_40B[0x12];
    /* 0x41D */ u8 target_41D;
    /* 0x41E */ u8 target_41E;
    /* 0x41F */ u8 blue;
};

/* Used by blade_bot_deactivate. */
struct BladeBotDeactivateVars {
    /* 0x000 */ u8 unk_00[0x404];
    /* 0x404 */ s8 unk_404;
    /* 0x405 */ s8 unk_405;
    /* 0x406 */ s8 unk_406;
    /* 0x407 */ s8 unk_407;
    /* 0x408 */ u8 unk_408[8];
    /* 0x410 */ s32 unk_410;
    /* 0x414 */ s32 unk_414;
    /* 0x418 */ s32 unk_418;
};

/* Used by breakable_l07_update. */
struct BreakableVars {
    /* 0x00 */ s32 timer;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
};

/* Used by camera_volume_trigger_apply_settings and camera_volume_trigger_update. */
struct CameraVolumeTriggerVars {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ s16 unk_1E;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21;
    /* 0x22 */ u8 unk_22;
    /* 0x23 */ u8 unk_23;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ u8 unk_28[0x28];
    /* 0x50 */ vu0_v4 unk_50;
    /* 0x60 */ s32 group;
};

/* Used by camera_volume_trigger_reset. */
struct CameraVolumeTriggerResetVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 unk_34[0xc];
    /* 0x40 */ s32 volume;
};

/* Used by collapsing_platform_place, collapsing_platform_return and collapsing_platform_update. */
struct CollapsingPlatformL07Vars {
    /* 0x00 */ u8 unk_00[0x6c];
    /* 0x6C */ s32 flags;
    /* 0x70 */ s32 index;
    /* 0x74 */ s32 other;
    /* 0x78 */ u8 toggle;
    /* 0x79 */ u8 delay;
    /* 0x7A */ s16 timer;
    /* 0x7C */ u8 unk_7C[4];
    /* 0x80 */ vu0_v4 position;
    /* 0x90 */ vu0_v4 saved;
    /* 0xA0 */ vu0_v4 unk_A0;
};

/* Used by cone_wave_damage, cone_wave_draw and cone_wave_update. */
struct ConeWaveVars {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ s32 timer;
    /* 0x78 */ f32 unk_78;
};

/* Used by cone_wave_damage and cone_wave_spawn. */
struct ConeWaveL07Vars {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ u8 damage;
};

/* Used by enemy_hatch_init. */
struct EnemyHatch2Vars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ void *unk_04;
    /* 0x08 */ void *unk_08;
    /* 0x0C */ u8 unk_0C[0x24];
    /* 0x30 */ s32 unk_30;
};

/* Used by enemy_hatch_place_member. */
struct EnemyHatchPlaceMemberVars {
    /* 0x00 */ void *controller;
    /* 0x04 */ u8 unk_04[0x38];
    /* 0x3C */ u8 unk_3C;
};

/* Used by enemy_hatch_spawn. */
struct EnemyHatchL07Vars {
    /* 0x00 */ s32 controller;
    /* 0x04 */ u8 unk_04[0xf];
    /* 0x13 */ u8 unk_13;
    /* 0x14 */ u16 unk_14;
    /* 0x16 */ u8 unk_16[0x26];
    /* 0x3C */ u8 unk_3C;
};

/* Used by enemy_l07_spawner_init, enemy_l07_spawner_update and 3 more. */
struct EnemySpawnerVars {
    /* 0x00 */ struct Moby *owner;
    /* 0x04 */ void *unk_04;
    /* 0x08 */ void *unk_08;
    /* 0x0C */ u8 unk_0C[0x34];
    /* 0x40 */ void *attached_40;
    /* 0x44 */ void *attached_44;
    /* 0x48 */ f32 unk_48;
};

/* Used by enemy_spawner_reset. */
struct EnemySpawnerResetVars {
    /* 0x00 */ u8 unk_00[0x44];
    /* 0x44 */ void *unk_44;
    /* 0x48 */ s32 unk_48;
};

/* Used by extending_platform_place_parts. */
struct ExtendingPlatformPlacePartsVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[8];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
};

/* Used by extending_platform_reset. */
struct ExtendingPlatformResetVars {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s32 unk_14;
};

/* Used by extending_platform_update. */
struct ExtendingPlatformVars {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ s32 cuboid_index;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ f32 unk_14;
};

/* Used by fire_hazard_activate, fire_hazard_deactivate and 3 more. */
struct FireHazardVars {
    /* 0x000 */ u8 unk_00[0x6c];
    /* 0x06C */ s32 unk_6C;
    /* 0x070 */ s32 key;
    /* 0x074 */ s32 controller;
    /* 0x078 */ s16 delay;
    /* 0x07A */ s16 burn;
    /* 0x07C */ s16 unk_7C;
    /* 0x07E */ u8 unk_7E[2];
    /* 0x080 */ s32 unk_80;
    /* 0x084 */ s32 timer_84;
    /* 0x088 */ u8 unk_88[8];
    /* 0x090 */ vu0_v4 position;
    /* 0x0A0 */ u8 grid[0xb4];
    /* 0x154 */ u8 phase[4];
    /* 0x158 */ s32 timer_158;
};

/* Used by floor_switch_update_us. */
struct FloorSwitchVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ f32 position_z;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
};

/* Used by func_U_L07_003B1010, wheeled_boss_choose_attack and 12 more. */
struct WheeledBossVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ struct ColourPulse pulse;
    /* 0x080 */ vu0_v4 unk_80;
    /* 0x090 */ u8 unk_90[0x10];
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ f32 unk_A8;
    /* 0x0AC */ f32 unk_AC;
    /* 0x0B0 */ f32 unk_B0;
    /* 0x0B4 */ f32 accel;
    /* 0x0B8 */ f32 top;
    /* 0x0BC */ f32 unk_BC;
    /* 0x0C0 */ u8 unk_C0[8];
    /* 0x0C8 */ f32 unk_C8;
    /* 0x0CC */ f32 unk_CC;
    /* 0x0D0 */ f32 unk_D0;
    /* 0x0D4 */ s32 unk_D4;
    /* 0x0D8 */ s32 unk_D8;
    /* 0x0DC */ u8 unk_DC[0x78];
    /* 0x154 */ u8 unk_154[0x3c];
    /* 0x190 */ s32 controller;
    /* 0x194 */ void *unk_194;
    /* 0x198 */ void *unk_198;
    /* 0x19C */ s16 unk_19C;
    /* 0x19E */ u8 unk_19E[0xf];
    /* 0x1AD */ u8 unk_1AD;
    /* 0x1AE */ u8 unk_1AE;
    /* 0x1AF */ u8 unk_1AF[0x1e1];
    /* 0x390 */ u8 unk_390[1];
    /* 0x391 */ u8 unk_391;
    /* 0x392 */ u8 unk_392[0xe];
    /* 0x3A0 */ u8 unk_3A0[0x230];
    /* 0x5D0 */ struct SpringJointLayer layer;
    /* 0x650 */ u8 unk_650[4];
    /* 0x654 */ f32 unk_654;
    /* 0x658 */ f32 phase;
    /* 0x65C */ f32 unk_65C;
    /* 0x660 */ s16 timer_660;
    /* 0x662 */ u8 unk_662[2];
    /* 0x664 */ s16 timer_664;
    /* 0x666 */ u8 unk_666;
    /* 0x667 */ u8 unk_667;
    /* 0x668 */ u8 unk_668;
    /* 0x669 */ u8 unk_669[1];
    /* 0x66A */ u8 unk_66A;
    /* 0x66B */ u8 unk_66B;
    /* 0x66C */ s16 timer_66C;
    /* 0x66E */ s16 timer_66E;
    /* 0x670 */ s16 timer_670;
    /* 0x672 */ u16 max_health;
    /* 0x674 */ u16 base_health;
    /* 0x676 */ u8 unk_676;
    /* 0x677 */ u8 unk_677[5];
    /* 0x67C */ s32 colour;
};

/* Used by func_U_L07_003B36E0, jumping_boss_aim_joints and 15 more. */
struct JumpingBossVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ vu0_v4 damage_70;
    /* 0x080 */ vu0_v4 unk_80;
    /* 0x090 */ u8 unk_90[0x10];
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ f32 unk_A8;
    /* 0x0AC */ f32 unk_AC;
    /* 0x0B0 */ f32 unk_B0;
    /* 0x0B4 */ f32 accel;
    /* 0x0B8 */ f32 top;
    /* 0x0BC */ f32 mode;
    /* 0x0C0 */ u8 unk_C0[0xc];
    /* 0x0CC */ f32 unk_CC;
    /* 0x0D0 */ f32 unk_D0;
    /* 0x0D4 */ f32 unk_D4;
    /* 0x0D8 */ s32 unk_D8;
    /* 0x0DC */ u8 unk_DC[0x6c];
    /* 0x148 */ f32 unk_148;
    /* 0x14C */ u8 unk_14C[8];
    /* 0x154 */ u8 rate[0x3c];
    /* 0x190 */ s32 anim;
    /* 0x194 */ void *unk_194;
    /* 0x198 */ void *unk_198;
    /* 0x19C */ s16 unk_19C;
    /* 0x19E */ u8 unk_19E[0xf];
    /* 0x1AD */ u8 unk_1AD;
    /* 0x1AE */ u8 unk_1AE;
    /* 0x1AF */ u8 unk_1AF[1];
    /* 0x1B0 */ struct SpringJointLayer layer_1B0;
    /* 0x230 */ struct SpringJointLayer layer_230;
    /* 0x2B0 */ u8 unk_2B0[0x40];
    /* 0x2F0 */ vu0_v4 destination;
    /* 0x300 */ s32 child_index;
    /* 0x304 */ u8 unk_304[4];
    /* 0x308 */ struct Moby *child;
    /* 0x30C */ s32 unk_30C;
    /* 0x310 */ f32 health;
    /* 0x314 */ f32 distance;
    /* 0x318 */ s16 timer_318;
    /* 0x31A */ s16 timer_31A;
    /* 0x31C */ u8 unk_31C;
    /* 0x31D */ u8 shot;
    /* 0x31E */ u8 throw_window;
    /* 0x31F */ u8 attack_set;
    /* 0x320 */ u8 counter;
    /* 0x321 */ u8 phase;
    /* 0x322 */ u8 state;
    /* 0x323 */ u8 face_mode;
    /* 0x324 */ u8 tracking;
    /* 0x325 */ u8 unk_325[1];
    /* 0x326 */ u8 effect;
    /* 0x327 */ u8 unk_327;
    /* 0x328 */ s16 timer_328;
    /* 0x32A */ s16 unk_32A;
    /* 0x32C */ u16 max_health;
    /* 0x32E */ u16 base_health;
    /* 0x330 */ s16 cooldown;
    /* 0x332 */ u8 unk_332[0xa];
    /* 0x33C */ s32 saved;
};

/* Used by green_gladiator_activate. */
struct GreenGladiatorActivateVars {
    /* 0x000 */ u8 unk_00[0x45];
    /* 0x045 */ u8 damage;
    /* 0x046 */ u8 unk_46[0x21a];
    /* 0x260 */ s32 item_in_hand2;
    /* 0x264 */ s32 unk_264;
    /* 0x268 */ u8 unk_268[0x8];
    /* 0x270 */ void *unk_270;
    /* 0x274 */ u8 unk_274[0x19];
    /* 0x28D */ u8 unk_28D;
    /* 0x28E */ u8 unk_28E[0x206];
    /* 0x494 */ struct Moby *item_in_hand;
    /* 0x498 */ s32 unk_498;
};

/* Used by green_gladiator_choose_weapon, green_gladiator_hit and 13 more. */
struct GreenGladiatorVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ struct HitReaction reaction;
    /* 0x130 */ vu0_v4 target;
    /* 0x140 */ void *unk_140;
    /* 0x144 */ s16 unk_144;
    /* 0x146 */ u8 unk_146[0xa];
    /* 0x150 */ f32 unk_150;
    /* 0x154 */ f32 unk_154;
    /* 0x158 */ f32 unk_158;
    /* 0x15C */ f32 unk_15C;
    /* 0x160 */ f32 unk_160;
    /* 0x164 */ f32 accel;
    /* 0x168 */ f32 top;
    /* 0x16C */ f32 mode;
    /* 0x170 */ f32 acceleration_170;
    /* 0x174 */ f32 acceleration_174;
    /* 0x178 */ f32 top_speed;
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ f32 unk_184;
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ u8 unk_18C[0x74];
    /* 0x200 */ f32 top_speed2;
    /* 0x204 */ u8 rate[0x24];
    /* 0x228 */ s32 unk_228;
    /* 0x22C */ u8 unk_22C[0x14];
    /* 0x240 */ u8 unk_240;
    /* 0x241 */ u8 unk_241;
    /* 0x242 */ u8 unk_242;
    /* 0x243 */ u8 unk_243;
    /* 0x244 */ u8 unk_244;
    /* 0x245 */ u8 unk_245[0xb];
    /* 0x250 */ f32 unk_250;
    /* 0x254 */ u8 unk_254[0xc];
    /* 0x260 */ s32 unk_260;
    /* 0x264 */ s32 unk_264;
    /* 0x268 */ u8 unk_268[8];
    /* 0x270 */ s32 controller;
    /* 0x274 */ void *unk_274;
    /* 0x278 */ void *unk_278;
    /* 0x27C */ s16 unk_27C;
    /* 0x27E */ u8 unk_27E[2];
    /* 0x280 */ f32 angle;
    /* 0x284 */ f32 angle2;
    /* 0x288 */ u8 unk_288[5];
    /* 0x28D */ u8 unk_28D;
    /* 0x28E */ u8 unk_28E;
    /* 0x28F */ u8 unk_28F;
    /* 0x290 */ struct SpringJointLayer layer;
    /* 0x310 */ u8 node[0x180];
    /* 0x490 */ u8 unk_490;
    /* 0x491 */ u8 count;
    /* 0x492 */ s16 timer;
    /* 0x494 */ s32 item_in_hand;
    /* 0x498 */ s32 rope;
    /* 0x49C */ f32 unk_49C;
    /* 0x4A0 */ f32 out_left;
    /* 0x4A4 */ u8 unk_4A4[1];
    /* 0x4A5 */ u8 unk_4A5;
};

/* Used by green_gladiator_draw_trail. */
struct GreenGladiatorDrawTrailVars {
    /* 0x000 */ u8 unk_00[0x350];
    /* 0x350 */ u8 unk_350[0xa0];
    /* 0x3F0 */ u8 unk_3F0[0xa0];
    /* 0x490 */ u8 unk_490;
    /* 0x491 */ u8 unk_491;
    /* 0x492 */ u8 unk_492[0x12];
    /* 0x4A4 */ u8 unk_4A4;
};

/* Used by group_gate_disable and group_gate_enable. */
struct GroupGateVars {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* Used by group_gate_is_met. */
struct GroupGateIsMetVars {
    /* 0x00 */ s32 unk_00;
};

/* Used by hover_drone_bank, hover_drone_check_damage and 4 more. */
struct HoverDroneVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ u8 unk_34[0x9c];
    /* 0x0D0 */ u8 velocity[0x14];
    /* 0x0E4 */ f32 turn_rate;
    /* 0x0E8 */ u8 unk_E8[0x38];
    /* 0x120 */ struct SpringJointLayer layer_120;
    /* 0x1A0 */ struct SpringJointLayer layer_1A0;
    /* 0x220 */ vu0_v4 velocity2;
    /* 0x230 */ vu0_v4 position;
    /* 0x240 */ vu0_v4 rotation;
    /* 0x250 */ u8 unk_250[8];
    /* 0x258 */ s32 cuboid_index;
    /* 0x25C */ s16 timer;
    /* 0x25E */ u8 unk_25E[2];
    /* 0x260 */ f32 unk_260;
    /* 0x264 */ f32 unk_264;
    /* 0x268 */ f32 unk_268;
    /* 0x26C */ f32 unk_26C;
    /* 0x270 */ f32 phase;
    /* 0x274 */ f32 unk_274;
    /* 0x278 */ f32 angle;
    /* 0x27C */ f32 unk_27C;
};

/* Used by laser_bot_aim_beam, laser_bot_aim_joint and 8 more. */
struct LaserBotVars {
    /* 0x000 */ u8 unk_00[0x44];
    /* 0x044 */ u8 damage;
    /* 0x045 */ u8 unk_45[0xeb];
    /* 0x130 */ vu0_v4 unk_130;
    /* 0x140 */ u8 unk_140[0x148];
    /* 0x288 */ f32 unk_288;
    /* 0x28C */ u8 unk_28C[0x1e4];
    /* 0x470 */ vu0_v4 unk_470;
    /* 0x480 */ u8 unk_480[8];
    /* 0x488 */ f32 hit_distance;
    /* 0x48C */ f32 scroll;
    /* 0x490 */ u8 unk_490[0x20];
    /* 0x4B0 */ s32 unk_4B0;
    /* 0x4B4 */ s32 unk_4B4;
    /* 0x4B8 */ s32 unk_4B8;
    /* 0x4BC */ u8 unk_4BC[0xa];
    /* 0x4C6 */ s16 life;
    /* 0x4C8 */ u8 unk_4C8[4];
    /* 0x4CC */ f32 distance_4CC;
    /* 0x4D0 */ f32 distance_4D0;
    /* 0x4D4 */ s16 unk_4D4;
    /* 0x4D6 */ u8 unk_4D6[1];
    /* 0x4D7 */ u8 unk_4D7;
    /* 0x4D8 */ u8 unk_4D8[4];
    /* 0x4DC */ u8 joint;
};

/* Used by laser_bot_animate_motion, laser_bot_common_update and laser_bot_init. */
struct LaserBotL07Vars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ struct HitReaction reaction;
    /* 0x130 */ u8 unk_130[0x58];
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ u8 unk_18C[0x9c];
    /* 0x228 */ s32 unk_228;
    /* 0x22C */ u8 unk_22C[0x14];
    /* 0x240 */ struct SpringJointLayer layer_240;
    /* 0x2C0 */ struct SpringJointLayer layer_2C0;
    /* 0x340 */ struct SpringJointLayer layer_340;
    /* 0x3C0 */ u8 unk_3C0[0x10];
    /* 0x3D0 */ u8 unk_3D0[0x30];
    /* 0x400 */ u8 node[0x40];
    /* 0x440 */ vu0_v4 unk_440;
    /* 0x450 */ vu0_v4 unk_450;
    /* 0x460 */ u8 unk_460[0x30];
    /* 0x490 */ s32 unk_490;
    /* 0x494 */ f32 unk_494;
    /* 0x498 */ s32 unk_498;
    /* 0x49C */ f32 unk_49C;
    /* 0x4A0 */ u8 unk_4A0[0x38];
    /* 0x4D8 */ s32 unk_4D8;
};

/* Used by laser_bot_approach. */
struct LaserBotApproachVars {
    /* 0x000 */ u8 unk_00[0x4d6];
    /* 0x4D6 */ u8 unk_4D6;
};

/* Used by laser_bot_go_idle. */
struct LaserBotGoIdleVars {
    /* 0x000 */ u8 unk_00[0x4a8];
    /* 0x4A8 */ s32 unk_4A8;
};

/* Used by laser_bot_go_return. */
struct LaserBotGoReturnVars {
    /* 0x000 */ u8 unk_00[0x4ac];
    /* 0x4AC */ s32 unk_4AC;
};

/* Used by laser_bot_look_at and laser_bot_spin. */
struct LaserBot2Vars {
    /* 0x000 */ u8 unk_00[0x288];
    /* 0x288 */ f32 unk_288;
    /* 0x28C */ u8 unk_28C[0x1c];
    /* 0x2A8 */ f32 unk_2A8;
    /* 0x2AC */ u8 unk_2AC[0x21c];
    /* 0x4C8 */ f32 unk_4C8;
};

/* Used by moby_turn_motion_update. */
struct MobyTurnMotionVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ u8 unk_30[0x3c];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ vu0_v4 rot;
};

/* Used by mortar_shell_spawn. */
struct MortarShellVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 speed;
    /* 0x08 */ f32 length;
    /* 0x0C */ u8 kind;
    /* 0x0D */ u8 unk_0D[3];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ u8 unk_30[1];
};

/* Used by petal_lift_init and petal_lift_reset. */
struct PetalLiftL07Vars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ void *unk_04;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09[0x1b];
    /* 0x24 */ s32 link_index;
    /* 0x28 */ s32 unk_28;
};

/* Used by petal_lift_init. */
struct PetalLift2Vars {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ void *unk_08;
};

/* Used by petal_lift_pose and petal_lift_update. */
struct PetalLiftVars {
    /* 0x00 */ s32 controller;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ u8 stage;
    /* 0x09 */ u8 unk_09[0x1b];
    /* 0x24 */ s32 index;
    /* 0x28 */ f32 progress;
};

/* Used by rope_draw and rope_segment_draw. */
struct Rope2Vars {
    /* 0x000 */ u8 unk_00[0x120];
    /* 0x120 */ f32 unk_120;
};

/* Used by rope_simulate. */
struct RopeSimulateVars {
    /* 0x000 */ vu0_v4 link;
    /* 0x010 */ u8 unk_10[0x70];
    /* 0x080 */ vu0_v4 prev;
    /* 0x090 */ u8 unk_90[0x80];
    /* 0x110 */ void *params_from;
    /* 0x114 */ void *params_to;
    /* 0x118 */ s32 joint;
    /* 0x11C */ u8 unk_11C[0xc];
    /* 0x128 */ f32 floor_z;
};

/* Used by rope_spawn and rope_straighten. */
struct RopeL07Vars {
    /* 0x000 */ u8 unk_00[0x100];
    /* 0x100 */ vu0_v4 anchor;
    /* 0x110 */ u8 unk_110[8];
    /* 0x118 */ s32 joint;
    /* 0x11C */ f32 damage;
    /* 0x120 */ u8 unk_120[4];
    /* 0x124 */ s32 timer;
    /* 0x128 */ f32 floor_z;
};

/* Used by rope_update. */
struct RopeVars {
    /* 0x000 */ u8 unk_00[0x110];
    /* 0x110 */ void *unk_110;
    /* 0x114 */ void *unk_114;
};

/* Used by selector_wheel_update. */
struct SelectorWheelVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[8];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 phase;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 unk_1C;
};

/* Used by shock_trap_init, shock_trap_reset and shock_trap_update. */
struct ShockTrapVars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ void *unk_04;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09[7];
    /* 0x10 */ void *child;
    /* 0x14 */ f32 unk_14;
};

/* Used by sound_stream_queue_idle_frames. */
struct SoundStreamQueueIdleFramesVars {
    /* 0x000 */ u8 unk_00[0x214];
    /* 0x214 */ s16 unk_214;
};

/* Used by sound_stream_queue_update. */
struct SoundStreamQueueVars {
    /* 0x000 */ u8 unk_00[0x210];
    /* 0x210 */ s16 slot;
    /* 0x212 */ s16 unk_212;
    /* 0x214 */ s16 timer;
};

/* Used by swivel_lamp_update. */
struct SwivelLampVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 angle;
    /* 0x14 */ u8 top[4];
    /* 0x18 */ f32 turn;
    /* 0x1C */ s16 timer;
    /* 0x1E */ u8 unk_1E[2];
    /* 0x20 */ f32 pulse;
};

/* Used by triggered_hazard_activate, triggered_hazard_deactivate and triggered_hazard_update. */
struct TriggeredHazardVars {
    /* 0x00 */ u8 unk_00[0x6c];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ s32 key;
    /* 0x74 */ s32 controller;
    /* 0x78 */ u8 unk_78[8];
    /* 0x80 */ vu0_v4 position;
};

/* Used by twin_blade_enemy_approach, twin_blade_enemy_blade_hit and 10 more. */
struct TwinBladeEnemyVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ struct HitReaction reaction;
    /* 0x130 */ vu0_v4 unk_130;
    /* 0x140 */ u8 unk_140[0x10];
    /* 0x150 */ f32 unk_150;
    /* 0x154 */ f32 unk_154;
    /* 0x158 */ f32 unk_158;
    /* 0x15C */ f32 unk_15C;
    /* 0x160 */ f32 unk_160;
    /* 0x164 */ f32 slew;
    /* 0x168 */ f32 accel;
    /* 0x16C */ f32 top;
    /* 0x170 */ u8 unk_170[0xc];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ f32 unk_184;
    /* 0x188 */ u8 unk_188[0x7c];
    /* 0x204 */ u8 unk_204[0x3c];
    /* 0x240 */ s32 controller;
    /* 0x244 */ void *on_reset;
    /* 0x248 */ void *on_spawn;
    /* 0x24C */ s16 unk_24C;
    /* 0x24E */ u8 unk_24E[2];
    /* 0x250 */ f32 unk_250;
    /* 0x254 */ f32 unk_254;
    /* 0x258 */ f32 yaw;
    /* 0x25C */ u8 unk_25C[1];
    /* 0x25D */ u8 unk_25D;
    /* 0x25E */ u8 unk_25E;
    /* 0x25F */ u8 unk_25F;
    /* 0x260 */ u8 unk_260[0x200];
    /* 0x460 */ s32 unk_460;
    /* 0x464 */ u8 next_attack;
    /* 0x465 */ u8 unk_465;
    /* 0x466 */ u8 unk_466;
    /* 0x467 */ u8 unk_467;
    /* 0x468 */ u8 unk_468;
    /* 0x469 */ u8 unk_469;
};

/* Used by twin_blade_enemy_draw_blades, twin_blade_enemy_trail_push and twin_blade_enemy_upkeep. */
struct TwinBladeEnemyL07Vars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ struct HitReaction reaction;
    /* 0x130 */ u8 unk_130[0x14];
    /* 0x144 */ s16 unk_144;
    /* 0x146 */ u8 unk_146[0xe2];
    /* 0x228 */ s32 unk_228;
    /* 0x22C */ u8 unk_22C[0x14];
    /* 0x240 */ s32 controller;
    /* 0x244 */ u8 unk_244[0x1c];
    /* 0x260 */ struct SpringJointLayer layer;
    /* 0x2E0 */ u8 node[0x40];
    /* 0x320 */ u8 bases[0xa0];
    /* 0x3C0 */ u8 tips[0xa0];
    /* 0x460 */ f32 unk_460;
    /* 0x464 */ u8 unk_464[3];
    /* 0x467 */ u8 unk_467;
    /* 0x468 */ u8 unk_468;
    /* 0x469 */ u8 count;
    /* 0x46A */ u8 unk_46A;
};

/* Used by twin_blade_enemy_set_state. */
struct TwinBladeEnemy2Vars {
    /* 0x000 */ u8 unk_00[0x170];
    /* 0x170 */ f32 unk_170;
    /* 0x174 */ f32 unk_174;
    /* 0x178 */ f32 unk_178;
    /* 0x17C */ u8 unk_17C[0x74];
    /* 0x1F0 */ vu0_v4 unk_1F0;
    /* 0x200 */ f32 unk_200;
    /* 0x204 */ u8 unk_204[0x263];
    /* 0x467 */ u8 unk_467;
};

/* Used by two_part_target_break and two_part_target_stage. */
struct TwoPartTargetVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 second;
};

/* Used by walker_face_movement. */
struct WalkerFaceMovementVars {
    /* 0x000 */ u8 unk_00[0x164];
    /* 0x164 */ f32 accel;
    /* 0x168 */ f32 top;
    /* 0x16C */ f32 mode;
    /* 0x170 */ u8 unk_170[0x94];
    /* 0x204 */ u8 rate[1];
};

/* Used by walker_keep_distance. */
struct WalkerKeepDistanceVars {
    /* 0x000 */ u8 unk_00[0x130];
    /* 0x130 */ vu0_v4 unk_130;
};

/* Used by walker_l07_set_path. */
struct WalkerSetPathVars {
    /* 0x000 */ u8 unk_00[0x214];
    /* 0x214 */ void *path;
    /* 0x218 */ s16 point;
    /* 0x21A */ s16 unk_21A;
};

/* Used by wheeled_boss_fire. */
struct WheeledBossFireVars {
    /* 0x000 */ u8 unk_00[0x45];
    /* 0x045 */ u8 damage;
    /* 0x046 */ u8 unk_46[0x4a];
    /* 0x090 */ s32 target;
    /* 0x094 */ u8 unk_94[0x57c];
    /* 0x610 */ vu0_v4 unk_610;
};

/* Used by wheeled_boss_pose_arm. */
struct WheeledBossPoseArmVars {
    /* 0x000 */ u8 unk_00[0x80];
    /* 0x080 */ vu0_v4 unk_80;
    /* 0x090 */ u8 unk_90[0x588];
    /* 0x618 */ f32 unk_618;
};

/* Used by wheeled_boss_set_phase. */
struct WheeledBossSetPhaseVars {
    /* 0x000 */ u8 unk_00[0x1ae];
    /* 0x1AE */ u8 unk_1AE;
};

/* Used by whip_init_rope, whip_set_state and 2 more. */
struct WhipVars {
    /* 0x000 */ vu0_v4 points;
    /* 0x010 */ u8 point[0x120];
    /* 0x130 */ vu0_v4 unk_130;
    /* 0x140 */ vu0_v4 previous;
    /* 0x150 */ u8 unk_150[0x130];
    /* 0x280 */ vu0_v4 vector;
    /* 0x290 */ s32 current;
    /* 0x294 */ void *target;
    /* 0x298 */ f32 scale;
    /* 0x29C */ f32 unk_29C;
    /* 0x2A0 */ vu0_v4 unk_2A0;
    /* 0x2B0 */ u8 unk_2B0[4];
    /* 0x2B4 */ void *unk_2B4;
    /* 0x2B8 */ s16 timer;
    /* 0x2BA */ u8 joint;
    /* 0x2BB */ u8 damage;
    /* 0x2BC */ u8 unk_2BC;
};

/* Used by whip_request_hit. */
struct WhipRequestHitVars {
    /* 0x000 */ u8 unk_00[0x2bc];
    /* 0x2BC */ s8 unk_2BC;
};

/* Used by whip_simulate. */
struct WhipSimulateVars {
    /* 0x000 */ vu0_v4 position;
    /* 0x010 */ u8 unk_10[0x130];
    /* 0x140 */ vu0_v4 position2;
    /* 0x150 */ u8 unk_150[0x140];
    /* 0x290 */ void *unk_290;
    /* 0x294 */ void *unk_294;
    /* 0x298 */ f32 unk_298;
    /* 0x29C */ f32 unk_29C;
    /* 0x2A0 */ u8 unk_2A0[0x1a];
    /* 0x2BA */ u8 joint;
};

#endif
