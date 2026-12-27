#ifndef STRUCTS_GLOBALS_CAMERA_H
#define STRUCTS_GLOBALS_CAMERA_H

/*
 * Globals of camera. A struct has the fields that the code reads and writes; the rest is unknown.
 */

#include "common.h"
#include "vu0.h"

/* `camera_help_entries`. */
struct CameraHelpEntries {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
};

/* `camera_instance_table`, the data at 0x1C. */
struct CameraInstanceTableParams {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s32 path;
    /* 0x24 */ u8 unk_24[0x4];
    /* 0x28 */ s16 unk_28[4];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s16 prepared;
    /* 0x36 */ s16 camera_ahead;
    /* 0x38 */ u8 unk_38[0x4];
    /* 0x3C */ u8 alt_hero_path;
    /* 0x3D */ u8 unk_3D[0x3];
};

/* `camera_instance_table`. */
struct CameraInstanceTable {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ struct CameraInstanceTableParams *params;
};

/* `camera_mode_table`. */
struct CameraModeTable {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0x4];
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 update_fn;
    /* 0x10 */ s32 unk_10;
};

/* `camera_option_values`. */
struct CameraOptionValues {
    /* 0x00 */ s32 cur;
    /* 0x04 */ s32 min;
    /* 0x08 */ s32 max;
};

/* `camera_transform`, the data at 0x50. */
struct CameraTransformObject {
    /* 0x00 */ vu0_v4 pos;
    /* 0x10 */ u8 unk_10[0x6C];
    /* 0x7C */ u8 unk_7C;
    /* 0x7D */ u8 unk_7D[0x9];
    /* 0x86 */ s16 unk_86;
    /* 0x88 */ u8 unk_88[0xC];
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ u8 unk_98[0x8];
};

/* `camera_transform`, the data at 0x54. */
struct CameraTransformUnk54 {
    /* 0x00 */ vu0_v4 pos;
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ vu0_q unk_20;
    /* 0x30 */ vu0_q position;
    /* 0x40 */ u8 unk_40[0x30];
    /* 0x70 */ u8 *unk_70;
    /* 0x74 */ u8 unk_74[0x8];
    /* 0x7C */ u8 unk_7C;
    /* 0x7D */ u8 unk_7D[0x9];
    /* 0x86 */ s16 unk_86;
    /* 0x88 */ u8 unk_88[0xC];
    /* 0x94 */ s32 index;
    /* 0x98 */ u8 unk_98[0x8];
};

/* `camera_transform`, the data at 0x150, the data at 0xF0. */
struct CameraTransformUnk150UnkF0 {
    /* 0x00 */ u8 unk_00[0xC0];
    /* 0xC0 */ vu0_v4 unk_C0;
};

/* `camera_transform`, the data at 0x150, the data at 0x134. */
struct CameraTransformUnk150Unk134 {
    /* 0x000 */ u8 unk_00[0x100];
    /* 0x100 */ f32 unk_100;
    /* 0x104 */ f32 unk_104;
    /* 0x108 */ u8 unk_108[0x98];
    /* 0x1A0 */ s32 unk_1A0;
};

/* `camera_transform`. */
struct CameraTransform {
    /* 0x000 */ f32 pos;
    /* 0x004 */ f32 y;
    /* 0x008 */ f32 z;
    /* 0x00C */ u8 unk_0C[0x4];
    /* 0x010 */ f32 unk_10;
    /* 0x014 */ f32 pitch;
    /* 0x018 */ f32 yaw;
    /* 0x01C */ u8 unk_1C[0x4];
    /* 0x020 */ f32 shake;
    /* 0x024 */ u8 unk_24[0x4];
    /* 0x028 */ s32 timer;
    /* 0x02C */ s32 timer_2C;
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ u8 unk_34[0x4];
    /* 0x038 */ s32 unk_38;
    /* 0x03C */ u8 unk_3C[0x4];
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44[0x4];
    /* 0x048 */ s32 unk_48;
    /* 0x04C */ u8 unk_4C[0x4];
    /* 0x050 */ struct CameraTransformObject *object;
    /* 0x054 */ struct CameraTransformUnk54 *unk_54;
    /* 0x058 */ u8 unk_58[0x8];
    /* 0x060 */ u8 unk_60;
    /* 0x061 */ u8 unk_61[0xF];
    /* 0x070 */ void *follow;
    /* 0x074 */ u8 unk_74[0xC];
    /* 0x080 */ u8 unk_80[0x10];
    /* 0x090 */ vu0_v4 unk_90;
    /* 0x0A0 */ u8 unk_A0[0x30];
    /* 0x0D0 */ f32 look_height;
    /* 0x0D4 */ u8 unk_D4[0x12];
    /* 0x0E6 */ s16 unk_E6;
    /* 0x0E8 */ u8 unk_E8[0x4];
    /* 0x0EC */ f32 unk_EC;
    /* 0x0F0 */ f32 scale;
    /* 0x0F4 */ u8 unk_F4[0x14];
    /* 0x108 */ f32 unk_108[6];
    /* 0x120 */ u8 unk_120[0x4];
    /* 0x124 */ s32 moby;
    /* 0x128 */ f32 rate;
    /* 0x12C */ f32 unk_12C;
    /* 0x130 */ s32 mode;
    /* 0x134 */ u8 unk_134[0x10];
    /* 0x144 */ u8 *unk_144;
    /* 0x148 */ s32 unk_148;
    /* 0x14C */ u8 unk_14C[0x4];
    /* 0x150 */ u8 unk_150[0x40];
    /* 0x190 */ vu0_v4 position;
    /* 0x1A0 */ u8 unk_1A0[0x8];
    /* 0x1A8 */ f32 unk_1A8;
    /* 0x1AC */ u8 unk_1AC[0x14];
    /* 0x1C0 */ vu0_v4 hero_carry;
    /* 0x1D0 */ vu0_v4 unk_1D0;
    /* 0x1E0 */ u8 unk_1E0[0xC];
    /* 0x1EC */ s32 state324;
    /* 0x1F0 */ u8 unk_1F0[0x10];
    /* 0x200 */ u8 look_matrix[48];
    /* 0x230 */ vu0_q look_position;
    /* 0x240 */ u8 *frame;
    /* 0x244 */ u8 *vehicle;
    /* 0x248 */ u8 unk_248[0x4];
    /* 0x24C */ s32 requested_class;
    /* 0x250 */ u8 unk_250[0x10];
    /* 0x260 */ f32 unk_260;
    /* 0x264 */ u8 unk_264[0x3C];
    /* 0x2A0 */ s16 counter;
    /* 0x2A2 */ u8 unk_2A2[0x1];
    /* 0x2A3 */ u8 unk_2A3;
    /* 0x2A4 */ u8 unk_2A4[0x14];
    /* 0x2B8 */ f32 unk_2B8;
    /* 0x2BC */ u8 unk_2BC[0x4];
    /* 0x2C0 */ f32 unk_2C0;
    /* 0x2C4 */ u8 unk_2C4[0x4];
    /* 0x2C8 */ f32 unk_2C8;
    /* 0x2CC */ u8 unk_2CC[0xC];
    /* 0x2D8 */ s32 unk_2D8;
    /* 0x2DC */ u8 unk_2DC[0x48];
    /* 0x324 */ s32 unk_324;
    /* 0x328 */ u8 unk_328[0x58];
    /* 0x380 */ vu0_q vector;
    /* 0x390 */ u8 unk_390[0x80];
    /* 0x410 */ vu0_v4 unk_410;
    /* 0x420 */ s32 unk_420;
    /* 0x424 */ f32 unk_424;
    /* 0x428 */ f32 unk_428;
    /* 0x42C */ f32 unk_42C;
    /* 0x430 */ f32 unk_430;
    /* 0x434 */ s32 unk_434;
    /* 0x438 */ u8 unk_438[0x1];
    /* 0x439 */ u8 unk_439;
    /* 0x43A */ u8 unk_43A[0x16];
    /* 0x450 */ s32 unk_450;
    /* 0x454 */ u8 unk_454[0x4];
    /* 0x458 */ s32 unk_458;
    /* 0x45C */ u8 unk_45C[0x4];
};

/* `camera_view_blocks`. */
struct CameraViewBlocks {
    /* 0x000 */ u8 unk_00[0x20];
    /* 0x020 */ f32 unk_20[4];
    /* 0x030 */ u8 unk_30[0xA4];
    /* 0x0D4 */ f32 unk_D4;
    /* 0x0D8 */ f32 unk_D8;
    /* 0x0DC */ f32 unk_DC;
    /* 0x0E0 */ s32 unk_E0;
    /* 0x0E4 */ u8 unk_E4[0x37C];
};

/* `camera_view_slots`. */
struct CameraViewSlots {
    /* 0x000 */ vu0_q unk_00;
    /* 0x010 */ u8 unk_10[0x1B0];
    /* 0x1C0 */ vu0_v4 unk_1C0;
    /* 0x1D0 */ u8 unk_1D0[0x1B0];
    /* 0x380 */ u8 unk_380[64];
    /* 0x3C0 */ u8 unk_3C0[0xA0];
};

/* `level_cameras`. */
struct LevelCameras {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ f32 angle;
    /* 0x1C */ void *unk_1C;
};

/* `level_cameras_mp`, the data at 0x1C. */
struct LevelCamerasMpInfo {
    /* 0x000 */ u8 unk_00[0x4];
    /* 0x004 */ void *obj;
    /* 0x008 */ s32 sphere;
    /* 0x00C */ s32 cuboid;
    /* 0x010 */ s32 cylinder;
    /* 0x014 */ u8 unk_14[0x8];
    /* 0x01C */ u8 unk_1C;
    /* 0x01D */ u8 unk_1D[0x2];
    /* 0x01F */ u8 unk_1F;
    /* 0x020 */ u8 *state[1];
    /* 0x024 */ s16 flag24;
    /* 0x026 */ s16 flag26;
    /* 0x028 */ f32 was_asked;
    /* 0x02C */ f32 angle;
    /* 0x030 */ f32 yaw;
    /* 0x034 */ s32 unk_34;
    /* 0x038 */ f32 dist;
    /* 0x03C */ f32 along;
    /* 0x040 */ f32 height[2];
    /* 0x048 */ s16 unk_48;
    /* 0x04A */ s16 unk_4A;
    /* 0x04C */ u8 unk_4C[0x4];
    /* 0x050 */ f32 side_velocity[4];
    /* 0x060 */ f32 unk_60[4];
    /* 0x070 */ f32 unk_70[4];
    /* 0x080 */ f32 unk_80[4];
    /* 0x090 */ f32 unk_90[4];
    /* 0x0A0 */ f32 fov_degrees[4];
    /* 0x0B0 */ f32 unk_B0[4];
    /* 0x0C0 */ f32 unk_C0[4];
    /* 0x0D0 */ u8 unk_D0[0x10];
    /* 0x0E0 */ f32 target_z[4];
    /* 0x0F0 */ f32 unk_F0[4];
    /* 0x100 */ s32 unk_100[4];
};

/* `level_cameras_mp`. */
struct LevelCamerasMp {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 pitch;
    /* 0x18 */ f32 yaw;
    /* 0x1C */ struct LevelCamerasMpInfo *info;
};

/* `screen_width`. */
struct ScreenWidth {
    /* 0x00 */ s32 w;
    /* 0x04 */ s32 height;
    /* 0x08 */ s32 x;
    /* 0x0C */ s32 y;
    /* 0x10 */ s32 left;
    /* 0x14 */ s32 top;
    /* 0x18 */ s32 right;
    /* 0x1C */ s32 bottom;
};

/* `mp_draw_environment_packet`. */
struct MpDrawEnvironmentPacket {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ unsigned long frame1;
    /* 0x18 */ u8 unk_18[0x8];
    /* 0x20 */ unsigned long frame2;
    /* 0x28 */ u8 unk_28[0x8];
    /* 0x30 */ unsigned long zbuf1;
    /* 0x38 */ u8 unk_38[0x8];
    /* 0x40 */ unsigned long zbuf2;
    /* 0x48 */ u8 unk_48[0x8];
    /* 0x50 */ unsigned long xyoffset1;
    /* 0x58 */ u8 unk_58[0x8];
    /* 0x60 */ unsigned long xyoffset2;
};

/* `mp_game_camera_bodies`. */
struct MpGameCameraBodies {
    /* 0x000 */ u8 unk_00[0x20];
    /* 0x020 */ f32 unk_20[4];
    /* 0x030 */ u8 unk_30[0x430];
};

/* `mp_game_camera_heroes`, the data at 0x134. */
struct MpGameCameraHeroesUnk134 {
    /* 0x000 */ u8 unk_00[0x100];
    /* 0x100 */ f32 unk_100;
    /* 0x104 */ f32 unk_104;
};

/* `mp_game_camera_heroes`. */
struct MpGameCameraHeroes {
    /* 0x000 */ u8 unk_00[0x134];
    /* 0x134 */ struct MpGameCameraHeroesUnk134 *unk_134;
    /* 0x138 */ u8 unk_138[0x328];
};

#endif
