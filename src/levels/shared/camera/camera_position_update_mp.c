#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/camera/camera_position_update_mp.h"
#include "structs/shared_camera_records.h"
#include "structs/globals_camera.h"

/* localdecomp:start func_L39_0056EBC0 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 pad0[0x4];
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ f32 distance;
    /* 0x0C */ f32 unk_0C;
} CameraRetreatState;
typedef struct {
    /* 0x00 */ u8 pad0[0x58];
    /* 0x58 */ f32 distance;
} MpCameraArm;
typedef struct {
    /* 0x00 */ u8 pad0[0x70];
    /* 0x70 */ u8 *unk_70;
    /* 0x74 */ u8 pad74[0x20];
    /* 0x94 */ s32 player;
} MpSpringCamera;
typedef struct {
    /* 0x000 */ u8 pad0[0xF0];
    /* 0x0F0 */ u8 *unk_F0;
    /* 0x0F4 */ u8 padF4[0xC];
    /* 0x100 */ s32 unk_100;
} MpSpringHero;
typedef struct { u8 pad0[0x80]; u8 unk_80[0x24]; f32 unk_A4; u8 padA8[0xF0 - 0xA8]; MpSpringHero b; u8 pad[0x460 - 0xF0 - sizeof(MpSpringHero)]; } MpCameraBodyEntry;
extern MpCameraBodyEntry mp_game_camera_bodies_0056EBC0[];
extern f32 vec3_dot(void *, void *);
extern void camera_set_distance(s32, s32, f32, f32);
/* Chooses the camera spring rates (out1, out2) and, for a while after the hero moves toward the
   camera, a longer camera distance. */
void camera_position_spring_rates_mp(struct CameraPositionSpringRecord *camera, f32 *stiffness, f32 *damping) {
    MpSpringCamera *a = (MpSpringCamera *)camera;
    s32 player = a->player;
    CameraRetreatState *q = (CameraRetreatState *)(a->unk_70 + 0x260);
    MpCameraArm *r = (MpCameraArm *)(a->unk_70 + 0x180);
    MpCameraBodyEntry *e = &mp_game_camera_bodies_0056EBC0[player];
    MpSpringHero *g = &mp_game_camera_bodies_0056EBC0[player].b;
    f32 t;
    if (q->unk_06 == 0 && ((q->unk_04 != 0 && e->unk_A4 == 0.0f && vec3_dot(g->unk_F0 + 0xC0, a) <= -0.3f)
                       || (fabs_asm(e->unk_A4) > 0.0001f && vec3_dot(e->unk_80, a) <= -0.3f))) {
        q->unk_04 = 100;
        t = e->unk_A4 * 14.2857f;
        if (t > 1.0f) t = 1.0f;
        {
            f32 v = r->distance + (q->unk_0C - r->distance) * t;
            if (q->distance < v) q->distance = v;
        }
        camera_set_distance(a->player, 0, q->distance, 0.003f);
        *stiffness = t * 0.02f + 0.02f;
        *damping = t * 0.100000009f + 0.2f;
    } else {
        if (q->unk_04 != 0) {
            q->unk_04 = 0;
            q->distance = r->distance;
        }
        if (g->unk_100 == 0x86) {
            *stiffness = 0.04f;
            *damping = 0.2f;
        } else {
            *stiffness = 0.02f;
            *damping = 0.2f;
        }
    }
}
/* localdecomp:end func_L39_0056EBC0 */

/* localdecomp:start func_L39_0056EE00 */
#include "vu0.h"

extern struct MpGameCameraBodies mp_game_camera_bodies[];
extern vu0_v4 coll_hit_position;
extern f32 vec_length(void *);
extern void vec_scale(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_asin(f32);
extern void camera_position_spring_rates_mp(struct CameraPositionSpringRecord *, f32 *, f32 *);
extern f32 spring_step_mp(f32, f32 *, f32, f32, f32, f32);
extern f32 camera_angle_spring(f32 *, f32, f32, f32, f32, f32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);

/* Moves the camera position: springs the arm length, keeps the arm's angle to the up axis and
   its sideways swing smooth, then pushes the camera out of collisions and shifts the follow
   state by the same amount. */
void camera_position_update_mp(struct CameraPositionSpringRecord *camera)
{
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
    vu0_v4 v50;
    vu0_v4 v60;
    vu0_v4 v70;
    vu0_v4 old;
    vu0_v4 d;
    f32 fa;
    f32 fb;
    u8 *ent = (u8 *)&mp_game_camera_bodies[camera->player];
    struct CameraPositionVars *st = (u8 *)mp_game_camera_bodies + 0xF0 + camera->player * 0x460;
    struct CameraPositionCam *cam = camera->cam;
    struct CameraPositionRecord2 *c180;
    struct CameraPositionRecord *c60;
    f32 arm_length, view_length, dot1, dot2;
    f32 ang1 = 0.0f;
    f32 ang2;
    f32 r2;
    f32 t;
    f32 zero;
    f32 sgn;
    f32 dd, ll, ang3;
    f32 side;
    s32 i;
    s32 pushed;

    c180 = &cam->springs;
    {
        vu0_q qt, qd;
        __asm__("lqc2 %0, %1" : "=j"(qt) : "m"(*(vu0_v4 *)&cam->unk_B0));
        __asm__("lqc2 %0, %1" : "=j"(qd) : "m"(*(vu0_v4 *)&cam->springs));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qt) : "0"(qt), "j"(qd));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&cam->unk_00) : "j"(qt));
    }
    c60 = &cam->unk_10[80];
    arm_length = vec_length(c180);
    view_length = vec_length(&cam->unk_190);
    camera_position_spring_rates_mp(camera, &fa, &fb);
    view_length = spring_step_mp(view_length, (f32 *)((u8 *)cam + 0x1A8), arm_length, fa, fb, ang1);
    dot1 = vec3_dot(c180, (ent + 0x20));
    if (!(fabs_asm(arm_length) < 0.0001f)) {
        t = dot1 / arm_length;
        if (t > 1.0f) {
            t = 1.0f;
        } else if (t < -1.0f) {
            t = -1.0f;
        }
        ang1 = fast_asin(t);
    }
    dot2 = vec3_dot(&c180->unk_10, (ent + 0x20));
    if (fabs_asm(view_length) < 0.0001f) {
        ang2 = 0.0f;
    } else {
        t = dot2 / view_length;
        if (t > 1.0f) {
            t = 1.0f;
        } else if (t < -1.0f) {
            t = -1.0f;
        }
        ang2 = fast_asin(t);
    }
    zero = 0.0f;
    ang2 = camera_angle_spring((f32 *)c180->velocity2, ang2, ang1, 0.015f, 0.2f, zero);
    vec_scale(&v0, (ent + 0x20), dot1);
    vec_sub_ba(&v10, c180, &v0);
    vec_scale(&v20, (ent + 0x20), dot2);
    vec_sub_ba(&v30, &c180->unk_10, &v20);
    dd = vec3_dot(&v10, &v30);
    ll = vec_length(&v10) * vec_length(&v30);
    if (ll < 0.0001f) {
        ang3 = zero;
    } else {
        ang3 = 1.5707964f - fast_asin(dd / ll);
    }
    if (st->unk_126 != 0 && st->unk_100 != 0x7D) {
        r2 = camera_angle_spring((f32 *)c180->velocity, 0.0f, ang3, 0.2f, 0.2f, 0.0f);
    } else {
        r2 = camera_angle_spring((f32 *)c180->velocity, 0.0f, ang3, 0.015f, 0.2f, 0.0f);
    }
    vec3_cross(&v40, &v30, (ent + 0x20));
    side = vec3_dot(&v40, &v10);
    sgn = -1.0f;
    if (side >= 0.0f) {
        sgn = 1.0f;
    }
    vec_rotate_axis(&v50, &v30, (ent + 0x20), r2 * sgn);
    pushed = 0;
    vec3_cross(&v40, (ent + 0x20), &v50);
    vec_rotate_axis(&v50, &v50, &v40, ang2);
    vec_set_length(&c180->unk_10, &v50, view_length);
    vec_scale(&v60, (ent + 0x20), c180->scale);
    vec_add_ba(&v70, &v60, &c60->unk_60);
    vec_add_ba(&camera->unk_30, &v70, &c180->unk_10);
    old = *(vu0_v4 *)&camera->unk_30;
    for (i = 0; i < 3; i++) {
        if (coll_sphere_push(&camera->unk_30, 0x36, 0, 0.25f)) {
            *(vu0_v4 *)&camera->unk_30 = coll_hit_position;
            pushed = 1;
        } else {
            break;
        }
    }
    if (pushed) {
        vec_sub_ba(&d, &camera->unk_30, &old);
        {
            vu0_q qt, qd;
            __asm__("lqc2 %0, %1" : "=j"(qt) : "m"(*(vu0_v4 *)&c60->unk_00));
            __asm__("lqc2 %0, %1" : "=j"(qd) : "m"(d));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qt) : "0"(qt), "j"(qd));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&c60->unk_00) : "j"(qt));
        }
        vec_add_ba(&c60->unk_60, &c60->unk_60, &d);
        {
            vu0_q qt, qd;
            __asm__("lqc2 %0, %1" : "=j"(qt) : "m"(*(vu0_v4 *)&c60->unk_B0));
            __asm__("lqc2 %0, %1" : "=j"(qd) : "m"(d));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qt) : "0"(qt), "j"(qd));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&c60->unk_B0) : "j"(qt));
        }
        vec_add_ab(&c60->unk_30, &c60->unk_30, &d);
    }
}
/* localdecomp:end func_L39_0056EE00 */
