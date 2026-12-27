#ifndef STRUCTS_ENEMY_H
#define STRUCTS_ENEMY_H

/* Blocks that the pvars of many moby classes share: health, hit reaction, color pulse and joint
   layers. The first words of the pvars of an enemy point to its blocks (struct EnemyBlocks).
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* A moby's health and what the last hits did to it. Read by enemy_infection_update and
   enemy_take_hit. */
struct DamageRecord {
    /* 0x00 */ f32 health;
    /* 0x04 */ s16 max_health;
    /* 0x06 */ s16 hit_delay; /* frames before a hit is accepted */
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u8 radius; /* in eighths of a world unit */
    /* 0x0B */ u8 unk_0B[3];
    /* 0x0E */ u8 life_state;
    /* 0x0F */ u8 unk_0F;
    /* 0x10 */ f32 aim_height; /* the place to aim at, this far along the moby's up axis */
    /* 0x14 */ u8 damage;
    /* 0x15 */ u8 damage2;
    /* 0x16 */ u8 unk_16;
    /* 0x17 */ u8 weapon; /* item whose weapon row scales the damage */
    /* 0x18 */ void *attacker;
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ u16 unk_1E; /* flags; 0x80 is set when a homing shot is aimed at it */
    /* 0x20 */ u8 unk_20[8];
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 unk_29;
    /* 0x2A */ u8 unk_2A;
    /* 0x2B */ u8 unk_2B[3];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 infected; /* set while enemy_infection_update runs */
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31[3];
    /* 0x34 */ u8 unk_34;
    /* 0x35 */ u8 infection_ended; /* set when infection_timer runs out */
    /* 0x36 */ u8 unk_36[2];
    /* 0x38 */ s32 infection_timer;
    /* 0x3C */ u8 unk_3C[4];
};

/* A fade of a moby's color to a second color and back (moby_colour_pulse_update). */
struct ColourPulse {
    /* 0x00 */ s16 timer;
    /* 0x02 */ s16 fading_back;
    /* 0x04 */ u8 from[3];
    /* 0x07 */ u8 to[3]; /* a channel of 0 is left unchanged */
    /* 0x0A */ u8 unk_0A[2];
    /* 0x0C */ s16 fade_in_frames;
    /* 0x0E */ s16 fade_out_frames;
};

/* What a hit does to an enemy: the color pulse, the effect and the knockback motion. Filled by
   enemy_take_hit, stepped by enemy_knockback_update. */
struct HitReaction {
    /* 0x00 */ struct ColourPulse pulse;
    /* 0x10 */ u8 state; /* state the moby enters */
    /* 0x11 */ u8 start_animation;
    /* 0x12 */ u8 unk_12;
    /* 0x13 */ u8 unk_13;
    /* 0x14 */ u8 idle_ticks;
    /* 0x15 */ u8 end_animation;
    /* 0x16 */ u8 unk_16;
    /* 0x17 */ u8 unk_17;
    /* 0x18 */ u8 effect; /* 1 flames, 2 textured spray, 3 spray, 4 tinted burn */
    /* 0x19 */ u8 effect_amount;
    /* 0x1A */ u8 mode; /* 0 to 2: the knockback motion runs */
    /* 0x1B */ u8 contact_age;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 damping;
    /* 0x30 */ f32 probe_range;
    /* 0x34 */ f32 probe_offset;
    /* 0x38 */ u16 flags;
    /* 0x3A */ s16 ground_material; /* -1 when no ground was hit */
    /* 0x3C */ f32 repel;
    /* 0x40 */ f32 minimum_height; /* below this the moby dies */
    /* 0x44 */ s32 last_hit_frame;
    /* 0x48 */ u8 behavior;
    /* 0x49 */ u8 checks_ground;
    /* 0x4A */ u16 lethal_materials; /* one bit for each ground material */
    /* 0x4C */ f32 acceleration;
    /* 0x50 */ f32 fall_acceleration;
    /* 0x54 */ f32 stop_frame;
    /* 0x58 */ f32 light_hit_share; /* share of max_health that makes a hit grade 2 */
    /* 0x5C */ f32 heavy_hit_share; /* share of max_health that makes a hit grade 3 */
    /* 0x60 */ f32 end_frame;
    /* 0x64 */ f32 turn_target;
    /* 0x68 */ f32 turn_rate;
    /* 0x6C */ u8 unk_6C[4];
    /* 0x70 */ s16 attacker; /* index in the moby array, or -1 */
    /* 0x72 */ u8 unk_72;
    /* 0x73 */ u8 unk_73;
    /* 0x74 */ u8 unk_74;
    /* 0x75 */ u8 unk_75;
    /* 0x76 */ u8 unk_76;
    /* 0x77 */ u8 unk_77;
    /* 0x78 */ u8 unk_78;
    /* 0x79 */ u8 unk_79;
    /* 0x7A */ u8 unk_7A;
    /* 0x7B */ u8 finish_frame;
    /* 0x7C */ s32 collision_id;
    /* 0x80 */ vu0_v4 velocity;
    /* 0x90 */ vu0_v4 rotation;
    /* 0xA0 */ u8 unk_A0[4];
    /* 0xA4 */ f32 unk_A4;
    /* 0xA8 */ f32 same_class_scale; /* damage scale for hits by a moby of the same class */
    /* 0xAC */ f32 special_scale; /* damage scale for a special hit */
    /* 0xB0 */ f32 ground_snap;
    /* 0xB4 */ s32 unk_B4;
    /* 0xB8 */ s32 unk_B8;
    /* 0xBC */ s32 timer;
};

/* A change to one joint of a moby on top of its animation. Hooked by joint_layer_hook. */
struct JointLayer {
    /* 0x00 */ u8 point; /* class point that names the joint */
    /* 0x01 */ u8 active;
    /* 0x02 */ u8 unk_02[2];
    /* 0x04 */ u32 joint_matrix; /* scratchpad address of the joint's matrix */
    /* 0x08 */ void *next;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ vu0_v4 transform;
    /* 0x20 */ vu0_v4 scale;
    /* 0x30 */ vu0_v4 offset;
};

/* A joint layer that springs towards target angles (joint_layer_drive). */
struct SpringJointLayer {
    /* 0x00 */ struct JointLayer layer;
    /* 0x40 */ vu0_v4 rotation;
    /* 0x50 */ vu0_v4 speed;
    /* 0x60 */ vu0_v4 target;
    /* 0x70 */ f32 factor;
    /* 0x74 */ u8 unk_74[4];
    /* 0x78 */ struct Moby *owner;
    /* 0x7C */ u8 unk_7C[4];
};

/* What an enemy aims at (moby_target_info). */
struct TargetInfo {
    /* 0x00 */ vu0_v4 position;
    /* 0x10 */ struct Moby *target;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ s16 infected_frames;
};

#endif
