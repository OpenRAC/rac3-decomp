#ifndef STRUCTS_CAMERA_TYPES_H
#define STRUCTS_CAMERA_TYPES_H

/* Types that several camera files use. */

#include "version.h"
#include "common.h"
#include "vu0.h"
#include "structs/collision_types.h"

typedef struct {
    /* 0x00 */ s32 ids[4];
    /* 0x10 */ s32 min_delay;
    /* 0x14 */ s32 max_delay;
    /* 0x18 */ s32 delay_timer;
    /* 0x1C */ s32 sound;
    /* 0x20 */ s32 sound2;
    /* 0x24 */ s32 id_index;
    /* 0x28 */ s32 pad28;
    /* 0x2C */ s32 id_index2;
} AmbientBoxSwitchVars;

typedef struct {
    /* 0x000 */ u8 pad[0xC8];
    /* 0x0C8 */ f32 max_step;
    /* 0x0CC */ f32 target;
    /* 0x0D0 */ u8 unk_D0[0x390];
} CameraBlackFadeTrack;

typedef struct {
    /* 0x00 */ s32 pad[3];
    /* 0x0C */ s32 ticks;
    /* 0x10 */ f32 rate;
    /* 0x14 */ s32 counter;
} CameraBlendTiming;

typedef struct {
    /* 0x0000 */ u8 pad0[0x4954 + DISC_TOC_SHIFT];
    /* 0x4954 */ s32 unk_4954;
    /* 0x4958 */ u8 unk_4958[0xCD0];
    /* 0x5628 */ u8 fX[1];
} CameraHelpDiscToc;

typedef struct {
    /* 0x000 */ u8 pad0[0x100];
    /* 0x100 */ f32 rx;
    /* 0x104 */ f32 ry;
    /* 0x108 */ u8 unk_108[0x98];
    /* 0x1A0 */ s32 held;
} CameraPadInput;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_q height;
    /* 0x20 */ vu0_q height_start;
    /* 0x30 */ vu0_q rise_target;
    /* 0x40 */ u8 pad40[0xA4];
    /* 0xE4 */ u8 mode;
    /* 0xE5 */ u8 old_mode;
    /* 0xE6 */ s16 blend_frames;
    /* 0xE8 */ f32 blend_rate;
    /* 0xEC */ f32 rise_rate;
    /* 0xF0 */ f32 rise_height;
    /* 0xF4 */ s16 rise_frames;
    /* 0xF6 */ u8 padF6;
    /* 0xF7 */ u8 rise_tick;
} CameraVerticalState;

typedef struct {
    /* 0x000 */ u8 pad[0xD4];
    /* 0x0D4 */ f32 max_step;
    /* 0x0D8 */ f32 max_step2;
    /* 0x0DC */ f32 target;
    /* 0x0E0 */ u8 unk_E0[0x380];
} CameraWhiteFlashTrack;

typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s16 frames_asked[4];
    /* 0x28 */ s16 was_asked[4];
    /* 0x30 */ s16 steer_frames[4];
    /* 0x38 */ u8 unk_38[4];
    /* 0x3C */ u8 unk_3C[4];
} LookCameraVars;

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
    /* 0x08 */ s32 c;
    /* 0x0C */ s32 d;
} ModelViewerEntry;

typedef struct {
    /* 0x000 */ u8 pad0[0x40];
    /* 0x040 */ u8 pos[0x10];
    /* 0x050 */ u8 unk_50[0xA0];
    /* 0x0F0 */ u8 *unk_F0;
    /* 0x0F4 */ s32 unk_F4;
    /* 0x0F8 */ s32 unk_F8;
    /* 0x0FC */ s32 unk_FC;
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ s32 unk_104;
    /* 0x108 */ u8 unk_108[0x14];
    /* 0x11C */ s32 unk_11C;
    /* 0x120 */ u8 unk_120[0x6];
    /* 0x126 */ s16 unk_126;
    /* 0x128 */ u8 unk_128[0x4];
    /* 0x12C */ u8 unk_12C;
    /* 0x12D */ u8 unk_12D[0x6];
    /* 0x133 */ u8 unk_133;
    /* 0x134 */ CameraPadInput *unk_134;
    /* 0x138 */ u8 unk_138[0xC];
    /* 0x144 */ s32 unk_144;
    /* 0x148 */ f32 angle;
    /* 0x14C */ u8 unk_14C[0x164];
} MpCameraHeroState;

typedef struct {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s16 view_ease_frames;
    /* 0x022 */ u8 unk_22[0x22];
    /* 0x044 */ f32 view_ease_rate;
    /* 0x048 */ u8 unk_48[0x18];
    /* 0x060 */ CameraVerticalState v;
} MpFollowData;

typedef struct {
    /* 0x00 */ u8 pad0[0x4E];
    /* 0x4E */ s16 unk_4E;
} P210;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0xC];
    /* 0x10 */ s32 unk_10;
} P260;

struct CameraTransformUnk150Unk134;
struct CameraTransformUnk150UnkF0;
struct Moby;

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ s32 volume;
    /* 0x10 */ u8 pad10[8];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19[7];
} AmbientBoxDistanceUpdateView;

typedef struct {
    /* 0x00 */ s32 sound_index;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 timer;
    /* 0x10 */ s32 sound_slot;
} AmbientBoxRandomVars;

typedef struct {
    /* 0x00 */ f32 near_distance;
    /* 0x04 */ f32 far_distance;
    /* 0x08 */ u8 pad8[4];
    /* 0x0C */ s32 volume;
    /* 0x10 */ u8 pad10[8];
    /* 0x18 */ u8 flags;
    /* 0x19 */ u8 unk_19[7];
} AmbientBoxUpdateView;

typedef struct {
    /* 0x00 */ u8 unk_00[6];
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ u8 unk_08[4];
    /* 0x0C */ f32 far_distance;
} Approach;

typedef struct {
    /* 0x00 */ u8 pad[8];
    /* 0x08 */ s32 (*test)(u8 *);
} Callbacks;

typedef struct {
    /* 0x00 */ s32 unused[4];
    /* 0x10 */ f32 vals[9];
} CamK;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ u8 unk_04[0x18];
    /* 0x1C */ f32 gain;
    /* 0x20 */ f32 damping;
    /* 0x24 */ u8 unk_24[4];
    /* 0x28 */ f32 value;
    /* 0x2C */ f32 target;
    /* 0x30 */ f32 velocity;
    /* 0x34 */ f32 accel;
    /* 0x38 */ f32 decel;
} FollowCameraLookUp;

typedef struct {
    /* 0x000 */ u8 unk_00[0xD0];
    /* 0x0D0 */ f32 height;
    /* 0x0D4 */ f32 height_target;
    /* 0x0D8 */ f32 height_gain;
    /* 0x0DC */ f32 height_velocity;
    /* 0x0E0 */ u8 unk_E0[0x19];
    /* 0x0F9 */ u8 unk_F9;
    /* 0x0FA */ s16 height_set;
    /* 0x0FC */ u8 unk_FC[0x8];
    /* 0x104 */ f32 spring_gain;
    /* 0x108 */ f32 spring_damping;
    /* 0x10C */ s16 spring_frames;
} Look;

typedef struct {
    /* 0x00 */ u8 unk_00[0x2C];
    /* 0x2C */ f32 distance;
    /* 0x30 */ f32 height;
    /* 0x34 */ u8 unk_34[0x8];
    /* 0x3C */ s16 distance_set;
    /* 0x3E */ s16 height_set;
    /* 0x40 */ f32 distance_target;
    /* 0x44 */ f32 distance_velocity;
    /* 0x48 */ f32 distance_gain;
    /* 0x4C */ f32 height_target;
    /* 0x50 */ f32 height_velocity;
    /* 0x54 */ f32 height_gain;
    /* 0x58 */ f32 rest_distance;
} FollowCameraArm;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ f32 max_speed;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
} Stick;

typedef struct {
    /* 0x00 */ u8 unk_00[0x3C];
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ u8 unk_4C[2];
    /* 0x4E */ s16 unk_4E;
} Steer;

typedef struct {
    /* 0x000 */ u8 unk_00[0x10];
    /* 0x010 */ s16 unk_10;
    /* 0x012 */ u8 unk_12[0xE];
    /* 0x020 */ FollowCameraLookUp view;
    /* 0x05C */ u8 unk_5C[0x4];
    /* 0x060 */ Look look;
    /* 0x170 */ u8 unk_170[0x10];
    /* 0x180 */ FollowCameraArm springs;
    /* 0x1DC */ u8 unk_1DC[0x4];
    /* 0x1E0 */ Stick stick;
    /* 0x208 */ u8 unk_208[0x8];
    /* 0x210 */ Steer steer;
    /* 0x260 */ Approach approach;
} FollowCameraData;

typedef struct {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ FollowCameraData *follow;
    /* 0x74 */ u8 unk_74[0x3C];
} CameraAim2SpringSlot;

typedef struct {
    /* 0x00 */ vu0_v4 v;
    /* 0x10 */ u8 pad10[0x1C];
    /* 0x2C */ f32 distance;
} CameraAim2SpringView;

typedef struct {
    /* 0x00 */ vu0_v4 v;
    /* 0x10 */ u8 pad10[0x1C];
    /* 0x2C */ f32 unk_2C;
} CameraArm;

typedef struct {
    /* 0x00 */ u8 pad0[0x30];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ s16 timer;
    /* 0x36 */ s16 pad36;
    /* 0x38 */ s16 pad38;
    /* 0x3A */ s16 unk_3A;
    /* 0x3C */ u8 unk_3C[0x10];
    /* 0x4C */ s16 counter;
    /* 0x4E */ s16 unk_4E;
} CameraArmState;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 *unk_20;
    struct {
        u8 pad[0x10];
        s32 w10;
    } *unk_24;
    u8 pad28[0x70];
    s32 unk_98;
    u8 pad9C[0xE];
    s16 o_class;
} CameraArmSweepView;

typedef struct {
    /* 0x00 */ u8 pad0[0x50];
    /* 0x50 */ vu0_v4 pos;
} CameraArmUpdateView;

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
} CameraBlendProgress;

typedef struct {
    /* 0x00 */ s16 state;
    /* 0x02 */ u8 previous;
    /* 0x03 */ u8 mode;
    /* 0x04 */ u8 pad[12];
    /* 0x10 */ CameraBlendProgress a;
    /* 0x30 */ vu0_q unk_30;
    /* 0x40 */ vu0_q unk_40;
    /* 0x50 */ vu0_q unk_50;
    /* 0x60 */ vu0_q unk_60;
    /* 0x70 */ CameraBlendTiming r;
} CameraBlendStartStateUs;

typedef union {
    vu0_q q;
    struct {
        f32 x, y, z, w;
    } v;
} CameraBlendStepWorldView;

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ u8 unk_08[8];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[8];
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ CameraBlendStepWorldView unk_40;
    /* 0x50 */ u8 unk_50[0x40];
} CameraBlendWorld;

typedef union {
    vu0_q q;
    f32 f[4];
} CameraCarryVector;

typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ CameraCarryVector pos;
    /* 0x40 */ u8 unk_40[0x30];
    /* 0x70 */ u8 *follow;
    /* 0x74 */ u8 unk_74[0x20];
    /* 0x94 */ s32 player;
} CameraCarryObject;

typedef struct {
    /* 0x000 */ u8 unk_00[0x40];
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ f32 unk_44;
    /* 0x048 */ u8 unk_48[0xB8];
    /* 0x100 */ s32 state;
    /* 0x104 */ s32 state_type;
    /* 0x108 */ u8 unk_108[0x10];
    /* 0x118 */ f32 unk_118;
    /* 0x11C */ u8 unk_11C[0x12];
    /* 0x12E */ u8 unk_12E;
    /* 0x12F */ u8 unk_12F;
    /* 0x130 */ u8 unk_130;
    /* 0x131 */ u8 unk_131;
    /* 0x132 */ u8 unk_132;
} CameraCollisionHeroState;

typedef struct {
    /* 0x00 */ u8 unk_00[0xC0];
    /* 0xC0 */ s32 unk_C0;
} CameraCollisionTrack;

typedef struct {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 angle;
    /* 0x34 */ u8 unk_34[0x4];
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 height;
    /* 0x40 */ f32 height2;
    /* 0x44 */ f32 angle2;
} CameraFixedRecord;

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 unk_0C[0x8];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 angle;
    /* 0x1C */ u8 unk_1C[0x4];
} CameraFixedTrackView;

typedef struct {
    /* 0x00 */ u8 pad[0x60];
    /* 0x60 */ f32 vals[8];
    /* 0x80 */ s32 ids[8];
} CameraFlythroughFovKeys;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
} CameraFlythroughMotion;

typedef struct {
    /* 0x000 */ u8 pad0[0x40];
    /* 0x040 */ u8 pos[0x10];
    /* 0x050 */ u8 unk_50[0xA0];
    /* 0x0F0 */ u8 *unk_F0;
    /* 0x0F4 */ s32 unk_F4;
    /* 0x0F8 */ s32 unk_F8;
    /* 0x0FC */ s32 unk_FC;
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ s32 unk_104;
    /* 0x108 */ u8 unk_108[0x14];
    /* 0x11C */ s32 unk_11C;
    /* 0x120 */ u8 unk_120[0x6];
    /* 0x126 */ s16 unk_126;
    /* 0x128 */ u8 unk_128[0x3];
    /* 0x12B */ u8 unk_12B;
    /* 0x12C */ u8 unk_12C[0x8];
    /* 0x134 */ struct CameraTransformUnk150Unk134 *unk_134;
    /* 0x138 */ u8 unk_138[0xC];
    /* 0x144 */ s32 unk_144;
    /* 0x148 */ f32 angle;
    /* 0x14C */ u8 unk_14C[0x164];
} CameraHeroData;

typedef struct {
    u8 pad0[0x108];
    f32 unk_108[6];
    u8 pad120[0x24];
    struct {
        u8 *w144;
        s32 w148;
    } unk_144;
    u8 pad14C[4];
    CameraHeroData ratchet;
    void (*fn400)(s32);
    u8 pad404[0x5C];
} CameraFollowParamsView;

typedef struct {
    /* 0x000 */ u8 pad0[0xD0];
    /* 0x0D0 */ f32 unk_D0;
    /* 0x0D4 */ u8 unk_D4[0x30];
    /* 0x104 */ f32 unk_104;
    /* 0x108 */ u8 unk_108[0x8];
    /* 0x110 */ f32 unk_110;
    /* 0x114 */ s32 timer;
} CameraFollowSettingsView;

typedef struct {
    /* 0x00 */ u8 pad0[0x50];
    /* 0x50 */ vu0_v4 pos;
} CameraObstaclesView;

typedef struct {
    /* 0x000 */ u8 pad0[0x60];
    /* 0x060 */ CameraObstaclesView c;
    /* 0x0C0 */ u8 unk_C0[0xC0];
    /* 0x180 */ CameraAim2SpringView d;
    /* 0x1B0 */ u8 unk_1B0[0x60];
    /* 0x210 */ CameraArmState e;
} CameraFollowVars;

typedef struct {
    /* 0x000 */ u8 pad0[0x100];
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
} CameraFollowVerticalMpCameraHeroState;

typedef struct {
    /* 0x00 */ vu0_q pos;
    /* 0x10 */ u8 pad10[0x30];
    /* 0x40 */ vu0_q pos2;
    /* 0x50 */ u8 unk_50[0x20];
    /* 0x70 */ u8 *unk_70;
    /* 0x74 */ u8 unk_74[0x20];
    /* 0x94 */ s32 idx;
    /* 0x98 */ f32 platform_z;
} CameraL39FollowUpdateFollowCameraObject;

typedef struct {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ vu0_q unk_40;
    /* 0x50 */ u8 unk_50[0x8];
    /* 0x58 */ f32 angle;
    /* 0x5C */ u8 unk_5C[0x94];
    /* 0xF0 */ struct CameraTransformUnk150UnkF0 *unk_F0;
    /* 0xF4 */ u8 unk_F4[0x8];
    /* 0xFC */ s32 unk_FC;
} CameraLookCondView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ u8 unk_50[0x24];
    /* 0x74 */ u8 unk_74[0x10];
    /* 0x84 */ s16 level_camera_index;
    /* 0x86 */ u8 unk_86[0xE];
    /* 0x94 */ s32 unk_94;
} CameraMatchStartInitView;

typedef struct {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ s32 arr[9];
    /* 0x44 */ u8 pad44[0x0];
    /* 0x44 */ s16 unk_44;
    /* 0x46 */ s16 unk_46;
    /* 0x48 */ s16 unk_48;
} CameraMatchStartVars;

typedef struct {
    /* 0x00 */ u8 pad0[0x40];
    /* 0x40 */ u8 unk_40[8];
    /* 0x48 */ f32 angle;
    /* 0x4C */ u8 unk_4C[0x38];
    /* 0x84 */ s16 unk_84;
    /* 0x86 */ u8 unk_86[0xE];
    /* 0x94 */ s32 unk_94;
} CameraMobyHideObjectMp;

typedef struct {
    /* 0x00 */ s32 v;
    /* 0x04 */ u8 pad[0x1C];
} CameraOptionRow;

typedef struct {
    u8 pad0[0x108];
    f32 unk_108[6];
    u8 pad120[0x24];
    struct {
        u8 *w144;
        s32 w148;
    } unk_144;
    u8 pad14C[4];
    MpCameraHeroState st;
    void (*fn400)(s32);
    u8 pad404[0x5C];
} CameraPlaceBehindHeroView;

typedef struct {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 unk_1C[0xA];
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ s16 unk_28;
    /* 0x2A */ s16 unk_2A;
    /* 0x2C */ s16 unk_2C;
    /* 0x2E */ u8 unk_2E[2];
    /* 0x30 */ s32 unk_30;
} CameraScriptedInitObj16C580;

typedef struct {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ s32 w;
} __attribute__((aligned(16))) CameraScriptedInitView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ u8 unk_20[4];
    /* 0x24 */ f32 unk_24;
} CameraStickState;

typedef struct {
    /* 0x00 */ u8 pad0[0x30];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ u8 unk_50[8];
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
} CameraSwingAim;

typedef struct {
    /* 0x00 */ f32 angle;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ void *unk_08;
} CameraSwingAnchor;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ s32 unk_0C;
} CameraSwingAngleSpring;

typedef struct {
    /* 0x00 */ vu0_q unk_00;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ s16 unk_1E;
    /* 0x20 */ u8 pad20[0x10];
    /* 0x30 */ CameraSwingAngleSpring swing_spring;
} CameraSwingPositionSpring;

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ u8 pad8[8];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
} CameraSwingFollow;

typedef struct {
    /* 0x00 */ CameraSwingPositionSpring position_spring;
    /* 0x40 */ CameraSwingAim swing;
    /* 0xA0 */ CameraSwingFollow a;
    /* 0xB8 */ CameraSwingAnchor t;
} CameraSwingVars;

typedef struct {
    /* 0x00 */ vu0_q unk_00;
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ vu0_q unk_20;
    /* 0x30 */ vu0_q unk_30;
    /* 0x40 */ vu0_q unk_40;
    /* 0x50 */ u8 unk_50[0x20];
    /* 0x70 */ CameraSwingVars *pv;
    /* 0x74 */ u8 unk_74[0xA];
    /* 0x7E */ s16 unk_7E;
    /* 0x80 */ u8 unk_80[0x14];
    /* 0x94 */ s32 unk_94;
} CameraSwingCamera;

typedef struct {
    /* 0x000 */ u8 pad0[0xF0];
    /* 0x0F0 */ s32 unk_F0;
    /* 0x0F4 */ u8 unk_F4[0xC];
    /* 0x100 */ s32 unk_100;
    /* 0x104 */ u8 unk_104[0x34];
    /* 0x138 */ u8 *unk_138;
    /* 0x13C */ f32 angle;
} CameraSwingHeroData;

typedef struct {
    /* 0x00 */ vu0_q unk_00;
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ vu0_q unk_20;
    /* 0x30 */ vu0_q unk_30;
} CameraSwingInitView;

typedef struct {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ s16 view_ease_frames;
    /* 0x022 */ u8 unk_22[0x22];
    /* 0x044 */ f32 view_ease_rate;
    /* 0x048 */ u8 unk_48[0x18];
    /* 0x060 */ CameraVerticalState v;
} CameraVerticalFollow;

typedef struct {
    /* 0x000 */ u8 pad0[0x104];
    /* 0x104 */ f32 right_y;
} CameraVerticalPadView;

typedef struct {
    /* 0x000 */ u8 pad0[0x100];
    /* 0x100 */ s32 state;
    /* 0x104 */ s32 type;
    /* 0x108 */ u8 unk_108[0x18];
    /* 0x120 */ s16 air_frames;
    /* 0x122 */ u8 unk_122[0x4];
    /* 0x126 */ s16 strafe_active;
    /* 0x128 */ u8 unk_128[0x2];
    /* 0x12A */ u8 past_apex;
    /* 0x12B */ u8 unk_12B[0x9];
    /* 0x134 */ CameraVerticalPadView *pad;
} CameraVerticalHeroView;

typedef struct {
    /* 0x000 */ u8 pad0[0x100];
    /* 0x100 */ s32 state;
    /* 0x104 */ s32 type;
    /* 0x108 */ u8 unk_108[0x18];
    /* 0x120 */ s16 air_frames;
    /* 0x122 */ u8 unk_122[0x4];
    /* 0x126 */ s16 is_strafing;
    /* 0x128 */ u8 unk_128[0x2];
    /* 0x12A */ u8 past_apex;
    /* 0x12B */ u8 unk_12B[0x9];
    /* 0x134 */ CameraVerticalPadView *pad;
} CameraVerticalModesCameraVerticalHeroView;

typedef struct {
    /* 0x00 */ vu0_q position;
    /* 0x10 */ u8 pad10[0x30];
    /* 0x40 */ vu0_q view_from;
    /* 0x50 */ u8 unk_50[0x20];
    /* 0x70 */ MpFollowData *follow;
    /* 0x74 */ u8 unk_74[0x20];
    /* 0x94 */ s32 player;
} CameraVerticalModesMpVerticalCamera;

typedef struct {
    /* 0x00 */ vu0_q position;
    /* 0x10 */ u8 pad10[0x30];
    /* 0x40 */ vu0_q view_from;
    /* 0x50 */ u8 unk_50[0x20];
    /* 0x70 */ CameraVerticalFollow *follow;
    /* 0x74 */ u8 unk_74[0x20];
    /* 0x94 */ s32 player;
} CameraVerticalObject;

typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 f12;
    /* 0x10 */ f32 f16;
    /* 0x14 */ f32 f20;
    /* 0x18 */ u8 b24;
    /* 0x19 */ u8 b25;
    /* 0x1A */ s16 h26;
    /* 0x1C */ u8 priority;
    /* 0x1D */ u8 b29;
    /* 0x1E */ u8 b30;
    /* 0x1F */ u8 b31;
    /* 0x20 */ u8 unk_20[16];
    /* 0x30 */ s16 h48;
    /* 0x32 */ s16 h50;
    /* 0x34 */ s32 w52;
    /* 0x38 */ s32 w56;
    /* 0x3C */ s32 w60;
} CameraVolumeAddView;

typedef struct {
    /* 0x00 */ u8 pad0[0x30];
    /* 0x30 */ u8 pos[0x50];
} CameraVolumeCuboidMp;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 level_cuboids_index;
    /* 0x0C */ s32 level_cuboids_index2;
    /* 0x10 */ s32 level_cuboids_index3;
    /* 0x14 */ u8 pad14[0x12];
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ u8 unk_28[0xC];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u8 unk_38[0x12];
    /* 0x4A */ s16 unk_4A;
} CameraVolumeSettingsMp;

typedef struct {
    /* 0x000 */ u8 pad0[0x18];
    /* 0x018 */ f32 unk_18;
    /* 0x01C */ u8 unk_1C[0x34];
    /* 0x050 */ u8 *unk_50;
    /* 0x054 */ u8 unk_54[0xB0];
    /* 0x104 */ f32 unk_104;
    /* 0x108 */ u8 unk_108[0x358];
} CameraVolumeViewRecord;

typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ u8 unk_3C[0x58];
    /* 0x94 */ s32 camera_view_slot_index;
} CameraWorldBlendGoalUs;

typedef struct {
    /* 0x00 */ vu0_v4 dir;
    /* 0x10 */ u8 *owner;
    /* 0x14 */ s32 flags;
    /* 0x18 */ u8 kind;
    /* 0x19 */ u8 count;
    /* 0x1A */ s16 oclass;
    /* 0x1C */ f32 damage;
    /* 0x20 */ s32 unk_20;
} EggHitDamage;

typedef struct {
    /* 0x00 */ vu0_q start;
    /* 0x10 */ vu0_q end;
    /* 0x20 */ vu0_q velocity;
    /* 0x30 */ u8 *hit;
    /* 0x34 */ s32 *options;
    /* 0x38 */ s32 mode;
    /* 0x3C */ f32 radius;
    /* 0x40 */ f32 factor0;
    /* 0x44 */ f32 factor1;
    /* 0x48 */ s32 flags;
    /* 0x4C */ s32 unknown;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 material;
    /* 0x58 */ s32 unk_58;
    /* 0x5C */ f32 unk_5C;
} EggSweepQuery;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s32 unk_10;
} FollowCameraApproach;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
} FollowCameraControl;

typedef struct {
    /* 0x000 */ u8 pad0[0x50];
    /* 0x050 */ vu0_v4 unk_50;
    /* 0x060 */ u8 unk_60[0x70];
    /* 0x0D0 */ f32 unk_D0;
    /* 0x0D4 */ s32 unk_D4;
    /* 0x0D8 */ f32 unk_D8;
    /* 0x0DC */ s32 unk_DC;
    /* 0x0E0 */ s32 unk_E0;
    /* 0x0E4 */ u8 unk_E4;
    /* 0x0E5 */ u8 unk_E5[0x1];
    /* 0x0E6 */ s16 unk_E6;
    /* 0x0E8 */ u8 unk_E8[0xE];
    /* 0x0F6 */ u8 unk_F6;
    /* 0x0F7 */ u8 unk_F7[0x1];
    /* 0x0F8 */ u8 unk_F8;
    /* 0x0F9 */ u8 unk_F9;
    /* 0x0FA */ s16 unk_FA;
    /* 0x0FC */ f32 unk_FC;
    /* 0x100 */ f32 unk_100;
    /* 0x104 */ f32 unk_104;
    /* 0x108 */ f32 unk_108;
    /* 0x10C */ s16 unk_10C;
    /* 0x10E */ u8 unk_10E;
    /* 0x10F */ u8 unk_10F[0x1];
    /* 0x110 */ s32 unk_110;
    /* 0x114 */ s32 unk_114;
    /* 0x118 */ s32 unk_118;
    /* 0x11C */ s32 unk_11C;
} FollowCameraLookPoint;

typedef struct {
    /* 0x00 */ u8 pad0[0x30];
    /* 0x30 */ vu0_v4 pos;
    /* 0x40 */ u8 pad40[0x30];
    /* 0x70 */ CameraFollowVars *base;
    /* 0x74 */ u8 unk_74[0x20];
    /* 0x94 */ s32 idx;
} FollowCameraObject;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
} FollowCameraStick;

typedef struct {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ vu0_q unk_20;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ s16 unk_34;
    /* 0x36 */ s16 unk_36;
    /* 0x38 */ s16 unk_38;
    /* 0x3A */ s16 unk_3A;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s16 unk_4C;
    /* 0x4E */ s16 unk_4E;
} FollowCameraSweep;

typedef struct {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ s32 (*test)(u8 *);
} GroupMemberFilterMethods;

typedef struct {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ void (*set)(u8 *, void *);
    /* 0x0C */ void (*get)(u8 *, void *);
} GroupMemberMoveMethods;

typedef struct {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s32 unk_18;
} LevelVolumeRecord;

typedef struct {
    /* 0x00 */ u8 unk_00[0x40];
    /* 0x40 */ vu0_q unk_40;
    /* 0x50 */ u8 unk_50[0x8];
    /* 0x58 */ f32 angle;
    /* 0x5C */ u8 unk_5C[0x94];
    /* 0xF0 */ struct Moby *unk_F0;
    /* 0xF4 */ u8 unk_F4[0x8];
    /* 0xFC */ s32 unk_FC;
} MpCameraHeroCopy;

typedef struct {
    /* 0x00 */ vu0_v4 pos;
    /* 0x10 */ u8 unk_10[0x6C];
    /* 0x7C */ u8 priority;
    /* 0x7D */ u8 unk_7D[0x7];
    /* 0x84 */ s16 record_index;
    /* 0x86 */ s16 cam_class;
    /* 0x88 */ u8 unk_88[0xC];
    /* 0x94 */ s32 player;
} MpCameraObject;

typedef struct {
    /* 0x000 */ u8 pad0[0x12];
    /* 0x012 */ s16 timer;
    /* 0x014 */ s16 timer2;
    /* 0x016 */ s16 unk_16;
    /* 0x018 */ u8 unk_18[0x48];
    /* 0x060 */ u8 unk_60[0xD0];
    /* 0x130 */ f32 unk_130;
} MpFollowCameraVars;

typedef struct {
    /* 0x00 */ u8 pad0[0x70];
    /* 0x70 */ MpFollowCameraVars *cam;
    /* 0x74 */ u8 unk_74[0x20];
    /* 0x94 */ s32 player;
} MpFollowCameraObject;

typedef struct {
    /* 0x000 */ u8 unk_00[0x1E0];
    /* 0x1E0 */ CameraStickState q;
} MpLookFollowData;

typedef struct {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ MpLookFollowData *unk_70;
    /* 0x74 */ u8 unk_74[0x20];
    /* 0x94 */ s32 player;
} MpLookCamera;

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ void *cells;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 option_count;
    /* 0x10 */ s32 visible_rows;
    /* 0x14 */ s32 column_count;
    /* 0x18 */ f32 text_height;
    /* 0x1C */ f32 top_y;
    /* 0x20 */ f32 row_height;
    /* 0x24 */ f32 unk_24[4];
    /* 0x34 */ f32 unk_34[4];
    /* 0x44 */ f32 unk_44[4];
} PauseListParams;

typedef struct {
    /* 0x00 */ u8 pad0[0x3C];
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ u8 pad40[4];
    /* 0x44 */ f32 unk_44;
} Q210;

typedef struct {
    /* 0x00 */ u8 pad[0x1C];
    /* 0x1C */ f32 width;
    /* 0x20 */ f32 height;
} RideCameraUpdateArcStyle;

typedef struct {
    /* 0x00 */ u8 pad0[0x86];
    /* 0x86 */ s16 mode;
} RideCameraUpdateCamera;

typedef struct {
    /* 0x00 */ u8 pad[0xAA];
    /* 0xAA */ u16 oClass;
} RideHeroStandMoby;

typedef struct {
    /* 0x0000 */ u8 unk_00[0x80];
    /* 0x0080 */ vu0_v4 pos;
    /* 0x0090 */ u8 unk_90[0x2AC];
    /* 0x033C */ f32 ground_clearance;
    /* 0x0340 */ u8 unk_340[0x1C];
    /* 0x035C */ RideHeroStandMoby *ground_moby;
    /* 0x0360 */ s32 ground_frames;
    /* 0x0364 */ u8 unk_364[0xA];
    /* 0x036E */ s16 air_frames;
    /* 0x0370 */ u8 unk_370[0x2254];
    /* 0x25C4 */ s32 state;
    /* 0x25C8 */ u8 unk_25C8[0x288];
    /* 0x2850 */ s32 health;
} RideHeroView;

typedef struct {
    /* 0x000 */ char pad0[0x150];
    /* 0x150 */ vu0_q unk_150;
    /* 0x160 */ char unk_160[0x30];
    /* 0x190 */ vu0_q unk_190;
    /* 0x1A0 */ char unk_1A0[0x160];
    /* 0x300 */ vu0_q unk_300;
    /* 0x310 */ char unk_310[0x630];
    /* 0x940 */ vu0_q unk_940;
} SparkleBurstToCameraVars;

typedef struct {
    /* 0x00 */ char pad0[0x10];
    /* 0x10 */ vu0_q pos;
    /* 0x20 */ char pad20[0x14];
    /* 0x34 */ u16 flags;
    /* 0x36 */ char unk_36[0x32];
    /* 0x68 */ SparkleBurstToCameraVars *vars;
    /* 0x6C */ char unk_6C[0x3C];
    /* 0xA8 */ u8 hit;
    /* 0xA9 */ char unk_A9[0x1];
    /* 0xAA */ s16 oClass;
} SparkleBurstToCameraMoby;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s16 unk_3C;
    /* 0x3E */ s16 unk_3E;
    /* 0x40 */ u8 pad40[0x4];
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ u8 unk_4C[0x4];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
} State_springs;

typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
} State_view;

typedef struct {
    /* 0x00 */ f32 near_distance;
    /* 0x04 */ f32 far_distance;
    /* 0x08 */ u8 pad8[4];
    /* 0x0C */ s32 volume;
    /* 0x10 */ u8 pad10[8];
    /* 0x18 */ u8 flags;
    /* 0x19 */ u8 unk_19[7];
} SwitchBoxSoundDef;

typedef struct {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ FollowCameraData *follow;
    /* 0x74 */ u8 unk_74[0x20];
    /* 0x94 */ s32 player;
} Update;

typedef struct {
    /* 0x000 */ u8 unk_00[0x198];
    /* 0x198 */ u16 counter;
    /* 0x19A */ u16 unk_19A;
    /* 0x19C */ u32 game_time;
    /* 0x1A0 */ u32 unk_1A0;
} UsageRecordBlock;

typedef struct {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ u8 *unk_20[4];
    /* 0x30 */ u8 pad30[0x10];
    /* 0x40 */ s32 unk_40[4];
    /* 0x50 */ s32 unk_50[4];
    /* 0x60 */ u8 unk_60[0x40];
    /* 0xA0 */ f32 unk_A0[4];
    /* 0xB0 */ u8 unk_B0[0x30];
    /* 0xE0 */ f32 unk_E0[4];
    /* 0xF0 */ s32 unk_F0[4];
} VehicleCameraShared;

typedef struct {
    /* 0x000 */ u8 pad[0x450];
    /* 0x450 */ s32 unk_450;
} ViewMatricesUpdateView;

typedef struct {
    /* 0x000 */ u8 pad[0x240];
    /* 0x240 */ ScissorRect scissor;
} ViewProjectionSetupView;

typedef struct {
    /* 0x000 */ u8 unk_00[0x100];
    /* 0x100 */ f32 unk_100;
} CameraArmLengthLimitHeroBlockUnk134;

typedef struct {
    /* 0x00 */ u8 unk_00[0xE0];
    /* 0xE0 */ u8 *unk_E0;
} CameraArmLengthLimitMpData;

typedef struct {
    /* 0x00 */ u8 unk_00[0x50];
    /* 0x50 */ vu0_v4 mid;
} CameraArmSweepMpLookState;

typedef struct {
    /* 0x000 */ u8 unk_00[0x100];
    /* 0x100 */ f32 unk_100;
} CameraArmSweepRatchetUnk134;

typedef struct {
    /* 0x000 */ u8 unk_00[0x200];
    /* 0x200 */ f32 unk_200;
} CameraCarryObjectFollow;

typedef struct {
    /* 0x00 */ u8 unk_00[0x86];
    /* 0x86 */ s16 unk_86;
} CameraFollowCameraUnk54;

typedef struct {
    /* 0x00 */ u8 unk_00[0xA];
    /* 0x0A */ s16 unk_0A;
} CameraMatchStartInitMpData;

typedef struct {
    /* 0x0000 */ u8 unk_00[0x2544];
    /* 0x2544 */ s32 unk_2544;
} CameraOptionsStepValueContext;

typedef struct {
    /* 0x000 */ u8 unk_00[0x100];
    /* 0x100 */ f32 unk_100;
} CameraSetPullInRatchetUnk134;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u32 flags;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[4];
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ u8 pad20[4];
    /* 0x24 */ f32 unk_24;
} CameraStickInputCameraStickState;

typedef struct {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ vu0_v4 unk_70;
} CameraVehicleMoveMpCameraData;

typedef struct {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ f32 unk_0C;
} CameraVehicleMoveVehicleVarsUnk720;

typedef struct {
    /* 0x00 */ u8 unk_00[0xD0];
    /* 0xD0 */ f32 unk_D0;
} CameraVolumeApplyData;

typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ f32 unk_30;
} CameraVolumeApplyDataView;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ u32 unk_10;
} CameraVolumeApplyDataView2;

typedef struct {
    /* 0x000 */ u8 unk_00[0x270];
    /* 0x270 */ s32 unk_270;
} CameraVolumeApplyHeroUnk70;

typedef struct {
    /* 0x00 */ u8 unk_00[0x50];
    /* 0x50 */ u8 *owner;
} CameraVolumeHeroInsideMpCamera;

typedef struct {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ f32 unk_34;
} CameraVolumeHeroInsideMpFollowMove;

typedef struct {
    /* 0x00 */ u8 unk_00[0x8];
    /* 0x08 */ f32 unk_08;
} CameraVolumeHeroInsideMpFollowTurn;

typedef struct {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ u8 *unk_70;
} CameraVolumeViewRecordUnk50;

typedef struct {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ f32 unk_14;
} CameraZoneVarsVolume;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
} MobyStickingBeaconRatchetUnk24;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
} MobyStickingBeaconRecordUnk24;

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} MobyStickingBeaconVarsOwner;

typedef struct {
    /* 0x000 */ u8 unk_00[0x24C];
    /* 0x24C */ f32 unk_24C;
} ObjCam;

typedef struct {
    /* 0x00 */ u8 unk_00[0xC];
    /* 0x0C */ f32 swing_rate;
    /* 0x10 */ u8 unk_10[0xC];
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ u8 unk_20[0x8];
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 unk_2C[0x20];
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ u8 unk_50[0xC];
    /* 0x5C */ f32 unk_5C;
} RideCameraUpdateVarEntry;

typedef struct {
    /* 0x000 */ u8 pad0[0xD0];
    /* 0x0D0 */ u8 unk_D0;
    /* 0x0D1 */ u8 unk_D1[0xF];
    /* 0x0E0 */ vu0_v4 posE0;
    /* 0x0F0 */ u8 unk_F0[0x10];
    /* 0x100 */ void *unk_100;
} SoundSlotView;

typedef struct {
    /* 0x000 */ vu0_q unk_00;
    /* 0x010 */ vu0_q unk_10;
    /* 0x020 */ vu0_q unk_20;
    /* 0x030 */ u8 unk_30[0x110];
    /* 0x140 */ vu0_q unk_140;
    /* 0x150 */ u8 unk_150[0x10];
    /* 0x160 */ vu0_q unk_160;
    /* 0x170 */ vu0_q unk_170;
    /* 0x180 */ vu0_q unk_180;
} ViewMatricesData;

/* The part of the view matrices that a camera bearing needs. */
typedef struct CameraEyeView {
    /* 0x000 */ u8 unk_00[0x140];
    /* 0x140 */ vu0_v4 position;
} CameraEyeView;

/* Camera that the overlay screens draw with. */
typedef struct OverlayCameraPose {
    /* 0x00 */ vu0_v4 position;
    /* 0x10 */ vu0_v4 angles;
    /* 0x20 */ f32 matrix[16];
} OverlayCameraPose;

#endif
