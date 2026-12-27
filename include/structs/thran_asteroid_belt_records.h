#ifndef STRUCTS_THRAN_ASTEROID_BELT_RECORDS_H
#define STRUCTS_THRAN_ASTEROID_BELT_RECORDS_H

/* Records that the thran asteroid belt code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by bolt_purchase_point_update_us. */
struct BoltPurchasePointRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[0x47];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0x10];
    /* 0x7C */ u16 unk_7C;
    /* 0x7E */ u8 unk_7E[0x17];
    /* 0x95 */ u8 unk_95;
    /* 0x96 */ u16 unk_96;
};

/* Used by breakable_wreck_swap_update_thran. */
struct BreakableWreckSwapRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ u8 unk_20[0x4];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x8];
    /* 0x30 */ u8 update_dist;
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u16 draw_dist;
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x62];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 unk_9C[0x24];
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ vu0_v4 unk_D0;
    /* 0xE0 */ vu0_v4 unk_E0;
    /* 0xF0 */ vu0_v4 rotation;
};

/* Used by hero_change_state_thran. */
struct HeroChangeStateTargetVars3 {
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

/* Used by hero_change_state_thran. */
struct HeroChangeStateComboRow4d2 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
};

/* Used by hero_transitions_asteroid. */
struct HeroTransitionsAsteroidRecord {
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

/* Used by hero_update_state_thran. */
struct HeroUpdateStateIdleBody3 {
    /* 0x00 */ u8 unk_00[0x41];
    /* 0x41 */ u8 unk_41;
    /* 0x42 */ u8 unk_42;
    /* 0x43 */ u8 unk_43;
};

/* Used by hero_update_state_thran_us. */
struct HeroUpdateStateRecord3 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[0x2b];
    /* 0x43 */ u8 unk_43;
};

/* Used by impact_burst_spawn. */
struct ImpactBurstSmoke {
    /* 0x00 */ u8 unk_00[3];
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[5];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 unk_0A;
};

/* Used by impact_burst_spawn. */
struct ImpactBurstSmokeData {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ f32 unk_1C;
};

/* Used by impact_burst_spawn_alt. */
struct ImpactBurstSpawnSmoke {
    /* 0x00 */ u8 unk_00[3];
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[5];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 unk_0A;
};

/* Used by impact_burst_spawn_alt. */
struct ImpactBurstSpawnSmokeData {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ f32 unk_1C;
};

/* Used by launched_enemy_move_us. */
struct LaunchedEnemyRecord {
    /* 0x000 */ u8 unk_00[0x9c];
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ u8 unk_A0[8];
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ u8 unk_AC[0x64];
    /* 0x110 */ vu0_v4 unk_110;
    /* 0x120 */ u8 unk_120[0x2f8];
    /* 0x418 */ s32 unk_418;
    /* 0x41C */ u8 unk_41C[0x2c];
    /* 0x448 */ f32 unk_448;
};

/* Used by moby_burst_debris_thran. */
struct MobyBurstDebrisVelocityRange {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
};

/* Used by particle_spawn_type_60_thran. */
struct ParticleSpawnTypeRecord {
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

/* Used by particle_spawn_type_60_thran. */
struct ParticleSpawnTypeRecord2 {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
};

/* Used by scripted_sequence_controller_update. */
struct ScriptedSequenceControllerRecord {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 group;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[8];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 unk_2C[0x14];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
};

/* Used by turret_l19_update. */
struct TurretHit {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ void *unk_20;
    /* 0x24 */ u8 unk_24[6];
    /* 0x2A */ u16 unk_2A;
    /* 0x2C */ f32 unk_2C;
};

/* Used by aim_3A9788. */
struct Aim3A9788Record {
    /* 0x00 */ u8 unk_00[0xe0];
    /* 0xE0 */ f32 unk_E0;
    /* 0xE4 */ f32 unk_E4;
};

/* Used by hero_ground_probe_thran. */
struct HeroGroundProbeThranInfo {
    /* 0x00 */ u8 unk_00[0x1e];
    /* 0x1E */ u16 unk_1E;
    /* 0x20 */ u8 unk_20[0x1c];
    /* 0x3C */ s32 unk_3C;
};

/* Used by laser_l19_beam_trace. */
struct LaserL19BeamTraceB68 {
    /* 0x000 */ u8 unk_00[0x12c];
    /* 0x12C */ void *unk_12C;
    /* 0x130 */ u8 unk_130[0xc];
    /* 0x13C */ s32 cuboid;
};

/* Used by laser_l19_beam_trace. */
struct LaserL19BeamTraceRecord {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ void *unk_18;
    /* 0x1C */ s16 unk_1C;
};

/* Used by launched_enemy_update. */
struct LaunchedEnemyRecord2 {
    /* 0x00 */ u8 unk_00[0x31];
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32[0x78];
    /* 0xAA */ s16 unk_AA;
};

/* Used by soldier_fire_shot. */
struct SoldierFireShotRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x98];
    /* 0xB8 */ void *unk_B8;
};

/* Used by hydra_spit_strike and soldier_update. */
struct SoldierLink {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 home;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 group;
    /* 0x22 */ u8 unk_22[0x2];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x9];
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32[0x2];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0xc];
    /* 0x42 */ u8 unk_42;
    /* 0x43 */ u8 unk_43;
    /* 0x44 */ u8 unk_44[0x4];
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ u8 unk_4C[0x14];
    /* 0x60 */ u8 unk_60;
    /* 0x61 */ u8 unk_61[0x7];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0x28];
    /* 0x94 */ u8 unk_94;
    /* 0x95 */ u8 unk_95;
    /* 0x96 */ u16 unk_96;
    /* 0x98 */ s32 collision;
    /* 0x9C */ u8 unk_9C[0xc];
    /* 0xA8 */ u8 unk_A8;
    /* 0xA9 */ u8 unk_A9;
    /* 0xAA */ u16 class_id;
    /* 0xAC */ u8 unk_AC[0xc];
    /* 0xB8 */ void *next;
    /* 0xBC */ u8 timer;
    /* 0xBD */ u8 unk_BD[0x3];
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ vu0_v4 unk_D0;
    /* 0xE0 */ u8 unk_E0[0x10];
    /* 0xF0 */ vu0_v4 homerot;
};

/* Used by soldier_update. */
struct SoldierPclass {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 unk_14[0x30];
    /* 0x44 */ u16 unk_44;
};

/* Used by clank_section_controller_update. */
struct ClankSectionControllerRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 unk_14[0x30];
    /* 0x44 */ u16 unk_44;
};

/* Used by floor_button_pressed. */
struct FloorButtonPressedRecord {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x74];
    /* 0xAA */ s16 moby_class;
};

/* Used by hero_change_state, hero_change_state_holostar_clank and 2 more. */
struct HeroChangeStateThranGrindStanceObject {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
};

/* Used by soldier_smash_moby_ahead. */
struct SoldierSmashMobyAheadRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x8a];
    /* 0xAA */ s16 unk_AA;
};

/* Used by teleport_dissolve_update. */
struct TeleportDissolveTargets {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x74];
    /* 0xAA */ u16 target_class;
};

#endif
