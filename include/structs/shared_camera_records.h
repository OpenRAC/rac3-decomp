#ifndef STRUCTS_SHARED_CAMERA_RECORDS_H
#define STRUCTS_SHARED_CAMERA_RECORDS_H

/* Records that the shared camera code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by ambient_box_distance_update. */
struct AmbientBoxDistanceVars {
    /* 0x00 */ s32 sound_index;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 timer;
    /* 0x10 */ s32 sound;
};

/* Used by ambient_box_distance_update. */
struct AmbientBoxDistanceRecord {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ void *pvars;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x20];
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ vu0_v4 unk_50;
};

/* Used by ambient_box_loop_update. */
struct AmbientBoxLoopVars {
    /* 0x00 */ s32 sound_index;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 timer;
    /* 0x10 */ s32 sound;
};

/* Used by ambient_box_loop_update. */
struct AmbientBoxLoopRecord {
    /* 0x000 */ u8 unk_00[0xd0];
    /* 0x0D0 */ u8 unk_D0;
    /* 0x0D1 */ u8 unk_D1[0x2f];
    /* 0x100 */ void *unk_100;
    /* 0x104 */ u8 unk_104[0x14];
    /* 0x118 */ s32 flags;
};

/* Used by ambient_box_loop_update. */
struct AmbientBoxLoopRecord2 {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ void *pvars;
    /* 0x0C */ u8 unk_0C[0x34];
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ vu0_v4 unk_50;
};

/* Used by ambient_box_random_update. */
struct AmbientBoxRandomRecord {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ void *pvars;
    /* 0x0C */ f32 radius;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x20];
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ vu0_v4 unk_50;
};

/* Used by ambient_box_switch_update. */
struct AmbientBoxSwitchRecord {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ void *pvars;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x20];
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ vu0_v4 unk_50;
};

/* Used by ambient_box_update. */
struct AmbientBoxVars {
    /* 0x00 */ s32 sound_index;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 timer;
    /* 0x10 */ s32 sound;
    /* 0x14 */ s32 sound2;
    /* 0x18 */ s32 unk_18;
};

/* Used by ambient_box_update. */
struct AmbientBoxRecord {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ void *pvars;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x20];
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ vu0_v4 unk_50;
};

/* Used by ambient_grid_update. */
struct AmbientGridVars {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 sound_index;
    /* 0x08 */ u8 unk_08[0xc];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 ambient_grid_index;
};

/* Used by ambient_grid_update. */
struct AmbientGridRecord {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ void *pvars;
    /* 0x0C */ u8 unk_0C[0x34];
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ vu0_v4 unk_50;
};

/* Used by ambient_sphere_update. */
struct AmbientSphereVars {
    /* 0x00 */ s32 sound_index;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 timer;
    /* 0x10 */ s32 sound;
    /* 0x14 */ s32 unk_14;
};

/* Used by ambient_sphere_update. */
struct AmbientSphereRecord {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ void *pvars;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 unk_10[0x30];
    /* 0x40 */ vu0_v4 unk_40;
};

/* Used by camera_aim2_spring, camera_follow_vertical and 4 more. */
struct Camera {
    /* 0x000 */ vu0_v4 camera;
    /* 0x010 */ vu0_v4 target2;
    /* 0x020 */ vu0_v4 target3;
    /* 0x030 */ vu0_v4 target;
    /* 0x040 */ vu0_v4 camera2;
    /* 0x050 */ u8 unk_50[0x10];
    /* 0x060 */ u8 unk_60[0x10];
    /* 0x070 */ void *follow;
    /* 0x074 */ u8 unk_74[0x20];
    /* 0x094 */ s32 camera_transform_index;
    /* 0x098 */ u8 unk_98[0x38];
    /* 0x0D0 */ f32 look_height;
    /* 0x0D4 */ u8 unk_D4[0x10];
    /* 0x0E4 */ u8 state;
    /* 0x0E5 */ u8 unk_E5[1];
    /* 0x0E6 */ s16 blend_frames;
    /* 0x0E8 */ f32 blend_rate;
    /* 0x0EC */ f32 rise_rate;
    /* 0x0F0 */ f32 scale;
    /* 0x0F4 */ s16 timer;
    /* 0x0F6 */ u8 unk_F6[1];
    /* 0x0F7 */ u8 rise_tick;
    /* 0x0F8 */ u8 unk_F8[0x16];
    /* 0x10E */ u8 unk_10E;
    /* 0x10F */ u8 lim;
};

/* Used by camera_approach_distance, camera_arm_drag and 7 more. */
struct CameraObj {
    /* 0x00 */ vu0_v4 camera_obj;
    /* 0x10 */ u8 unk_10[0x20];
    /* 0x30 */ vu0_v4 unpushed_position;
    /* 0x40 */ u8 unk_40[0x30];
    /* 0x70 */ void *follow;
    /* 0x74 */ u8 unk_74[0x20];
    /* 0x94 */ s32 player;
};

/* Used by camera_approach_distance. */
struct CameraApproachDistanceRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ f32 distance;
    /* 0x0C */ f32 far;
};

/* Used by camera_approach_distance, camera_arm_drag and 3 more. */
struct Follow {
    /* 0x000 */ vu0_v4 unk_00;
    /* 0x010 */ s16 unk_10;
    /* 0x012 */ u8 unk_12[0x8e];
    /* 0x0A0 */ vu0_v4 unk_A0;
    /* 0x0B0 */ vu0_v4 unk_B0;
    /* 0x0C0 */ u8 unk_C0[0xc0];
    /* 0x180 */ vu0_v4 arm;
    /* 0x190 */ vu0_v4 unk_190;
    /* 0x1A0 */ u8 unk_1A0[8];
    /* 0x1A8 */ u8 unk_1A8[0x38];
    /* 0x1E0 */ f32 unk_1E0;
    /* 0x1E4 */ u8 unk_1E4[0x2C];
    /* 0x210 */ u8 unk_210[0x50];
    /* 0x260 */ u8 unk_260[0x10];
};

/* Used by camera_arm_length_limit_mp. */
struct CameraArmLengthRecord {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ s16 unk_34;
    /* 0x36 */ u8 unk_36[2];
    /* 0x38 */ s16 unk_38;
};

/* Used by camera_arm_push. */
struct CameraArmPushFollowBlock {
    /* 0x000 */ u8 unk_00[0x24c];
    /* 0x24C */ f32 unk_24C;
    /* 0x250 */ f32 unk_250;
    /* 0x254 */ f32 unk_254;
};

/* Used by camera_arm_sweep and camera_arm_sweep_mp. */
struct CameraArmSweepRecord {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ s16 unk_34;
    /* 0x36 */ u8 unk_36[0x6];
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
};

/* Used by camera_boom_collide_mp and fps_cam_update_mp. */
struct CameraBoomCollideCam {
    /* 0x000 */ vu0_v4 cam_state;
    /* 0x010 */ vu0_v4 unk_10;
    /* 0x020 */ vu0_v4 unk_20;
    /* 0x030 */ vu0_v4 pos;
    /* 0x040 */ f32 angle;
    /* 0x044 */ f32 unk_44;
    /* 0x048 */ f32 unk_48;
    /* 0x04C */ f32 unk_4C;
    /* 0x050 */ f32 yaw_accel;
    /* 0x054 */ f32 unk_54;
    /* 0x058 */ f32 unk_58;
    /* 0x05C */ f32 unk_5C;
    /* 0x060 */ f32 angle2;
    /* 0x064 */ f32 pitch_speed;
    /* 0x068 */ f32 unk_68;
    /* 0x06C */ f32 unk_6C;
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 pitch_factor;
    /* 0x07C */ u8 unk_7C[4];
    /* 0x080 */ s32 turn_state;
    /* 0x084 */ s16 counter;
    /* 0x086 */ s16 timer;
    /* 0x088 */ f32 stick_x;
    /* 0x08C */ void *target;
    /* 0x090 */ u8 unk_90[0x10];
    /* 0x0A0 */ vu0_v4 target_motion;
    /* 0x0B0 */ f32 target_weight;
    /* 0x0B4 */ f32 angle3;
    /* 0x0B8 */ f32 angle22;
    /* 0x0BC */ void *skip_moby;
    /* 0x0C0 */ vu0_v4 boom;
    /* 0x0D0 */ u8 unk_D0[0x10];
    /* 0x0E0 */ u16 flags;
    /* 0x0E2 */ u8 unk_E2[6];
    /* 0x0E8 */ void *unk_E8;
    /* 0x0EC */ void *unk_EC;
    /* 0x0F0 */ vu0_v4 unk_F0;
    /* 0x100 */ u8 unk_100[0x24];
    /* 0x124 */ f32 boom_length;
    /* 0x128 */ f32 vel_x;
    /* 0x12C */ s32 mp_game_camera_index;
    /* 0x130 */ u8 unk_130[4];
    /* 0x134 */ u8 unk_134[4];
    /* 0x138 */ s32 player;
};

/* Used by camera_collider_at and camera_collider_test. */
struct CameraColliderVolume {
    /* 0x00 */ vu0_v4 volume;
    /* 0x10 */ s32 state;
    /* 0x14 */ s32 cuboid_index;
};

/* Used by camera_collider_test. */
struct CameraColliderTestShape {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0x20];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ u8 unk_50[0x30];
    /* 0x80 */ f32 unk_80;
};

/* Used by camera_end_sphere. */
struct CameraEndSphereSweep {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ u8 unk_30[8];
    /* 0x38 */ s16 unk_38;
    /* 0x3A */ u8 unk_3A[0xe];
    /* 0x48 */ s32 mask;
};

/* Used by camera_end_sphere and camera_set_pull_in. */
struct CameraSetPullCameraObj {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ u8 unk_40[0x30];
    /* 0x70 */ void *follow;
    /* 0x74 */ u8 unk_74[0x20];
    /* 0x94 */ s32 unk_94;
};

/* Used by camera_end_sphere. */
struct CameraEndSphereFollowBlock {
    /* 0x000 */ u8 unk_00[0x24c];
    /* 0x24C */ f32 unk_24C;
    /* 0x250 */ f32 unk_250;
    /* 0x254 */ f32 unk_254;
};

/* Used by camera_fixed_inside. */
struct CameraFixedInsideRecord {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 cuboid_index2;
    /* 0x0C */ s32 cuboid_index;
    /* 0x10 */ s32 cuboid_index3;
    /* 0x14 */ u8 unk_14[0x12];
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ u8 unk_28[0xc];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u8 unk_38[0x10];
    /* 0x48 */ s16 unk_48;
    /* 0x4A */ s16 unk_4A;
};

/* Used by camera_fixed_inside. */
struct CameraFixedInsideHeroData {
    /* 0x000 */ u8 unk_00[0x40];
    /* 0x040 */ vu0_v4 point;
    /* 0x050 */ u8 unk_50[0xb0];
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ u8 unk_104[0xc];
    /* 0x110 */ f32 unk_110;
    /* 0x114 */ u8 unk_114[0x17];
    /* 0x12B */ u8 unk_12B;
};

/* Used by camera_flythrough_trigger. */
struct CameraFlythroughTriggerRecord {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 cuboid_index;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 map_path_index;
    /* 0x18 */ u8 unk_18[0x20];
    /* 0x38 */ u8 unk_38;
    /* 0x39 */ u8 unk_39;
    /* 0x3A */ u8 unk_3A[0x66];
    /* 0xA0 */ s32 unk_A0;
};

/* Used by camera_follow_adopt_position, camera_follow_init, camera_follow_reset and
   camera_follow_update_mp. */
struct CameraFollowRecord {
    /* 0x000 */ vu0_v4 unk_00;
    /* 0x010 */ u8 unk_10[0x10];
    /* 0x020 */ s16 unk_20;
    /* 0x022 */ u8 unk_22[0x3e];
    /* 0x060 */ vu0_v4 unk_60;
    /* 0x070 */ vu0_v4 height_part;
    /* 0x080 */ u8 unk_80[0x20];
    /* 0x0A0 */ vu0_v4 unk_A0;
    /* 0x0B0 */ vu0_v4 unk_B0;
    /* 0x0C0 */ vu0_v4 unk_C0;
    /* 0x0D0 */ u8 unk_D0[0x20];
    /* 0x0F0 */ vu0_v4 unk_F0;
    /* 0x100 */ vu0_v4 unk_100;
    /* 0x110 */ vu0_v4 unk_110;
    /* 0x120 */ vu0_v4 unk_120;
    /* 0x130 */ u8 unk_130[0x60];
    /* 0x190 */ vu0_v4 unk_190;
    /* 0x1A0 */ u8 unk_1A0[0x80];
    /* 0x220 */ vu0_v4 unk_220;
    /* 0x230 */ vu0_v4 unk_230;
    /* 0x240 */ u8 unk_240[0xc];
    /* 0x24C */ f32 unk_24C;
    /* 0x250 */ f32 unk_250;
    /* 0x254 */ f32 unk_254;
    /* 0x258 */ u8 unk_258[0x8];
    /* 0x260 */ s32 unk_260;
};

/* Used by camera_follow_adopt_position, camera_follow_init and camera_follow_reset. */
struct CameraFollowCameraObj {
    /* 0x00 */ vu0_v4 camera_obj;
    /* 0x10 */ u8 unk_10[0x20];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ vu0_v4 camera_obj2;
    /* 0x50 */ u8 unk_50[0x20];
    /* 0x70 */ void *follow;
    /* 0x74 */ u8 unk_74[9];
    /* 0x7D */ u8 unk_7D;
    /* 0x7E */ s16 unk_7E;
    /* 0x80 */ u8 unk_80[6];
    /* 0x86 */ s16 unk_86;
    /* 0x88 */ u8 unk_88[0xc];
    /* 0x94 */ s32 player;
    /* 0x98 */ s32 unk_98;
};

/* Used by camera_follow_init. */
struct CameraFollowRatchet {
    /* 0x000 */ u8 unk_00[0x80];
    /* 0x080 */ vu0_v4 unk_80;
    /* 0x090 */ u8 unk_90[0x60];
    /* 0x0F0 */ s32 unk_F0;
    /* 0x0F4 */ u8 unk_F4[0x2c];
    /* 0x120 */ s16 unk_120;
    /* 0x122 */ u8 unk_122[0x9];
    /* 0x12B */ u8 unk_12B;
};

/* Used by camera_follow_params. */
struct CameraFollowParamsRecord {
    /* 0x000 */ u8 unk_00[0x60];
    /* 0x060 */ vu0_v4 point;
    /* 0x070 */ u8 unk_70[0x30];
    /* 0x0A0 */ vu0_v4 unk_A0;
    /* 0x0B0 */ vu0_v4 unk_B0;
    /* 0x0C0 */ vu0_v4 unk_C0;
    /* 0x0D0 */ u8 unk_D0[0x40];
    /* 0x110 */ vu0_v4 unk_110;
    /* 0x120 */ u8 unk_120[0xF0];
    /* 0x210 */ u8 unk_210[0x50];
    /* 0x260 */ u8 unk_260[0x10];
};

/* Used by camera_follow_release. */
struct CameraFollowReleaseRecord {
    /* 0x000 */ u8 unk_00[0x70];
    /* 0x070 */ void *follow;
    /* 0x074 */ u8 unk_74[0x12];
    /* 0x086 */ s16 unk_86;
    /* 0x088 */ u8 unk_88[0x1d8];
    /* 0x260 */ void *unk_260;
};

/* Used by camera_follow_reset. */
struct CameraFollowResetVertical {
    /* 0x00 */ u8 unk_00[0xd0];
    /* 0xD0 */ f32 scale;
    /* 0xD4 */ u8 unk_D4[0x10];
    /* 0xE4 */ u8 unk_E4;
    /* 0xE5 */ u8 unk_E5;
    /* 0xE6 */ s16 unk_E6;
    /* 0xE8 */ f32 unk_E8;
};

/* Used by camera_follow_snap. */
struct CameraFollowSnapCameraObj {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 target;
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ u8 unk_50[0x20];
    /* 0x70 */ void *follow;
};

/* Used by camera_follow_update_mp. */
struct CameraFollowLookState {
    /* 0x000 */ vu0_v4 target_0;
    /* 0x010 */ f32 target_10;
    /* 0x014 */ f32 target_14;
    /* 0x018 */ f32 target_18;
    /* 0x01C */ u8 unk_1C[0x34];
    /* 0x050 */ vu0_v4 mid;
    /* 0x060 */ u8 unk_60[0x70];
    /* 0x0D0 */ f32 scale;
    /* 0x0D4 */ u8 unk_D4[0x24];
    /* 0x0F8 */ u8 counter;
    /* 0x0F9 */ u8 unk_F9;
    /* 0x0FA */ u8 unk_FA[2];
    /* 0x0FC */ f32 gain_FC;
    /* 0x100 */ f32 damping_100;
    /* 0x104 */ f32 gain_104;
    /* 0x108 */ f32 damping_108;
    /* 0x10C */ s16 counter2;
    /* 0x10E */ u8 unk_10E[2];
    /* 0x110 */ f32 distance;
};

/* Used by camera_follow_vertical. */
struct CameraFollowVerticalHeroInfo {
    /* 0x000 */ u8 unk_00[0x100];
    /* 0x100 */ s32 state;
    /* 0x104 */ u8 unk_104[0x10];
    /* 0x114 */ f32 unk_114;
    /* 0x118 */ u8 unk_118[8];
    /* 0x120 */ s16 unk_120;
    /* 0x122 */ s16 unk_122;
    /* 0x124 */ s16 unk_124;
    /* 0x126 */ u8 unk_126[2];
    /* 0x128 */ s16 unk_128;
    /* 0x12A */ u8 unk_12A;
};

/* Used by camera_ground_below. */
struct CameraGroundBelowHeroInfo {
    /* 0x000 */ u8 unk_00[0xf0];
    /* 0x0F0 */ s32 unk_F0;
    /* 0x0F4 */ u8 unk_F4[0x20];
    /* 0x114 */ f32 ground_clearance;
    /* 0x118 */ u8 unk_118[8];
    /* 0x120 */ s16 unk_120;
};

/* Used by camera_hero_view_init. */
struct CameraHeroViewRecord {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ u8 unk_40[0x3e];
    /* 0x7E */ u16 unk_7E;
    /* 0x80 */ u8 unk_80[0x14];
    /* 0x94 */ s32 camera_transform_index;
};

/* Used by camera_l05_zone_update, camera_volume_remove and vr_course_camera_update. */
struct CameraZoneVolume {
    /* 0x00 */ f32 volume;
    /* 0x04 */ u8 unk_04[0xc];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 unk_14[9];
    /* 0x1D */ u8 unk_1D;
    /* 0x1E */ u8 unk_1E[2];
    /* 0x20 */ vu0_v4 loc;
};

/* Used by camera_lock_on_turn, camera_steer_at and 2 more. */
struct CameraSteerCameraObj {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ void *follow;
    /* 0x74 */ u8 unk_74[0x12];
    /* 0x86 */ s16 unk_86;
    /* 0x88 */ u8 unk_88[0xc];
    /* 0x94 */ s32 unk_94;
};

/* Used by camera_look_restore_pose. */
struct CameraLookRestoreRecord {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
};

/* Used by camera_look_turn_mp. */
struct CameraLookTurnRecord {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 unk_04[4];
    /* 0x08 */ f32 velocity;
    /* 0x0C */ u8 unk_0C[8];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[8];
    /* 0x20 */ f32 unk_20;
};

/* Used by camera_manual_input. */
struct CameraManualInputArm {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0x24];
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 angle;
};

/* Used by camera_manual_input. */
struct CameraManualInputStick {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ f32 old_y;
    /* 0x0C */ u8 velocity[8];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[8];
    /* 0x20 */ f32 unk_20;
};

/* Used by camera_move_collide. */
struct CameraMoveCollideRecord {
    /* 0x000 */ vu0_v4 unk_00;
    /* 0x010 */ u8 unk_10[0x40];
    /* 0x050 */ void *update;
    /* 0x054 */ u8 unk_54[0x1ec];
    /* 0x240 */ void *unk_240;
};

/* Used by camera_orient. */
struct CameraOrientLookup {
    /* 0x00 */ s16 timer;
    /* 0x02 */ u8 unk_02[2];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 velocity[4];
    /* 0x10 */ u8 velocity2[4];
    /* 0x14 */ f32 eased_pitch;
    /* 0x18 */ u8 velocity3[4];
    /* 0x1C */ f32 accel;
    /* 0x20 */ f32 damping;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
};

/* Used by camera_place. */
struct CameraPlacePoint {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0x20];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ u8 unk_40[0x20];
    /* 0x60 */ vu0_v4 unk_60;
    /* 0x70 */ u8 unk_70[0x40];
    /* 0xB0 */ vu0_v4 unk_B0;
};

/* Used by camera_place. */
struct CameraPlaceArm {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 velocity[4];
    /* 0x24 */ u8 velocity2[0xc];
    /* 0x30 */ f32 unk_30;
};

/* Used by camera_place_above_hero_mp. */
struct CameraPlaceAboveCameraObject {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ u8 unk_50[0x44];
    /* 0x94 */ s32 mp_game_camera_index;
};

/* Used by camera_place_behind_hero_mp. */
struct CameraPlaceBehindRecord {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ u8 unk_50[0x20];
    /* 0x70 */ void *unk_70;
};

/* Used by camera_platform_ride. */
struct CameraPlatformRideVertical {
    /* 0x000 */ vu0_v4 unk_00;
    /* 0x010 */ vu0_v4 unk_10;
    /* 0x020 */ u8 unk_20[0x10];
    /* 0x030 */ vu0_v4 unk_30;
    /* 0x040 */ u8 unk_40[0x20];
    /* 0x060 */ vu0_v4 unk_60;
    /* 0x070 */ u8 unk_70[0x40];
    /* 0x0B0 */ vu0_v4 unk_B0;
    /* 0x0C0 */ u8 unk_C0[0x58];
    /* 0x118 */ void *platform;
    /* 0x11C */ f32 unk_11C;
};

/* Used by camera_platform_ride. */
struct CameraPlatformRideHeroInfo {
    /* 0x000 */ u8 unk_00[0xf8];
    /* 0x0F8 */ void *platform;
    /* 0x0FC */ u8 unk_FC[4];
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ u8 unk_104[0x20];
    /* 0x124 */ s16 busy;
};

/* Used by camera_platform_ride. */
struct CameraPlatformRideTrack {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ u8 unk_40[0x40];
    /* 0x80 */ vu0_v4 unk_80;
    /* 0x90 */ u8 unk_90[0x14];
    /* 0xA4 */ f32 scale;
};

/* Used by camera_position_spring_rates_mp and camera_position_update_mp. */
struct CameraPositionSpringRecord {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ u8 unk_40[0x30];
    /* 0x70 */ void *cam;
    /* 0x74 */ u8 unk_74[0x20];
    /* 0x94 */ s32 player;
};

/* Used by camera_position_spring_rates_mp_us. */
struct CameraPositionSpringApproach {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ f32 distance;
    /* 0x0C */ f32 far;
};

/* Used by camera_position_update_mp. */
struct CameraPositionCam {
    /* 0x000 */ vu0_v4 unk_00;
    /* 0x010 */ u8 unk_10[0xa0];
    /* 0x0B0 */ vu0_v4 unk_B0;
    /* 0x0C0 */ u8 unk_C0[0xc0];
    /* 0x180 */ vu0_v4 springs;
    /* 0x190 */ vu0_v4 unk_190;
    /* 0x1A0 */ u8 unk_1A0[0x8];
    /* 0x1A8 */ u8 unk_1A8[0xB8];
    /* 0x260 */ u8 unk_260[0x10];
};

/* Used by camera_position_update_mp. */
struct CameraPositionRecord {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0x20];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ u8 unk_40[0x20];
    /* 0x60 */ vu0_v4 unk_60;
    /* 0x70 */ u8 unk_70[0x40];
    /* 0xB0 */ vu0_v4 unk_B0;
};

/* Used by camera_position_update_mp. */
struct CameraPositionRecord2 {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 velocity[4];
    /* 0x24 */ u8 velocity2[0xc];
    /* 0x30 */ f32 scale;
};

/* Used by camera_reset_follow_mp and camera_reset_follow. */
struct CameraResetFollowRecord {
    /* 0x000 */ vu0_v4 unk_00;
    /* 0x010 */ u8 unk_10[0x40];
    /* 0x050 */ void *camera_object;
    /* 0x054 */ u8 unk_54[0x1ec];
    /* 0x240 */ s32 unk_240;
    /* 0x244 */ u8 unk_244[0x40];
    /* 0x284 */ s32 unk_284;
    /* 0x288 */ u8 unk_288[0x18];
    /* 0x2A0 */ s16 unk_2A0;
    /* 0x2A2 */ u8 unk_2A2[0x1b2];
    /* 0x454 */ s32 unk_454;
};

/* Used by camera_scripted_attach_update_mp, camera_scripted_move, func_L01_003EBED8 and 2 more.
   */
struct CameraScriptedRecord {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ vu0_v4 position;
    /* 0x40 */ vu0_v4 from;
    /* 0x50 */ u8 unk_50[0x20];
    /* 0x70 */ void *camera_data;
    /* 0x74 */ u8 unk_74[0x9];
    /* 0x7D */ u8 unk_7D;
    /* 0x7E */ u8 unk_7E[0x6];
    /* 0x84 */ s16 unk_84;
    /* 0x86 */ u8 unk_86[0x2];
    /* 0x88 */ u8 mode;
    /* 0x89 */ u8 unk_89;
    /* 0x8A */ u8 unk_8A[0xa];
    /* 0x94 */ s32 player;
};

/* Used by camera_scripted_move. */
struct CameraScriptedOrbit {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 to_angle;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 unk_14[8];
    /* 0x1C */ f32 spherical;
    /* 0x20 */ f32 from_angle;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ u8 unk_28[8];
    /* 0x30 */ vu0_v4 from;
    /* 0x40 */ u8 unk_40[4];
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
};

/* Used by camera_scripted_move. */
struct CameraScriptedRecord2 {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ u8 velocity[4];
    /* 0x08 */ u8 velocity2[8];
    /* 0x10 */ f32 accel;
    /* 0x14 */ f32 damping;
    /* 0x18 */ f32 max_speed;
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ u8 unk_1E[0x12];
    /* 0x30 */ u8 unk_30[0x4];
    /* 0x34 */ u8 unk_34[4];
    /* 0x38 */ u8 unk_38[0x48];
    /* 0x80 */ vu0_v4 position;
    /* 0x90 */ vu0_v4 unk_90;
    /* 0xA0 */ u8 unk_A0[0x40];
    /* 0xE0 */ u8 unk_E0[0x8];
    /* 0xE8 */ u8 unk_E8[0x68];
    /* 0x150 */ u8 unk_150[0x10];
};

/* Used by camera_scripted_move. */
struct CameraScriptedSwingSpring {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ s16 unk_2C;
};

/* Used by camera_scripted_move and position_to_spherical. */
struct CameraScriptedPoint {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 angle;
};

/* Used by camera_scripted_set. */
struct CameraScriptedRecord5 {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[0x38];
    /* 0x40 */ s32 owner;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ s32 unk_48;
};

/* Used by camera_scripted_set. */
struct CameraScriptedRecord7 {
    /* 0x00 */ u8 unk_00[0x80];
    /* 0x80 */ vu0_v4 unk_80;
    /* 0x90 */ vu0_v4 unk_90;
    /* 0xA0 */ u8 unk_A0[0x40];
    /* 0xE0 */ s32 unk_E0;
    /* 0xE4 */ u8 unk_E4[0x2C];
    /* 0x110 */ vu0_v4 unk_110;
};

/* Used by camera_scripted_set_mp. */
struct CameraScriptedRecord6 {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[0x38];
    /* 0x40 */ s32 owner;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ s32 unk_48;
};

/* Used by camera_scripted_set_mp. */
struct CameraScriptedCameraData {
    /* 0x00 */ u8 unk_00[0x80];
    /* 0x80 */ vu0_v4 unk_80;
    /* 0x90 */ vu0_v4 unk_90;
    /* 0xA0 */ u8 unk_A0[0x40];
    /* 0xE0 */ s32 unk_E0;
    /* 0xE4 */ u8 unk_E4[0x2C];
    /* 0x110 */ vu0_v4 unk_110;
};

/* Used by camera_scripted_set_tuning. */
struct CameraScriptedSetRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
};

/* Used by camera_scripted_set_tuning. */
struct CameraScriptedSetRecord2 {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
};

/* Used by camera_set_arm_sweep. */
struct CameraSetArmRecord {
    /* 0x00 */ u8 unk_00[0x3c];
    /* 0x3C */ f32 radius_scale;
    /* 0x40 */ f32 steps;
    /* 0x44 */ f32 radius_growth;
};

/* Used by camera_set_distance. */
struct CameraSetDistanceArm {
    /* 0x00 */ u8 unk_00[0x3c];
    /* 0x3C */ s16 unk_3C;
    /* 0x3E */ u8 unk_3E[2];
    /* 0x40 */ f32 distance_40;
    /* 0x44 */ u8 unk_44[4];
    /* 0x48 */ f32 gain;
    /* 0x4C */ u8 unk_4C[0xc];
    /* 0x58 */ f32 distance_58;
};

/* Used by camera_set_extra_yaw. */
struct CameraSetExtraLookup {
    /* 0x00 */ u8 unk_00[0x2c];
    /* 0x2C */ f32 yaw;
    /* 0x30 */ u8 unk_30[4];
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
};

/* Used by camera_set_height. */
struct CameraSetHeightArm {
    /* 0x00 */ u8 unk_00[0x3e];
    /* 0x3E */ s16 unk_3E;
    /* 0x40 */ u8 unk_40[0xc];
    /* 0x4C */ f32 height;
    /* 0x50 */ u8 unk_50[4];
    /* 0x54 */ f32 gain;
};

/* Used by camera_set_look_height. */
struct CameraSetLookPoint {
    /* 0x00 */ u8 unk_00[0xd4];
    /* 0xD4 */ f32 height;
    /* 0xD8 */ f32 gain;
    /* 0xDC */ u8 unk_DC[0x1e];
    /* 0xFA */ s16 unk_FA;
};

/* Used by camera_set_pull_in. */
struct CameraSetPullSweep {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ s16 unk_34;
    /* 0x36 */ u8 unk_36[2];
    /* 0x38 */ s16 unk_38;
};

/* Used by camera_swing_aim, camera_swing_follow and 3 more. */
struct CameraSwingRecord {
    /* 0x00 */ vu0_v4 camera;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 position;
    /* 0x40 */ vu0_v4 camera2;
    /* 0x50 */ u8 unk_50[0x20];
    /* 0x70 */ void *unk_70;
    /* 0x74 */ u8 unk_74[0x20];
    /* 0x94 */ s32 player;
};

/* Used by camera_swing_follow. */
struct CameraSwingFollowHeroData {
    /* 0x000 */ u8 unk_00[0x40];
    /* 0x040 */ vu0_v4 unk_40;
    /* 0x050 */ u8 unk_50[8];
    /* 0x058 */ f32 angle;
    /* 0x05C */ u8 unk_5C[0xa4];
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ u8 unk_104[0x34];
    /* 0x138 */ void *anchor;
    /* 0x13C */ u8 unk_13C[4];
    /* 0x140 */ f32 lim;
};

/* Used by camera_swing_follow. */
struct CameraSwingFollowRecord {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ s32 unk_40;
};

/* Used by camera_swing_follow. */
struct CameraSwingFollowRecord2 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[1];
    /* 0x21 */ u8 moby_group_index;
};

/* Used by camera_system_init. */
struct CameraSystemRecord {
    /* 0x000 */ u8 unk_00[0x54];
    /* 0x054 */ s32 unk_54;
    /* 0x058 */ u8 unk_58[0x28];
    /* 0x080 */ vu0_v4 unk_80;
    /* 0x090 */ vu0_v4 unk_90;
    /* 0x0A0 */ vu0_v4 unk_A0;
    /* 0x0B0 */ vu0_v4 unk_B0;
    /* 0x0C0 */ vu0_v4 unk_C0;
    /* 0x0D0 */ u8 unk_D0[0xc0];
    /* 0x190 */ vu0_v4 unk_190;
    /* 0x1A0 */ u8 unk_1A0[8];
    /* 0x1A8 */ f32 unk_1A8;
    /* 0x1AC */ u8 unk_1AC[0x94];
    /* 0x240 */ void *unk_240;
    /* 0x244 */ u8 unk_244[0x5c];
    /* 0x2A0 */ s16 unk_2A0;
    /* 0x2A2 */ u8 unk_2A2[0x14e];
    /* 0x3F0 */ s32 camera_tail;
    /* 0x3F4 */ u8 unk_3F4[0x1c];
    /* 0x410 */ vu0_v4 unk_410;
    /* 0x420 */ u8 unk_420[0x30];
    /* 0x450 */ s32 unk_450;
    /* 0x454 */ s32 unk_454;
};

/* Used by camera_system_init. */
struct CameraSystemFollow {
    /* 0x00 */ u8 unk_00[0xac];
    /* 0xAC */ f32 unk_AC;
    /* 0xB0 */ f32 unk_B0;
    /* 0xB4 */ f32 unk_B4;
    /* 0xB8 */ f32 unk_B8;
    /* 0xBC */ f32 unk_BC;
    /* 0xC0 */ s32 unk_C0;
    /* 0xC4 */ s32 unk_C4;
    /* 0xC8 */ u8 unk_C8[4];
    /* 0xCC */ s32 unk_CC;
    /* 0xD0 */ u8 unk_D0[0x14];
    /* 0xE4 */ s32 unk_E4;
    /* 0xE8 */ s32 unk_E8;
};

/* Used by camera_system_init. */
struct CameraSystemObject {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ void *camera_object;
    /* 0x08 */ u8 unk_08[0x14];
    /* 0x1C */ u8 unk_1C;
    /* 0x1D */ u8 unk_1D[2];
    /* 0x1F */ u8 unk_1F;
};

/* Used by camera_system_init. */
struct CameraSystemCameraTail {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
};

/* Used by camera_vehicle_aim_mp, vec_sub_ba and vehicle_camera_aim. */
struct CameraVehicleAimRecord {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ u8 unk_40[0x44];
    /* 0x84 */ s16 unk_84;
    /* 0x86 */ u8 unk_86[0xe];
    /* 0x94 */ s32 player;
};

/* Used by camera_vehicle_init_mp and camera_vehicle_move_mp. */
struct CameraVehicleCameraObject {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ vu0_v4 prev_position;
    /* 0x40 */ u8 unk_40[0x30];
    /* 0x70 */ void *camera_data;
    /* 0x74 */ u8 unk_74[0x10];
    /* 0x84 */ s16 level_cameras_index;
    /* 0x86 */ u8 unk_86[0xe];
    /* 0x94 */ s32 player;
};

/* Used by camera_vehicle_init_mp. */
struct CameraVehicleCameraData {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ vu0_v4 offset;
    /* 0x80 */ u8 unk_80[0x14];
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ s32 unk_98;
};

/* Used by camera_vehicle_move_mp. */
struct CameraVehicleVehicleInfo {
    /* 0x000 */ u8 unk_00[0x2d0];
    /* 0x2D0 */ void *unk_2D0;
    /* 0x2D4 */ u8 unk_2D4[0x28];
    /* 0x2FC */ s16 unk_2FC;
    /* 0x2FE */ u8 unk_2FE[2];
    /* 0x300 */ u8 unk_300;
    /* 0x301 */ u8 unk_301[0xf];
    /* 0x310 */ f32 unk_310;
};

/* Used by camera_vehicle_move_mp. */
struct CameraVehicleRecord2 {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ void *moby;
    /* 0x1C */ u8 unk_1C[0x14];
    /* 0x30 */ vu0_v4 prev_position;
    /* 0x40 */ vu0_v4 normal;
};

/* Used by camera_volume_apply. */
struct CameraVolumeApplyRecord {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 unk_04[0x1c];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 distance;
    /* 0x28 */ f32 height_28;
    /* 0x2C */ s16 unk_2C;
    /* 0x2E */ s16 counter;
    /* 0x30 */ f32 height_30;
    /* 0x34 */ s16 unk_34;
    /* 0x36 */ s16 unk_36;
    /* 0x38 */ f32 gain;
    /* 0x3C */ f32 damping;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ s16 unk_48;
    /* 0x4A */ s16 unk_4A;
    /* 0x4C */ u8 unk_4C[4];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ s16 unk_54;
    /* 0x56 */ s16 unk_56;
};

/* Used by camera_volume_apply. */
struct CameraVolumeApplyRecord2 {
    /* 0x000 */ vu0_v4 unk_00;
    /* 0x010 */ u8 unk_10[0x50];
    /* 0x060 */ vu0_v4 unk_60;
    /* 0x070 */ u8 unk_70[0x30];
    /* 0x0A0 */ vu0_v4 unk_A0;
    /* 0x0B0 */ vu0_v4 unk_B0;
    /* 0x0C0 */ vu0_v4 unk_C0;
    /* 0x0D0 */ u8 unk_D0[0x40];
    /* 0x110 */ vu0_v4 unk_110;
    /* 0x120 */ u8 unk_120[0x60];
    /* 0x180 */ vu0_v4 unk_180;
    /* 0x190 */ vu0_v4 unk_190;
    /* 0x1A0 */ u8 unk_1A0[0x90];
    /* 0x230 */ vu0_v4 unk_230;
};

/* Used by camera_volume_apply. */
struct CameraVolumeApplyRecord3 {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 spin_phase;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
};

/* Used by camera_volume_apply. */
struct CameraVolumeApplyHero {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ u8 unk_40[0x30];
    /* 0x70 */ void *unk_70;
    /* 0x74 */ u8 unk_74[0x20];
    /* 0x94 */ s32 unk_94;
};

/* Used by camera_volume_hero_inside_mp. */
struct CameraVolumeHeroHeroCopy {
    /* 0x000 */ u8 unk_00[0x40];
    /* 0x040 */ vu0_v4 point;
    /* 0x050 */ u8 unk_50[0xb0];
    /* 0x100 */ s32 ratchet_state;
    /* 0x104 */ u8 unk_104[0xc];
    /* 0x110 */ f32 unk_110;
};

/* Used by camera_volume_reframe_update_mp. */
struct CameraVolumeReframeFollowData {
    /* 0x000 */ vu0_v4 unk_00;
    /* 0x010 */ u8 unk_10[0x50];
    /* 0x060 */ vu0_v4 unk_60;
    /* 0x070 */ u8 unk_70[0x30];
    /* 0x0A0 */ vu0_v4 unk_A0;
    /* 0x0B0 */ vu0_v4 unk_B0;
    /* 0x0C0 */ vu0_v4 unk_C0;
    /* 0x0D0 */ u8 unk_D0[0x40];
    /* 0x110 */ vu0_v4 unk_110;
    /* 0x120 */ u8 unk_120[0x60];
    /* 0x180 */ vu0_v4 unk_180;
    /* 0x190 */ vu0_v4 unk_190;
    /* 0x1A0 */ u8 unk_1A0[0x90];
    /* 0x230 */ vu0_v4 unk_230;
};

/* Used by camera_volume_reframe_update_mp. */
struct CameraVolumeReframeRecord {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ f32 look_height;
    /* 0x08 */ f32 height;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 unk_1C[0xc];
    /* 0x28 */ f32 turn_yaw;
};

/* Used by camera_volume_reframe_update_mp. */
struct CameraVolumeReframeHeroCopy {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ u8 unk_50[0x30];
    /* 0x80 */ vu0_v4 unk_80;
};

/* Used by camera_volume_triggered. */
struct CameraVolumeTriggeredRecord {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 cuboid_index;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 map_path_index;
    /* 0x18 */ u8 unk_18[0x14];
    /* 0x2C */ s16 unk_2C;
    /* 0x2E */ s16 unk_2E;
    /* 0x30 */ u8 unk_30[0x1c];
    /* 0x4C */ s32 cuboid_index2;
};

/* Used by cameras_level_init_mp. */
struct CamerasLevelRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
};

/* Used by duck_list_remove and qwack_duck_end. */
struct QwackDuckEndRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
};

/* Used by flutter_pieces_update. */
struct FlutterPiecesPiece {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 point;
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ u8 unk_40[4];
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 angle;
    /* 0x4C */ f32 swing_size;
    /* 0x50 */ s32 timer;
    /* 0x54 */ u8 state;
    /* 0x55 */ u8 unk_55;
    /* 0x56 */ u8 unk_56[2];
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
};

/* Used by fps_cam_find_target, fps_cam_place and 2 more. */
struct FpsCamCamState {
    /* 0x000 */ vu0_v4 cam_state;
    /* 0x010 */ vu0_v4 unk_10;
    /* 0x020 */ vu0_v4 unk_20;
    /* 0x030 */ vu0_v4 pos;
    /* 0x040 */ f32 angle;
    /* 0x044 */ f32 unk_44;
    /* 0x048 */ f32 unk_48;
    /* 0x04C */ f32 unk_4C;
    /* 0x050 */ f32 yaw_accel;
    /* 0x054 */ f32 unk_54;
    /* 0x058 */ f32 unk_58;
    /* 0x05C */ f32 unk_5C;
    /* 0x060 */ f32 angle2;
    /* 0x064 */ f32 pitch_goal;
    /* 0x068 */ f32 unk_68;
    /* 0x06C */ f32 unk_6C;
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 pitch_factor;
    /* 0x07C */ f32 assist_angle;
    /* 0x080 */ s32 turn_latch;
    /* 0x084 */ s16 counter;
    /* 0x086 */ s16 timer;
    /* 0x088 */ f32 stick_x;
    /* 0x08C */ void *targ;
    /* 0x090 */ vu0_v4 target_last_pos;
    /* 0x0A0 */ vu0_v4 target_motion;
    /* 0x0B0 */ f32 target_weight;
    /* 0x0B4 */ f32 angle3;
    /* 0x0B8 */ f32 angle22;
    /* 0x0BC */ void *owner;
    /* 0x0C0 */ vu0_v4 boom;
    /* 0x0D0 */ u8 unk_D0[0x10];
    /* 0x0E0 */ u16 flags;
    /* 0x0E2 */ u8 unk_E2[2];
    /* 0x0E4 */ void *custom_finder;
    /* 0x0E8 */ void *unk_E8;
    /* 0x0EC */ void *unk_EC;
    /* 0x0F0 */ vu0_v4 unk_F0;
    /* 0x100 */ u8 unk_100[0x10];
    /* 0x110 */ vu0_v4 aim_end;
    /* 0x120 */ f32 range;
    /* 0x124 */ u8 unk_124[8];
    /* 0x12C */ s32 camera_transform_index;
    /* 0x130 */ u8 unk_130[4];
    /* 0x134 */ u8 unk_134[4];
    /* 0x138 */ s32 player;
};

/* Used by fps_cam_frame_matrix_off. */
struct FpsCamFrameCamState {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ f32 angle;
    /* 0x44 */ u8 unk_44[0x1c];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ u8 unk_64[0x7c];
    /* 0xE0 */ u16 unk_E0;
    /* 0xE2 */ u8 unk_E2[0xe];
    /* 0xF0 */ vu0_v4 unk_F0;
};

/* Used by fps_cam_init and hero_init_mp. */
struct FpsCamCamState2 {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ vu0_v4 unk_30;
    /* 0x040 */ f32 yaw;
    /* 0x044 */ s32 unk_44;
    /* 0x048 */ f32 unk_48;
    /* 0x04C */ f32 unk_4C;
    /* 0x050 */ f32 unk_50;
    /* 0x054 */ f32 unk_54;
    /* 0x058 */ u8 unk_58[4];
    /* 0x05C */ f32 unk_5C;
    /* 0x060 */ f32 pitch;
    /* 0x064 */ s32 unk_64;
    /* 0x068 */ f32 unk_68;
    /* 0x06C */ f32 unk_6C;
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ s32 unk_80;
    /* 0x084 */ s16 unk_84;
    /* 0x086 */ s16 unk_86;
    /* 0x088 */ s32 unk_88;
    /* 0x08C */ s32 unk_8C;
    /* 0x090 */ u8 unk_90[0x10];
    /* 0x0A0 */ vu0_v4 unk_A0;
    /* 0x0B0 */ s32 unk_B0;
    /* 0x0B4 */ f32 unk_B4;
    /* 0x0B8 */ f32 unk_B8;
    /* 0x0BC */ s32 exclude_moby;
    /* 0x0C0 */ u8 unk_C0[0x60];
    /* 0x120 */ f32 unk_120;
    /* 0x124 */ u8 unk_124[8];
    /* 0x12C */ s32 unk_12C;
    /* 0x130 */ u8 unk_130[4];
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ s32 unk_138;
    /* 0x13C */ u8 unk_13C[4];
    /* 0x140 */ vu0_v4 unk_140;
};

/* Used by fps_cam_reset. */
struct FpsCamResetCamState {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ vu0_v4 unk_30;
    /* 0x040 */ f32 yaw;
    /* 0x044 */ s32 unk_44;
    /* 0x048 */ u8 unk_48[0x18];
    /* 0x060 */ f32 pitch;
    /* 0x064 */ s32 unk_64;
    /* 0x068 */ u8 unk_68[0x18];
    /* 0x080 */ s32 unk_80;
    /* 0x084 */ u8 unk_84[8];
    /* 0x08C */ s32 unk_8C;
    /* 0x090 */ u8 unk_90[0x10];
    /* 0x0A0 */ vu0_v4 unk_A0;
    /* 0x0B0 */ s32 unk_B0;
    /* 0x0B4 */ f32 pitch2;
    /* 0x0B8 */ f32 pitch22;
    /* 0x0BC */ u8 unk_BC[0x34];
    /* 0x0F0 */ u8 unk_F0[0x50];
    /* 0x140 */ vu0_v4 unk_140;
};

/* Used by fps_cam_target_side. */
struct FpsCamTargetCamState {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ u8 unk_38[8];
    /* 0x40 */ f32 angle;
    /* 0x44 */ u8 unk_44[0x48];
    /* 0x8C */ void *target;
};

/* Used by fps_cam_update and fps_cam_update_mp. */
struct FpsCamRecord {
    /* 0x000 */ u8 unk_00[0x100];
    /* 0x100 */ f32 unk_100;
    /* 0x104 */ f32 stick_y_104;
    /* 0x108 */ f32 unk_108;
    /* 0x10C */ f32 stick_y_10C;
    /* 0x110 */ u8 unk_110[0xa0];
    /* 0x1B0 */ s32 buttons;
};

/* Used by func_L01_003EAF20 and func_L01_003ECDD0. */
struct ClassL01_003eaf20Record {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ u8 unk_08[8];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ u8 unk_28[8];
    /* 0x30 */ vu0_v4 unk_30;
};

/* Used by func_L01_003EB2F0 and func_L01_003ED1F8. */
struct ClassL01_003eb2f0CamDef {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 map_path_index;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 moby_index;
    /* 0x2C */ u8 look_offset[0xd];
    /* 0x39 */ u8 unk_39;
    /* 0x3A */ s16 timer;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 unk_40;
    /* 0x41 */ u8 unk_41;
    /* 0x42 */ u8 unk_42[3];
    /* 0x45 */ u8 unk_45;
    /* 0x46 */ s16 unk_46;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 record_index;
    /* 0x50 */ u8 unk_50[4];
    /* 0x54 */ u8 unk_54;
    /* 0x55 */ u8 unk_55;
    /* 0x56 */ u8 unk_56;
    /* 0x57 */ u8 unk_57[1];
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 unk_5C;
};

/* Used by func_L01_003EB2F0 and func_L01_003ED1F8. */
struct ClassL01_003eb2f0Motion {
    /* 0x00 */ s32 segment;
    /* 0x04 */ f32 offset;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 travelled;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 timer;
};

/* Used by func_L01_003EB9C8. */
struct ClassL01_003eb9c8Record {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ s16 unk_1C;
};

/* Used by func_L01_003EB9C8. */
struct ClassL01_003eb9c8SwingSpring {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ s16 unk_2C;
};

/* Used by func_L01_003EC0B0 and func_L01_003EDFF0. */
struct ClassL01_003ec0b0FollowVars {
    /* 0x000 */ vu0_v4 unk_00;
    /* 0x010 */ u8 unk_10[0x50];
    /* 0x060 */ vu0_v4 unk_60;
    /* 0x070 */ u8 unk_70[0x30];
    /* 0x0A0 */ vu0_v4 unk_A0;
    /* 0x0B0 */ vu0_v4 unk_B0;
    /* 0x0C0 */ vu0_v4 unk_C0;
    /* 0x0D0 */ u8 unk_D0[0x40];
    /* 0x110 */ vu0_v4 unk_110;
    /* 0x120 */ u8 unk_120[0x60];
    /* 0x180 */ vu0_v4 unk_180;
    /* 0x190 */ vu0_v4 unk_190;
    /* 0x1A0 */ u8 unk_1A0[0x90];
    /* 0x230 */ vu0_v4 unk_230;
};

/* Used by func_L01_003EC0B0 and func_L01_003EDFF0. */
struct ClassL01_003ec0b0Record {
    /* 0x00 */ u8 unk_00[2];
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ f32 height;
    /* 0x08 */ f32 height2;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 unk_1C[0xc];
    /* 0x28 */ f32 angle;
};

/* Used by func_L01_003EC0B0 and func_L01_003EDFF0. */
struct ClassL01_003ec0b0Record2 {
    /* 0x0000 */ u8 unk_00[0x80];
    /* 0x0080 */ vu0_v4 unk_80;
    /* 0x0090 */ u8 unk_90[8];
    /* 0x0098 */ f32 yaw;
    /* 0x009C */ u8 unk_9C[0x1630];
    /* 0x16CC */ f32 unk_16CC;
};

/* Used by func_L01_003EDFF0. */
struct ClassL01_003edff0HeroData {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ u8 unk_50[0x30];
    /* 0x80 */ vu0_v4 unk_80;
};

/* Used by func_L02_003C5C48. */
struct ClassL02_003c5c48Record {
    /* 0x00 */ u8 unk_00[0x2c];
    /* 0x2C */ s16 unk_2C;
    /* 0x2E */ s16 unk_2E;
    /* 0x30 */ u8 unk_30[0x18];
    /* 0x48 */ s16 unk_48;
    /* 0x4A */ s16 unk_4A;
};

/* Used by level_up_sparkle_update. */
struct LevelUpSparkleRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 unk_20[0x98];
    /* 0xB8 */ void *parent;
    /* 0xBC */ u8 class_byte;
};

/* Used by music_box_trigger_update. */
struct MusicBoxTriggerVars {
    /* 0x00 */ s32 track_0;
    /* 0x04 */ s32 track_4;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 argument_C;
    /* 0x10 */ s32 argument_10;
};

/* Used by music_box_trigger_update. */
struct MusicBoxTriggerRecord {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ void *pvars;
    /* 0x0C */ u8 unk_0C[0x34];
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ vu0_v4 unk_50;
};

/* Used by qwack_duck_spawn. */
struct QwackDuckEnemy {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 rotation;
    /* 0x20 */ u8 unk_20[0x8a];
    /* 0xAA */ s16 oclass;
    /* 0xAC */ u8 unk_AC[0x14];
    /* 0xC0 */ u8 unk_C0[0x20];
    /* 0xE0 */ vu0_v4 unk_E0;
};

/* Used by reverb_box_update. */
struct ReverbBoxRecord {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ void *pvars;
    /* 0x0C */ u8 unk_0C[0x34];
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ vu0_v4 unk_50;
};

/* Used by ride_attacks_update, ride_fire_at_hero and 3 more. */
struct RideFireRecord {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 level_cuboids_index;
    /* 0x08 */ u8 unk_08[0x2c];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u8 unk_38[4];
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 unk_40[8];
    /* 0x48 */ s32 shot_damage;
    /* 0x4C */ u8 unk_4C[0x10];
    /* 0x5C */ s32 unk_5C;
};

/* Used by ride_particle_spawn, ride_particles_emit and 2 more. */
struct RideParticlesRecord {
    /* 0x000 */ u8 unk_00[4];
    /* 0x004 */ s32 unk_04;
    /* 0x008 */ u8 unk_08[8];
    /* 0x010 */ s32 unk_10;
    /* 0x014 */ s32 unk_14;
    /* 0x018 */ s32 unk_18;
    /* 0x01C */ s32 next_frame;
    /* 0x020 */ f32 unk_20;
    /* 0x024 */ u8 unk_24[0xc];
    /* 0x030 */ f32 progress;
    /* 0x034 */ u8 unk_34[0x20];
    /* 0x054 */ f32 unk_54;
    /* 0x058 */ u8 unk_58[0xc];
    /* 0x064 */ s32 unk_64;
    /* 0x068 */ u8 unk_68[0xd0];
    /* 0x138 */ void *node_138;
    /* 0x13C */ void *node_13C;
    /* 0x140 */ vu0_v4 unk_140;
};

/* Used by ride_particles_update. */
struct RideParticlesRecord2 {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[8];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 angle;
    /* 0x1C */ f32 angle2;
    /* 0x20 */ u8 unk_20[8];
    /* 0x28 */ void *node;
};

/* Used by ride_thin_group. */
struct RideThinGroupRecord {
    /* 0x00 */ u8 unk_00[0x2c];
    /* 0x2C */ s32 moby_group_index;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 unk_34[0xc];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 unk_44[0x9c];
    /* 0xE0 */ f32 unk_E0;
    /* 0xE4 */ s32 unk_E4;
    /* 0xE8 */ s32 alive;
    /* 0xEC */ s32 timer;
};

/* Used by ride_update_progress. */
struct RideUpdateProgressRecord {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ f32 start_radius;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 unk_10[0x20];
    /* 0x30 */ f32 progress;
    /* 0x34 */ u8 unk_34[0x20];
    /* 0x54 */ f32 unk_54;
};

/* Used by arc_effect_update. */
struct ArcEffectArc {
    /* 0x00 */ u8 unk_00[0xc8];
    /* 0xC8 */ void *unk_C8;
    /* 0xCC */ u8 unk_CC[0x4];
    /* 0xD0 */ void *unk_D0;
};

/* Used by camera_aim2_spring. */
struct CameraAim2SpringPoint2 {
    /* 0x00 */ u8 unk_00[0xe4];
    /* 0xE4 */ u8 mode;
    /* 0xE5 */ u8 mode2;
    /* 0xE6 */ s16 unk_E6;
    /* 0xE8 */ f32 unk_E8;
};

/* Used by camera_approach_distance. */
struct CameraApproachDistanceRatchet {
    /* 0x000 */ u8 unk_00[0xf0];
    /* 0x0F0 */ void *unk_F0;
    /* 0x0F4 */ u8 unk_F4[0xc];
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ u8 unk_104[0x27];
    /* 0x12B */ u8 unk_12B;
};

/* Used by camera_arm_length_limit. */
struct CameraArmLengthLimitHeroBlock {
    /* 0x000 */ u8 unk_00[0x104];
    /* 0x104 */ s32 unk_104;
    /* 0x108 */ u8 unk_108[0x2c];
    /* 0x134 */ void *unk_134;
};

/* Used by camera_arm_length_limit. */
struct CameraArmLengthLimitRecord {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ void *follow_block;
    /* 0x74 */ u8 unk_74[0x20];
    /* 0x94 */ s32 player;
};

/* Used by camera_arm_sweep. */
struct CameraArmSweepFollow {
    /* 0x000 */ u8 unk_00[0x60];
    /* 0x060 */ u8 unk_60[0x50];
    /* 0x0B0 */ vu0_v4 pos;
    /* 0x0C0 */ u8 unk_C0[0xc0];
    /* 0x180 */ vu0_v4 dir;
    /* 0x190 */ u8 unk_190[0x80];
    /* 0x210 */ u8 unk_210[0x10];
};

/* Used by camera_arm_sweep. */
struct CameraArmSweepRatchet {
    /* 0x000 */ u8 unk_00[0xf0];
    /* 0x0F0 */ void *unk_F0;
    /* 0x0F4 */ u8 unk_F4[0x37];
    /* 0x12B */ u8 unk_12B;
    /* 0x12C */ u8 unk_12C[0x8];
    /* 0x134 */ void *unk_134;
};

/* Used by camera_arm_sweep. */
struct CameraArmSweepRecord3 {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ void *follow_block;
    /* 0x74 */ u8 unk_74[0x20];
    /* 0x94 */ s32 unk_94;
};

/* Used by camera_fixed_inside. */
struct CameraFixedInsideOwn {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ void *follow_block;
    /* 0x74 */ u8 unk_74[0x12];
    /* 0x86 */ s16 class;
};

/* Used by camera_fixed_update. */
struct CameraFixedRecord2 {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[0x2];
    /* 0x26 */ s16 unk_26;
};

/* Used by camera_fixed_reset. */
struct CameraFixedResetRecord {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 unk_24[0x2];
    /* 0x26 */ s16 unk_26;
};

/* Used by camera_fixed_track. */
struct CameraFixedTrackOwner {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ u8 unk_40[0x30];
    /* 0x70 */ void *follow_block;
};

/* Used by camera_fixed_inside and camera_fixed_track. */
struct CameraFixedTrackRecord {
    /* 0x00 */ u8 unk_00[0x84];
    /* 0x84 */ s16 unk_84;
    /* 0x86 */ u8 unk_86[0xe];
    /* 0x94 */ s32 player;
};

/* Used by camera_fixed_track. */
struct CameraFixedTrackS180 {
    /* 0x00 */ u8 unk_00[0x2c];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 height;
};

/* Used by camera_follow_init. */
struct CameraFollowCamera {
    /* 0x000 */ u8 unk_00[0x54];
    /* 0x054 */ void *unk_54;
    /* 0x058 */ u8 unk_58[0xF8];
    /* 0x150 */ u8 unk_150[0x40];
    /* 0x190 */ vu0_v4 unk_190;
};

/* Used by camera_follow_init. */
struct CameraFollowHero {
    /* 0x000 */ u8 unk_00[0xf0];
    /* 0x0F0 */ s32 unk_F0;
    /* 0x0F4 */ u8 unk_F4[0x2c];
    /* 0x120 */ s16 unk_120;
};

/* Used by camera_follow_motion. */
struct CameraFollowMotionRatchet2 {
    /* 0x000 */ u8 unk_00[0xf0];
    /* 0x0F0 */ void *unk_F0;
    /* 0x0F4 */ u8 unk_F4[0x10];
    /* 0x104 */ s32 unk_104;
    /* 0x108 */ u8 unk_108[0x23];
    /* 0x12B */ u8 unk_12B;
};

/* Used by camera_follow_motion. */
struct CameraFollowMotionRecord2 {
    /* 0x000 */ u8 unk_00[0x24c];
    /* 0x24C */ f32 unk_24C;
    /* 0x250 */ f32 unk_250;
    /* 0x254 */ f32 unk_254;
};

/* Used by camera_follow_params. */
struct CameraFollowParamsRecord2 {
    /* 0x000 */ u8 unk_00[0x180];
    /* 0x180 */ vu0_v4 unk_180;
    /* 0x190 */ vu0_v4 unk_190;
};

/* Used by camera_follow_params. */
struct CameraFollowParamsRecord3 {
    /* 0x00 */ u8 unk_00[0x2c];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
};

/* Used by camera_follow_snap. */
struct CameraFollowSnapArm {
    /* 0x00 */ u8 unk_00[0x2c];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
};

/* Used by camera_follow_vertical. */
struct CameraFollowVerticalFollow {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s16 view_ease_frames;
    /* 0x22 */ u8 unk_22[0x22];
    /* 0x44 */ f32 view_ease_rate;
};

/* Used by camera_look_blocked. */
struct CameraLookBlockedCamera {
    /* 0x000 */ u8 unk_00[0x50];
    /* 0x050 */ void *update;
    /* 0x054 */ u8 unk_54[0x400];
    /* 0x454 */ s32 unk_454;
};

/* Used by camera_match_start_check. */
struct CameraMatchStartCheckSelf {
    /* 0x00 */ u8 unk_00[0x84];
    /* 0x84 */ s16 level_cameras_index;
    /* 0x86 */ u8 unk_86[0xe];
    /* 0x94 */ s32 unk_94;
};

/* Used by camera_moby_collision_restore. */
struct CameraMobyCollisionRestoreRecord {
    /* 0x000 */ u8 unk_00[0x24];
    /* 0x024 */ void *unk_24;
    /* 0x028 */ u8 unk_28[0x70];
    /* 0x098 */ s32 unk_98;
    /* 0x09C */ u8 unk_9C[0x88];
    /* 0x124 */ void *unk_124;
};

/* Used by camera_orient. */
struct CameraOrientPoint {
    /* 0x00 */ u8 unk_00[0xd0];
    /* 0xD0 */ f32 target;
    /* 0xD4 */ u8 unk_D4[0x10];
    /* 0xE4 */ u8 unk_E4;
};

/* Used by camera_place_behind_hero. */
struct CameraPlaceBehindHeroRecord {
    /* 0x00 */ u8 unk_00[0x2c];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
};

/* Used by camera_position_spring_rates. */
struct CameraPositionSpringRatesHero {
    /* 0x000 */ u8 unk_00[0xf0];
    /* 0x0F0 */ void *unk_F0;
    /* 0x0F4 */ u8 unk_F4[0xc];
    /* 0x100 */ s32 unk_100;
};

/* Used by camera_position_update. */
struct CameraPositionVars {
    /* 0x000 */ u8 unk_00[0x100];
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ u8 unk_104[0x22];
    /* 0x126 */ s16 unk_126;
};

/* Used by camera_scripted_init. */
struct CameraScriptedCamera {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ u8 unk_40[0x30];
    /* 0x70 */ void *unk_70;
    /* 0x74 */ u8 unk_74[0xa];
    /* 0x7E */ s16 unk_7E;
};

/* Used by camera_set_extra_yaw. */
struct CameraSetExtraYawObject {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ void *unk_70;
    /* 0x74 */ u8 unk_74[0x12];
    /* 0x86 */ s16 unk_86;
};

/* Used by camera_set_pull_in. */
struct CameraSetPullInRatchet {
    /* 0x000 */ u8 unk_00[0x104];
    /* 0x104 */ s32 unk_104;
    /* 0x108 */ u8 unk_108[0x23];
    /* 0x12B */ u8 unk_12B;
    /* 0x12C */ u8 unk_12C[0x8];
    /* 0x134 */ void *unk_134;
};

/* Used by camera_swing_aim. */
struct CameraSwingAimPlayerCamera {
    /* 0x000 */ u8 unk_00[0x100];
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ u8 unk_104[0x4C];
    /* 0x150 */ u8 unk_150[0x40];
    /* 0x190 */ vu0_v4 target;
};

/* Used by camera_swing_update. */
struct CameraSwingHeroData2 {
    /* 0x000 */ u8 unk_00[0x100];
    /* 0x100 */ s32 ratchet_state;
    /* 0x104 */ u8 unk_104[0x34];
    /* 0x138 */ s32 unk_138;
};

/* Used by camera_system_init. */
struct CameraSystemCameraObject2 {
    /* 0x00 */ u8 unk_00[0x74];
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ u8 unk_7C;
    /* 0x7D */ u8 unk_7D;
    /* 0x7E */ s16 unk_7E;
    /* 0x80 */ s16 unk_80;
    /* 0x82 */ s16 unk_82;
    /* 0x84 */ s16 unk_84;
    /* 0x86 */ s16 unk_86;
    /* 0x88 */ u8 unk_88;
    /* 0x89 */ u8 unk_89;
    /* 0x8A */ s16 unk_8A;
    /* 0x8C */ s16 unk_8C;
    /* 0x8E */ s16 unk_8E;
    /* 0x90 */ u8 unk_90[0x4];
    /* 0x94 */ s32 player;
    /* 0x98 */ u8 unk_98[0x18];
    /* 0xB0 */ u8 unk_B0[0x10];
};

/* Used by camera_system_init. */
struct CameraSystemRecord2 {
    /* 0x00 */ u8 unk_00[0xc];
    /* 0x0C */ u16 unk_0C;
    /* 0x0E */ u8 unk_0E[0xe];
    /* 0x1C */ void *unk_1C;
};

/* Used by camera_vehicle_aim. */
struct CameraVehicleAimVehicleInfo {
    /* 0x000 */ u8 unk_00[0x2d0];
    /* 0x2D0 */ void *unk_2D0;
    /* 0x2D4 */ u8 unk_2D4[0x28];
    /* 0x2FC */ s16 vehicle_camera_fov_index;
    /* 0x2FE */ u8 unk_2FE[0x12];
    /* 0x310 */ f32 unk_310;
};

/* Used by camera_vehicle_init. */
struct CameraVehicleCollResult {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ void *unk_18;
    /* 0x1C */ u8 unk_1C[0x14];
    /* 0x30 */ vu0_v4 prev_position;
};

/* Used by camera_vehicle_move. */
struct CameraVehicleMoveVehicleVars {
    /* 0x000 */ u8 unk_00[0x713];
    /* 0x713 */ u8 unk_713;
    /* 0x714 */ u8 unk_714[0xc];
    /* 0x720 */ void *unk_720;
};

/* Used by camera_volume_hero_inside. */
struct CameraVolumeHeroInsideCurrent {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ void *follow_data;
    /* 0x74 */ u8 unk_74[0x12];
    /* 0x86 */ s16 unk_86;
};

/* Used by camera_volume_hero_inside. */
struct CameraVolumeHeroInsideRecord {
    /* 0x00 */ u8 unk_00[0x84];
    /* 0x84 */ s16 level_cameras_index;
    /* 0x86 */ u8 unk_86[0xe];
    /* 0x94 */ s32 unk_94;
};

/* Used by camera_volume_hero_inside. */
struct CameraVolumeHeroInsideVars {
    /* 0x000 */ u8 unk_00[0x100];
    /* 0x100 */ s32 mode;
    /* 0x104 */ u8 unk_104[0xc];
    /* 0x110 */ f32 unk_110;
};

/* Used by camera_volume_reframe_update. */
struct CameraVolumeReframeCurrent {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ vu0_v4 record_pos;
    /* 0x40 */ u8 unk_40[0x30];
    /* 0x70 */ void *follow_data;
};

/* Used by camera_volume_reframe_update. */
struct CameraVolumeReframeS180 {
    /* 0x00 */ u8 unk_00[0x2c];
    /* 0x2C */ f32 distance;
    /* 0x30 */ f32 height;
};

/* Used by fps_cam_place. */
struct FpsCamPlaceRecord {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ vu0_v4 pos;
    /* 0x040 */ u8 unk_40[0x7c];
    /* 0x0BC */ void *skip_moby;
    /* 0x0C0 */ u8 unk_C0[0x20];
    /* 0x0E0 */ u16 flags;
    /* 0x0E2 */ u8 unk_E2[0x42];
    /* 0x124 */ f32 len;
    /* 0x128 */ f32 vel_x;
};

/* Used by fps_cam_update. */
struct FpsCamTarg {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
};

/* Used by reverb_box_update. */
struct ReverbBoxVars {
    /* 0x00 */ u8 reverb_type;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 feedback;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ s32 depth;
};

/* Used by ride_held_moby_place. */
struct RideHeldMobyPlaceVars {
    /* 0x00 */ u8 unk_00[0x60];
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 cuboid_index;
    /* 0x68 */ u8 unk_68[0x8];
    /* 0x70 */ u8 unk_70[0x10];
    /* 0x80 */ vu0_v4 unk_80;
};

/* Used by rumble_clear_all. */
struct RumbleClearAllStep2 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02[0x8];
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ u8 unk_0E;
};

/* Used by rumble_stop. */
struct RumbleStopStep {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02[0x4];
    /* 0x06 */ s16 unk_06;
};

/* Used by camera_end_current. */
struct CameraEndCurrentCameraObj {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ u8 unk_40[0x3e];
    /* 0x7E */ s16 unk_7E;
};

/* Used by camera_fixed_inside, camera_fixed_track and 2 more. */
struct CameraFixedInsidePlayerCamera {
    /* 0x00 */ u8 unk_00[0x50];
    /* 0x50 */ void *follow_camera;
    /* 0x54 */ void *unk_54;
    /* 0x58 */ u8 unk_58[0xF8];
    /* 0x150 */ u8 unk_150[0x10];
};

/* Used by camera_flythrough_update. */
struct CameraFlythroughMotion2 {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ f32 offset;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 travelled;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 timer;
};

/* Used by camera_flythrough_update. */
struct CameraFlythroughRecord3 {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 map_path_index;
    /* 0x24 */ s32 map_path_index2;
    /* 0x28 */ s32 moby_index;
    /* 0x2C */ u8 unk_2C[0xe];
    /* 0x3A */ s16 timer;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 unk_40[0x6];
    /* 0x46 */ s16 unk_46;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 record_index;
    /* 0x50 */ u8 unk_50[0x8];
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ s32 moby_index2;
};

/* Used by camera_follow_vertical. */
struct CameraFollowVerticalHeroInfo2 {
    /* 0x000 */ u8 unk_00[0x100];
    /* 0x100 */ s32 state;
    /* 0x104 */ u8 unk_104[0x10];
    /* 0x114 */ f32 unk_114;
    /* 0x118 */ u8 unk_118[0x8];
    /* 0x120 */ s16 unk_120;
    /* 0x122 */ s16 unk_122;
    /* 0x124 */ s16 unk_124;
    /* 0x126 */ u8 unk_126[0x2];
    /* 0x128 */ s16 unk_128;
    /* 0x12A */ u8 unk_12A;
};

/* Used by camera_ground_below, camera_platform_ride and 1 more. */
struct CameraGroundBelowRecord {
    /* 0x000 */ u8 unk_00[0x50];
    /* 0x050 */ void *camera;
    /* 0x054 */ u8 unk_54[0xC];
    /* 0x060 */ u8 unk_60[0x20];
    /* 0x080 */ u8 unk_80[0x10];
    /* 0x090 */ u8 unk_90[0xC0];
    /* 0x150 */ u8 unk_150[0x304];
    /* 0x454 */ s32 unk_454;
};

/* Used by camera_lock_on_turn, camera_manual_input and 2 more. */
struct CameraLockOnTurnFollow {
    /* 0x000 */ u8 unk_00[0x22];
    /* 0x022 */ s16 unk_22;
    /* 0x024 */ u8 unk_24[0x1d0];
    /* 0x1F4 */ f32 turn_speed;
    /* 0x1F8 */ u8 unk_1F8[0xc];
    /* 0x204 */ f32 unk_204;
    /* 0x208 */ u8 unk_208[0x40];
    /* 0x248 */ s16 unk_248;
};

/* Used by camera_lock_stick and camera_steer_to. */
struct CameraLockStick {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ u8 unk_14[0x8];
    /* 0x1C */ f32 unk_1C;
};

/* Used by camera_move_collide and camera_reset_follow. */
struct CameraMoveCollideUpdate {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ u8 unk_40[0x4a];
    /* 0x8A */ s16 unk_8A;
};

/* Used by camera_platform_ride. */
struct CameraPlatformRidePlatform {
    /* 0x00 */ u8 bsphere[0x18];
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 unk_1C[0x8e];
    /* 0xAA */ s16 oclass;
};

/* Used by camera_reset_follow. */
struct CameraResetFollowCameraObject {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ u8 unk_40[0x30];
    /* 0x70 */ void *unk_70;
    /* 0x74 */ u8 unk_74[0x9];
    /* 0x7D */ u8 unk_7D;
    /* 0x7E */ s16 unk_7E;
    /* 0x80 */ u8 unk_80[0xe];
    /* 0x8E */ s16 unk_8E;
};

/* Used by camera_vehicle_init, hero_take_hit and 1 more. */
struct CameraVehicle {
    /* 0x000 */ u8 unk_00[0x2d0];
    /* 0x2D0 */ void *moby;
    /* 0x2D4 */ u8 unk_2D4[0x28];
    /* 0x2FC */ s16 unk_2FC;
};

/* Used by camera_volume_apply. */
struct CameraVolumeApplyRecord4 {
    /* 0x000 */ u8 unk_00[0x15c];
    /* 0x15C */ f32 unk_15C;
    /* 0x160 */ f32 unk_160;
    /* 0x164 */ u8 unk_164[0x10c];
    /* 0x270 */ s32 unk_270;
};

/* Used by moby_sticking_beacon_update. */
struct MobyStickingBeaconHero {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x70];
    /* 0x98 */ s32 unk_98;
};

/* Used by moby_sticking_beacon_update. */
struct MobyStickingBeaconRatchet {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x70];
    /* 0x98 */ s32 unk_98;
};

/* Used by moby_sticking_beacon_update. */
struct MobyStickingBeaconRecord {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x70];
    /* 0x98 */ s32 unk_98;
};

/* Used by qwack_duck_spawn. */
struct QwackDuckSpawnRecord {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 unk_14[0x10];
    /* 0x24 */ f32 unk_24;
};

/* Used by ride_fire_shot and ride_thin_group. */
struct RideFireShotVars {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 level_cuboids_l_index;
    /* 0x08 */ u8 unk_08[0x24];
    /* 0x2C */ s32 moby_group_index;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 unk_34[0x8];
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 unk_44[0x4];
    /* 0x48 */ s32 shot_damage; /* the damage of its homing shot */
    /* 0x4C */ u8 unk_4C[0x10];
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ u8 unk_60[0x80];
    /* 0xE0 */ f32 unk_E0;
    /* 0xE4 */ s32 unk_E4;
    /* 0xE8 */ s32 alive;
    /* 0xEC */ s32 timer;
};

#endif
