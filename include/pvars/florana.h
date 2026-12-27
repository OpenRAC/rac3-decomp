#ifndef PVARS_FLORANA_H
#define PVARS_FLORANA_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the florana code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by drop_ahead_check. */
struct DropAheadVars {
    /* 0x000 */ u8 unk_00[0x7c];
    /* 0x07C */ f32 step_down;
    /* 0x080 */ u8 unk_80[0x998];
    /* 0xA18 */ f32 ground_z;
};

/* Used by florana_enemy_die, florana_enemy_init and 2 more. */
struct FloranaEnemyVars {
    /* 0x000 */ struct EnemyBlocks blocks;
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ f32 walker_radius;
    /* 0x074 */ f32 clearance;
    /* 0x078 */ f32 step_up;
    /* 0x07C */ f32 step_down;
    /* 0x080 */ f32 max_slope;
    /* 0x084 */ u8 unk_84[0x18];
    /* 0x09C */ f32 gravity;
    /* 0x0A0 */ f32 turn_limit;
    /* 0x0A4 */ f32 stop_distance;
    /* 0x0A8 */ u8 unk_A8[4];
    /* 0x0AC */ s32 boundary_path;
    /* 0x0B0 */ u8 unk_B0[8];
    /* 0x0B8 */ void *unk_B8;
    /* 0x0BC */ void *unk_BC;
    /* 0x0C0 */ u8 unk_C0[0xa0];
    /* 0x160 */ u8 unk_160[0x10];
    /* 0x170 */ u8 state;
    /* 0x171 */ u8 light_hit_sequence;
    /* 0x172 */ u8 heavy_hit_sequence;
    /* 0x173 */ u8 unk_173[3];
    /* 0x176 */ u8 death_sequence;
    /* 0x177 */ u8 unk_177[5];
    /* 0x17C */ f32 hit_speed;
    /* 0x180 */ f32 hit_up_speed;
    /* 0x184 */ f32 hit_acceleration;
    /* 0x188 */ f32 hit_fall_acceleration;
    /* 0x18C */ f32 damping;
    /* 0x190 */ f32 probe_range;
    /* 0x194 */ f32 probe_offset;
    /* 0x198 */ u8 unk_198[4];
    /* 0x19C */ f32 repel;
    /* 0x1A0 */ u8 unk_1A0[8];
    /* 0x1A8 */ u8 behavior;
    /* 0x1A9 */ u8 unk_1A9[0x23];
    /* 0x1CC */ u8 unk_1CC;
    /* 0x1CD */ u8 unk_1CD;
    /* 0x1CE */ u8 unk_1CE[4];
    /* 0x1D2 */ u8 death_stop_frame;
    /* 0x1D3 */ u8 death_end_frame;
    /* 0x1D4 */ u8 unk_1D4[4];
    /* 0x1D8 */ u8 light_hit_key;
    /* 0x1D9 */ u8 heavy_hit_key;
    /* 0x1DA */ u8 death_key;
    /* 0x1DB */ u8 finish_frame;
    /* 0x1DC */ u8 unk_1DC[0x64];
    /* 0x240 */ u8 layer[0x80];
    /* 0x2C0 */ s32 zone_2C0;
    /* 0x2C4 */ f32 position_2C4;
    /* 0x2C8 */ s32 zone_2C8;
    /* 0x2CC */ f32 position_2CC;
    /* 0x2D0 */ u8 give_up_timer[4];
    /* 0x2D4 */ u8 unk_2D4[0xc];
    /* 0x2E0 */ struct Moby *part;
    /* 0x2E4 */ u8 unk_2E4[0x60c];
    /* 0x8F0 */ struct SpringJointLayer layer_8F0;
    /* 0x970 */ struct SpringJointLayer layer_970;
    /* 0x9F0 */ u8 unk_9F0[0x10];
    /* 0xA00 */ vu0_v4 ignore_hero_state;
    /* 0xA10 */ u8 unk_A10[0x20];
    /* 0xA30 */ s32 unk_A30;
    /* 0xA34 */ s32 unk_A34;
    /* 0xA38 */ u8 path_point[0x1c];
    /* 0xA54 */ s32 unk_A54;
    /* 0xA58 */ s32 unk_A58;
    /* 0xA5C */ u8 unk_A5C[4];
    /* 0xA60 */ s32 unk_A60;
    /* 0xA64 */ u8 unk_A64[0x10];
    /* 0xA74 */ s32 home_cuboid_index;
    /* 0xA78 */ s32 unk_A78;
    /* 0xA7C */ u8 unk_A7C[0x94];
    /* 0xB10 */ s32 moby_index;
    /* 0xB14 */ void *linked_moby;
    /* 0xB18 */ u8 unk_B18[8];
    /* 0xB20 */ s32 unk_B20;
};

/* Used by florana_enemy_projectile_update. */
struct FloranaEnemyProjectileVars {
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

/* Used by florana_flame_hazard_init. */
struct FloranaFlameHazardVars {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ f32 gravity;
    /* 0x0C */ u8 unk_0C[0x14];
    /* 0x20 */ s32 remove_timer;
    /* 0x24 */ f32 radius;
    /* 0x28 */ f32 spin_speed;
    /* 0x2C */ s16 collision_delay;
    /* 0x2E */ s16 bounces_left;
};

/* Used by florana_flame_spawner_init. */
struct FloranaFlameSpawnerVars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s16 unk_04;
};

/* Used by florana_swaying_platform_update. */
struct FloranaSwayingPlatformVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ u8 unk_30[0x40];
    /* 0x070 */ u8 wobble[0xc0];
    /* 0x130 */ s32 unk_130;
    /* 0x134 */ s32 cuboid_index;
    /* 0x138 */ f32 position_z;
};

/* Used by florana_thrower_die, florana_thrower_init and florana_thrower_pre_update. */
struct FloranaThrowerVars {
    /* 0x000 */ struct EnemyBlocks blocks;
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ f32 walker_radius;
    /* 0x074 */ s32 unk_74;
    /* 0x078 */ f32 step_up;
    /* 0x07C */ f32 step_down;
    /* 0x080 */ f32 max_slope;
    /* 0x084 */ u8 unk_84[0x18];
    /* 0x09C */ f32 gravity;
    /* 0x0A0 */ f32 turn_limit;
    /* 0x0A4 */ u8 unk_A4[8];
    /* 0x0AC */ s32 collision_id2;
    /* 0x0B0 */ u8 unk_B0[0xb0];
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ u8 unk_220[0xa0];
    /* 0x2C0 */ s32 zone;
    /* 0x2C4 */ f32 scale;
    /* 0x2C8 */ u8 unk_2C8[4];
    /* 0x2CC */ f32 unk_2CC;
    /* 0x2D0 */ u8 unk_2D0[0x1c];
    /* 0x2EC */ s32 part_2EC;
    /* 0x2F0 */ u8 unk_2F0[0x10];
    /* 0x300 */ vu0_v4 position;
    /* 0x310 */ u8 unk_310[0x610];
    /* 0x920 */ s32 unk_920;
    /* 0x924 */ s32 collision_id;
    /* 0x928 */ u8 unk_928[0x10];
    /* 0x938 */ s32 part_938;
    /* 0x93C */ u8 unk_93C[0x100];
    /* 0xA3C */ s32 unk_A3C;
};

/* Used by florana_thrower_head_aim and florana_thrower_post_update. */
struct FloranaThrowerHeadAimVars {
    /* 0x000 */ u8 unk_00[0x240];
    /* 0x240 */ u8 layer2[0x64];
    /* 0x2A4 */ f32 pitch;
    /* 0x2A8 */ f32 unk_2A8;
    /* 0x2AC */ u8 unk_2AC[0x24];
    /* 0x2D0 */ u8 unk_2D0[4];
    /* 0x2D4 */ u8 unk_2D4[0x66c];
    /* 0x940 */ struct SpringJointLayer layer;
};

/* Used by florana_vent_init. */
struct FloranaVentVars {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ u8 unk_02[6];
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ u8 unk_0A[1];
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[0x4];
    /* 0x10 */ u8 unk_10[0x10];
};

/* Used by swamp_monster_init, swamp_monster_post_update and swamp_monster_upkeep. */
struct SwampMonsterVars {
    /* 0x000 */ struct EnemyBlocks blocks;
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ f32 walker_radius;
    /* 0x074 */ f32 clearance;
    /* 0x078 */ f32 step_up;
    /* 0x07C */ f32 step_down;
    /* 0x080 */ f32 max_slope;
    /* 0x084 */ u8 unk_84[0x18];
    /* 0x09C */ f32 gravity;
    /* 0x0A0 */ f32 turn_limit;
    /* 0x0A4 */ u8 unk_A4[0xc3];
    /* 0x167 */ u8 unk_167;
    /* 0x168 */ u8 unk_168[8];
    /* 0x170 */ u8 state;
    /* 0x171 */ u8 light_hit_sequence;
    /* 0x172 */ u8 heavy_hit_sequence;
    /* 0x173 */ u8 unk_173[3];
    /* 0x176 */ u8 death_sequence;
    /* 0x177 */ u8 unk_177[0x19];
    /* 0x190 */ f32 probe_range;
    /* 0x194 */ f32 probe_offset;
    /* 0x198 */ u8 unk_198[4];
    /* 0x19C */ f32 repel;
    /* 0x1A0 */ u8 unk_1A0[8];
    /* 0x1A8 */ u8 behavior;
    /* 0x1A9 */ u8 unk_1A9[0x2f];
    /* 0x1D8 */ u8 light_hit_key;
    /* 0x1D9 */ u8 heavy_hit_key;
    /* 0x1DA */ u8 death_key;
    /* 0x1DB */ u8 finish_frame;
    /* 0x1DC */ u8 unk_1DC[0x64];
    /* 0x240 */ u8 layer[0x80];
    /* 0x2C0 */ s32 zone_2C0;
    /* 0x2C4 */ f32 scale_2C4;
    /* 0x2C8 */ s32 zone_2C8;
    /* 0x2CC */ f32 scale_2CC;
    /* 0x2D0 */ u8 unk_2D0[4];
    /* 0x2D4 */ u8 unk_2D4[1];
};

/* Used by swamp_monster_spit_update. */
struct SwampMonsterSpitVars {
    /* 0x00 */ vu0_v4 push;
    /* 0x10 */ void *unk_10;
    /* 0x14 */ f32 damage;
    /* 0x18 */ u8 unk_18[0xc];
    /* 0x24 */ s32 counter;
};

#endif
