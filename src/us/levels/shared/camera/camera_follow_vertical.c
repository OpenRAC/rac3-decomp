#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "common.h"
#include "structs/globals_camera.h"


/* localdecomp:start func_L01_003E3130 */
#include "vu0.h"
extern s32 D_L01_001DF698, camera_custom_gravity_hold_frames_us;
__asm__(".extern D_L01_001DF698, 4");
__asm__(".extern D_L01_001DF6A0, 4");
static __inline__ void vsubst_3E4F20(struct Camera *d, vu0_q a, vu0_q b) {
    __asm__("vsub.xyz %0, %1, %2" : "=j"(a) : "j"(a), "j"(b));
    __asm__("sqc2 %1, %0" : "=m"(d->camera) : "j"(a));
}
extern s32 level_custom_gravity_us;
extern struct CameraTransform camera_transform_us[];
/* camera vertical follow step: per-frame update of the follow point's vertical motion
   (cam->follow + 0x60, mode byte +0xE4) from the hero's state; writes the follow point to *out */
void camera_follow_vertical_us(struct Camera *cam, vu0_q *out) {
    extern s32 camera_ground_below(u8 *, void *, s32);
    extern void camera_rise_target(struct CameraTransform *, void *, f32, s32);
    extern void camera_hero_position(struct Camera *, vu0_q *);
    extern f32 camera_head_angle(struct Camera *, f32);
    extern f32 vec3_dot_us(void *, void *);
    extern void vec_scale_us(void *, void *, f32);
    extern f32 vec_length_us(void *);
    extern void vec3_lerp_us(void *, void *, void *, f32);
    extern s32 coll_sphere_push(void *, s32, void *, f32);
    vu0_v4 target, scratch;
    u8 *entry = (u8 *)&camera_transform_us[cam->camera_transform_index];
    struct Camera *v = (u8 *)cam->follow + 0x60;
    struct CameraFollowVerticalHeroInfo *hero = entry + 0x150;
    u8 *motion = entry + 0x60;
    u8 *axis;
    s32 mode, flag;
    f32 dot, a, b, ang;

    if (vec3_dot_us(entry + 0x80, entry + 0x90) < 0.99900001f || level_custom_gravity_us != 0) {
        v->unk_10E = 1;
        if (level_custom_gravity_us != 0) {
            v->lim = camera_custom_gravity_hold_frames_us;
        } else if ((s8)v->lim <= 0) {
            v->lim = D_L01_001DF698;
        } else {
            v->lim += 2;
            if ((s8)v->lim > D_L01_001DF698) v->lim = D_L01_001DF698;
        }
    }
    if (hero->unk_124 != 0 || level_custom_gravity_us != 0 ||
        (v->unk_10E != 0 && hero->unk_122 != 0)) {
        dot = vec3_dot_us(v, motion + 0x30);
        vec_scale_us(&v->target2, motion + 0x30, dot);
        v->target3 = v->target2;
        *out = *(vu0_q *)&v->target2;
        mode = v->state;
        if ((u32)(mode - 5) < 3 || mode == 3)
            camera_rise_target((struct CameraTransform *)entry, &v->target, 1.5f, 1);
    }
    axis = motion + 0x30;
    camera_hero_position(cam, (vu0_q *)&target);

    if (hero->state == 0x79) {
        dot = vec3_dot_us(v, axis);
        vec_scale_us(out, axis, dot);
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(out)));
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(v->camera));
            vsubst_3E4F20(v, qa, qb);
        }
        dot = vec3_dot_us(axis, v->unk_60);
        vec_scale_us(out, axis, dot);
        *(vu0_q *)&v->target2 = *out;
        if (v->state != 0xB) {
            struct CameraFollowVerticalFollow *follow;
            v->state = 0xB;
            cam->camera2 = cam->camera;
            follow = cam->follow;
            follow->view_ease_frames = 90;
            follow->view_ease_rate = 0.0111111114f;
        }
        return;
    }
    switch (v->state) {
    case 2:
        if (hero->state == 17 ||
            (hero->unk_12A != 0 && 0.2f < hero->unk_114 &&
             ((ang = camera_head_angle(cam, v->look_height)) < -0.01f || DEG_TO_RAD(90.0f) < ang))) {
            v->state = 1;
            v->blend_frames = 10;
            v->blend_rate = 0.1f;
        }
        flag = 0;
        if (hero->unk_120 != 0 && (hero->unk_12A == 0 || hero->unk_128 >= 16)) {
            flag = 1;
        } else {
            if (camera_ground_below(entry, &scratch, 1) != 1) {
                flag = 1;
            } else {
                a = vec3_dot_us(&scratch, axis);
                b = vec_length_us(&v->target2);
                if (a < b) flag = 1;
            }
        }
        if (flag) {
            *out = *(vu0_q *)&v->target2;
            dot = vec3_dot_us(&target, axis);
            vec_scale_us(&scratch, axis, dot);
            {
                vu0_q qa, qb;
                __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(&target)));
                __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(&scratch)));
                vsubst_3E4F20(v, qa, qb);
            }
        } else {
            camera_ground_below(entry, &scratch, 1);
            dot = vec3_dot_us(&scratch, axis);
            vec_scale_us(out, axis, dot);
            {
                vu0_q qa, qb;
                __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(out)));
                __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(&scratch)));
                vsubst_3E4F20(v, qa, qb);
            }
        }
        break;
    case 3: case 5: case 6: case 7:
        vec3_lerp_us(&v->target2, &v->target, &v->target3, (f32)v->timer * v->rise_rate);
        if (v->rise_tick == 0) {
            if (coll_sphere_push(&cam->target, 18, 0, 0.2f)) {
                v->rise_tick = 1;
                v->target = v->target2;
            }
        }
        *out = *(vu0_q *)&v->target2;
        dot = vec3_dot_us(&target, axis);
        vec_scale_us(&scratch, axis, dot);
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(&target)));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(&scratch)));
            vsubst_3E4F20(v, qa, qb);
        }
        if (timer_tick_short_us(&v->timer)) {
            mode = v->state;
            if (mode == 9) {
                vu0_q q = *(vu0_q *)&v->target2;
                v->state = 10;
                v->timer = 30;
                *(vu0_q *)&v->target3 = q;
                vec_scale_us(&scratch, axis, v->scale);
                {
                    vu0_q qa, qb;
                    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(v->target3));
                    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(&scratch)));
                    vsubst_3E4F20(&v->target, qa, qb);
                }
            } else if (mode == 6) {
                vu0_q old20 = *(vu0_q *)&v->target3;
                vu0_q cur10 = *(vu0_q *)&v->target2;
                v->state = 7;
                v->timer = 35;
                *(vu0_q *)&v->target = old20;
                *(vu0_q *)&v->target3 = cur10;
            } else {
                v->state = 4;
                v->blend_frames = 20;
                v->blend_rate = 0.05f;
            }
        }
        break;
    case 8:
        *out = *(vu0_q *)&v->target2;
        dot = vec3_dot_us(&target, axis);
        vec_scale_us(&scratch, axis, dot);
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(&target)));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(&scratch)));
            vsubst_3E4F20(v, qa, qb);
        }
        break;
    case 9: case 10:
        dot = vec3_dot_us(&target, axis);
        vec_scale_us(out, axis, dot);
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(&target)));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(out)));
            vsubst_3E4F20(v, qa, qb);
        }
        vec3_lerp_us(out, out, &v->target3, 0.5f);
        break;
    default:
        dot = vec3_dot_us(&target, axis);
        vec_scale_us(out, axis, dot);
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(out)));
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(&target)));
            vsubst_3E4F20(v, qa, qb);
        }
        break;
    }
}
/* localdecomp:end func_L01_003E3130 */
