#ifndef PVARS_SHARED_VEHICLES_H
#define PVARS_SHARED_VEHICLES_H

/* Pvars, the own data behind Moby.pvars, of the moby classes in the shared vehicles code.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"
#include "structs/enemy.h"

struct Moby;

/* Used by func_L09_003C7748, hover_vehicle_collide_move and 9 more. */
struct HoverVehicleVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ u8 unk_70[0x160];
    /* 0x1D0 */ s32 unk_1D0;
    /* 0x1D4 */ u8 unk_1D4[0xbc];
    /* 0x290 */ vu0_v4 unk_290;
    /* 0x2A0 */ vu0_v4 unk_2A0;
    /* 0x2B0 */ vu0_v4 unk_2B0;
    /* 0x2C0 */ vu0_v4 unk_2C0;
    /* 0x2D0 */ vu0_v4 unk_2D0;
    /* 0x2E0 */ vu0_v4 unk_2E0;
    /* 0x2F0 */ vu0_v4 unk_2F0;
    /* 0x300 */ f32 position_z;
    /* 0x304 */ f32 unk_304;
    /* 0x308 */ u8 part_slots[0x48];
    /* 0x350 */ s32 unk_350;
    /* 0x354 */ s32 unk_354;
    /* 0x358 */ u8 unk_358[8];
    /* 0x360 */ s32 unk_360;
    /* 0x364 */ s32 unk_364;
    /* 0x368 */ f32 position2_z;
    /* 0x36C */ u8 unk_36C[8];
    /* 0x374 */ s32 unk_374;
    /* 0x378 */ s32 unk_378;
    /* 0x37C */ s16 unk_37C;
    /* 0x37E */ s16 timer_37E;
    /* 0x380 */ u8 joint;
    /* 0x381 */ u8 unk_381;
    /* 0x382 */ u8 unk_382[2];
    /* 0x384 */ void *unk_384;
    /* 0x388 */ s32 unk_388;
    /* 0x38C */ s32 unk_38C;
    /* 0x390 */ f32 unk_390;
    /* 0x394 */ s32 unk_394;
    /* 0x398 */ s32 unk_398;
    /* 0x39C */ s32 unk_39C;
    /* 0x3A0 */ s32 unk_3A0;
    /* 0x3A4 */ s32 unk_3A4;
    /* 0x3A8 */ s32 unk_3A8;
    /* 0x3AC */ s32 unk_3AC;
    /* 0x3B0 */ u8 unk_3B0[8];
    /* 0x3B8 */ s32 unk_3B8;
    /* 0x3BC */ s32 unk_3BC;
    /* 0x3C0 */ vu0_v4 unk_3C0;
    /* 0x3D0 */ u8 unk_3D0[4];
    /* 0x3D4 */ s32 timer;
    /* 0x3D8 */ s32 timer2;
    /* 0x3DC */ s32 unk_3DC;
    /* 0x3E0 */ s32 unk_3E0;
    /* 0x3E4 */ s32 counter;
    /* 0x3E8 */ s32 unk_3E8;
    /* 0x3EC */ s32 cuboid_index;
    /* 0x3F0 */ vu0_v4 unk_3F0;
    /* 0x400 */ u8 unk_400[0x20];
    /* 0x420 */ vu0_v4 unk_420;
    /* 0x430 */ u8 unk_430[0xc];
    /* 0x43C */ s32 zone;
    /* 0x440 */ u8 unk_440[0x290];
    /* 0x6D0 */ void *motion;
    /* 0x6D4 */ u8 unk_6D4[0x3c];
    /* 0x710 */ u16 unk_710;
    /* 0x712 */ u8 unk_712[2];
    /* 0x714 */ u8 touched;
    /* 0x715 */ u8 unk_715[1];
    /* 0x716 */ s16 timer_716;
    /* 0x718 */ u8 unk_718[0x40];
    /* 0x758 */ s32 gunner_index;
    /* 0x75C */ u8 unk_75C[6];
    /* 0x762 */ s16 unk_762;
    /* 0x764 */ u8 unk_764[0x70];
    /* 0x7D4 */ s32 unk_7D4;
};

/* Used by func_L39_0052CF88, vehicle_type0_corner_collide and 4 more. */
struct VehicleType0Vars {
    /* 0x000 */ void *unk_00;
    /* 0x004 */ u8 unk_04[0x2c];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ vu0_v4 cam;
    /* 0x080 */ u8 unk_80[0x30];
    /* 0x0B0 */ f32 rotation_z2;
    /* 0x0B4 */ u8 unk_B4[4];
    /* 0x0B8 */ f32 unk_B8;
    /* 0x0BC */ f32 unk_BC;
    /* 0x0C0 */ u8 unk_C0[0x10];
    /* 0x0D0 */ f32 unk_D0;
    /* 0x0D4 */ u8 unk_D4[4];
    /* 0x0D8 */ f32 unk_D8;
    /* 0x0DC */ u8 unk_DC[0x20];
    /* 0x0FC */ s32 target_moby;
    /* 0x100 */ u8 unk_100[0x10];
    /* 0x110 */ vu0_v4 unk_110;
    /* 0x120 */ f32 unk_120;
    /* 0x124 */ f32 pitch;
    /* 0x128 */ f32 yaw;
    /* 0x12C */ u8 unk_12C[4];
    /* 0x130 */ vu0_v4 unk_130;
    /* 0x140 */ vu0_v4 unk_140;
    /* 0x150 */ s16 unk_150;
    /* 0x152 */ s16 unk_152;
    /* 0x154 */ void *unk_154;
    /* 0x158 */ u8 unk_158[0x28];
    /* 0x180 */ vu0_v4 unk_180;
    /* 0x190 */ f32 unk_190;
    /* 0x194 */ f32 fov;
    /* 0x198 */ u8 unk_198[4];
    /* 0x19C */ s32 player2;
    /* 0x1A0 */ void *passenger;
    /* 0x1A4 */ u8 unk_1A4[4];
    /* 0x1A8 */ s32 controller;
    /* 0x1AC */ u8 unk_1AC[0x3c4];
    /* 0x570 */ u8 unk_570[0x40];
    /* 0x5B0 */ vu0_v4 unk_5B0;
    /* 0x5C0 */ u8 unk_5C0[0x30];
    /* 0x5F0 */ vu0_v4 unk_5F0;
    /* 0x600 */ u8 unk_600[0x20];
    /* 0x620 */ u8 unk_620[0x30];
    /* 0x650 */ u8 unk_650[4];
    /* 0x654 */ u8 unk_654[4];
    /* 0x658 */ u8 unk_658[0x78];
    /* 0x6D0 */ void *vehicle;
    /* 0x6D4 */ u8 unk_6D4[8];
    /* 0x6DC */ f32 unk_6DC;
    /* 0x6E0 */ u8 unk_6E0[0x30];
    /* 0x710 */ u16 unk_710;
    /* 0x712 */ u8 unk_712[2];
    /* 0x714 */ u8 unk_714;
    /* 0x715 */ u8 unk_715;
    /* 0x716 */ s16 timer;
    /* 0x718 */ u8 unk_718[8];
    /* 0x720 */ void *unk_720;
    /* 0x724 */ f32 rotation_z;
    /* 0x728 */ f32 unk_728;
    /* 0x72C */ s32 player;
    /* 0x730 */ s32 frames_left;
    /* 0x734 */ f32 unk_734;
    /* 0x738 */ f32 yaw_diff;
    /* 0x73C */ f32 unk_73C;
    /* 0x740 */ u8 unk_740[8];
    /* 0x748 */ s32 unk_748;
    /* 0x74C */ u8 unk_74C[0x10];
    /* 0x75C */ s32 unk_75C;
    /* 0x760 */ u8 unk_760[0x18];
    /* 0x778 */ s32 unk_778;
    /* 0x77C */ s32 unk_77C;
    /* 0x780 */ s32 unk_780;
    /* 0x784 */ s32 unk_784;
    /* 0x788 */ s32 unk_788;
};

/* Used by hover_ride_activate, hover_ride_bob and 7 more. */
struct HoverRideVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ u8 unk_30[0x40];
    /* 0x070 */ s32 unk_70;
    /* 0x074 */ s32 cuboid_index;
    /* 0x078 */ s32 flag;
    /* 0x07C */ u8 unk_7C[4];
    /* 0x080 */ s32 unk_80;
    /* 0x084 */ s32 unk_84;
    /* 0x088 */ s32 old_mode;
    /* 0x08C */ u8 unk_8C[0xc4];
    /* 0x150 */ f32 phase;
    /* 0x154 */ f32 angle;
    /* 0x158 */ f32 angle2;
    /* 0x15C */ s32 cur;
    /* 0x160 */ s32 spline;
    /* 0x164 */ f32 unk_164;
    /* 0x168 */ s32 unk_168;
    /* 0x16C */ u8 unk_16C[4];
    /* 0x170 */ vu0_v4 unk_170;
    /* 0x180 */ vu0_v4 unk_180;
    /* 0x190 */ vu0_v4 unk_190;
    /* 0x1A0 */ vu0_v4 unk_1A0;
    /* 0x1B0 */ vu0_v4 unk_1B0;
    /* 0x1C0 */ vu0_v4 unk_1C0;
};

/* Used by hover_ride_exhaust and hover_ride_sound_update. */
struct HoverRide2Vars {
    /* 0x000 */ u8 unk_00[0x168];
    /* 0x168 */ f32 unk_168;
    /* 0x16C */ s32 sound_index;
};

/* Used by hover_vehicle_animate, hover_vehicle_bob and 4 more. */
struct HoverVehicle3Vars {
    /* 0x000 */ u8 unk_00[0x1a0];
    /* 0x1A0 */ vu0_v4 quat;
    /* 0x1B0 */ u8 unk_1B0[0x30];
    /* 0x1E0 */ vu0_v4 quat2;
    /* 0x1F0 */ u8 unk_1F0[0xa0];
    /* 0x290 */ vu0_v4 unk_290;
    /* 0x2A0 */ u8 unk_2A0[0x14];
    /* 0x2B4 */ f32 unk_2B4;
    /* 0x2B8 */ u8 unk_2B8[8];
    /* 0x2C0 */ u8 angles[4];
    /* 0x2C4 */ f32 unk_2C4;
    /* 0x2C8 */ f32 pitch;
    /* 0x2CC */ u8 unk_2CC[0x84];
    /* 0x350 */ f32 unk_350;
    /* 0x354 */ u8 unk_354[4];
    /* 0x358 */ f32 unk_358;
    /* 0x35C */ f32 bob;
    /* 0x360 */ u8 unk_360[4];
    /* 0x364 */ u8 unk_364[4];
    /* 0x368 */ f32 position_z;
    /* 0x36C */ u8 unk_36C[0x18];
    /* 0x384 */ void *vehicle;
    /* 0x388 */ f32 unk_388;
    /* 0x38C */ f32 unk_38C;
    /* 0x390 */ f32 unk_390;
    /* 0x394 */ f32 unk_394;
    /* 0x398 */ u8 unk_398[4];
    /* 0x39C */ f32 unk_39C;
    /* 0x3A0 */ u8 unk_3A0[4];
    /* 0x3A4 */ u8 direction[4];
    /* 0x3A8 */ u8 direction2[0x14];
    /* 0x3BC */ s32 unk_3BC;
    /* 0x3C0 */ vu0_v4 unk_3C0;
    /* 0x3D0 */ u8 unk_3D0[0x50];
    /* 0x420 */ vu0_v4 unk_420;
};

/* Used by hover_vehicle_auto_turret_update and hover_vehicle_gunner_anim_update. */
struct HoverVehicle2Vars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ u8 unk_34[0x53c];
    /* 0x570 */ u8 unk_570[0x1a6];
    /* 0x716 */ s16 timer;
    /* 0x718 */ u8 unk_718[0xc];
    /* 0x724 */ f32 yaw;
    /* 0x728 */ u8 unk_728[0x30];
    /* 0x758 */ s32 unk_758;
    /* 0x75C */ void *far_target;
    /* 0x760 */ s16 unk_760;
    /* 0x762 */ s16 unk_762;
    /* 0x764 */ f32 unk_764;
    /* 0x768 */ u8 unk_768[4];
    /* 0x76C */ u8 unk_76C[4];
    /* 0x770 */ f32 unk_770;
    /* 0x774 */ u8 unk_774[0x1a];
    /* 0x78E */ s16 unk_78E;
    /* 0x790 */ u8 unk_790[0x1c];
    /* 0x7AC */ s16 unk_7AC;
    /* 0x7AE */ u8 unk_7AE;
    /* 0x7AF */ u8 unk_7AF;
};

/* Used by hover_vehicle_reset. */
struct HoverVehicleResetVars {
    /* 0x000 */ u8 unk_00[0x620];
    /* 0x620 */ vu0_v4 unk_620;
    /* 0x630 */ vu0_v4 unk_630;
    /* 0x640 */ vu0_v4 unk_640;
    /* 0x650 */ vu0_v4 unk_650;
    /* 0x660 */ u8 unk_660[0x40];
    /* 0x6A0 */ vu0_v4 unk_6A0;
    /* 0x6B0 */ u8 unk_6B0[0x20];
    /* 0x6D0 */ void *motion;
    /* 0x6D4 */ s32 unk_6D4;
    /* 0x6D8 */ f32 unk_6D8;
    /* 0x6DC */ s32 unk_6DC;
    /* 0x6E0 */ s32 unk_6E0;
    /* 0x6E4 */ u8 unk_6E4[4];
    /* 0x6E8 */ s32 unk_6E8;
    /* 0x6EC */ u8 unk_6EC[4];
    /* 0x6F0 */ f32 unk_6F0;
    /* 0x6F4 */ f32 unk_6F4;
    /* 0x6F8 */ s32 unk_6F8;
    /* 0x6FC */ u8 unk_6FC[4];
    /* 0x700 */ f32 unk_700;
    /* 0x704 */ s32 unk_704;
    /* 0x708 */ s32 unk_708;
    /* 0x70C */ s32 unk_70C;
    /* 0x710 */ u16 unk_710;
    /* 0x712 */ u8 unk_712[1];
    /* 0x713 */ u8 unk_713;
    /* 0x714 */ u8 unk_714;
    /* 0x715 */ u8 unk_715[3];
    /* 0x718 */ s16 unk_718;
    /* 0x71A */ s16 unk_71A;
    /* 0x71C */ s16 unk_71C;
    /* 0x71E */ s16 unk_71E;
    /* 0x720 */ void *handling;
    /* 0x724 */ f32 unk_724;
    /* 0x728 */ s32 unk_728;
    /* 0x72C */ s32 unk_72C;
    /* 0x730 */ s32 unk_730;
    /* 0x734 */ u8 unk_734[0x18];
    /* 0x74C */ f32 unk_74C;
    /* 0x750 */ f32 unk_750;
    /* 0x754 */ u8 unk_754[0x50];
    /* 0x7A4 */ s32 unk_7A4;
    /* 0x7A8 */ s32 unk_7A8;
};

/* Used by linked_vehicle_flags_update. */
struct LinkedVehicleFlagsVars {
    /* 0x00 */ s32 target_index_0;
    /* 0x04 */ s32 target_index_4;
    /* 0x08 */ s32 target_index_8;
    /* 0x0C */ s16 state;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ u8 unk_10[1];
};

/* Used by ship_update. */
struct ShipVars {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ u8 unk_0E;
};

/* Used by shock_droid_draw_sprite. */
struct ShockDroidDrawSpriteVars {
    /* 0x000 */ u8 unk_00[0x250];
    /* 0x250 */ vu0_v4 unk_250;
};

/* Used by shock_droid_net_think. */
struct ShockDroidNetThinkVars {
    /* 0x000 */ u8 unk_00[0x1f0];
    /* 0x1F0 */ vu0_v4 unk_1F0;
    /* 0x200 */ u8 unk_200[0x20];
    /* 0x220 */ vu0_v4 unk_220;
    /* 0x230 */ u8 unk_230[0x74];
    /* 0x2A4 */ s32 step;
    /* 0x2A8 */ s32 counter;
    /* 0x2AC */ s32 unk_2AC;
    /* 0x2B0 */ u8 unk_2B0[0x10];
    /* 0x2C0 */ s32 target;
    /* 0x2C4 */ s32 unk_2C4;
};

/* Used by vehicle_align_to_up. */
struct VehicleAlignToUpVars {
    /* 0x000 */ u8 unk_00[0x2d0];
    /* 0x2D0 */ u8 unk_2D0[0xc];
    /* 0x2DC */ s32 unk_2DC;
    /* 0x2E0 */ vu0_v4 unk_2E0;
    /* 0x2F0 */ vu0_v4 unk_2F0;
    /* 0x300 */ u8 unk_300[0xc0];
    /* 0x3C0 */ vu0_v4 unk_3C0;
};

/* Used by vehicle_animate_parts, vehicle_drift_update and 5 more. */
struct VehicleVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[2];
    /* 0x038 */ u8 unk_38;
    /* 0x039 */ u8 unk_39[5];
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 unk_3F[0x19];
    /* 0x058 */ u8 unk_58;
    /* 0x059 */ u8 unk_59[1];
    /* 0x05A */ u8 unk_5A;
    /* 0x05B */ u8 unk_5B[7];
    /* 0x062 */ u8 unk_62;
    /* 0x063 */ u8 unk_63[0x1d];
    /* 0x080 */ s32 unk_80;
    /* 0x084 */ u8 unk_84[0xa];
    /* 0x08E */ u8 unk_8E;
    /* 0x08F */ u8 unk_8F;
    /* 0x090 */ u8 unk_90[0x10];
    /* 0x0A0 */ u8 unk_A0[0x40];
    /* 0x0E0 */ u8 unk_E0[0x40];
    /* 0x120 */ u8 unk_120[0x40];
    /* 0x160 */ u8 unk_160[0x40];
    /* 0x1A0 */ vu0_v4 quat;
    /* 0x1B0 */ u8 unk_1B0[0x30];
    /* 0x1E0 */ vu0_v4 quat2;
    /* 0x1F0 */ u8 unk_1F0[0xa0];
    /* 0x290 */ vu0_v4 unk_290;
    /* 0x2A0 */ vu0_v4 unk_2A0;
    /* 0x2B0 */ vu0_v4 unk_2B0;
    /* 0x2C0 */ vu0_v4 angles;
    /* 0x2D0 */ vu0_v4 unk_2D0;
    /* 0x2E0 */ vu0_v4 unk_2E0;
    /* 0x2F0 */ vu0_v4 unk_2F0;
    /* 0x300 */ u8 unk_300[0x50];
    /* 0x350 */ f32 unk_350;
    /* 0x354 */ s32 unk_354;
    /* 0x358 */ u8 unk_358[8];
    /* 0x360 */ f32 unk_360;
    /* 0x364 */ f32 unk_364;
    /* 0x368 */ f32 position_z;
    /* 0x36C */ u8 unk_36C[4];
    /* 0x370 */ s32 group;
    /* 0x374 */ s32 unk_374;
    /* 0x378 */ s32 unk_378;
    /* 0x37C */ s16 unk_37C;
    /* 0x37E */ s16 timer_37E;
    /* 0x380 */ u8 joint;
    /* 0x381 */ u8 unk_381;
    /* 0x382 */ u8 unk_382;
    /* 0x383 */ u8 unk_383[1];
    /* 0x384 */ s32 unk_384;
    /* 0x388 */ f32 unk_388;
    /* 0x38C */ f32 unk_38C;
    /* 0x390 */ f32 unk_390;
    /* 0x394 */ f32 unk_394;
    /* 0x398 */ f32 unk_398;
    /* 0x39C */ f32 unk_39C;
    /* 0x3A0 */ f32 unk_3A0;
    /* 0x3A4 */ f32 direction_3A4;
    /* 0x3A8 */ f32 direction_3A8;
    /* 0x3AC */ s32 unk_3AC;
    /* 0x3B0 */ u8 unk_3B0[8];
    /* 0x3B8 */ s32 unk_3B8;
    /* 0x3BC */ s32 unk_3BC;
    /* 0x3C0 */ vu0_v4 unk_3C0;
    /* 0x3D0 */ u8 unk_3D0[4];
    /* 0x3D4 */ s32 count;
    /* 0x3D8 */ s32 timer_3D8;
    /* 0x3DC */ s32 unk_3DC;
    /* 0x3E0 */ s32 unk_3E0;
    /* 0x3E4 */ s32 unk_3E4;
    /* 0x3E8 */ s32 unk_3E8;
    /* 0x3EC */ u8 unk_3EC[4];
    /* 0x3F0 */ vu0_v4 unk_3F0;
    /* 0x400 */ vu0_v4 unk_400;
    /* 0x410 */ vu0_v4 unk_410;
    /* 0x420 */ vu0_v4 unk_420;
    /* 0x430 */ s8 unk_430;
    /* 0x431 */ s8 unk_431;
    /* 0x432 */ s8 unk_432;
    /* 0x433 */ s8 unk_433;
    /* 0x434 */ s32 unk_434;
    /* 0x438 */ s32 unk_438;
    /* 0x43C */ u8 unk_43C[4];
    /* 0x440 */ u8 unk_440;
    /* 0x441 */ u8 unk_441[3];
    /* 0x444 */ f32 unk_444;
    /* 0x448 */ s32 timer_448;
};

/* Used by vehicle_apply_settings. */
struct VehicleApplySettingsVars {
    /* 0x000 */ u8 unk_00[0x300];
    /* 0x300 */ f32 unk_300;
    /* 0x304 */ f32 unk_304;
    /* 0x308 */ u8 unk_308[0x134];
    /* 0x43C */ s32 unk_43C;
    /* 0x440 */ u8 unk_440;
    /* 0x441 */ u8 unk_441[3];
    /* 0x444 */ f32 mount_distance;
};

/* Used by vehicle_bullet_spawn. */
struct VehicleBulletVars {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ f32 phase;
    /* 0x14 */ s32 ticks;
    /* 0x18 */ s32 owner;
    /* 0x1C */ f32 damage;
    /* 0x20 */ s32 flags;
    /* 0x24 */ u8 unk_24[4];
    /* 0x28 */ s32 unk_28;
};

/* Used by vehicle_camera_aim, vehicle_camera_init and vehicle_camera_move. */
struct VehicleCamera2Vars {
    /* 0x000 */ u8 unk_00[0x2d0];
    /* 0x2D0 */ vu0_v4 unk_2D0;
    /* 0x2E0 */ vu0_v4 unk_2E0;
    /* 0x2F0 */ u8 unk_2F0[0x60];
    /* 0x350 */ f32 tilt;
    /* 0x354 */ u8 unk_354[0x68];
    /* 0x3BC */ s32 unk_3BC;
    /* 0x3C0 */ vu0_v4 dir;
    /* 0x3D0 */ u8 unk_3D0[0x300];
    /* 0x6D0 */ void *motion;
    /* 0x6D4 */ u8 unk_6D4[0x3f];
    /* 0x713 */ u8 unk_713;
};

/* Used by vehicle_drive_update. */
struct VehicleDriveVars {
    /* 0x000 */ u8 unk_00[0x290];
    /* 0x290 */ vu0_v4 vel;
    /* 0x2A0 */ u8 direction[4];
    /* 0x2A4 */ u8 direction2[4];
    /* 0x2A8 */ f32 angle;
    /* 0x2AC */ u8 unk_2AC[4];
    /* 0x2B0 */ f32 unk_2B0;
    /* 0x2B4 */ f32 angle2;
    /* 0x2B8 */ u8 unk_2B8[0x18];
    /* 0x2D0 */ u8 unk_2D0[0x10];
    /* 0x2E0 */ u8 unk_2E0[0x10];
    /* 0x2F0 */ u8 axis[0x60];
    /* 0x350 */ f32 rotation_y;
    /* 0x354 */ u8 unk_354[0x3c];
    /* 0x390 */ f32 unk_390;
    /* 0x394 */ f32 unk_394;
    /* 0x398 */ u8 unk_398[4];
    /* 0x39C */ f32 unk_39C;
    /* 0x3A0 */ u8 unk_3A0[0x1c];
    /* 0x3BC */ s32 unk_3BC;
};

/* Used by vehicle_explode. */
struct VehicleExplodeVars {
    /* 0x000 */ u8 unk_00[0x290];
    /* 0x290 */ vu0_v4 unk_290;
};

/* Used by vehicle_hover_bob. */
struct VehicleHoverBobVars {
    /* 0x000 */ u8 unk_00[0x358];
    /* 0x358 */ f32 phase;
    /* 0x35C */ f32 bob;
    /* 0x360 */ u8 unk_360[4];
    /* 0x364 */ u8 unk_364[4];
    /* 0x368 */ f32 unk_368;
    /* 0x36C */ u8 unk_36C[0x50];
    /* 0x3BC */ s32 unk_3BC;
    /* 0x3C0 */ vu0_v4 unk_3C0;
    /* 0x3D0 */ u8 unk_3D0[0x50];
    /* 0x420 */ vu0_v4 unk_420;
};

/* Used by vehicle_move_and_collide. */
struct VehicleMoveAndCollideVars {
    /* 0x000 */ u8 unk_00[0x290];
    /* 0x290 */ vu0_v4 unk_290;
    /* 0x2A0 */ u8 unk_2A0[0x30];
    /* 0x2D0 */ vu0_v4 unk_2D0;
    /* 0x2E0 */ u8 unk_2E0[0x20];
    /* 0x300 */ f32 position_z;
    /* 0x304 */ f32 scale;
    /* 0x308 */ u8 unk_308[0x60];
    /* 0x368 */ f32 position2_z;
    /* 0x36C */ u8 unk_36C[0x50];
    /* 0x3BC */ s32 unk_3BC;
    /* 0x3C0 */ vu0_v4 radial;
    /* 0x3D0 */ u8 unk_3D0[0x1c];
    /* 0x3EC */ s32 cuboid_index;
    /* 0x3F0 */ vu0_v4 unk_3F0;
    /* 0x400 */ u8 unk_400[0x20];
    /* 0x420 */ vu0_v4 unk_420;
    /* 0x430 */ u8 unk_430[0xc];
    /* 0x43C */ s32 zone;
};

/* Used by vehicle_pad_update. */
struct VehiclePadVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x18];
    /* 0x1C */ s32 vehicle_index;
};

/* Used by vehicle_restore_position. */
struct VehicleRestorePositionVars {
    /* 0x000 */ u8 unk_00[0x368];
    /* 0x368 */ f32 position_z;
    /* 0x36C */ u8 unk_36C[0x50];
    /* 0x3BC */ s32 unk_3BC;
    /* 0x3C0 */ u8 unk_3C0[0x60];
    /* 0x420 */ vu0_v4 unk_420;
};

/* Used by vehicle_type0_reset. */
struct VehicleType0ResetVars {
    /* 0x000 */ u8 unk_00[0x2b0];
    /* 0x2B0 */ u8 unk_2B0[0x100];
    /* 0x3B0 */ u8 unk_3B0[0x270];
    /* 0x620 */ vu0_v4 unk_620;
    /* 0x630 */ vu0_v4 unk_630;
    /* 0x640 */ vu0_v4 unk_640;
    /* 0x650 */ vu0_v4 unk_650;
    /* 0x660 */ u8 unk_660[0x40];
    /* 0x6A0 */ vu0_v4 unk_6A0;
    /* 0x6B0 */ u8 unk_6B0[0x20];
    /* 0x6D0 */ void *vehicle;
    /* 0x6D4 */ s32 unk_6D4;
    /* 0x6D8 */ f32 unk_6D8;
    /* 0x6DC */ s32 unk_6DC;
    /* 0x6E0 */ s32 unk_6E0;
    /* 0x6E4 */ u8 unk_6E4[4];
    /* 0x6E8 */ s32 unk_6E8;
    /* 0x6EC */ u8 unk_6EC[4];
    /* 0x6F0 */ f32 unk_6F0;
    /* 0x6F4 */ s32 unk_6F4;
    /* 0x6F8 */ s32 unk_6F8;
    /* 0x6FC */ u8 unk_6FC[4];
    /* 0x700 */ f32 unk_700;
    /* 0x704 */ s32 unk_704;
    /* 0x708 */ s32 unk_708;
    /* 0x70C */ s32 unk_70C;
    /* 0x710 */ s16 unk_710;
    /* 0x712 */ u8 unk_712[1];
    /* 0x713 */ u8 unk_713;
    /* 0x714 */ u8 unk_714;
    /* 0x715 */ u8 unk_715[3];
    /* 0x718 */ s16 unk_718;
    /* 0x71A */ s16 unk_71A;
    /* 0x71C */ s16 unk_71C;
    /* 0x71E */ s16 unk_71E;
    /* 0x720 */ void *handling;
    /* 0x724 */ f32 unk_724;
    /* 0x728 */ s32 unk_728;
    /* 0x72C */ s32 unk_72C;
    /* 0x730 */ s32 unk_730;
    /* 0x734 */ u8 unk_734[0x18];
    /* 0x74C */ f32 unk_74C;
    /* 0x750 */ s32 unk_750;
    /* 0x754 */ u8 unk_754[0x50];
    /* 0x7A4 */ s32 unk_7A4;
    /* 0x7A8 */ s32 unk_7A8;
};

/* Used by vehicle_type3_aim_and_fire, vehicle_type3_draw_target and 3 more. */
struct VehicleType3Vars {
    /* 0x000 */ void *unk_00;
    /* 0x004 */ u8 unk_04[0x2c];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ u8 unk_70[0x10];
    /* 0x080 */ u8 unk_80[0x40];
    /* 0x0C0 */ u8 unk_C0[0x30];
    /* 0x0F0 */ vu0_v4 unk_F0;
    /* 0x100 */ vu0_v4 unk_100;
    /* 0x110 */ u8 unk_110[0x10];
    /* 0x120 */ u8 unk_120[0x10];
    /* 0x130 */ u8 unk_130[0x14];
    /* 0x144 */ f32 position_z;
    /* 0x148 */ u8 rate[8];
    /* 0x150 */ f32 angle;
    /* 0x154 */ f32 angle2;
    /* 0x158 */ u8 unk_158[8];
    /* 0x160 */ void *vehicle;
    /* 0x164 */ s32 unk_164;
    /* 0x168 */ s32 timer;
    /* 0x16C */ s32 unk_16C;
};

/* Used by vehicle_type3_reset. */
struct VehicleType3ResetVars {
    /* 0x000 */ u8 unk_00[0x100];
    /* 0x100 */ vu0_v4 unk_100;
    /* 0x110 */ vu0_v4 unk_110;
    /* 0x120 */ u8 unk_120[0x20];
    /* 0x140 */ s32 unk_140;
    /* 0x144 */ s32 unk_144;
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ f32 unk_14C;
    /* 0x150 */ s32 unk_150;
    /* 0x154 */ s32 unk_154;
    /* 0x158 */ s32 unk_158;
    /* 0x15C */ s32 unk_15C;
    /* 0x160 */ void *vehicle;
    /* 0x164 */ s32 target;
    /* 0x168 */ s32 fire_cooldown;
};

/* Used by water_plane_draw and water_plane_update. */
struct WaterPlaneVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ s32 near_color;
    /* 0x10 */ s32 far_color;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 tile_size;
    /* 0x1C */ s32 texture_base;
    /* 0x20 */ f32 min_camera_z;
    /* 0x24 */ u8 unk_24[4];
    /* 0x28 */ f32 strip_offset;
    /* 0x2C */ u8 unk_2C[4];
    /* 0x30 */ s32 plane_id;
    /* 0x34 */ f32 bob_amplitude;
    /* 0x38 */ s32 use_third_list;
};

#endif
