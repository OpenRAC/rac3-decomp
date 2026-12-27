#ifndef PVARS_VIDCOMIC_4_H
#define PVARS_VIDCOMIC_4_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the vidcomic 4 code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by enemy_flock_cohesion, enemy_flock_spawn and enemy_flock_update. */
struct EnemyFlockVars {
    /* 0x00 */ u8 unk_00[0x80];
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ s32 unk_8C;
};

/* Used by flame_jet_base_sprites_draw, flame_jet_burn and 3 more. */
struct FlameJetVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ s32 timer;
    /* 0x08 */ s32 default_frames;
    /* 0x0C */ f32 angle;
    /* 0x10 */ f32 angle2;
    /* 0x14 */ u8 unk_14[0x28];
    /* 0x3C */ s32 slot;
};

/* Used by homing_orb_chase. */
struct HomingOrbChaseVars {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ f32 move;
    /* 0x14 */ u8 light_handle[8];
    /* 0x1C */ f32 angle;
    /* 0x20 */ s32 sound;
};

/* Used by homing_orb_draw and homing_orb_init. */
struct HomingOrbVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ f32 roll;
    /* 0x20 */ s32 unk_20;
};

/* Used by homing_orb_explode. */
struct HomingOrbExplodeVars {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ u8 light_handle[4];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ s32 slot;
};

/* Used by homing_orb_launch. */
struct HomingOrbLaunchVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 light_handle[4];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ f32 angle;
    /* 0x20 */ s32 sound;
};

/* Used by homing_orb_spark_update. */
struct HomingOrbSparkVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 length;
    /* 0x14 */ u8 unk_14[4];
    /* 0x18 */ s32 unk_18;
};

/* Used by lobbed_bomb_arc_point, lobbed_bomb_burst_particle_update and 6 more. */
struct LobbedBombVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 target_pos;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ f32 arc_height;
    /* 0x34 */ f32 progress;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
};

/* Used by lobbed_bomb_init. */
struct LobbedBombL32Vars {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u8 unk_38[4];
    /* 0x3C */ f32 trail_time;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
};

/* Used by ride_platform_carry_and_explode, ride_platform_damage_particle_update and 5 more. */
struct RidePlatformVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ u8 unk_30[0xa0];
    /* 0x0D0 */ f32 unk_D0;
    /* 0x0D4 */ f32 unk_D4;
    /* 0x0D8 */ f32 unk_D8;
    /* 0x0DC */ f32 unk_DC;
    /* 0x0E0 */ u8 unk_E0[0x50];
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ u8 unk_134[4];
    /* 0x138 */ f32 unk_138;
    /* 0x13C */ u8 unk_13C[4];
    /* 0x140 */ vu0_v4 velocity;
    /* 0x150 */ u8 carried[0xd4];
    /* 0x224 */ f32 unk_224;
    /* 0x228 */ f32 unk_228;
    /* 0x22C */ f32 unk_22C;
    /* 0x230 */ u8 unk_230[8];
    /* 0x238 */ f32 unk_238;
    /* 0x23C */ f32 angle;
    /* 0x240 */ f32 unk_240;
    /* 0x244 */ f32 unk_244;
    /* 0x248 */ f32 unk_248;
    /* 0x24C */ s32 unk_24C;
    /* 0x250 */ u8 unk_250[4];
    /* 0x254 */ f32 unk_254;
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ s32 held_slot;
    /* 0x260 */ s32 unk_260;
};

/* Used by ride_platform_init and ride_platform_move. */
struct RidePlatformL32Vars {
    /* 0x000 */ u8 unk_00[0x130];
    /* 0x130 */ vu0_v4 pos;
    /* 0x140 */ vu0_v4 velocity;
    /* 0x150 */ u8 unk_150[0xe4];
    /* 0x234 */ s32 idx;
    /* 0x238 */ f32 unk_238;
    /* 0x23C */ s32 unk_23C;
    /* 0x240 */ u8 unk_240[0xc];
    /* 0x24C */ s32 unk_24C;
    /* 0x250 */ f32 unk_250;
    /* 0x254 */ s32 unk_254;
    /* 0x258 */ s32 unk_258;
    /* 0x25C */ s32 unk_25C;
    /* 0x260 */ s32 unk_260;
};

/* Used by target_pos, vidcomic4_ring_boss_beam_draw and 22 more. */
struct Vidcomic4RingBossVars {
    /* 0x000 */ f32 unk_00;
    /* 0x004 */ s16 unk_04;
    /* 0x006 */ u8 unk_06[0x3a];
    /* 0x040 */ struct ColourPulse pulse;
    /* 0x050 */ u8 motion[0x10];
    /* 0x060 */ vu0_v4 velocity;
    /* 0x070 */ u8 unk_70[4];
    /* 0x074 */ s32 unk_74;
    /* 0x078 */ s32 alive;
    /* 0x07C */ u8 unk_7C[4];
    /* 0x080 */ s32 unk_80;
    /* 0x084 */ u8 unk_84[0xc];
    /* 0x090 */ s32 ids;
    /* 0x094 */ u8 unk_94[0xc];
    /* 0x0A0 */ s32 points;
    /* 0x0A4 */ u8 unk_A4[0x1c];
    /* 0x0C0 */ s32 unk_C0;
    /* 0x0C4 */ u8 unk_C4[0x24];
    /* 0x0E8 */ s32 unk_E8;
    /* 0x0EC */ s32 cuboid_index;
    /* 0x0F0 */ s32 unk_F0;
    /* 0x0F4 */ u8 unk_F4[0xcc];
    /* 0x1C0 */ vu0_v4 target;
    /* 0x1D0 */ f32 ribbon_angles;
    /* 0x1D4 */ f32 unk_1D4;
    /* 0x1D8 */ f32 unk_1D8;
    /* 0x1DC */ f32 unk_1DC;
    /* 0x1E0 */ f32 unk_1E0;
    /* 0x1E4 */ f32 unk_1E4;
    /* 0x1E8 */ f32 reach;
    /* 0x1EC */ s32 strike_frame;
    /* 0x1F0 */ f32 beam_length;
    /* 0x1F4 */ s32 sound_slot;
    /* 0x1F8 */ u8 steps;
    /* 0x1F9 */ u8 sides;
    /* 0x1FA */ s16 timer_1FA;
    /* 0x1FC */ u8 unk_1FC[0x1c];
    /* 0x218 */ void *camera;
    /* 0x21C */ s32 ring_state;
    /* 0x220 */ s32 timer_220;
    /* 0x224 */ s32 unk_224;
    /* 0x228 */ u8 unk_228;
    /* 0x229 */ u8 ring_at_rest;
    /* 0x22A */ s16 unk_22A;
};

/* Used by vidcomic4_boss_choose_attack, vidcomic4_boss_init and 20 more. */
struct Vidcomic4BossVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[0xe];
    /* 0x044 */ u8 damage;
    /* 0x045 */ u8 unk_45[0x2b];
    /* 0x070 */ struct ColourPulse pulse;
    /* 0x080 */ u8 unk_80[0x10];
    /* 0x090 */ f32 velocity_90;
    /* 0x094 */ u8 unk_94[4];
    /* 0x098 */ f32 z_speed;
    /* 0x09C */ u8 unk_9C[8];
    /* 0x0A4 */ s32 timer_A4;
    /* 0x0A8 */ s32 timer_A8;
    /* 0x0AC */ u8 unk_AC[0x14];
    /* 0x0C0 */ s32 unk_C0;
    /* 0x0C4 */ s32 unk_C4;
    /* 0x0C8 */ u8 unk_C8[8];
    /* 0x0D0 */ s32 unk_D0;
    /* 0x0D4 */ s32 unk_D4;
    /* 0x0D8 */ s32 cuboid_index;
    /* 0x0DC */ u8 unk_DC[4];
    /* 0x0E0 */ f32 unk_E0;
    /* 0x0E4 */ f32 position_y;
    /* 0x0E8 */ f32 unk_E8;
    /* 0x0EC */ u8 unk_EC[4];
    /* 0x0F0 */ s32 unk_F0;
    /* 0x0F4 */ s32 state;
    /* 0x0F8 */ s32 unk_F8;
    /* 0x0FC */ s32 unk_FC;
    /* 0x100 */ s32 facing;
    /* 0x104 */ u8 unk_104[4];
    /* 0x108 */ s32 counter;
    /* 0x10C */ s32 timer_10C;
    /* 0x110 */ s32 collision;
    /* 0x114 */ s32 state2;
    /* 0x118 */ s32 unk_118;
    /* 0x11C */ s32 counter2;
    /* 0x120 */ s32 unk_120;
    /* 0x124 */ s32 half_frames;
    /* 0x128 */ s32 cooldown;
    /* 0x12C */ s32 unk_12C;
    /* 0x130 */ s32 rate;
    /* 0x134 */ s32 hero_near_x;
    /* 0x138 */ s32 hero_near_z;
    /* 0x13C */ f32 start_x;
    /* 0x140 */ vu0_v4 gravity;
    /* 0x150 */ vu0_v4 velocity_150;
    /* 0x160 */ void *camera;
    /* 0x164 */ struct Moby *second;
    /* 0x168 */ struct Moby *unk_168;
    /* 0x16C */ struct Moby *owner_16C;
    /* 0x170 */ struct Moby *owner_170;
    /* 0x174 */ f32 unk_174;
    /* 0x178 */ f32 x_min;
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ f32 x_max;
    /* 0x184 */ s32 moby;
    /* 0x188 */ struct Moby *pickup;
    /* 0x18C */ s32 unk_18C;
    /* 0x190 */ s32 unk_190;
    /* 0x194 */ s32 track;
};

/* Used by vidcomic4_boss_pick_retreat_target. */
struct Vidcomic4BossPickRetreatTargetVars {
    /* 0x000 */ u8 unk_00[0xe0];
    /* 0x0E0 */ vu0_v4 unk_E0;
    /* 0x0F0 */ u8 unk_F0[4];
    /* 0x0F4 */ s32 mode;
    /* 0x0F8 */ u8 unk_F8[0x7c];
    /* 0x174 */ f32 unk_174;
    /* 0x178 */ f32 unk_178;
    /* 0x17C */ u8 unk_17C[4];
    /* 0x180 */ f32 unk_180;
};

/* Used by vidcomic4_boss_state_fall. */
struct Vidcomic4BossStateFallVars {
    /* 0x000 */ u8 unk_00[0x44];
    /* 0x044 */ u8 damage;
    /* 0x045 */ u8 unk_45[0x4b];
    /* 0x090 */ f32 velocity;
    /* 0x094 */ u8 unk_94[4];
    /* 0x098 */ f32 z_speed;
    /* 0x09C */ u8 unk_9C[0x58];
    /* 0x0F4 */ s32 mode;
    /* 0x0F8 */ u8 unk_F8[4];
    /* 0x0FC */ s32 unk_FC;
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ u8 unk_104[0xc];
    /* 0x110 */ s32 unk_110;
    /* 0x114 */ u8 unk_114[0x68];
    /* 0x17C */ f32 unk_17C;
};

/* Used by vidcomic4_boss_state_wind_up. */
struct Vidcomic4BossStateWindUpVars {
    /* 0x000 */ u8 unk_00[0x90];
    /* 0x090 */ s32 velocity;
    /* 0x094 */ u8 unk_94[0x7c];
    /* 0x110 */ s32 unk_110;
    /* 0x114 */ u8 unk_114[0x2c];
    /* 0x140 */ u8 gravity[1];
};

/* Used by vidcomic4_ring_boss_place_orbiters. */
struct Vidcomic4RingBossPlaceOrbitersVars {
    /* 0x000 */ u8 unk_00[0x60];
    /* 0x060 */ vu0_v4 unk_60;
    /* 0x070 */ u8 unk_70[0x1b4];
    /* 0x224 */ f32 spin;
};

/* Used by vidcomic4_ring_boss_set_ring_state. */
struct Vidcomic4RingBossSetRingVars {
    /* 0x000 */ u8 unk_00[0x1c0];
    /* 0x1C0 */ u8 unk_1C0[0x28];
    /* 0x1E8 */ s32 unk_1E8;
    /* 0x1EC */ s32 unk_1EC;
    /* 0x1F0 */ s32 unk_1F0;
    /* 0x1F4 */ s32 sound_slot;
    /* 0x1F8 */ u8 unk_1F8;
    /* 0x1F9 */ u8 unk_1F9;
    /* 0x1FA */ u16 unk_1FA;
    /* 0x1FC */ u8 unk_1FC[0x20];
    /* 0x21C */ s32 state;
    /* 0x220 */ s32 unk_220;
    /* 0x224 */ u8 unk_224[4];
    /* 0x228 */ u8 unk_228;
    /* 0x229 */ u8 unk_229;
};

/* Used by vidcomic_edge_bands_draw. */
struct VidcomicEdgeBandsVars {
    /* 0x00 */ u8 unk_00[0xd0];
    /* 0xD0 */ f32 unk_D0;
};

/* Used by vidcomic_enemy_1946_spawn. */
struct VidcomicEnemy1946Vars {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 position;
    /* 0x40 */ u8 unk_40[0x14];
    /* 0x54 */ s32 flags;
    /* 0x58 */ u8 unk_58[0x1c];
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ f32 unk_78;
};

/* Used by vidcomic_enemy_spawner_init, vidcomic_enemy_spawner_update and
   vidcomic_enemy_spawner_upkeep. */
struct VidcomicEnemySpawnerVars {
    /* 0x000 */ f32 unk_00;
    /* 0x004 */ u8 unk_04[0x43];
    /* 0x047 */ u8 unk_47;
    /* 0x048 */ u8 unk_48[8];
    /* 0x050 */ u8 unk_50[0x24];
    /* 0x074 */ s32 timer;
    /* 0x078 */ u8 unk_78[0x858];
    /* 0x8D0 */ s32 unk_8D0;
    /* 0x8D4 */ s32 unk_8D4;
    /* 0x8D8 */ f32 unk_8D8;
    /* 0x8DC */ f32 unk_8DC;
    /* 0x8E0 */ f32 unk_8E0;
    /* 0x8E4 */ f32 unk_8E4;
    /* 0x8E8 */ s32 unk_8E8;
    /* 0x8EC */ f32 strength;
    /* 0x8F0 */ f32 radius;
};

/* Used by voice_line_controller_play_next and voice_line_controller_request. */
struct VoiceLineControllerVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[4];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
};

#endif
