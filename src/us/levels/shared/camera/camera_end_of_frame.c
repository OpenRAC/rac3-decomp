#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003E5E50 (src/levels/shared/L01_003E5700.c). */
#include "common.h"
extern f32 func_L01_003F13A8_003E4008(f32 *, f32, f32, f32, f32, f32);
#include "vu0.h"
extern f32 func_L01_003F13A8_003E4008(f32 *, f32, f32, f32, f32, f32);

/* localdecomp:start func_U_L01_003E4008 */
/* Ps2EeAs only uses $gp for these if it knows they are small before the use. */
__asm__(".extern D_L01_001DF6A4, 4");
__asm__(".extern D_L01_001DF6A8, 4");
__asm__(".extern D_L01_001DF6AC, 4");
__asm__(".extern D_L01_001DF6B0, 4");
extern f32 camera_look_spring_h_gain_us;
extern f32 D_L01_001DF6A8;
extern f32 camera_look_spring_damping_us;
extern s32 camera_look_blend_frames_us;
extern f32 camera_stick_turn_speeds[2];
extern s32 camera_sweep_coll_masks_us[2];      /* one per player: 8 bytes, so its address is one `la` */
extern f32 func_L01_003F13A8_003E4008(f32 *, f32, f32, f32, f32, f32);
extern void func_003BEC60(f32 *, f32 *, f32, f32, f32, f32);
extern void camera_look_springs_h(s32, f32, f32);

typedef struct {
    s16 x0;
    s16 x2;
    u8 pad_4[0x1C - 0x4];
    f32 gain;                  /* 0x1C */
    f32 damping;               /* 0x20 */
    u8 pad_24[4];
    f32 value;                 /* 0x28 */
    f32 target;                /* 0x2C */
    f32 velocity;              /* 0x30 */
    f32 x34;
    f32 x38;
} FollowCameraLookUp;
typedef struct {
    u8 pad_0[0xD0];
    f32 height;                /* 0xD0 */
    f32 height_target;         /* 0xD4 */
    f32 height_gain;           /* 0xD8 */
    f32 height_velocity;       /* 0xDC */
    u8 pad_E0[0xF9 - 0xE0];
    u8 xF9;
    s16 height_set;            /* 0xFA */
    u8 pad_FC[0x104 - 0xFC];
    f32 spring_gain;           /* 0x104 */
    f32 spring_damping;        /* 0x108 */
    s16 spring_frames;         /* 0x10C */
} Look_3E5E50;
typedef struct {
    u8 pad_0[0x2C];
    f32 distance;              /* 0x2C */
    f32 height;                /* 0x30 */
    u8 pad_34[0x3C - 0x34];
    s16 distance_set;          /* 0x3C */
    s16 height_set;            /* 0x3E */
    f32 distance_target;       /* 0x40 */
    f32 distance_velocity;     /* 0x44 */
    f32 distance_gain;         /* 0x48 */
    f32 height_target;         /* 0x4C */
    f32 height_velocity;       /* 0x50 */
    f32 height_gain;           /* 0x54 */
    f32 rest_distance;         /* 0x58 */
} FollowCameraArm;
typedef struct {
    u8 pad_0[0x10];
    s32 x10;
    f32 x14;
    u8 pad_18[4];
    f32 x1C;
    f32 x20;
    f32 x24;
} Stick_3E5E50;
typedef struct {
    u8 pad_0[0x3C];
    f32 x3C;
    f32 x40;
    f32 x44;
    s32 x48;
    u8 pad_4C[2];
    s16 x4E;
} Steer_3E5E50;
typedef struct {
    u8 pad_0[6];
    s16 x6;
    u8 pad_8[4];
    f32 far_distance;          /* 0xC */
} Approach_3E5E50;
typedef struct {
    u8 pad_0[0x10];
    s16 x10;
    u8 pad_12[0x20 - 0x12];
    FollowCameraLookUp view;          /* 0x20 */
    u8 pad_5C[0x60 - 0x5C];
    Look_3E5E50 look;          /* 0x60 */
    u8 pad_170[0x180 - 0x170];
    FollowCameraArm springs;    /* 0x180 */
    u8 pad_1DC[0x1E0 - 0x1DC];
    Stick_3E5E50 stick;        /* 0x1E0 */
    u8 pad_208[0x210 - 0x208];
    Steer_3E5E50 steer;        /* 0x210 */
    Approach_3E5E50 approach;  /* 0x260 */
} FollowCameraData;
typedef struct {
    u8 pad_0[0x70];
    FollowCameraData *follow;     /* 0x70 */
    u8 pad_74[0x94 - 0x74];
    s32 player;                /* 0x94 */
} Update_3E5E50;
typedef struct {
    u8 pad_0[0x70];
    FollowCameraData *follow;     /* 0x70 */
    u8 pad_74[0xB0 - 0x74];
} Slot_3E5E50;
extern u8 D_L01_001E5150[];

/* camera_end_of_frame: springs the distance (gain 0.003, damping 0.2), height and look
   height to their targets and resets the per-frame overrides. The fields are struct members
   on purpose: a member store cannot alias a scalar global, which is what lets retail load
   the look-spring defaults ahead of the stores around them. */
void func_U_L01_003E4008(Update_3E5E50 *update) {
    Stick_3E5E50 *stick = &update->follow->stick;
    FollowCameraData *follow;
    FollowCameraArm *springs;
    Look_3E5E50 *look;
    FollowCameraData *rest;
    Look_3E5E50 *rest_look;
    FollowCameraArm *rest_springs;
    FollowCameraLookUp *view;
    Steer_3E5E50 *steer;
    Approach_3E5E50 *approach;

    /* the virtual stick */
    stick->x14 = camera_stick_turn_speeds[update->player];
    stick->x1C = 0.0f;
    stick->x20 = 0.0f;
    stick->x10 = 0;
    stick->x24 = 0.0f;

    follow = update->follow;
    springs = &follow->springs;
    look = &follow->look;
    /* the follow camera at rest gives the targets nothing set this frame */
    rest = ((Slot_3E5E50 *)(D_L01_001E5150 + update->player * 0xB0))->follow;
    rest_springs = &rest->springs;
    rest_look = &rest->look;
    /* the distance: towards this frame's target if one was set, else the resting one */
    if (springs->distance_set != 0) {
        springs->distance = func_L01_003F13A8_003E4008(&follow->springs.distance_velocity, springs->distance,
            springs->distance_target, springs->distance_gain, 0.2f, stick->x1C);
    } else {
        springs->distance = func_L01_003F13A8_003E4008(&follow->springs.distance_velocity, springs->distance,
            rest_springs->distance, springs->distance_gain, 0.2f, stick->x1C);
    }
    /* the height */
    if (springs->height_set != 0) {
        springs->height = func_L01_003F13A8_003E4008(&springs->height_velocity, springs->height,
            springs->height_target, springs->height_gain, 0.2f, 0.0f);
    } else {
        springs->height = func_L01_003F13A8_003E4008(&springs->height_velocity, springs->height,
            rest_springs->height, springs->height_gain, 0.2f, 0.0f);
    }
    /* the look height */
    if (look->height_set != 0) {
        look->height = func_L01_003F13A8_003E4008(&look->height_velocity, look->height,
            look->height_target, look->height_gain, 0.2f, 0.0f);
    } else {
        look->height = func_L01_003F13A8_003E4008(&look->height_velocity, look->height,
            rest_look->height, look->height_gain, 0.2f, 0.0f);
    }
    springs->distance_set = 0;
    springs->height_set = 0;
    springs->distance_target = 0.0f;
    springs->height_target = 0.0f;
    springs->rest_distance = rest_springs->distance;
    look->height_set = 0;
    look->height_target = 0.0f;

    update->follow->x10 = 1;
    view = &update->follow->view;
    /* the look-up's spring */
    view->gain = 0.005f;
    view->damping = 0.2f;
    view->x2 = 0;
    if (view->target != 0.0f) {
        func_003BEC60(&view->value, &view->velocity, view->target, view->x34, view->x38, 1.0f);
    } else if (view->value != 0.0f) {
        func_003BEC60(&view->value, &view->velocity, 0.0f, view->x34, view->x38, 1.0f);
    }
    view->target = 0.0f;

    /* the look point's springs back to their defaults */
    camera_look_springs_h(update->player, camera_look_spring_h_gain_us, camera_look_spring_damping_us);
    look->spring_gain = D_L01_001DF6A8;
    look->spring_damping = camera_look_spring_damping_us;
    look->xF9 = 0;
    look->spring_frames = (camera_look_blend_frames_us);

    steer = &update->follow->steer;
    steer->x44 = 0.1f;
    steer->x3C = 1.0f;
    steer->x40 = 8.0f;
    steer->x48 = camera_sweep_coll_masks_us[update->player];
    steer->x4E = 0;
    /* the approach's far distance, and its per-frame switch */
    approach = &update->follow->approach;
    approach->far_distance = 6.0f;
    approach->x6 = 0;
}
/* localdecomp:end func_U_L01_003E4008 */
