#ifndef STRUCTS_CRASH_SITE_RECORDS_H
#define STRUCTS_CRASH_SITE_RECORDS_H

/* Records that the crash site code reads and writes and that no other header has.
   Fields named unk_XX are read or written, but their meaning is not known. */

#include "common.h"
#include "vu0.h"

struct Moby;

/* Used by moby_spray_glares_along_up. */
struct MobySprayGlaresMobyBytes {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 unk_20[0x4];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x4];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 unk_30[0xb0];
    /* 0xE0 */ vu0_v4 up_offset;
};

/* Used by moving_l17_platform_nearer_end. */
struct MovingPlatformNearerVars {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ vu0_v4 unk_70;
    /* 0x80 */ u8 unk_80[0x24];
    /* 0xA4 */ f32 rise;
    /* 0xA8 */ u8 unk_A8[0x18];
    /* 0xC0 */ s32 unk_C0;
};

/* Used by rail_camera_activate and rail_camera_setup. */
struct RailCameraRecord2 {
    /* 0x00 */ vu0_v4 camera;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ vu0_v4 camera2;
    /* 0x50 */ u8 unk_50[0x20];
    /* 0x70 */ void *unk_70;
    /* 0x74 */ u8 unk_74[0x10];
    /* 0x84 */ s16 camera_instance_index;
    /* 0x86 */ u8 unk_86[0xe];
    /* 0x94 */ s32 unk_94;
};

/* Used by rail_camera_setup. */
struct RailCameraSetupRecord {
    /* 0x000 */ vu0_v4 unk_00;
    /* 0x010 */ f32 unk_10;
    /* 0x014 */ f32 unk_14;
    /* 0x018 */ s32 unk_18;
    /* 0x01C */ s16 unk_1C;
    /* 0x01E */ u8 unk_1E[2];
    /* 0x020 */ f32 unk_20;
    /* 0x024 */ s32 unk_24;
    /* 0x028 */ u8 unk_28[8];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ f32 unk_34;
    /* 0x038 */ f32 unk_38;
    /* 0x03C */ s32 unk_3C;
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44[0xbc];
    /* 0x100 */ vu0_v4 unk_100;
    /* 0x110 */ u8 unk_110[0x10];
    /* 0x120 */ vu0_v4 unk_120;
};

/* Used by rail_camera_setup. */
struct RailCameraSetupRecord2 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
};

/* Used by rail_camera_setup. */
struct RailCameraSetupRecord3 {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ u8 unk_10[0x10];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ s16 unk_2C;
};

/* Used by rail_camera_setup. */
struct RailCameraSetupRecord4 {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ u8 unk_44[4];
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
};

/* Used by rail_camera_setup. */
struct RailCameraSetupRecord5 {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ u8 unk_08[8];
    /* 0x10 */ f32 unk_10;
};

/* Used by rail_camera_update. */
struct RailCameraRecord {
    /* 0x00 */ vu0_v4 unk_00;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0x10];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ u8 unk_50[0x20];
    /* 0x70 */ void *cam_data;
    /* 0x74 */ u8 unk_74[0x10];
    /* 0x84 */ s16 camera_instance_index;
    /* 0x86 */ u8 unk_86[0xe];
    /* 0x94 */ s32 view;
};

/* Used by rail_camera_setup. */
struct RailCameraSetupG100 {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ f32 unk_40;
};

/* Used by aim_l17_cone_target_search. */
struct AimL17ConeTargetSearchSeeThrough {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ void *unk_24;
    /* 0x28 */ u8 unk_28[0x70];
    /* 0x98 */ s32 unk_98;
};

/* Used by bomb_game_bomb_update, moving_l17_platform_update and 1 more. */
struct MovingL17PlatformRecord2 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 unk_14[0x30];
    /* 0x44 */ u16 unk_44;
};

#endif
