#ifndef STRUCTS_FLORANA_RECORDS_H
#define STRUCTS_FLORANA_RECORDS_H

/* Records that the florana code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by florana_enemy_projectile_trail_draw. */
struct FloranaEnemyProjectileOwnerVars {
    /* 0x000 */ u8 unk_00[0x2e4];
    /* 0x2E4 */ f32 tex;
    /* 0x2E8 */ s32 unk_2E8;
    /* 0x2EC */ s32 steps;
    /* 0x2F0 */ u8 unk_2F0[0x200];
    /* 0x4F0 */ u8 unk_4F0[0x200];
    /* 0x6F0 */ vu0_v4 vertices;
    /* 0x700 */ vu0_v4 unk_700;
};

/* Used by florana_enemy_projectile_trail_reset. */
struct FloranaEnemyProjectileOwnerVars2 {
    /* 0x000 */ u8 unk_00[0x2e4];
    /* 0x2E4 */ s32 unk_2E4;
    /* 0x2E8 */ s32 unk_2E8;
    /* 0x2EC */ s32 unk_2EC;
};

/* Used by florana_exploding_breakable_update. */
struct FloranaExplodingBreakableRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 center;
    /* 0x20 */ u8 unk_20[0xa0];
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ u8 unk_D0[0x10];
    /* 0xE0 */ vu0_v4 unk_E0;
};

/* Used by florana_thrower_projectile_trail_clear. */
struct FloranaThrowerProjectileOwnerVars {
    /* 0x000 */ u8 unk_00[0x910];
    /* 0x910 */ s32 unk_910;
    /* 0x914 */ s32 unk_914;
    /* 0x918 */ s32 unk_918;
};

/* Used by hero_change_state_florana. */
struct HeroChangeStateTargetVars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ f32 swing_rest_length;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[0xc];
    /* 0x24 */ f32 swing_rope_spring_k;
    /* 0x28 */ f32 damping;
    /* 0x2C */ f32 swing_rope_max_speed;
};

/* Used by hero_update_state_florana_us. */
struct HeroUpdateStateRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[0x2b];
    /* 0x43 */ u8 unk_43;
};

/* Used by moby_random_idle_anim_update_us. */
struct MobyRandomIdleRecord {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[0x22];
    /* 0x43 */ u8 temp_s0;
    /* 0x44 */ u8 unk_44[0x1c];
    /* 0x60 */ u8 anim_flags;
};

/* Used by florana_enemy_die. */
struct FloranaEnemyDieHeldPvars {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ void *first_attachment;
    /* 0x1C */ void *second_attachment;
};

/* Used by florana_enemy_projectile_trail_draw. */
struct FloranaEnemyProjectileTrailProjectile {
    /* 0x00 */ u8 unk_00[0x68];
    /* 0x68 */ void *pvars;
    /* 0x6C */ u8 unk_6C[0x4c];
    /* 0xB8 */ void *unk_B8;
};

/* Used by florana_aim_assist_find_target. */
struct FloranaAimAssistFindTargetList {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x70];
    /* 0x98 */ s32 unk_98;
};

/* Used by florana_aim_assist_find_target. */
struct FloranaAimAssistFindTargetSkipped {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x70];
    /* 0x98 */ s32 unk_98;
};

/* Used by florana_enemy_projectile_update. */
struct FloranaEnemyProjectileRecord2 {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x70];
    /* 0x98 */ s32 unk_98;
};

/* Used by florana_thrower_pre_update. */
struct FloranaThrowerPreRecord {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ void *unk_20;
    /* 0x24 */ u8 unk_24[0x8];
    /* 0x2C */ f32 unk_2C;
};

/* Used by florana_thrower_update. */
struct FloranaThrowerRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0x30];
    /* 0x44 */ u16 unk_44;
};

/* Used by hero_update_state, hero_update_state_florana and 5 more. */
struct HeroUpdateStateFloranaVecC {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u16 oclass;
};

/* Used by swamp_monster_update. */
struct SwampMonsterRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0x30];
    /* 0x44 */ u16 unk_44;
};

#endif
