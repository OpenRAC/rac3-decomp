#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_camera_records.h"
#include "common.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/globals_camera.h"
#include "structs/camera_types.h"

/* localdecomp:start func_L01_003EC0B0 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x1C];
    CameraVolumeSettingsMp *info;
} Row_H003EDFF0;

extern struct CameraTransform camera_transform_us[];
extern Row_H003EDFF0 *D_L01_001DF884;


__asm__(".extern D_001D52FC, 16");
extern struct Pad *hero_pad_us;
extern s32 game_mode_frames_us;
extern CameraFixedTrackView *D_L01_001DF884_001DF804 __attribute__((section(".sdata")));
extern struct Hero hero_us;
extern u8 D_001A4C00[];
extern u8 fps_cam[];
extern void fps_cam_reset(void *, void *, f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 camera_fixed_inside_us(u8 *);
extern s32 camera_follow_claim(u8 *);
extern s32 camera_follow_release(u8 *);
extern s32 pad_button_for_us(s32, s32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 vec3_dot_us(void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern f32 vec_length_us(void *);
extern f32 fast_sin_us(f32);
extern f32 fast_cos_us(f32);
extern void camera_set_distance(s32, s32, f32, f32);
extern void camera_no_push_back(s32);
extern void camera_set_height(s32, f32, f32);
extern void camera_set_look_height(s32, s32, f32, f32);
extern void camera_set_tilt(s32, f32);
extern void camera_set_arm_drag(s32, s32);
extern void camera_set_extra_yaw_us(s32, f32, f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x40];
    /* 0x40 */ vu0_v4 unk_40;
} CameraFixedTrackData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ u8 *owner;
} CameraFixedTrackEnt;

typedef struct {
    /* 0x00 */ u8 pad_00[0xD0];
    /* 0xD0 */ f32 height;
} CameraFixedTrackS60;


/* Holds the camera at the fixed point of its record and sets the follow camera's distance,
   height, look height and yaw from the hero's position. It lets go when the hero leaves the
   volume or asks for the first-person view. */
void camera_fixed_track_us(struct CameraFixedTrackRecord *a)
{
    u8 *ent = (u8 *)((s32)camera_transform_us + a->player * 0x460);
    CameraFixedRecord *info = (CameraFixedRecord *)D_L01_001DF884[a->unk_84].info;
    u8 *st = ent + 0x150;
    s32 n;
    vu0_v4 v0;
    vu0_v4 d;
    vu0_v4 pr;
    vu0_v4 pe;
    vu0_q q1, q2, q3;

    if (!camera_fixed_inside_us(a)) {
        u8 *p;
        struct ClassL01_003ec0b0Record2 *c;

        if (info->unk_20 != 0) {
            info->unk_26 = 1;
        }
        info->unk_20 = 0;
        camera_follow_release(a);
        p = D_001A4C00;
        c = p - 0x20;
        vec_set_length_us(&v0, p, c->unk_16CC);
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(v0));
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(*(vu0_v4 *)&c->unk_80));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(q2) : "j"(q2), "j"(q1));
        __asm__("sqc2 %1, %0" : "=m"(v0) : "j"(q2));
        fps_cam_reset(p + 0x1520, &v0, c->yaw, 0.0f);
        return;
    }
    if (camera_follow_claim(a) <= 0) {
        if (info->unk_20 != 0) {
            info->unk_26 = 1;
        }
        info->unk_20 = 0;
        return;
    }
    if ((hero_pad_us->held & pad_button_for_us(4, 0)) && game_mode_frames_us >= 11) {
        u8 *q;

        if (info->unk_20 != 0) {
            info->unk_26 = 1;
        }
        info->unk_20 = 0;
        camera_follow_release(a);
        q = fps_cam;
        fps_cam_reset(q, q - 0x14C0, *(f32 *)(q - 0x14A8), 0.0f);
        return;
    }

    if (info->unk_20 < 2) {
        f32 ang;
        f32 dot;
        f32 t;
        struct CameraFixedTrackOwner *owner;
        struct ClassL01_003ec0b0FollowVars *sub;
        struct CameraFixedTrackS180 *s180;
        struct ClassL01_003ec0b0Record *s20;
        CameraFixedTrackS60 *s60;
        struct CameraFixedTrackS180 *s210;

        if (info->unk_2C == 0.0f && info->angle == 0.0f) {
            CameraFixedTrackView *tbl = D_L01_001DF884_001DF804;
            info->unk_2C = tbl[a->unk_84].unk_14;
            info->angle = tbl[a->unk_84].angle;
        }
        ang = fast_atan2_us(((CameraFixedTrackData *)st)->unk_40.x - ((CameraFixedTrackView *)D_L01_001DF884)[a->unk_84].unk_00,
                            ((CameraFixedTrackData *)st)->unk_40.y - ((CameraFixedTrackView *)D_L01_001DF884)[a->unk_84].unk_04);
        if (angle_between_us(info->angle, ang) > DEG_TO_RAD(2.0f)) {
            info->angle2 = angle_sub_us(info->angle, ang);
        }
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(((CameraFixedTrackData *)st)->unk_40));
        v0.x = ((CameraFixedTrackView *)D_L01_001DF884)[a->unk_84].unk_00;
        v0.y = ((CameraFixedTrackView *)D_L01_001DF884)[a->unk_84].unk_04;
        v0.z = ((CameraFixedTrackView *)D_L01_001DF884)[a->unk_84].unk_08;
        v0.w = 0.0f;
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(v0));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(d) : "j"(q3));
        dot = vec3_dot_us(&d, (st + 0x80));
        vec_scale_us(&pr, (st + 0x80), dot);
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(d));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(pr));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(pe) : "j"(q3));
        info->unk_38 = vec_length_us(&pe);
        info->height = -dot;
        t = info->unk_2C;
        if (__builtin_fabsf(t) == DEG_TO_RAD(90.0f)) {
            info->height2 = 0.0f;
        } else {
            f32 tn = fast_sin_us(t) / fast_cos_us(t);
            info->height2 = info->height - info->unk_38 * tn;
        }

        owner = ((CameraFixedTrackEnt *)ent)->owner;
        owner->unk_30 = v0;
        sub = owner->follow_block;
        s180 = &sub->unk_180;
        s20 = &sub->unk_10[16];
        s60 = &sub->unk_60;
        s210 = &sub->unk_1A0[112];
        s180->unk_2C = info->unk_38;
        s180->height = info->height;
        s20->angle = info->angle2;
        s60->height = info->height2;
        vec_scale_us(&pr, (st + 0x80), -s180->height);
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(pr));
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(((CameraFixedTrackData *)st)->unk_40));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&sub->unk_B0) : "j"(q3));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(*(vu0_v4 *)&sub->unk_B0));
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(v0));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&sub->unk_180) : "j"(q3));
        *(vu0_v4 *)&sub->unk_190 = *(vu0_v4 *)&sub->unk_180;
        vec_scale_us(&pr, (st + 0x80), -s60->height);
        __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(((CameraFixedTrackData *)st)->unk_40));
        __asm__("lqc2 %0, %1" : "=j"(q2) : "m"(pr));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(q3) : "j"(q1), "j"(q2));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&sub->unk_A0) : "j"(q3));
        *(vu0_v4 *)&sub->unk_110 = *(vu0_v4 *)&sub->unk_A0;
        *(vu0_v4 *)&sub->unk_C0 = *(vu0_v4 *)&sub->unk_60 = ((CameraFixedTrackData *)st)->unk_40;
        *(vu0_v4 *)&sub->unk_00 = owner->unk_30;
        *(vu0_v4 *)&sub->unk_230 = owner->unk_30;
        s210->height = 0.0f;
        s20->unk_14 = 0.0f;
        s20->height = s60->height;
        s20->height2 = s180->height;
        s20->unk_02 = 0;
        s20->unk_18 = s20->unk_14;
        s20->unk_10 = s20->unk_14;
        s20->unk_0C = s20->unk_14;
    }

    n = info->unk_20 + 1;
    info->unk_20 = n;
    if (n >= 0xC9) {
        info->unk_20 = 0xC8;
    }
    if (info->unk_38 != 0.0f) {
        camera_set_distance(a->player, 0, info->unk_38, 0.003f);
        camera_no_push_back(a->player);
    }
    if (info->height != 0.0f) {
        camera_set_height(a->player, info->height, 0.003f);
    }
    if (info->height2 != 0.0f) {
        camera_set_look_height(a->player, 0, info->height2, 0.005f);
    }
    if (info->unk_28 != 0.0f) {
        camera_set_tilt(a->player, info->unk_28 * DEG_TO_RAD(1.0f));
    }
    if (info->unk_24 == 0) {
        camera_set_arm_drag(a->player, 0);
    }
    if (info->angle2 != 0.0f) {
        camera_set_extra_yaw_us(a->player, info->angle2, 60.0f, 60.0f);
    }
    hero_us.look_lockout = 10;
}
/* localdecomp:end func_L01_003EC0B0 */
