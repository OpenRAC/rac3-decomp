#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/camera/camera_position_update_mp.h"

/* localdecomp:start func_L39_0056EBC0 */
#include "vu0.h"
typedef struct { u8 pad0[0x4]; s16 h4; s16 h6; f32 f8; f32 fC; } CameraRetreatState;
typedef struct { u8 pad0[0x58]; f32 f58; } MpCameraArm;
typedef struct { u8 pad0[0x70]; u8 *p70; u8 pad74[0x20]; s32 i94; } MpSpringCamera;
typedef struct { u8 pad0[0xF0]; u8 *pF0; u8 padF4[0xC]; s32 i100; } MpSpringHero;
typedef struct { u8 pad0[0x80]; u8 v80[0x24]; f32 fA4; u8 padA8[0xF0 - 0xA8]; MpSpringHero b; u8 pad[0x460 - 0xF0 - sizeof(MpSpringHero)]; } MpCameraBodyEntry;
extern MpCameraBodyEntry mp_game_camera_bodies_0056EBC0[];
extern f32 vec3_dot(void *, void *);
extern void camera_set_distance(s32, s32, f32, f32);
/* Chooses the camera spring rates (out1, out2) and, for a while after the hero moves toward the
   camera, a longer camera distance. */
void camera_position_spring_rates_mp(u8 *camera, f32 *stiffness, f32 *damping) {
    MpSpringCamera *a = (MpSpringCamera *)camera;
    s32 player = a->i94;
    CameraRetreatState *q = (CameraRetreatState *)(a->p70 + 0x260);
    MpCameraArm *r = (MpCameraArm *)(a->p70 + 0x180);
    MpCameraBodyEntry *e = &mp_game_camera_bodies_0056EBC0[player];
    MpSpringHero *g = &mp_game_camera_bodies_0056EBC0[player].b;
    f32 t;
    if (q->h6 == 0 && ((q->h4 != 0 && e->fA4 == 0.0f && vec3_dot(g->pF0 + 0xC0, a) <= -0.3f)
                       || (fabs_asm(e->fA4) > 0.0001f && vec3_dot(e->v80, a) <= -0.3f))) {
        q->h4 = 100;
        t = e->fA4 * 14.2857f;
        if (t > 1.0f) t = 1.0f;
        {
            f32 v = r->f58 + (q->fC - r->f58) * t;
            if (q->f8 < v) q->f8 = v;
        }
        camera_set_distance(a->i94, 0, q->f8, 0.003f);
        *stiffness = t * 0.02f + 0.02f;
        *damping = t * 0.100000009f + 0.2f;
    } else {
        if (q->h4 != 0) {
            q->h4 = 0;
            q->f8 = r->f58;
        }
        if (g->i100 == 0x86) {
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
typedef int Q_0056EE00 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0056EE00;
typedef struct {
    u8 pad0[0x460];
} Ent_0056EE00;

extern Ent_0056EE00 mp_game_camera_bodies[];
extern V4_0056EE00 coll_hit_position;
extern f32 vec_length(void *);
extern f32 vec3_dot(void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_asin(f32);
extern void camera_position_spring_rates_mp(u8 *, f32 *, f32 *);
extern f32 spring_step_mp(f32, f32 *, f32, f32, f32, f32);
extern f32 camera_angle_spring(f32 *, f32, f32, f32, f32, f32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);

/* Moves the camera position: springs the arm length, keeps the arm's angle to the up axis and
   its sideways swing smooth, then pushes the camera out of collisions and shifts the follow
   state by the same amount. */
void camera_position_update_mp(u8 *camera)
{
    V4_0056EE00 v0;
    V4_0056EE00 v10;
    V4_0056EE00 v20;
    V4_0056EE00 v30;
    V4_0056EE00 v40;
    V4_0056EE00 v50;
    V4_0056EE00 v60;
    V4_0056EE00 v70;
    V4_0056EE00 old;
    V4_0056EE00 d;
    f32 fa;
    f32 fb;
    u8 *ent = (u8 *)&mp_game_camera_bodies[*(s32 *)(camera + 0x94)];
    u8 *st = (u8 *)mp_game_camera_bodies + 0xF0 + *(s32 *)(camera + 0x94) * 0x460;
    u8 *cam = *(u8 **)(camera + 0x70);
    u8 *c180;
    u8 *c60;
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

    c180 = cam + 0x180;
    {
        Q_0056EE00 qt, qd;
        __asm__("lqc2 %0, %1" : "=j"(qt) : "m"(*(V4_0056EE00 *)(cam + 0xB0)));
        __asm__("lqc2 %0, %1" : "=j"(qd) : "m"(*(V4_0056EE00 *)(cam + 0x180)));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qt) : "0"(qt), "j"(qd));
        __asm__("sqc2 %1, %0" : "=m"(*(V4_0056EE00 *)(cam + 0x0)) : "j"(qt));
    }
    c60 = cam + 0x60;
    arm_length = vec_length(c180);
    view_length = vec_length(cam + 0x190);
    camera_position_spring_rates_mp(camera, &fa, &fb);
    view_length = spring_step_mp(view_length, (f32 *)(cam + 0x1A8), arm_length, fa, fb, ang1);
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
    dot2 = vec3_dot(c180 + 0x10, (ent + 0x20));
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
    ang2 = camera_angle_spring((f32 *)(c180 + 0x24), ang2, ang1, 0.015f, 0.2f, zero);
    vec_scale(&v0, (ent + 0x20), dot1);
    vec_sub_ba(&v10, c180, &v0);
    vec_scale(&v20, (ent + 0x20), dot2);
    vec_sub_ba(&v30, c180 + 0x10, &v20);
    dd = vec3_dot(&v10, &v30);
    ll = vec_length(&v10) * vec_length(&v30);
    if (ll < 0.0001f) {
        ang3 = zero;
    } else {
        ang3 = 1.5707964f - fast_asin(dd / ll);
    }
    if (*(s16 *)(st + 0x126) != 0 && *(s32 *)(st + 0x100) != 0x7D) {
        r2 = camera_angle_spring((f32 *)(c180 + 0x20), 0.0f, ang3, 0.2f, 0.2f, 0.0f);
    } else {
        r2 = camera_angle_spring((f32 *)(c180 + 0x20), 0.0f, ang3, 0.015f, 0.2f, 0.0f);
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
    vec_set_length(c180 + 0x10, &v50, view_length);
    vec_scale(&v60, (ent + 0x20), *(f32 *)(c180 + 0x30));
    vec_add_ba(&v70, &v60, c60 + 0x60);
    vec_add_ba(camera + 0x30, &v70, c180 + 0x10);
    old = *(V4_0056EE00 *)(camera + 0x30);
    for (i = 0; i < 3; i++) {
        if (coll_sphere_push(camera + 0x30, 0x36, 0, 0.25f)) {
            *(V4_0056EE00 *)(camera + 0x30) = coll_hit_position;
            pushed = 1;
        } else {
            break;
        }
    }
    if (pushed) {
        vec_sub_ba(&d, camera + 0x30, &old);
        {
            Q_0056EE00 qt, qd;
            __asm__("lqc2 %0, %1" : "=j"(qt) : "m"(*(V4_0056EE00 *)(c60 + 0x0)));
            __asm__("lqc2 %0, %1" : "=j"(qd) : "m"(d));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qt) : "0"(qt), "j"(qd));
            __asm__("sqc2 %1, %0" : "=m"(*(V4_0056EE00 *)(c60 + 0x0)) : "j"(qt));
        }
        vec_add_ba(c60 + 0x60, c60 + 0x60, &d);
        {
            Q_0056EE00 qt, qd;
            __asm__("lqc2 %0, %1" : "=j"(qt) : "m"(*(V4_0056EE00 *)(c60 + 0xB0)));
            __asm__("lqc2 %0, %1" : "=j"(qd) : "m"(d));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qt) : "0"(qt), "j"(qd));
            __asm__("sqc2 %1, %0" : "=m"(*(V4_0056EE00 *)(c60 + 0xB0)) : "j"(qt));
        }
        vec_add_ab(c60 + 0x30, c60 + 0x30, &d);
    }
}
/* localdecomp:end func_L39_0056EE00 */
