#ifndef STRUCTS_FINAL_BOSS_RECORDS_H
#define STRUCTS_FINAL_BOSS_RECORDS_H

/* Records that the final boss code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by drop_missile_pick_target and drop_missile_update. */
struct DropMissileVars2 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 damage;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ vu0_v4 push;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ u8 unk_30[8];
    /* 0x38 */ s16 unk_38;
    /* 0x3A */ s16 unk_3A;
    /* 0x3C */ u8 unk_3C[4];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
};

/* Used by energy_ball_update. */
struct EnergyBallCamera {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 unk_24[4];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 unk_30[0x10];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ u8 unk_44[4];
    /* 0x48 */ s32 unk_48;
};

/* Used by final_boss_explosion_chunk_init and final_boss_explosion_damage. */
struct FinalBossExplosionParams {
    /* 0x00 */ vu0_v4 position;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ u8 unk_28[0xc];
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ u8 unk_40[0x8];
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ u16 unk_4C;
    /* 0x4E */ u16 unk_4E;
    /* 0x50 */ u8 unk_50[0x4];
    /* 0x54 */ f32 unk_54;
};

/* Used by final_boss_moby_swap_update. */
struct FinalBossMobyVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 cuboid_index;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
};

/* Used by final_boss_orb_draw_glow. */
struct FinalBossOrbRecord {
    /* 0x000 */ f32 unk_00;
    /* 0x004 */ f32 unk_04;
    /* 0x008 */ u8 unk_08[0x24];
    /* 0x02C */ f32 unk_2C;
    /* 0x030 */ u8 unk_30[0xd10];
    /* 0xD40 */ f32 unk_D40;
};

/* Used by final_boss_orb_update. */
struct FinalBossOrbRecord2 {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ u8 unk_08[0xe8];
    /* 0xF0 */ vu0_v4 rotation;
};

/* Used by final_boss_tick_common_us. */
struct FinalBossTickRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x11];
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32[0x36];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[3];
    /* 0x6F */ u8 unk_6F;
    /* 0x70 */ u8 unk_70[0x26];
    /* 0x96 */ u16 counter;
};

/* Used by red_orb_glow_draw_us. */
struct RedOrbGlowRecord {
    /* 0x000 */ f32 unk_00;
    /* 0x004 */ f32 unk_04;
    /* 0x008 */ u8 unk_08[0x24];
    /* 0x02C */ f32 unk_2C;
    /* 0x030 */ u8 unk_30[0xd10];
    /* 0xD40 */ f32 unk_D40;
};

/* Used by drop_missile_pick_target. */
struct DropMissilePickTargetVars {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ u8 unk_08[0x18];
    /* 0x20 */ vu0_v4 unk_20;
};

/* Used by drop_missile_update. */
struct DropMissileRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[0x30];
    /* 0x44 */ u16 unk_44;
};

/* Used by final_boss_screen_picture_start. */
struct FinalBossScreenPictureStartRecord {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[0xc];
    /* 0x30 */ s32 unk_30;
};

/* Used by sprite_burst_spawn. */
struct SpriteBurstSpawnEffects {
    /* 0x000 */ u8 unk_00[0x10];
    /* 0x010 */ void *unk_10;
    /* 0x014 */ u8 unk_14[0x170];
    /* 0x184 */ void *unk_184;
};

/* Used by final_boss_update. */
struct FinalBossRecord {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[0x14];
    /* 0x1C */ f32 unk_1C;
};

/* Used by path_flyer_update. */
struct PathFlyerNode {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
};

/* Used by soldier_bot_l20_update_common. */
struct SoldierBotL20UpdateCommonRecord {
    /* 0x00 */ u8 unk_00[0x68];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0x84];
    /* 0xF0 */ s32 unk_F0;
    /* 0xF4 */ s32 unk_F4;
};

#endif
