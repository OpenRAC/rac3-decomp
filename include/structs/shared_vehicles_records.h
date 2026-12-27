#ifndef STRUCTS_SHARED_VEHICLES_RECORDS_H
#define STRUCTS_SHARED_VEHICLES_RECORDS_H

/* Records that the shared vehicles code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by depth and hover_vehicle_suspension_update. */
struct HoverVehicleSuspensionRecord {
    /* 0x000 */ u8 unk_00[0x6a0];
    /* 0x6A0 */ vu0_v4 unk_6A0;
    /* 0x6B0 */ u8 unk_6B0[0x20];
    /* 0x6D0 */ void *motion;
    /* 0x6D4 */ u8 unk_6D4[0x3c];
    /* 0x710 */ u16 unk_710;
    /* 0x712 */ u8 unk_712[1];
    /* 0x713 */ u8 was;
    /* 0x714 */ u8 unk_714[1];
    /* 0x715 */ u8 unk_715;
    /* 0x716 */ u8 unk_716[4];
    /* 0x71A */ s16 unk_71A;
    /* 0x71C */ u8 unk_71C[0x38];
    /* 0x754 */ s16 unk_754;
    /* 0x756 */ u8 unk_756[0x4e];
    /* 0x7A4 */ f32 unk_7A4;
    /* 0x7A8 */ s32 unk_7A8;
};

/* Used by func_L39_0052CF88, vehicle_type0_corner_collide and 3 more. */
struct VehicleType0Record2 {
    /* 0x000 */ u8 unk_00[0xb0];
    /* 0x0B0 */ vu0_v4 position;
    /* 0x0C0 */ u8 unk_C0[0xf0];
    /* 0x1B0 */ u8 unk_1B0[0x40];
    /* 0x1F0 */ vu0_v4 unk_1F0;
    /* 0x200 */ f32 rate_200;
    /* 0x204 */ f32 rate_204;
    /* 0x208 */ f32 target;
    /* 0x20C */ u8 unk_20C[4];
    /* 0x210 */ vu0_v4 unk_210;
    /* 0x220 */ vu0_v4 unk_220;
    /* 0x230 */ u8 unk_230[0x40];
    /* 0x270 */ u8 push[0x60];
    /* 0x2D0 */ void *vehicle_moby;
    /* 0x2D4 */ u8 unk_2D4[4];
    /* 0x2D8 */ void *driver;
    /* 0x2DC */ void *passenger;
    /* 0x2E0 */ u8 unk_2E0[0x18];
    /* 0x2F8 */ s32 unk_2F8;
    /* 0x2FC */ u8 unk_2FC[2];
    /* 0x2FE */ u8 unk_2FE;
    /* 0x2FF */ u8 unk_2FF;
    /* 0x300 */ u8 unk_300[8];
    /* 0x308 */ f32 unk_308;
    /* 0x30C */ u8 unk_30C[4];
    /* 0x310 */ f32 speed;
};

/* Used by func_L39_0052CF88, hover_vehicle_collide_move and 7 more. */
struct VehicleRecord {
    /* 0x0000 */ s32 shooter;
    /* 0x0004 */ u8 unk_04[0x31c];
    /* 0x0320 */ s16 unk_320;
    /* 0x0322 */ u8 unk_322[0xf60];
    /* 0x1282 */ u16 unk_1282;
    /* 0x1284 */ u8 unk_1284[0x790];
    /* 0x1A14 */ u8 unk_1A14;
    /* 0x1A15 */ u8 unk_1A15[0xab4];
    /* 0x24C9 */ u8 player;
    /* 0x24CA */ u8 unk_24CA[0x66];
    /* 0x2530 */ void *camera;
    /* 0x2534 */ void *unk_2534;
    /* 0x2538 */ u8 unk_2538[0xc];
    /* 0x2544 */ s32 controller;
    /* 0x2548 */ u8 unk_2548[0x10];
    /* 0x2558 */ void *unk_2558;
    /* 0x255C */ u8 unk_255C[0x27d4];
    /* 0x4D30 */ vu0_v4 unk_4D30;
    /* 0x4D40 */ u8 unk_4D40[0x28];
    /* 0x4D68 */ f32 target;
};

/* In sound_stream_state. Used by hero_slide_to_target_update, item_l05_pickup_update and 6 more. */
struct SoundStreamState2 {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 unk_28[0x44];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ u8 unk_70[6];
    /* 0x76 */ u16 unk_76;
    /* 0x78 */ u8 unk_78[0x1c];
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ s16 unk_98;
    /* 0x9A */ u8 unk_9A[4];
    /* 0x9E */ u16 unk_9E;
};

/* Used by hover_ride_bob_us. */
struct HoverRideBobRecord {
    /* 0x000 */ u8 unk_00[0x150];
    /* 0x150 */ f32 angle;
    /* 0x154 */ f32 angle2;
    /* 0x158 */ f32 angle3;
};

/* Used by hover_ride_go_to_stop. */
struct HoverRideGoPoints {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
};

/* Used by hover_vehicle_corner_collide, hover_vehicle_dismount_hero and
   hover_vehicle_driver_fire. */
struct HoverVehicleMotion2 {
    /* 0x000 */ u8 unk_00[0xc0];
    /* 0x0C0 */ vu0_v4 unk_C0;
    /* 0x0D0 */ u8 unk_D0[0x58];
    /* 0x128 */ s16 unk_128;
    /* 0x12A */ u8 unk_12A[0xe];
    /* 0x138 */ f32 length;
};

/* Used by hover_vehicle_flame_puff. */
struct HoverVehicleFlameParticle {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[5];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 unk_0A;
};

/* Used by hover_vehicle_flame_puff. */
struct HoverVehicleFlameParticleData {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ f32 unk_1C;
};

/* Used by hover_vehicle_gunner_anim_update_us. */
struct HoverVehicleGunnerRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[0x13];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x12];
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ u8 unk_4C[0x14];
    /* 0x60 */ u8 unk_60;
    /* 0x61 */ u8 unk_61[0x35];
    /* 0x96 */ u16 counter;
    /* 0x98 */ s32 unk_98;
};

/* Used by hover_vehicle_init_pvars. */
struct HoverVehicleInitRecord {
    /* 0x000 */ u8 unk_00[0x91];
    /* 0x091 */ u8 unk_91;
    /* 0x092 */ u8 unk_92[0x7f];
    /* 0x111 */ u8 unk_111;
    /* 0x112 */ u8 unk_112[0x7f];
    /* 0x191 */ u8 unk_191;
};

/* Used by hover_vehicle_smoke_puff. */
struct HoverVehicleSmokeParticle {
    /* 0x00 */ u8 unk_00[3];
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[5];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 unk_0A;
};

/* Used by hover_vehicle_smoke_puff. */
struct HoverVehicleSmokeParticleData {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ f32 unk_1C;
};

/* Used by hover_vehicle_splash_spawn. */
struct HoverVehicleSplashRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
};

/* Used by hover_vehicle_sprung_pod_pose. */
struct HoverVehicleSprungRecord {
    /* 0x000 */ u8 unk_00[0x200];
    /* 0x200 */ f32 unk_200;
    /* 0x204 */ f32 unk_204;
    /* 0x208 */ f32 unk_208;
};

/* Used by hover_vehicle_suspension_update. */
struct HoverVehicleSuspensionMotion {
    /* 0x000 */ u8 unk_00[0xc0];
    /* 0x0C0 */ u8 push[0x20];
    /* 0x0E0 */ vu0_v4 position;
    /* 0x0F0 */ vu0_v4 rotation;
    /* 0x100 */ struct Moby *vehicle;
    /* 0x104 */ u8 unk_104[0x24];
    /* 0x128 */ s16 unk_128;
    /* 0x12A */ s16 unk_12A;
    /* 0x12C */ u8 unk_12C[4];
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ u8 unk_134[4];
    /* 0x138 */ f32 unk_138;
};

/* Used by hover_vehicle_suspension_update_us. */
struct HoverVehicleSuspensionBody {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 position;
    /* 0x20 */ u8 unk_20[0xa0];
    /* 0xC0 */ u8 unk_C0[0x30];
    /* 0xF0 */ vu0_v4 rotation;
};

/* Used by hover_vehicle_sync. */
struct HoverVehicleSyncRecord {
    /* 0x000 */ u8 unk_00[0xb0];
    /* 0x0B0 */ vu0_v4 unk_B0;
    /* 0x0C0 */ u8 unk_C0[0x130];
    /* 0x1F0 */ vu0_v4 unk_1F0;
    /* 0x200 */ f32 rate_200;
    /* 0x204 */ f32 rate_204;
    /* 0x208 */ f32 target;
    /* 0x20C */ u8 unk_20C[0x64];
    /* 0x270 */ vu0_v4 unk_270;
    /* 0x280 */ u8 direction[4];
    /* 0x284 */ u8 direction2[4];
    /* 0x288 */ u8 direction3[0x50];
    /* 0x2D8 */ void *driver;
    /* 0x2DC */ u8 unk_2DC[0x1c];
    /* 0x2F8 */ s32 unk_2F8;
    /* 0x2FC */ u8 unk_2FC[0x14];
    /* 0x310 */ f32 length;
};

/* Used by hover_vehicle_sync. */
struct HoverVehicleSyncDriver {
    /* 0x0000 */ u8 unk_00[0x1a14];
    /* 0x1A14 */ u8 unk_1A14;
    /* 0x1A15 */ u8 unk_1A15[0xb43];
    /* 0x2558 */ void *unk_2558;
    /* 0x255C */ u8 unk_255C[0x27d4];
    /* 0x4D30 */ vu0_v4 unk_4D30;
    /* 0x4D40 */ u8 unk_4D40[0x28];
    /* 0x4D68 */ f32 target;
};

/* Used by linked_vehicle_flags_update. */
struct LinkedVehicleFlagsTargetVars {
    /* 0x000 */ u8 unk_00[0x290];
    /* 0x290 */ vu0_v4 unk_290;
    /* 0x2A0 */ u8 unk_2A0[0x50];
    /* 0x2F0 */ s32 unk_2F0;
    /* 0x2F4 */ u8 unk_2F4[4];
    /* 0x2F8 */ u32 unk_2F8;
};

/* Used by ship_effects_draw, ship_engine_flames_draw and ship_exhaust_draw. */
struct ShipRecord {
    /* 0x00 */ u8 unk_00[0xc8];
    /* 0xC8 */ f32 unk_C8;
};

/* Used by ship_effects_draw, ship_engine_flames_draw and ship_exhaust_draw. */
struct ShipRecord2 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x48];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ u8 unk_6C[0x54];
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ vu0_v4 unk_D0;
    /* 0xE0 */ vu0_v4 unk_E0;
};

/* Used by ship_flight_step. */
struct ShipFlightStepCuboid {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ vu0_v4 unk_70;
};

/* Used by ship_ramp_open. */
struct ShipRampOpenRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0xa0];
    /* 0xC0 */ vu0_v4 unk_C0;
    /* 0xD0 */ u8 unk_D0[0x10];
    /* 0xE0 */ vu0_v4 unk_E0;
    /* 0xF0 */ vu0_v4 rotation;
};

/* Used by ship_sequence_update. */
struct ShipSequenceKey {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ f32 rotation_x;
};

/* Used by ship_shadow_draw. */
struct ShipShadowRecord {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 unk_20[0xa0];
    /* 0xC0 */ vu0_v4 unk_C0;
};

/* Used by unit_take_damage. */
struct UnitTakeParams {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 unk_11[0x33];
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ u8 unk_48[0x10];
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ u8 unk_5C[0x14];
    /* 0x70 */ s16 unk_70;
    /* 0x72 */ u8 unk_72[5];
    /* 0x77 */ u8 unk_77;
    /* 0x78 */ u8 unk_78[0x30];
    /* 0xA8 */ f32 unk_A8;
};

/* Used by vehicle_apply_settings. */
struct VehicleApplySettingsSourceVars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 unk_10[0xc];
    /* 0x1C */ u8 unk_1C;
    /* 0x1D */ u8 unk_1D[0xf];
    /* 0x2C */ s32 group;
    /* 0x30 */ u8 unk_30[0x30];
    /* 0x60 */ f32 mount_distance;
    /* 0x64 */ u8 unk_64[4];
    /* 0x68 */ s32 unk_68;
};

/* Used by vehicle_bullet_trail. */
struct VehicleBulletTrailRecord {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[0x28];
    /* 0x2C */ f32 unk_2C;
};

/* Used by vehicle_camera_enter, vehicle_camera_init and vehicle_camera_move. */
struct VehicleCameraRecord {
    /* 0x00 */ vu0_v4 camera;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ vu0_v4 prev_pos;
    /* 0x40 */ u8 unk_40[0x30];
    /* 0x70 */ void *cam_data;
    /* 0x74 */ u8 unk_74[0xa];
    /* 0x7E */ s16 unk_7E;
    /* 0x80 */ u8 unk_80[0x4];
    /* 0x84 */ s16 unk_84;
    /* 0x86 */ u8 unk_86[0xe];
    /* 0x94 */ s32 player;
};

/* Used by vehicle_camera_exit. */
struct VehicleCameraExitView {
    /* 0x000 */ u8 unk_00[0x24c];
    /* 0x24C */ s32 unk_24C;
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ u8 unk_254[0x4f];
    /* 0x2A3 */ u8 unk_2A3;
    /* 0x2A4 */ u8 unk_2A4[0x14];
    /* 0x2B8 */ f32 unk_2B8;
    /* 0x2BC */ u8 unk_2BC[0xc];
    /* 0x2C8 */ f32 unk_2C8;
};

/* Used by vehicle_camera_exit. */
struct VehicleCameraExitRecord {
    /* 0x00 */ u8 unk_00[0x7e];
    /* 0x7E */ s16 unk_7E;
    /* 0x80 */ u8 unk_80[4];
    /* 0x84 */ s16 unk_84;
    /* 0x86 */ u8 unk_86[0xe];
    /* 0x94 */ s32 player;
};

/* Used by vehicle_camera_init. */
struct VehicleCameraOffset {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ f32 length;
};

/* Used by vehicle_camera_init. */
struct VehicleCameraCamData {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ vu0_v4 offset;
    /* 0x80 */ u8 unk_80[0x14];
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ s32 unk_98;
};

/* Used by vehicle_camera_move. */
struct VehicleCameraMotion {
    /* 0x000 */ u8 unk_00[0x124];
    /* 0x124 */ s16 unk_124;
    /* 0x126 */ u8 unk_126[2];
    /* 0x128 */ s16 unk_128;
    /* 0x12A */ u8 unk_12A[0xe];
    /* 0x138 */ f32 unk_138;
};

/* Used by vehicle_remove_driver_us. */
struct VehicleRemoveDriverRecord {
    /* 0x0000 */ u8 unk_00[0x14];
    /* 0x0014 */ void *unk_14;
    /* 0x0018 */ u8 unk_18[0x88];
    /* 0x00A0 */ vu0_v4 unk_A0;
    /* 0x00B0 */ s32 unk_B0;
    /* 0x00B4 */ s32 unk_B4;
    /* 0x00B8 */ u8 unk_B8[0x2a8];
    /* 0x0360 */ s32 ground_frames;
    /* 0x0364 */ u8 unk_364[0xe1c];
    /* 0x1180 */ vu0_v4 unk_1180;
    /* 0x1190 */ u8 unk_1190[0x19c];
    /* 0x132C */ f32 unk_132C;
    /* 0x1330 */ u8 unk_1330[0x6da];
    /* 0x1A0A */ u8 saved;
    /* 0x1A0B */ u8 unk_1A0B[9];
    /* 0x1A14 */ u8 unk_1A14;
    /* 0x1A15 */ u8 unk_1A15[0xb13];
    /* 0x2528 */ s32 unk_2528;
    /* 0x252C */ u8 unk_252C[0x18];
    /* 0x2544 */ s32 unk_2544;
    /* 0x2548 */ u8 unk_2548[4];
    /* 0x254C */ s32 seat_state;
    /* 0x2550 */ u8 unk_2550[0x28];
    /* 0x2578 */ void *unk_2578;
};

/* Used by vehicle_remove_gunner. */
struct VehicleRemoveGunnerRatchet {
    /* 0x0000 */ u8 unk_00[0x14];
    /* 0x0014 */ void *unk_14;
    /* 0x0018 */ u8 unk_18[0x88];
    /* 0x00A0 */ vu0_v4 unk_A0;
    /* 0x00B0 */ u8 unk_B0[0x2b0];
    /* 0x0360 */ s32 ground_frames;
    /* 0x0364 */ u8 unk_364[0xe1c];
    /* 0x1180 */ vu0_v4 unk_1180;
    /* 0x1190 */ u8 unk_1190[0x19c];
    /* 0x132C */ f32 unk_132C;
    /* 0x1330 */ u8 unk_1330[0x6da];
    /* 0x1A0A */ u8 saved_flag;
    /* 0x1A0B */ u8 unk_1A0B[9];
    /* 0x1A14 */ u8 unk_1A14;
    /* 0x1A15 */ u8 unk_1A15[0xb13];
    /* 0x2528 */ s32 unk_2528;
    /* 0x252C */ u8 unk_252C[0x18];
    /* 0x2544 */ s32 mp_request_slot_index;
    /* 0x2548 */ u8 unk_2548[4];
    /* 0x254C */ s32 seat_state;
    /* 0x2550 */ u8 unk_2550[0x28];
    /* 0x2578 */ s32 unk_2578;
};

/* Used by vehicle_remove_gunner. */
struct VehicleRemoveGunnerVeh {
    /* 0x000 */ u8 unk_00[0x2d0];
    /* 0x2D0 */ s32 unk_2D0;
    /* 0x2D4 */ u8 unk_2D4[4];
    /* 0x2D8 */ void *driver;
    /* 0x2DC */ s32 unk_2DC;
    /* 0x2E0 */ u8 unk_2E0[0x26];
    /* 0x306 */ s16 counter;
};

/* Used by vehicle_spawn_smoke and vehicle_type3_update. */
struct VehicleRecord2 {
    /* 0x000 */ u32 vehicle;
    /* 0x004 */ u8 unk_04[0xac];
    /* 0x0B0 */ vu0_v4 target;
    /* 0x0C0 */ u8 unk_C0[0x148];
    /* 0x208 */ f32 rate;
    /* 0x20C */ u8 unk_20C[0x24];
    /* 0x230 */ vu0_v4 position;
    /* 0x240 */ vu0_v4 rotation;
    /* 0x250 */ vu0_v4 position2;
    /* 0x260 */ vu0_v4 rotation2;
    /* 0x270 */ u8 unk_270[0x18];
    /* 0x288 */ u8 direction[0x50];
    /* 0x2D8 */ void *driver;
    /* 0x2DC */ u8 unk_2DC[0xc];
    /* 0x2E8 */ s32 unk_2E8;
};

/* Used by vehicle_spawn_smoke. */
struct VehicleSpawnSmokeRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ u8 unk_0C[0x10];
    /* 0x1C */ f32 unk_1C;
};

/* Used by vehicle_spawn_smoke. */
struct VehicleSpawnSmokeParticle {
    /* 0x00 */ u8 unk_00[3];
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ u8 unk_04[5];
    /* 0x09 */ u8 unk_09;
    /* 0x0A */ s16 unk_0A;
};

/* Used by vehicle_type0_drive_remote. */
struct VehicleType0DriveHandling {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ u8 unk_08[0x14];
    /* 0x1C */ f32 target;
    /* 0x20 */ f32 unk_20;
};

/* Used by vehicle_type0_reset. */
struct VehicleType0ResetRecord {
    /* 0x000 */ u8 unk_00[0x270];
    /* 0x270 */ vu0_v4 unk_270;
    /* 0x280 */ u8 unk_280[0x88];
    /* 0x308 */ f32 health_308;
    /* 0x30C */ f32 health_30C;
    /* 0x310 */ s32 unk_310;
};

/* Used by vehicle_type0_suspension. */
struct VehicleType0SuspensionRecord {
    /* 0x000 */ u8 unk_00[0x1b0];
    /* 0x1B0 */ u8 unk_1B0[0x120];
    /* 0x2D0 */ struct Moby *moby;
    /* 0x2D4 */ u8 unk_2D4[4];
    /* 0x2D8 */ void *ratchet_2D8;
    /* 0x2DC */ void *ratchet_2DC;
    /* 0x2E0 */ u8 unk_2E0[0x18];
    /* 0x2F8 */ u32 unk_2F8;
    /* 0x2FC */ u8 unk_2FC[4];
    /* 0x300 */ u8 unk_300;
    /* 0x301 */ u8 unk_301[1];
    /* 0x302 */ s16 unk_302;
    /* 0x304 */ u8 unk_304[4];
    /* 0x308 */ f32 unk_308;
};

/* Used by vehicle_type3_aim_and_fire. */
struct VehicleType3AimRecord {
    /* 0x000 */ u8 unk_00[0x80];
    /* 0x080 */ u8 unk_80[0x40];
    /* 0x0C0 */ u8 unk_C0[0x70];
    /* 0x130 */ u8 unk_130[0x20];
    /* 0x150 */ f32 angle;
    /* 0x154 */ f32 angle2;
    /* 0x158 */ u8 unk_158[0x8];
    /* 0x160 */ void *unk_160;
    /* 0x164 */ s32 unk_164;
    /* 0x168 */ s32 unk_168;
};

/* Used by vehicle_type3_drive and vehicle_type3_ground_normal. */
struct VehicleType3Record {
    /* 0x000 */ u8 unk_00[0x230];
    /* 0x230 */ vu0_v4 position;
    /* 0x240 */ vu0_v4 rotation;
    /* 0x250 */ vu0_v4 position2;
    /* 0x260 */ vu0_v4 rotation2;
    /* 0x270 */ vu0_v4 unk_270;
    /* 0x280 */ u8 unk_280[4];
    /* 0x284 */ u8 spring_rate[0x4c];
    /* 0x2D0 */ void *unk_2D0;
    /* 0x2D4 */ u8 unk_2D4[4];
    /* 0x2D8 */ void *driver;
    /* 0x2DC */ u8 unk_2DC[0x24];
    /* 0x300 */ u8 unk_300;
    /* 0x301 */ u8 unk_301[1];
    /* 0x302 */ u16 counter;
    /* 0x304 */ u8 unk_304[0xc];
    /* 0x310 */ f32 old_speed;
};

/* Used by vehicle_update_remote. */
struct VehicleUpdateRemoteRecord {
    /* 0x000 */ u8 unk_00[0x20];
    /* 0x020 */ u8 track[0x90];
    /* 0x0B0 */ vu0_v4 position_B0;
    /* 0x0C0 */ u8 unk_C0[0x130];
    /* 0x1F0 */ vu0_v4 target;
    /* 0x200 */ vu0_v4 unk_200;
    /* 0x210 */ u8 unk_210[0x60];
    /* 0x270 */ vu0_v4 unk_270;
    /* 0x280 */ u8 unk_280[0x10];
    /* 0x290 */ vu0_v4 position_290;
    /* 0x2A0 */ vu0_v4 unk_2A0;
    /* 0x2B0 */ vu0_v4 unk_2B0;
    /* 0x2C0 */ vu0_v4 unk_2C0;
    /* 0x2D0 */ struct Moby *moby;
    /* 0x2D4 */ u8 unk_2D4[4];
    /* 0x2D8 */ void *rider_2D8;
    /* 0x2DC */ void *rider_2DC;
    /* 0x2E0 */ s32 time;
    /* 0x2E4 */ u8 unk_2E4[0x14];
    /* 0x2F8 */ u32 unk_2F8;
    /* 0x2FC */ s16 unk_2FC;
    /* 0x2FE */ u8 unk_2FE[0x12];
    /* 0x310 */ s32 unk_310;
    /* 0x314 */ u8 unk_314[4];
    /* 0x318 */ s32 frames_left;
};

/* Used by walker_collide_sphere. */
struct WalkerCollideSphereRecord {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ u8 unk_08[0x30];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u8 unk_3C[0x24];
    /* 0x60 */ vu0_v4 pos;
    /* 0x70 */ u8 unk_70[0x14];
    /* 0x84 */ void *moby;
    /* 0x88 */ u8 unk_88[0x64];
    /* 0xEC */ f32 unk_EC;
};

/* Used by walker_gravity_turn and walker_turn_towards_direction. */
struct WalkerRecord2 {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ f32 accel;
    /* 0x18 */ f32 top;
    /* 0x1C */ u8 unk_1C[0x14];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 unk_34[0x80];
    /* 0xB4 */ f32 rate;
};

/* Used by walker_inside_boundary. */
struct WalkerInsideBoundaryRecord {
    /* 0x00 */ f32 position;
    /* 0x04 */ u8 unk_04[0x38];
    /* 0x3C */ s32 spline_index;
    /* 0x40 */ u8 unk_40[0x5c];
    /* 0x9C */ s32 unk_9C;
};

/* Used by walker_jump_step. */
struct WalkerJumpStepRecord {
    /* 0x00 */ u8 unk_00[0x2c];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 unk_30[8];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u8 unk_3C[0x54];
    /* 0x90 */ f32 position_z;
    /* 0x94 */ u8 unk_94[0xc];
    /* 0xA0 */ vu0_v4 step;
    /* 0xB0 */ u8 unk_B0[0xc];
    /* 0xBC */ s32 unk_BC;
};

/* Used by walker_l04_follow_path. */
struct WalkerFollowPathRecord {
    /* 0x00 */ u8 unk_00[0x38];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u8 unk_3C[0x88];
    /* 0xC4 */ void *unk_C4;
    /* 0xC8 */ u16 node;
    /* 0xCA */ s16 goal_node;
};

/* Used by walker_set_params. */
struct WalkerSetParamsRecord {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ f32 turn_acceleration_14;
    /* 0x18 */ f32 turn_acceleration_18;
    /* 0x1C */ f32 max_turn;
    /* 0x20 */ f32 acceleration_20;
    /* 0x24 */ f32 acceleration_24;
    /* 0x28 */ f32 max_speed;
};

/* Used by walker_set_path. */
struct WalkerSetPathRecord {
    /* 0x00 */ u8 unk_00[0x9c];
    /* 0x9C */ s32 unk_9C;
    /* 0xA0 */ u8 unk_A0[0x24];
    /* 0xC4 */ void *path;
    /* 0xC8 */ s16 start_point;
    /* 0xCA */ s16 end_point;
};

/* Used by walker_set_speed_params. */
struct WalkerSetSpeedRecord {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ f32 acceleration;
    /* 0x24 */ f32 deceleration;
    /* 0x28 */ f32 max_speed;
};

/* Used by walker_set_turn_params. */
struct WalkerSetTurnRecord {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ f32 turn_accel;
    /* 0x18 */ f32 turn_decel;
    /* 0x1C */ f32 limit;
    /* 0x20 */ u8 unk_20[0x94];
    /* 0xB4 */ f32 turn_speed;
};

/* Used by walker_step_with_params. */
struct WalkerStepWithRecord {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ f32 old_acceleration;
    /* 0x24 */ f32 old_deceleration;
    /* 0x28 */ f32 old_max_speed;
    /* 0x2C */ u8 unk_2C[0xc];
    /* 0x38 */ s32 old_flags;
};

/* Used by walker_turn_towards. */
struct WalkerTurnTowardsRecord {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ f32 accel;
    /* 0x18 */ f32 top;
    /* 0x1C */ f32 mode;
};

/* Used by hover_ride_lights_update. */
struct HoverRideLightsParticle {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 color;
    /* 0x08 */ u8 unk_08[0x4];
    /* 0x0C */ f32 unk_0C;
};

/* Used by hover_ride_lights_update. */
struct HoverRideLightsRow {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ u8 unk_28[0x8];
    /* 0x30 */ s32 unk_30;
};

/* Used by hover_ride_lights_spawn. */
struct HoverRideLightsSpawnRow {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ f32 face_mode;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ s32 color;
    /* 0x2C */ s32 draw_distance;
    /* 0x30 */ s32 unk_30;
};

/* Used by func_L05_00329C88, hover_ride_carry_hero and 2 more. */
struct HoverRidePublishSplineVars {
    /* 0x000 */ u8 unk_00[0x7c];
    /* 0x07C */ u16 unk_7C;
    /* 0x07E */ u8 unk_7E[0x2];
    /* 0x080 */ s32 unk_80;
    /* 0x084 */ u8 unk_84[0x8];
    /* 0x08C */ s32 unk_8C;
    /* 0x090 */ u8 unk_90[0xd0];
    /* 0x160 */ s32 map_path_index;
    /* 0x164 */ f32 unk_164;
};

/* Used by hover_vehicle_auto_turret_update. */
struct HoverVehicleAutoTurretVars {
    /* 0x000 */ u8 unk_00[0x716];
    /* 0x716 */ s16 unk_716;
    /* 0x718 */ u8 unk_718[0xc];
    /* 0x724 */ f32 unk_724;
    /* 0x728 */ u8 unk_728[0x30];
    /* 0x758 */ s32 unk_758;
    /* 0x75C */ void *unk_75C;
    /* 0x760 */ s16 unk_760;
    /* 0x762 */ s16 unk_762;
    /* 0x764 */ f32 unk_764;
    /* 0x768 */ u8 unk_768[0x8];
    /* 0x770 */ f32 unk_770;
    /* 0x774 */ u8 unk_774[0x3a];
    /* 0x7AE */ u8 unk_7AE;
};

/* Used by hover_vehicle_collide_move. */
struct HoverVehicleCollideMoveGrp {
    /* 0x00 */ u8 unk_00[0x12];
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ u8 unk_14[0xc];
    /* 0x20 */ s32 *unk_20;
};

/* Used by hover_vehicle_collide_move. */
struct HoverVehicleCollideMoveRecord {
    /* 0x000 */ u8 unk_00[0x2d8];
    /* 0x2D8 */ void *unk_2D8;
    /* 0x2DC */ s32 unk_2DC;
};

/* Used by hover_vehicle_damage_update. */
struct HoverVehicleDamageRatchet {
    /* 0x0000 */ u8 unk_00[0x19e0];
    /* 0x19E0 */ void *vehicle_moby;
    /* 0x19E4 */ u8 unk_19E4[0xe6c];
    /* 0x2850 */ s32 health;
};

/* Used by hover_vehicle_drop_bomb. */
struct HoverVehicleDropBombRecord {
    /* 0x000 */ u8 unk_00[0x381];
    /* 0x381 */ u8 unk_381;
    /* 0x382 */ u8 unk_382[0x2];
    /* 0x384 */ void *unk_384;
    /* 0x388 */ u8 unk_388[0x30];
    /* 0x3B8 */ s32 unk_3B8;
};

/* Used by hover_vehicle_fire_missile. */
struct HoverVehicleFireMissileRecord {
    /* 0x000 */ u8 unk_00[0x2d8];
    /* 0x2D8 */ s32 *unk_2D8;
    /* 0x2DC */ s32 *unk_2DC;
};

/* Used by hover_vehicle_reset. */
struct HoverVehicleResetHandling {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ u8 unk_74[0xc];
    /* 0x80 */ f32 unk_80;
};

/* Used by ship_engine_glow_draw. */
struct ShipEngineGlowShip {
    /* 0x00 */ u8 unk_00[0xb2];
    /* 0xB2 */ s16 unk_B2;
    /* 0xB4 */ u8 unk_B4[0x8];
    /* 0xBC */ u8 intensity;
};

/* Used by ship_sequence_update. */
struct ShipSequenceClassData {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09[0x3f];
    /* 0x48 */ void *bones;
};

/* Used by vehicle_camera_aim. */
struct VehicleCameraAimRecord {
    /* 0x000 */ u8 unk_00[0x100];
    /* 0x100 */ void *unk_100;
    /* 0x104 */ u8 unk_104[0x34];
    /* 0x138 */ f32 unk_138;
};

/* Used by vehicle_camera_move. */
struct VehicleCameraMoveRecord {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ void *unk_18;
    /* 0x1C */ u8 unk_1C[0x14];
    /* 0x30 */ vu0_v4 prev_pos;
};

/* Used by vehicle_type0_reset. */
struct VehicleType0ResetHandling {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ u8 unk_74[0xc];
    /* 0x80 */ f32 unk_80;
};

/* Used by vehicle_type3_drive. */
struct VehicleType3DriveDriver {
    /* 0x0000 */ u8 unk_00[0x110];
    /* 0x0110 */ f32 unk_110;
    /* 0x0114 */ u8 unk_114[0x2410];
    /* 0x2524 */ void *unk_2524;
    /* 0x2528 */ u8 unk_2528[0xc];
    /* 0x2534 */ void *unk_2534;
};

/* Used by walker_check_ground_short. */
struct WalkerCheckGroundShortZone {
    /* 0x00 */ u8 unk_00[0x49];
    /* 0x49 */ u8 unk_49;
    /* 0x4A */ u16 unk_4A;
};

/* Used by walker_frame_check_ground. */
struct WalkerFrameCheckGroundZone {
    /* 0x00 */ u8 unk_00[0x49];
    /* 0x49 */ u8 unk_49;
    /* 0x4A */ u16 unk_4A;
};

/* Used by walker_gravity_check_ground. */
struct WalkerGravityCheckGroundZone {
    /* 0x00 */ u8 unk_00[0x49];
    /* 0x49 */ u8 unk_49;
    /* 0x4A */ u16 unk_4A;
};

/* Used by walker_probe_ground. */
struct WalkerProbeGroundZone {
    /* 0x00 */ u8 unk_00[0x49];
    /* 0x49 */ u8 unk_49;
    /* 0x4A */ u16 unk_4A;
};

/* Used by hover_vehicle_bob and hover_vehicle_exhaust_spawn. */
struct HoverVehicleBobVehicle {
    /* 0x000 */ u8 unk_00[0x2d8];
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ u8 unk_2DC[0x34];
    /* 0x310 */ f32 unk_310;
};

/* Used by hover_vehicle_collide_move. */
struct HoverVehicleCollideMoveRecord2 {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 unk_1C[0x8e];
    /* 0xAA */ s16 unk_AA;
};

/* Used by hover_vehicle_corner_collide. */
struct HoverVehicleCornerCollideCOLL {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ void *moby;
    /* 0x1C */ u8 unk_1C[0x2c];
    /* 0x48 */ f32 unk_48;
};

/* Used by hover_vehicle_dismount_hero. */
struct HoverVehicleDismountHeroRecord {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x70];
    /* 0x98 */ s32 unk_98;
};

/* Used by hover_vehicle_driver_weapon, hover_vehicle_drop_bomb and 1 more. */
struct HoverVehicleDropBombRecord2 {
    /* 0x000 */ u8 unk_00[0x2d8];
    /* 0x2D8 */ void *unk_2D8;
    /* 0x2DC */ void *unk_2DC;
};

/* Used by hover_vehicle_gunner_anim_update. */
struct HoverVehicleGunnerAnimRecord {
    /* 0x000 */ u8 unk_00[0xd8];
    /* 0x0D8 */ f32 unk_D8;
    /* 0x0DC */ u8 unk_DC[0x4c];
    /* 0x128 */ s16 unk_128;
    /* 0x12A */ s16 unk_12A;
    /* 0x12C */ u8 unk_12C[0xc];
    /* 0x138 */ f32 unk_138;
};

/* Used by sequence_mobys_hide. */
struct SequenceMobysHideD0016C580S {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ u16 unk_34;
    /* 0x36 */ u8 unk_36[0x62];
    /* 0x98 */ s32 unk_98;
};

/* Used by ship_ramp_open. */
struct ShipRampOpenBarrier {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x70];
    /* 0x98 */ s32 unk_98;
};

/* Used by vehicle_type0_drive. */
struct VehicleType0DriveList {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x70];
    /* 0x98 */ s32 unk_98;
};

/* Used by vehicle_type0_driver_fire, vehicle_type0_passenger_turret and 1 more. */
struct VehicleType0DriverFireRecord {
    /* 0x000 */ u8 unk_00[0x100];
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ s32 unk_104;
    /* 0x108 */ s32 unk_108;
    /* 0x10C */ s32 unk_10C;
    /* 0x110 */ u8 unk_110[0x90];
    /* 0x1A0 */ s32 unk_1A0;
    /* 0x1A4 */ s32 unk_1A4;
};

/* Used by vehicle_type0_driver_fire. */
struct VehicleType0DriverFireVars {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 unk_2C[0x18];
    /* 0x44 */ s32 state;
};

/* Used by vehicle_type0_driver_fire. */
struct VehicleType0DriverFireVars2 {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 unk_2C[0x18];
    /* 0x44 */ s32 unk_44;
};

/* Used by vehicle_type0_passenger_turret. */
struct VehicleType0PassengerTurretVars {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 unk_2C[0x18];
    /* 0x44 */ s32 unk_44;
};

/* Used by shot_event_send and vehicle_type0_drive_remote. */
struct VehicleType0DriveRemoteRecord {
    /* 0x000 */ u8 unk_00[0x4];
    /* 0x004 */ void *unk_04;
    /* 0x008 */ u8 unk_08[0x1a4];
    /* 0x1AC */ s32 unk_1AC;
};

/* Used by vehicle_camera_aim. */
struct VehicleCameraAimVars {
    /* 0x000 */ u8 unk_00[0x6d0];
    /* 0x6D0 */ void *unk_6D0;
    /* 0x6D4 */ u8 unk_6D4[0x4c];
    /* 0x720 */ void *unk_720;
};

#endif
