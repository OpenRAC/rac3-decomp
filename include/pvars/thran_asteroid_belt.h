#ifndef PVARS_THRAN_ASTEROID_BELT_H
#define PVARS_THRAN_ASTEROID_BELT_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the thran asteroid belt code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by aim_L19. */
struct AimL19Vars {
    /* 0x000 */ u8 unk_00[0x220];
    /* 0x220 */ f32 unk_220;
    /* 0x224 */ f32 unk_224;
};

/* Used by bolt_purchase_point_update. */
struct BoltPurchasePointVars {
    /* 0x00 */ s32 pvar;
};

/* Used by breakable_wreck_swap_update_thran. */
struct BreakableWreckSwapUpdateThranVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u16 unk_36;
    /* 0x038 */ u8 unk_38[0x118];
    /* 0x150 */ u16 unk_150;
};

/* Used by camera_volume_trigger_update_thran. */
struct CameraVolumeTriggerUpdateThranVars {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ u8 unk_04[0x24];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 volume;
};

/* Used by clank_section_controller_update, clank_section_finish and clank_section_start. */
struct ClankSectionVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ void *marker;
    /* 0x44 */ s16 unk_44;
    /* 0x46 */ s16 unk_46;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
};

/* Used by cuboid_faces_draw. */
struct CuboidFacesVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 strength;
    /* 0x08 */ u8 unk_08[8];
    /* 0x10 */ f32 angle;
    /* 0x14 */ u8 unk_14[8];
    /* 0x1C */ u8 unk_1C;
    /* 0x1D */ u8 unk_1D;
    /* 0x1E */ u8 unk_1E;
};

/* Used by enemy_launch. */
struct EnemyLaunchVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ u8 unk_70[0xa0];
    /* 0x110 */ vu0_v4 unk_110;
    /* 0x120 */ u8 unk_120[0x78];
    /* 0x198 */ s16 unk_198;
    /* 0x19A */ u8 unk_19A[0x2ae];
    /* 0x448 */ f32 unk_448;
};

/* Used by floating_platform_update. */
struct FloatingPlatformVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ u8 unk_30[0x40];
    /* 0x70 */ f32 vel_x;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ s32 cuboid_index;
    /* 0x7C */ s32 timer2;
    /* 0x80 */ f32 target;
    /* 0x84 */ s32 timer;
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ s32 was_stood_on;
};

/* Used by floor_button_pressed. */
struct FloorButtonPressedVars {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[0xc];
    /* 0x30 */ s32 level_visited_index;
};

/* Used by func_L19_00302998. */
struct ClassL19_00302998Vars {
    /* 0x00 */ s32 path;
    /* 0x04 */ f32 radius;
    /* 0x08 */ u8 unk_08[0x76];
    /* 0x7E */ s8 switches;
};

/* Used by gadget_pickup_start. */
struct GadgetPickupVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ f32 angle;
    /* 0x14 */ s16 unk_14;
};

/* Used by hero_update_state_thran. */
struct HeroUpdateStateThranVars {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ s32 unk_34;
};

/* Used by laser_l19_beam_trace. */
struct LaserBeamTraceL19Vars {
    /* 0x000 */ u8 unk_00[0x12c];
    /* 0x12C */ void *tgt;
    /* 0x130 */ u8 unk_130[0xc];
    /* 0x13C */ s32 unk_13C;
};

/* Used by launched_enemy_die, launched_enemy_hits_and_target and 3 more. */
struct LaunchedEnemyVars {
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
    /* 0x0A4 */ f32 unk_A4;
    /* 0x0A8 */ u8 unk_A8[0x4c];
    /* 0x0F4 */ void *unk_F4;
    /* 0x0F8 */ u8 unk_F8[4];
    /* 0x0FC */ s32 unk_FC;
    /* 0x100 */ u8 unk_100[0x10];
    /* 0x110 */ f32 unk_110;
    /* 0x114 */ f32 unk_114;
    /* 0x118 */ f32 unk_118;
    /* 0x11C */ u8 unk_11C[0x44];
    /* 0x160 */ u8 hit_block[0x10];
    /* 0x170 */ u8 unk_170;
    /* 0x171 */ u8 unk_171;
    /* 0x172 */ u8 unk_172[4];
    /* 0x176 */ u8 unk_176;
    /* 0x177 */ u8 unk_177[5];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ f32 unk_184;
    /* 0x188 */ f32 unk_188;
    /* 0x18C */ f32 unk_18C;
    /* 0x190 */ f32 probe_range;
    /* 0x194 */ f32 probe_offset;
    /* 0x198 */ u8 unk_198[2];
    /* 0x19A */ s16 unk_19A;
    /* 0x19C */ f32 unk_19C;
    /* 0x1A0 */ f32 unk_1A0;
    /* 0x1A4 */ u8 unk_1A4[5];
    /* 0x1A9 */ u8 unk_1A9;
    /* 0x1AA */ u8 unk_1AA[0xe];
    /* 0x1B8 */ f32 unk_1B8;
    /* 0x1BC */ f32 unk_1BC;
    /* 0x1C0 */ u8 unk_1C0[0xc];
    /* 0x1CC */ u8 unk_1CC;
    /* 0x1CD */ u8 unk_1CD;
    /* 0x1CE */ u8 unk_1CE[4];
    /* 0x1D2 */ u8 unk_1D2;
    /* 0x1D3 */ u8 unk_1D3;
    /* 0x1D4 */ u8 unk_1D4[3];
    /* 0x1D7 */ u8 unk_1D7;
    /* 0x1D8 */ u8 unk_1D8;
    /* 0x1D9 */ u8 unk_1D9[1];
    /* 0x1DA */ u8 unk_1DA;
    /* 0x1DB */ u8 unk_1DB;
    /* 0x1DC */ u8 unk_1DC[0x44];
    /* 0x220 */ vu0_v4 unk_220;
    /* 0x230 */ struct Moby *target;
    /* 0x234 */ s16 has_target;
    /* 0x236 */ u8 unk_236[0xa];
    /* 0x240 */ u8 layer[0x1d0];
    /* 0x410 */ s32 assigned_index;
    /* 0x414 */ s16 timer;
    /* 0x416 */ s16 unk_416;
    /* 0x418 */ s32 unk_418;
    /* 0x41C */ s32 attack_stage;
    /* 0x420 */ s32 zone_420;
    /* 0x424 */ f32 scale;
    /* 0x428 */ s32 zone_428;
    /* 0x42C */ f32 range;
    /* 0x430 */ s32 patrol_path;
    /* 0x434 */ s32 unk_434;
    /* 0x438 */ s32 patrol_point;
    /* 0x43C */ f32 wander_radius;
    /* 0x440 */ s32 unk_440;
    /* 0x444 */ s32 unk_444;
    /* 0x448 */ f32 vertical_velocity;
    /* 0x44C */ s32 unk_44C;
    /* 0x450 */ u8 unk_450[8];
    /* 0x458 */ s32 attack_delay;
    /* 0x45C */ s32 unk_45C;
    /* 0x460 */ vu0_v4 goal;
    /* 0x470 */ vu0_v4 unk_470;
};

/* Used by launched_enemy_move. */
struct LaunchedEnemyL19Vars {
    /* 0x000 */ u8 unk_00[0x9c];
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ u8 unk_A0[8];
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ u8 unk_AC[0x64];
    /* 0x110 */ vu0_v4 move;
    /* 0x120 */ u8 unk_120[0x2f8];
    /* 0x418 */ s32 unk_418;
    /* 0x41C */ u8 unk_41C[0x2c];
    /* 0x448 */ f32 unk_448;
};

/* Used by launcher_aim_debug_draw. */
struct LauncherAimDebugVars {
    /* 0x00 */ u8 unk_00[0x84];
    /* 0x84 */ s32 unk_84;
    /* 0x88 */ u8 unk_88[0x14];
    /* 0x9C */ s32 unk_9C;
    /* 0xA0 */ u8 unk_A0[0xc];
    /* 0xAC */ f32 angle;
    /* 0xB0 */ f32 angle2;
    /* 0xB4 */ u8 unk_B4[4];
    /* 0xB8 */ f32 pitch;
    /* 0xBC */ f32 pitch2;
};

/* Used by launcher_count_waiting, launcher_find_waiting and launcher_update. */
struct LauncherVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ u8 unk_34[0x3c];
    /* 0x070 */ struct ColourPulse pulse;
    /* 0x080 */ s32 moby_group_index;
    /* 0x084 */ u8 unk_84[4];
    /* 0x088 */ s32 cuboid_index;
    /* 0x08C */ s32 group;
    /* 0x090 */ s32 unk_90;
    /* 0x094 */ s32 unk_94;
    /* 0x098 */ s32 unk_98;
    /* 0x09C */ u8 unk_9C[4];
    /* 0x0A0 */ s32 slot;
    /* 0x0A4 */ s32 unk_A4;
    /* 0x0A8 */ f32 goal_A8;
    /* 0x0AC */ f32 rate_AC;
    /* 0x0B0 */ f32 unk_B0;
    /* 0x0B4 */ f32 goal_B4;
    /* 0x0B8 */ f32 rate_B8;
    /* 0x0BC */ f32 angle_x;
    /* 0x0C0 */ u8 unk_C0[0x10];
    /* 0x0D0 */ u8 unk_D0[0x40];
    /* 0x110 */ u8 unk_110[1];
};

/* Used by launcher_init. */
struct LauncherL19Vars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ struct DamageRecord damage;
    /* 0x70 */ u8 unk_70[0x2c];
    /* 0x9C */ s32 unk_9C;
    /* 0xA0 */ s32 unk_A0;
    /* 0xA4 */ u8 unk_A4[4];
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ s32 yaw_AC;
    /* 0xB0 */ f32 yaw_B0;
    /* 0xB4 */ s32 unk_B4;
    /* 0xB8 */ f32 pitch_B8;
    /* 0xBC */ f32 pitch_BC;
    /* 0xC0 */ struct SpringJointLayer layer;
};

/* Used by launcher_next_aim. */
struct LauncherNextAimVars {
    /* 0x00 */ u8 unk_00[0x84];
    /* 0x84 */ s32 path_index;
    /* 0x88 */ u8 unk_88[0x14];
    /* 0x9C */ s32 next;
    /* 0xA0 */ u8 unk_A0[0xc];
    /* 0xAC */ f32 angle;
    /* 0xB0 */ u8 unk_B0[8];
    /* 0xB8 */ f32 unk_B8;
};

/* Used by level19_script_update. */
struct Level19ScriptVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 cuboid_index;
    /* 0x18 */ s32 cuboid_index2;
    /* 0x1C */ s32 cuboid_index3;
    /* 0x20 */ s32 track;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
};

/* Used by lightning_barrier_update. */
struct LightningBarrierVars {
    /* 0x00 */ s32 moby_a;
    /* 0x04 */ s32 moby_b;
    /* 0x08 */ s32 cuboid_a;
    /* 0x0C */ s32 cuboid_b;
    /* 0x10 */ vu0_v4 end_a;
    /* 0x20 */ vu0_v4 end_b;
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 unk_32;
    /* 0x33 */ u8 unk_33;
    /* 0x34 */ u8 unk_34[0x10];
    /* 0x44 */ s32 sound_slot;
    /* 0x48 */ s32 hit_sound_timer;
    /* 0x4C */ u8 unk_4C[0x24];
    /* 0x70 */ vu0_v4 curve_start;
    /* 0x80 */ vu0_v4 curve_end;
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ s32 unk_9C;
};

/* Used by path_laser_update. */
struct PathLaserVars {
    /* 0x00 */ s32 map_path_index;
    /* 0x04 */ u8 unk_04[0x1c];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ f32 timer2;
    /* 0x28 */ f32 timer22;
    /* 0x2C */ u8 unk_2C;
    /* 0x2D */ u8 unk_2D;
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 unk_2F;
    /* 0x30 */ u8 unk_30[0x24];
    /* 0x54 */ void *unk_54;
    /* 0x58 */ f32 timer;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ s32 sound;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ u8 unk_68[8];
    /* 0x70 */ vu0_v4 from;
    /* 0x80 */ vu0_v4 position;
    /* 0x90 */ vu0_v4 curve;
    /* 0xA0 */ vu0_v4 unk_A0;
    /* 0xB0 */ s32 unk_B0;
    /* 0xB4 */ s32 unk_B4;
    /* 0xB8 */ s32 unk_B8;
    /* 0xBC */ s32 unk_BC;
};

/* Used by platform_debris_update. */
struct PlatformDebrisVars {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[0x14];
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ u8 unk_30[4];
    /* 0x34 */ u8 unk_34[0x20];
    /* 0x54 */ void *unk_54;
};

/* Used by rotating_laser_cast_beams, rotating_laser_draw and rotating_laser_update. */
struct RotatingLaserVars {
    /* 0x000 */ f32 unk_00;
    /* 0x004 */ s32 spin;
    /* 0x008 */ s32 unk_08;
    /* 0x00C */ f32 unk_0C;
    /* 0x010 */ s32 unk_10;
    /* 0x014 */ s32 unk_14;
    /* 0x018 */ s32 unk_18;
    /* 0x01C */ s32 unk_1C;
    /* 0x020 */ s32 unk_20;
    /* 0x024 */ s32 unk_24;
    /* 0x028 */ u8 unk_28[0x2d8];
    /* 0x300 */ s32 params;
};

/* Used by scripted_sequence_controller_update. */
struct ScriptedSequenceControllerVars {
    /* 0x00 */ s32 cuboid_index;
    /* 0x04 */ s32 group;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 unk_18[8];
    /* 0x20 */ s32 cuboid_index2;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 moby_index;
    /* 0x2C */ u8 unk_2C[0x14];
    /* 0x40 */ s32 moby_index2;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
};

/* Used by scripted_sequence_controller_update. */
struct ScriptedSequenceControllerL19Vars {
    /* 0x00 */ u8 unk_00[0x88];
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ u8 unk_8C[4];
    /* 0x90 */ s32 cuboid_index;
    /* 0x94 */ f32 unk_94;
    /* 0x98 */ f32 unk_98;
    /* 0x9C */ u8 unk_9C[4];
    /* 0xA0 */ s32 unk_A0;
};

/* Used by shot_draw. */
struct ShotVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ f32 tex;
    /* 0x18 */ f32 unk_18;
};

/* Used by shot_hit_test and shot_update. */
struct ShotL19Vars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0xc];
    /* 0x1C */ f32 damage;
    /* 0x20 */ struct Moby *unk_20;
    /* 0x24 */ s32 unk_24;
};

/* Used by shuttle_platform_update. */
struct ShuttlePlatformVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ u8 unk_30[0x100];
    /* 0x130 */ s32 unk_130;
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ f32 timer2;
    /* 0x13C */ f32 timer;
    /* 0x140 */ u8 unk_140[4];
    /* 0x144 */ s32 sound;
    /* 0x148 */ u8 unk_148[8];
    /* 0x150 */ vu0_v4 old_pos;
    /* 0x160 */ vu0_v4 unk_160;
};

/* Used by soldier_damage_update, soldier_explode and 10 more. */
struct SoldierVars {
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
    /* 0x0AC */ u8 unk_AC[0xb4];
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ vu0_v4 aim;
    /* 0x230 */ void *target;
    /* 0x234 */ s16 unk_234;
    /* 0x236 */ u8 unk_236[0xa];
    /* 0x240 */ u8 goal[0x80];
    /* 0x2C0 */ u8 layer[0x80];
    /* 0x340 */ vu0_v4 point;
    /* 0x350 */ s32 zone_350;
    /* 0x354 */ f32 scale_354;
    /* 0x358 */ s32 zone_358;
    /* 0x35C */ f32 scale_35C;
    /* 0x360 */ s32 map_path_index;
    /* 0x364 */ s32 map_path_index2;
    /* 0x368 */ s32 point2;
    /* 0x36C */ s32 route;
    /* 0x370 */ s32 unk_370;
    /* 0x374 */ s32 unk_374;
    /* 0x378 */ s16 unk_378;
    /* 0x37A */ s16 unk_37A;
    /* 0x37C */ s32 moby_index;
    /* 0x380 */ s16 current_point;
    /* 0x382 */ s16 unk_382;
    /* 0x384 */ s32 timer_38_c;
    /* 0x388 */ s32 hold_frames;
    /* 0x38C */ s32 timer_38C;
    /* 0x390 */ u8 unk_390[4];
    /* 0x394 */ u16 wait_left;
    /* 0x396 */ s16 shot_count;
    /* 0x398 */ s32 state;
    /* 0x39C */ void *child;
    /* 0x3A0 */ u8 unk_3A0[4];
    /* 0x3A4 */ s16 unk_3A4;
    /* 0x3A6 */ s16 unk_3A6;
    /* 0x3A8 */ s16 unk_3A8;
    /* 0x3AA */ s16 unk_3AA;
    /* 0x3AC */ s16 unk_3AC;
    /* 0x3AE */ s16 unk_3AE;
    /* 0x3B0 */ s16 timer_3B0;
    /* 0x3B2 */ s16 unk_3B2;
    /* 0x3B4 */ u8 unk_3B4[0x1c];
    /* 0x3D0 */ struct JointLayer layer_3D0;
    /* 0x410 */ struct JointLayer layer_410;
    /* 0x450 */ struct SpringJointLayer layer_450;
};

/* Used by teleport_dissolve_update and teleport_pad_update. */
struct TeleportDissolveVars {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[8];
    /* 0x18 */ void *moby;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ f32 angle;
    /* 0x24 */ s32 timer;
    /* 0x28 */ f32 scroll;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 sound_slot;
    /* 0x38 */ s32 unk_38;
};

/* Used by teleport_pad_draw_beams. */
struct TeleportPadDrawBeamsVars {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 scroll;
};

/* Used by thran_skill_point_breakable_update. */
struct ThranVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 timer;
};

/* Used by thran_particle_burst_spray. */
struct ThranParticleBurstSprayVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
};

/* Used by thran_weapon_character_update. */
struct ThranWeaponCharacterVars {
    /* 0x000 */ struct SpringJointLayer layer_0;
    /* 0x080 */ struct SpringJointLayer layer_80;
    /* 0x100 */ vu0_v4 look_target;
    /* 0x110 */ u8 unk_110[4];
    /* 0x114 */ s32 timer_114;
    /* 0x118 */ s32 timer_118;
    /* 0x11C */ s32 timer_11C;
    /* 0x120 */ u8 unk_120[4];
    /* 0x124 */ s32 unk_124;
    /* 0x128 */ s32 cuboid_index;
};

/* Used by triggered_slider_update. */
struct TriggeredSliderVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ u8 unk_30[0x40];
    /* 0x70 */ vu0_v4 home;
    /* 0x80 */ vu0_v4 away;
    /* 0x90 */ s32 start_on;
    /* 0x94 */ s32 move_ticks;
    /* 0x98 */ s32 wanted;
    /* 0x9C */ s32 sound_slot;
    /* 0xA0 */ s32 progress;
    /* 0xA4 */ s32 away_cuboid;
};

/* Used by turret_aim, turret_l19_init and 2 more. */
struct TurretL19Vars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ u8 pulse[7];
    /* 0x077 */ u8 unk_77;
    /* 0x078 */ u8 unk_78[8];
    /* 0x080 */ struct SpringJointLayer layer;
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ s32 unk_104;
    /* 0x108 */ s32 timer2;
    /* 0x10C */ s32 timer;
    /* 0x110 */ s32 unk_110;
    /* 0x114 */ s32 moby_index;
    /* 0x118 */ s32 unk_118;
    /* 0x11C */ s32 unk_11C;
    /* 0x120 */ vu0_v4 target;
    /* 0x130 */ vu0_v4 unk_130;
};

/* Used by turret_update_mount. */
struct TurretUpdateMountVars {
    /* 0x00 */ u8 unk_00[0x2c];
    /* 0x2C */ s32 unk_2C;
};

/* Used by weather_update. */
struct WeatherVars {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ u8 unk_40[8];
    /* 0x48 */ s32 cuboid_index;
};

#endif
