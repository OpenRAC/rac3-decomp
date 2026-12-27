#ifndef STRUCTS_HOLOSTAR_STUDIOS_CLANK_RECORDS_H
#define STRUCTS_HOLOSTAR_STUDIOS_CLANK_RECORDS_H

/* Records that the holostar studios clank code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by blade_enemy_die. */
struct BladeEnemyRecord {
    /* 0x000 */ u8 unk_00[0x210];
    /* 0x210 */ s32 unk_210;
    /* 0x214 */ u8 unk_214[0x14];
    /* 0x228 */ s32 unk_228;
    /* 0x22C */ u8 unk_22C[0x18];
    /* 0x244 */ s32 unk_244;
    /* 0x248 */ u8 unk_248[0x68];
    /* 0x2B0 */ s32 unk_2B0;
    /* 0x2B4 */ f32 angle;
    /* 0x2B8 */ f32 unk_2B8;
};

/* Used by blade_enemy_sense. */
struct BladeEnemySenseVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ u8 unk_34[0x12c];
    /* 0x160 */ u8 pulse[7];
    /* 0x167 */ u8 unk_167;
    /* 0x168 */ u8 unk_168[8];
    /* 0x170 */ vu0_v4 pos;
    /* 0x180 */ void *body_moby;
    /* 0x184 */ s16 unk_184;
    /* 0x186 */ u8 unk_186[0xa];
    /* 0x190 */ u8 layer[0x108];
    /* 0x298 */ f32 unk_298;
    /* 0x29C */ u8 unk_29C[0x18];
    /* 0x2B4 */ f32 angle;
    /* 0x2B8 */ f32 length;
};

/* Used by enemy_1be3_move_us. */
struct Enemy1be3Record {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x28];
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ u8 unk_4C[0x1c];
    /* 0x68 */ void *unk_68;
};

/* Used by glow_l23_shot_spawn and glow_l23_shot_update_us. */
struct GlowShotRecord {
    /* 0x00 */ s32 owner;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[0x8];
    /* 0x10 */ u8 unk_10[0x18];
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 unk_29;
    /* 0x2A */ u16 oclass;
    /* 0x2C */ u8 unk_2C[0x14];
    /* 0x40 */ vu0_v4 unk_40;
};

/* Used by hanging_prop_init. */
struct HangingPropTieMatrix {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 unk_30;
};

/* In camera_transform_holostar. Used by hanging_prop_update and holostar_boss_update. */
struct CameraTransformHolostar {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 unk_24[4];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
};

/* Used by hero_change_state_holostar_clank. */
struct HeroChangeStateRecord {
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

/* Used by hero_change_state_holostar_clank. */
struct HeroChangeStateComboRow4d3 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
};

/* Used by hero_transitions_clank. */
struct HeroTransitionsClankRow {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 lim;
    /* 0x1C */ u8 unk_1C[0x28];
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 sequence;
    /* 0x4C */ u8 unk_4C[0x10];
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ s32 unk_60;
};

/* Used by hero_update_state_holostar. */
struct HeroUpdateStateIdleBody4 {
    /* 0x00 */ u8 unk_00[0x41];
    /* 0x41 */ u8 unk_41;
    /* 0x42 */ u8 unk_42;
    /* 0x43 */ u8 unk_43;
};

/* Used by hero_update_state_holostar_us. */
struct HeroUpdateStateRecord4 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[0x2b];
    /* 0x43 */ u8 unk_43;
};

/* Used by particle_spawn_droplet. */
struct ParticleSpawnDropletRecord2 {
    /* 0x00 */ u8 unk_00[1];
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ s32 color;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ vu0_v4 unk_10;
};

/* Used by particle_spawn_droplet and particle_spawn_droplet_holostar_us. */
struct ParticleSpawnDropletRecord3 {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ f32 floor_z;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ f32 gravity;
    /* 0x1C */ s32 unk_1C;
};

/* Used by particle_spawn_droplet_holostar_us. */
struct ParticleSpawnDropletRecord {
    /* 0x00 */ u8 unk_00[1];
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u32 rgba;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
};

/* Used by particle_spawn_on_joint_holostar. */
struct ParticleSpawnOnRecord {
    /* 0x00 */ u8 unk_00[1];
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ s32 color;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ u8 unk_0A[2];
    /* 0x0C */ f32 size;
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ void *moby;
};

/* Used by particle_spawn_on_joint_holostar. */
struct ParticleSpawnOnRecord2 {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s16 lifetime_4;
    /* 0x06 */ s16 joint;
    /* 0x08 */ s32 lifetime_8;
    /* 0x0C */ s32 unk_0C;
};

/* Used by particle_spawn_phased_spin_holostar. */
struct ParticleSpawnPhasedRecord {
    /* 0x00 */ u8 unk_00[1];
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
};

/* Used by particle_spawn_phased_spin_holostar. */
struct ParticleSpawnPhasedRecord2 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s16 phase1_frames2;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 phase1_frames;
    /* 0x16 */ u8 phase2_frames;
    /* 0x17 */ u8 phase3_frames;
    /* 0x18 */ f32 unk_18;
};

/* Used by blade_enemy_sense. */
struct BladeEnemySenseHit {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ void *unk_20;
    /* 0x24 */ u8 unk_24[0x8];
    /* 0x2C */ f32 unk_2C;
};

/* Used by holostar_boss_upkeep. */
struct HolostarBossUpkeepHit {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ void *unk_20;
    /* 0x24 */ u8 unk_24[0x8];
    /* 0x2C */ f32 unk_2C;
};

/* Used by arc_prop_arc_update. */
struct ArcPropArcArcPropArcTargets {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x4];
    /* 0x2C */ f32 unk_2C;
};

/* Used by enemy_1be3_die. */
struct Enemy1be3DieRecord {
    /* 0x000 */ u8 unk_00[0x2f8];
    /* 0x2F8 */ f32 angle;
    /* 0x2FC */ f32 unk_2FC;
};

/* Used by floor_switch_pressed. */
struct FloorSwitchPressedRecord {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x74];
    /* 0xAA */ s16 moby_class;
};

/* Used by hanging_prop_update. */
struct HangingPropRecord {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 unk_24[0x4];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
};

#endif
