#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003E7138 (src/levels/shared/L01_003E5700.c). */
#include "common.h"
typedef struct {
    u8 pad[80];
    u8 *p50;
    u8 pad2[1036];
} CameraCurrentView;
typedef struct {
    u8 pad0[292];
    s32 w124;
    u8 pad128[672 - 296];
    s16 h2A0;
    u8 b2A2;
    u8 b2A3;
    u8 pad2A4[696 - 676];
    f32 f2B8;
    u8 pad2BC[712 - 700];
    f32 f2C8;
    u8 pad2CC[1120 - 716];
} CameraBlendRates;
extern CameraCurrentView camera_transform_us[];
#include "vu0.h"
extern f32 camera_look_spring_h_gain_us;
extern f32 D_L01_001DF6A8;
extern f32 camera_look_spring_damping_us;
extern s32 camera_look_blend_frames_us;
extern f32 camera_stick_turn_speeds[2];
extern s32 camera_sweep_coll_masks_us[2];
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"


/* localdecomp:start func_L01_003E52D0 */
typedef struct {
    u8 pad0[0x50];
    vu0_v4 f50;
    u8 pad60[0x70];
    f32 fD0;
    s32 fD4;
    f32 fD8;
    s32 fDC;
    s32 fE0;
    u8 fE4;
    u8 padE5[0x1];
    s16 fE6;
    u8 padE8[0xE];
    u8 fF6;
    u8 padF7[0x1];
    u8 fF8;
    u8 fF9;
    s16 fFA;
    f32 fFC;
    f32 f100;
    f32 f104;
    f32 f108;
    s16 f10C;
    u8 f10E;
    u8 pad10F[0x1];
    s32 f110;
    s32 f114;
    s32 f118;
    s32 f11C;
} FollowCameraLookPoint;
typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    s32 f20;
    s32 f24;
    s32 f28;
    f32 f2C;
    f32 f30;
    s32 f34;
    s32 f38;
    s16 f3C;
    s16 f3E;
    u8 pad40[0x4];
    s32 f44;
    f32 f48;
    u8 pad4C[0x4];
    s32 f50;
    f32 f54;
    f32 f58;
} State_springs_003E7138;
typedef struct {
    u8 pad0[0x10];
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
} FollowCameraControl;
typedef struct {
    s16 f0;
    s16 f2;
    f32 f4;
    f32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    f32 f34;
    f32 f38;
} State_view_003E7138;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    f32 f14;
    f32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
} FollowCameraStick;
typedef struct {
    s32 f0;
    s16 f4;
    s16 f6;
    f32 f8;
    f32 fC;
    s32 f10;
} FollowCameraApproach;
typedef struct {
    u8 pad0[0x20];
    vu0_q f20;
    f32 f30;
    s16 f34;
    s16 f36;
    s16 f38;
    s16 f3A;
    f32 f3C;
    f32 f40;
    f32 f44;
    s32 f48;
    s16 f4C;
    s16 f4E;
} FollowCameraSweep;

extern CameraCurrentView camera_transform_us[];
extern f32 camera_arm_drag_blends[] __attribute__((section(".sdata")));
extern f32 camera_stick_turn_speeds[2];
extern s32 camera_sweep_coll_masks_us[2];
extern s32 camera_stick_held_frames_us, camera_stick_use_counted_us;
extern s32 camera_look_blend_frames_us;
extern f32 camera_look_spring_h_gain_us, D_L01_001DF6A8, camera_look_spring_damping_us;
__asm__(".extern D_L01_001DF6A4, 4");
__asm__(".extern D_L01_001DF6A8, 4");
__asm__(".extern D_L01_001DF6AC, 4");
__asm__(".extern D_L01_001DF6B0, 4");
__asm__(".extern D_L01_001DF6B4, 4");
__asm__(".extern D_L01_001DF6B8, 4");
void camera_follow_init_us(u8 *obj) {
    extern void camera_follow_adopt_position(u8 *);
    extern void camera_follow_reset(u8 *);
    extern void func_L01_003E4F38_003E52D0(s32, s32);
    extern f32 func_00388730(f32 *, f32 *);
    extern void func_003886E8(f32 *, f32 *, f32);
    extern f32 func_00388770(f32 *);
    vu0_q projection, delta;
    u8 *hero;
    u8 *entry;
    u8 *viewbase, *steerbase;
    FollowCameraLookPoint *look;
    State_springs_003E7138 *springs;
    FollowCameraControl *control;
    State_view_003E7138 *view;
    FollowCameraStick *stick;
    FollowCameraApproach *approach;
    FollowCameraSweep *steer;

    s32 player = *(s32 *)(obj + 0x94);
    entry = (u8 *)&camera_transform_us[player];
    hero = entry + 0x150;
    *(s32 *)(obj + 0x98) = 0;
    look = (FollowCameraLookPoint *)(*(u8 **)(obj + 0x70) + 0x60);
    camera_stick_held_frames_us = 0;
    camera_stick_use_counted_us = 0;
    *(vu0_q *)look = *(vu0_q *)(entry + 0x190);
    look->fD0 = 1.5f;
    look->fE0 = *(s32 *)(hero + 0xF0);
    look->fE4 = 0;
    look->fF8 = 0;
    look->fF9 = 0;
    look->fF6 = 0;
    look->f10C = (camera_look_blend_frames_us);
    look->f10E = 0;
    look->fE6 = 0;
    look->fFC = camera_look_spring_h_gain_us;
    look->f100 = camera_look_spring_damping_us;
    look->f104 = D_L01_001DF6A8;
    look->f108 = camera_look_spring_damping_us;
    look->fD4 = 0;
    look->fFA = 0;
    look->fDC = 0;
    look->fD8 = 0.005f;
    look->f110 = 0;
    look->f114 = 0;
    look->f118 = 0;
    look->f11C = 0;
    springs = (State_springs_003E7138 *)(*(u8 **)(obj + 0x70) + 0x180);
    springs->f2C = 4.639999866485596f;
    springs->f30 = 2.0f;
    springs->f34 = 0;
    springs->f38 = 0;
    springs->f28 = 0;
    springs->f20 = 0;
    springs->f24 = 0;
    springs->f3C = 0;
    springs->f3E = 0;
    springs->f44 = 0;
    springs->f50 = 0;
    springs->f48 = 0.003000000026077032f;
    springs->f54 = 0.003000000026077032f;
    springs->f58 = springs->f2C;
    control = (FollowCameraControl *)(*(u8 **)(obj + 0x70));
    control->f10 = 1;
    control->f12 = 0;
    control->f14 = 0;
    control->f16 = 0;
    camera_arm_drag_blends[player] = 0.85f;
    viewbase = *(u8 **)(obj + 0x70);
    view = (State_view_003E7138 *)(viewbase + 0x20);
    view->f0 = 0;
    view->f1C = 0.005f;
    view->f20 = 0.2f;
    view->f10 = 0;
    view->fC = 0;
    view->f2 = 0;
    view->f14 = 0;
    view->f18 = 0;
    view->f28 = 0;
    view->f2C = 0;
    view->f30 = 0;
    view->f38 = view->f34 = 0.000290888216f;
    stick = (FollowCameraStick *)(*(u8 **)(obj + 0x70) + 0x1E0);
    stick->f0 = 0;
    stick->f8 = 0;
    stick->f4 = 0;
    stick->fC = 0;
    stick->f10 = 0;
    stick->f14 = camera_stick_turn_speeds[player];
    stick->f18 = 0.5235987901687622f;
    stick->f1C = 0;
    stick->f20 = 0;
    stick->f24 = 0;
    approach = (FollowCameraApproach *)(*(u8 **)(obj + 0x70) + 0x260);
    approach->f0 = 0;
    approach->f10 = 0;
    approach->f4 = 0;
    approach->f6 = 0;
    approach->f8 = springs->f2C;
    approach->fC = 6.0f;
    steerbase = *(u8 **)(obj + 0x70);
    steer = (FollowCameraSweep *)(steerbase + 0x210);
    steer->f34 = 0x7d0;
    steer->f44 = 0.1f;
    steer->f3C = 1.0f;
    steer->f40 = 8.0f;
    steer->f30 = 0;
    steer->f3A = 0;
    steer->f36 = 0;
    steer->f38 = 0;
    steer->f48 = camera_sweep_coll_masks_us[player];
    steer->f4C = 0;
    steer->f4E = 0;
    qzero(steerbase + 0x220);
    if (obj[0x7D] == 2) {
        camera_follow_adopt_position(obj);
        *(vu0_q *)(obj + 0x40) = *(vu0_q *)obj;
        if (*(s16 *)(*(u8 **)(entry + 0x54) + 0x86) == 7 && *(s16 *)(hero + 0x120) == 0) {
            *(s16 *)(viewbase + 0x20) = 0;
        } else {
            view->f0 = 90;
            view->f24 = 0.0111111114f;
        }
    } else {
        camera_follow_reset(obj);
        func_L01_003E4F38_003E52D0(player, 1);
    }
    vec_sub_ba(springs, obj + 0x30, &look->f50);
    springs->f10 = *(vu0_q *)springs;
    *(vu0_q *)control = *(vu0_q *)(obj + 0x30);
    steer->f20 = *(vu0_q *)(obj + 0x30);
    func_003886E8((f32 *)&projection, (f32 *)(hero + 0x80), func_00388730((f32 *)springs, (f32 *)(hero + 0x80)));
    vec_sub_ab(&delta, springs, &projection);
    steer->f30 = springs->f2C - func_00388770((f32 *)&delta);
    if (steer->f30 < -0.1f) steer->f3A = 1;
    view->f8 = springs->f30;
    view->f4 = look->fD0;
    *(s16 *)(obj + 0x7E) = 0;
    if (*(u8 **)(entry + 0x54) && *(s16 *)(*(u8 **)(entry + 0x54) + 0x86) == 32) {
        ((CameraBlendRates *)camera_transform_us)[*(s32 *)(obj + 0x94)].f2C8 = 0.075f;
        ((CameraBlendRates *)camera_transform_us)[*(s32 *)(obj + 0x94)].f2B8 = 0.075f;
    }
}
/* localdecomp:end func_L01_003E52D0 */
