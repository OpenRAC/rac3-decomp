#ifndef PVARS_OBANI_MOONS_H
#define PVARS_OBANI_MOONS_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the obani moons code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by blast_effect_spawn. */
struct BlastEffectVars {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ u8 unk_06[2];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 size;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 sprite_pair_count;
    /* 0x24 */ s32 fast_sprite_count;
    /* 0x28 */ s32 slow_sprite_count;
    /* 0x2C */ s32 smoke_count;
    /* 0x30 */ s32 glare_count;
    /* 0x34 */ s32 draw_dome;
    /* 0x38 */ s32 color;
};

/* Used by cuboid_save_flag_update. */
struct CuboidSaveFlagVars {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05;
};

/* Used by flying_enemy_common_update, flying_enemy_die and 2 more. */
struct FlyingEnemyVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x18];
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ u8 unk_A4[4];
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ u8 unk_AC[0x54];
    /* 0x100 */ f32 unk_100;
    /* 0x104 */ u8 unk_104[0x36];
    /* 0x13A */ s16 unk_13A;
    /* 0x13C */ u8 unk_13C[0x24];
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ vu0_v4 goal_220;
    /* 0x230 */ void *unk_230;
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0x8a];
    /* 0x2C0 */ s32 zone_2C0;
    /* 0x2C4 */ f32 scale_2C4;
    /* 0x2C8 */ s32 zone_2C8;
    /* 0x2CC */ f32 scale_2CC;
    /* 0x2D0 */ s32 unk_2D0;
    /* 0x2D4 */ s16 unk_2D4;
    /* 0x2D6 */ u16 unk_2D6;
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ f32 distance;
    /* 0x2E0 */ vu0_v4 goal_2E0;
    /* 0x2F0 */ s32 map_path_index;
    /* 0x2F4 */ s32 sound_slot;
    /* 0x2F8 */ f32 color;
    /* 0x2FC */ f32 goal_2FC;
    /* 0x300 */ vu0_v4 goal_300;
    /* 0x310 */ vu0_v4 position;
    /* 0x320 */ s32 unk_320;
};

/* Used by flying_enemy_glow_draw. */
struct FlyingEnemyGlowVars {
    /* 0x000 */ u8 unk_00[0x324];
    /* 0x324 */ s32 color;
    /* 0x328 */ u8 phase[1];
};

/* Used by laser_beam_trace. */
struct LaserBeamTraceL11Vars {
    /* 0x000 */ u8 unk_00[0x12c];
    /* 0x12C */ void *tgt;
    /* 0x130 */ u8 unk_130[0xc];
    /* 0x13C */ s32 unk_13C;
};

/* Used by launch_pad_target_position and launch_pad_update. */
struct LaunchPadVars {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ s32 moby_index;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ s32 sound;
    /* 0x34 */ u8 unk_34[4];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u8 unk_3C[4];
    /* 0x40 */ void *volume;
};

/* Used by obani_camera_flight_update and obani_gravity_controller_update. */
struct ObaniGravityControllerVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 unk_0C[0xc];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 timer;
    /* 0x20 */ s32 track_20;
    /* 0x24 */ s32 track_24;
    /* 0x28 */ s32 from;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
};

/* Used by obani_force_field_draw and obani_force_field_update. */
struct ObaniForceFieldVars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
};

/* Used by obani_laser_beam_draw. */
struct ObaniLaserBeamVars {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ vu0_v4 from;
    /* 0x50 */ vu0_v4 unk_50;
};

/* Used by obani_laser_emitter_update. */
struct ObaniLaserEmitterVars {
    /* 0x000 */ u8 unk_00[0x100];
    /* 0x100 */ vu0_v4 unk_100;
    /* 0x110 */ u8 unk_110[4];
    /* 0x114 */ s32 unk_114;
    /* 0x118 */ s32 cuboid_index;
    /* 0x11C */ s32 moby_index;
    /* 0x120 */ s32 moby_index2;
};

/* Used by obani_look_at_hero_npc_update. */
struct ObaniLookAtHeroNpcVars {
    /* 0x000 */ struct SpringJointLayer layer_0;
    /* 0x080 */ struct SpringJointLayer layer_80;
    /* 0x100 */ vu0_v4 target;
    /* 0x110 */ u8 unk_110[4];
    /* 0x114 */ s32 timer_114;
    /* 0x118 */ s32 timer_118;
    /* 0x11C */ s32 timer_11C;
    /* 0x120 */ s32 unk_120;
};

/* Used by obani_moving_platform_update. */
struct ObaniMovingPlatformVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ u8 unk_30[0x3c];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ vu0_v4 position;
    /* 0x80 */ vu0_v4 rot;
};

/* Used by obani_path_enemy_common_update, obani_path_enemy_init and obani_path_enemy_update. */
struct ObaniPathEnemyVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x18];
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ u8 unk_A4[0xbc];
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ u8 unk_220[0x14];
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0x8a];
    /* 0x2C0 */ s32 zone_2C0;
    /* 0x2C4 */ f32 scale_2C4;
    /* 0x2C8 */ s32 zone_2C8;
    /* 0x2CC */ f32 scale_2CC;
    /* 0x2D0 */ s32 unk_2D0;
    /* 0x2D4 */ u8 unk_2D4[2];
    /* 0x2D6 */ u16 unk_2D6;
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ u8 unk_2DC[8];
    /* 0x2E4 */ s32 map_path_index;
    /* 0x2E8 */ s32 counter;
};

/* Used by obani_sparkling_sound_update. */
struct ObaniSparklingSoundVars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 sound_slot;
};

/* Used by obani_toppling_object_update. */
struct ObaniTopplingObjectVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 sound_slot;
};

/* Used by obani_triggered_moby_update. */
struct ObaniTriggeredMobyVars {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 unk_44[0x2c];
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ s32 timer_74;
    /* 0x78 */ f32 rotation_x;
    /* 0x7C */ u8 unk_7C[4];
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ s32 timer_84;
    /* 0x88 */ s32 unk_88;
};

/* Used by obani_trooper_common_update, obani_trooper_init and 2 more. */
struct ObaniTrooperVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x18];
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ u8 unk_A4[0xbc];
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ vu0_v4 goal_220;
    /* 0x230 */ s32 unk_230;
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0xa];
    /* 0x240 */ u8 layer[0x80];
    /* 0x2C0 */ s32 zone_2C0;
    /* 0x2C4 */ f32 scale_2C4;
    /* 0x2C8 */ s32 zone_2C8;
    /* 0x2CC */ f32 scale_2CC;
    /* 0x2D0 */ s32 timer_2D0;
    /* 0x2D4 */ u8 unk_2D4[2];
    /* 0x2D6 */ s16 timer_2D6;
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ s32 unk_2DC;
    /* 0x2E0 */ s32 map_path_index;
    /* 0x2E4 */ s32 group;
    /* 0x2E8 */ s32 map_path_index2;
    /* 0x2EC */ s32 unk_2EC;
    /* 0x2F0 */ vu0_v4 goal_2F0;
    /* 0x300 */ vu0_v4 position;
    /* 0x310 */ vu0_v4 goal_310;
    /* 0x320 */ s32 zone_320;
    /* 0x324 */ s32 timer_324;
    /* 0x328 */ u8 unk_328[4];
    /* 0x32C */ s32 unk_32C;
    /* 0x330 */ f32 unk_330;
};

/* Used by obani_trooper_fire. */
struct ObaniTrooperFireVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ s32 curve;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[0x10];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 unk_30[0x10];
    /* 0x40 */ s32 unk_40;
};

/* Used by obani_trooper_shot_animate_arc, obani_trooper_shot_build_arc and 3 more. */
struct ObaniTrooperShotVars {
    /* 0x00 */ vu0_v4 pos;
    /* 0x10 */ s32 curve_record;
    /* 0x14 */ u8 unk_14[4];
    /* 0x18 */ f32 half_width;
    /* 0x1C */ s32 arc_frames_left;
    /* 0x20 */ s32 arc_life;
    /* 0x24 */ u8 roots[4];
    /* 0x28 */ s32 color;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ f32 angle;
    /* 0x34 */ f32 rotation_y;
    /* 0x38 */ f32 rotation_z;
    /* 0x3C */ u8 unk_3C[4];
    /* 0x40 */ s32 arc_slot;
    /* 0x44 */ s32 sound_slot;
};

/* Used by redirected_beam_spawn. */
struct RedirectedBeamVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0x30];
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ vu0_v4 unk_50;
};

#endif
