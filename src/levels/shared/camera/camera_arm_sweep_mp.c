#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0056CC48 */
#include "vu0.h"

typedef int u128_0056CC48 __attribute__((mode(TI)));

extern u8 mp_game_cameras[];
extern s32 camera_sphere_coll_flags_mp[2];
extern vu0_v4 coll_hit_point_mp;
extern s32 current_level_mp;
__asm__(".extern D_L39_002412DC, 16");
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern void vec_scale(void *, void *, f32);
extern s32 point_in_camera_collider(void *);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern s32 camera_arm_contact_behind(void *, s32, void *, f32);
extern s32 camera_arm_push(void *, void *, s32, f32, f32);

/* Steps along the camera arm testing collision spheres and pushes the arm in where it hits
   scenery, shortening it for sharp walls. Returns 1 if it was pushed. */
s32 camera_arm_sweep_mp(u8 *camera) {
    vu0_v4 dir0;
    vu0_v4 pos;
    vu0_v4 step_dir;
    vu0_v4 step;
    vu0_v4 old;
    vu0_v4 d;
    u8 *m;
    u8 *arm;
    u8 *st;
    u8 *pl;
    u8 *pls;
    u8 *look_state;
    s32 pushed;
    s32 flag;
    s32 i;
    f32 radius;
    f32 travelled;
    s32 *q;

    pushed = 0;
    m = *(u8 **)(camera + 0x70);
    look_state = m + 0x60;
    arm = m + 0x180;
    *(u128_0056CC48 *)&dir0 = *(u128_0056CC48 *)(m + 0x180);
    st = m + 0x210;
    pl = mp_game_cameras + *(s32 *)(camera + 0x94) * 0x460;
    travelled = 0.0f;
    *(u128_0056CC48 *)&pos = *(u128_0056CC48 *)(m + 0xB0);
    pls = pl + 0x150;
    vec_set_length(&step_dir, &dir0, 1.0f);
    radius = 0.35f;
    flag = 0;
    if (current_level_mp == 0x30 || current_level_mp == 0x1C) {
        if (!(camera_sphere_coll_flags_mp[*(s32 *)(camera + 0x94)] & 0x20)) {
            flag = 1;
            camera_sphere_coll_flags_mp[*(s32 *)(camera + 0x94)] |= 0x20;
        }
    }
    for (i = 0; i < (s32)(*(f32 *)(st + 0x40) - 1.0f); i++) {
        if (i > 0 && point_in_camera_collider(&pos) == 0
            && coll_sphere_push(&pos, camera_sphere_coll_flags_mp[*(s32 *)(camera + 0x94)], *(u8 **)(pls + 0xF0), radius) != 0
            && camera_arm_contact_behind(camera, i, &pos, radius) == 0) {
            *(u128_0056CC48 *)&step = *(u128_0056CC48 *)&coll_hit_point_mp;
            *(u128_0056CC48 *)&old = *(u128_0056CC48 *)&pos;
            if (camera_arm_push(camera, &pos, i, travelled, radius) != 0) {
                pushed = 1;
                if (fabs_asm(*(f32 *)(*(u8 **)(pls + 0x134) + 0x100)) > 0.05f) {
                    {
                        vu0_q qa, qb;
                        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(step));
                        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(old));
                        __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
                        __asm__("sqc2 %1, %0" : "=m"(d) : "j"(qa));
                    }
                    vec_set_length(&d, &d, 1.0f);
                    if (fabs_asm(vec3_dot(pl + 0x90, &d)) < 0.75f) {
                        *(s16 *)(st + 0x34) = 0x719;
                        *(f32 *)(st + 0x30) += 0.09f;
                        if (*(f32 *)(arm + 0x2C) - *(f32 *)(st + 0x30) < 0.2f) {
                            *(f32 *)(st + 0x30) = *(f32 *)(arm + 0x2C) - 0.2f;
                        }
                    }
                }
                {
                    vu0_q qa, qb;
                    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(pos));
                    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(look_state + 0x50)));
                    __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
                    __asm__("sqc2 %1, %0" : "=m"(d) : "j"(qa));
                }
                vec_set_length(arm, &d, *(f32 *)(arm + 0x2C) - *(f32 *)(st + 0x30));
                vec_set_length(&step_dir, arm, 1.0f);
            }
        }
        radius += *(f32 *)(st + 0x44) * *(f32 *)(st + 0x3C);
        travelled += radius;
        vec_scale(&step, &step_dir, radius * ((*(f32 *)(arm + 0x2C) - *(f32 *)(st + 0x30)) / *(f32 *)(arm + 0x2C)));
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(pos));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(step));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
            __asm__("sqc2 %1, %0" : "=m"(pos) : "j"(qa));
        }
    }
    if (current_level_mp == 0x30 || current_level_mp == 0x1C) {
        if (flag) {
            q = &camera_sphere_coll_flags_mp[*(s32 *)(camera + 0x94)];
            *q &= ~0x20;
        }
    }
    return pushed;
}
/* localdecomp:end func_L39_0056CC48 */

/* localdecomp:start func_L39_0056CFF8 */
#include "vu0.h"

typedef int q128_0056CFF8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_0056CFF8;

typedef struct {
    u8 pad0[0x10];
    V_0056CFF8 pos; /* 0x10 */
    u8 *p20;
    struct { u8 pad[0x10]; s32 w10; } *p24; /* 0x24 */
    u8 pad28[0x98 - 0x28];
    s32 w98; /* 0x98 */
    u8 pad9C[0xAA - 0x9C];
    s16 hAA; /* 0xAA */
} M_0056CFF8;

typedef struct {
    u8 pad0[0x50];
    V_0056CFF8 pos; /* 0x50 */
} C_0056CFF8;

typedef struct {
    V_0056CFF8 v; /* 0x00 */
    u8 pad10[0x2C - 0x10];
    f32 f2C; /* 0x2C */
} CameraArm;

typedef struct {
    u8 pad0[0x30];
    f32 f30;
    s16 h34;
    s16 pad36;
    s16 pad38;
    s16 h3A;
    u8 pad3C[0x4C - 0x3C];
    s16 h4C;
    s16 h4E;
} CameraArmState;

typedef struct {
    u8 pad0[0x60];
    C_0056CFF8 c;  /* 0x60 */
    u8 padC0[0x180 - 0xC0];
    CameraArm d;  /* 0x180 */
    u8 pad1B0[0x210 - 0x1B0];
    CameraArmState e;  /* 0x210 */
} CameraFollowVars;

typedef struct {
    u8 pad0[0x30];
    V_0056CFF8 pos; /* 0x30 */
    u8 pad40[0x70 - 0x40];
    CameraFollowVars *base; /* 0x70 */
    u8 pad74[0x94 - 0x74];
    s32 idx; /* 0x94 */
} FollowCameraObject;

typedef struct {
    u8 pad0[0x80];
    V_0056CFF8 v80; /* 0x80 */
    u8 pad90[0xF0 - 0x90];
    void *pF0; /* 0xF0 */
    u8 padF4[0x100 - 0xF4];
    s32 w100; /* 0x100 */
    u8 pad104[0x11C - 0x104];
    s32 w11C; /* 0x11C */
    u8 pad120[0x134 - 0x120];
    struct { u8 pad[0x100]; f32 f100; f32 f104; } *p134; /* 0x134 */
} R_0056CFF8;

typedef struct {
    u8 pad0[0x20];
    V_0056CFF8 v20; /* 0x80 */
    V_0056CFF8 v30; /* 0x90 */
} T_0056CFF8;

typedef struct {
    u8 pad0[0x54];
    struct { u8 pad[0x86]; s16 h86; } *p54; /* 0x54 */
    u8 pad58[0x60 - 0x58];
    T_0056CFF8 t;   /* 0x60 */
    u8 padA0[0x150 - 0xA0];
    R_0056CFF8 r;   /* 0x150 */
    u8 pad290[0x454 - 0x290];
    s32 w454;       /* 0x454 */
    u8 pad458[0x460 - 0x458];
} P_0056CFF8;

extern u8 mp_game_cameras[];
extern s32 camera_line_coll_flags_mp[] __attribute__((section(".sdata")));
extern M_0056CFF8 *coll_query_moby_list[];
extern M_0056CFF8 *camera_arm_hidden_coll_mobys[];
extern vu0_v4 coll_hit_point_mp;
extern f32 D_L39_0024B6A8 __attribute__((section(".sdata")));
extern s32 D_001D7B50_sda;
__asm__(".extern D_L39_0024B6A8, 4");
__asm__(".extern D_001D7B50_sda, 4");

extern void vec3_lerp(void *, void *, void *, f32);
extern s32 ball_damage(void *, s32, void *, void *, f32);
extern void camera_set_arm_sweep(s32, f32, f32, f32);
extern s32 moby_damageable(char *);
extern f32 vec3_dot(void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_asin(f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern s32 camera_arm_sweep_mp(u8 *);
extern s32 camera_obstacle_none(void *);
extern s32 camera_end_sphere(void *);
extern s32 timer_tick_short(void *);
extern f32 cosine_ease(f32, f32, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 point_in_camera_collider(void *);
extern void camera_reset_follow_mp(s32, s32);
extern f32 vec_length(void *);

/* Updates the camera arm: avoids nearby mobys, runs the collision sweep, eases the arm back out
   when clear, and asks for a camera reset when the view stays blocked or is left far behind. */
void camera_arm_update_mp(FollowCameraObject *camera) {
    V_0056CFF8 v0;
    V_0056CFF8 v10;
    V_0056CFF8 v20;
    V_0056CFF8 v30;
    V_0056CFF8 v40;
    P_0056CFF8 *p = &((P_0056CFF8 *)mp_game_cameras)[camera->idx];
    CameraFollowVars *base = camera->base;
    R_0056CFF8 *r = &p->r;
    C_0056CFF8 *c = &base->c;
    CameraArmState *e;
    CameraArm *d = &base->d;
    T_0056CFF8 *t;
    f32 len;
    s32 pushed = 0;
    s32 saved_count = 0;
    s32 n;
    s32 i;
    s32 j;
    f32 x;
    s32 set;
    f32 distance;

    e = &base->e;
    t = &p->t;
    len = d->f2C - e->f30 + 1.5f;

    vec3_lerp(&v0, &c->pos, p, 0.5f);
    n = ball_damage(&v0, 1, r->pF0, 0, len * 0.5f);
    if (n > 0) {
        for (i = 0; i < n; i++) {
            M_0056CFF8 *m = coll_query_moby_list[i];
            if (m->hAA == 0x191F || m->hAA == 0x1920) {
                camera_set_arm_sweep(camera->idx, -1.0f, -1.0f, D_L39_0024B6A8);
            }
            if (m->w98 != 0 && (!moby_damageable((char *)m) || m->hAA == 0xB6B)) {
                if (m->hAA != 0x477 && m->hAA != 0xB && m->hAA != 0x1AD6 && m->hAA != 0x1ADA &&
                    m->hAA != 0x1944 && m->hAA != 0x18DE && m->hAA != 0x1F89 && m->hAA != 0x1CAA &&
                    m->hAA != 0x109E && m->hAA != 0x109F) {
                    camera_arm_hidden_coll_mobys[saved_count++] = m;
                    m->w98 = 0;
                } else {
                    vec_sub_ab(&v10, &m->pos, &c->pos);
                    vec_scale(&v20, &t->v30, vec3_dot(&t->v30, &v10));
                    vec_sub_ab(&v30, &v10, &v20);
                    vec_set_length(&v30, &v30, 1.0f);
                    if (fabs_asm(1.5707964f - fast_asin(vec3_dot(&v30, d) / (d->f2C - e->f30))) < 0.43633232f) {
                        vec3_cross(&v40, d, &t->v30);
                        vec_set_length(&v40, &v40, 1.0f);
                        if (vec3_dot(&v40, &v10) > 0.0f) {
                            vec_rotate_axis(d, d, &t->v20, -0.017453292f);
                        } else {
                            vec_rotate_axis(d, d, &t->v20, 0.017453292f);
                        }
                    }
                }
            }
        }
    }

    if (e->h4E == 0) {
        if (camera_arm_sweep_mp((u8 *)camera)) {
            pushed = 1;
        }
        if (camera_obstacle_none(camera)) {
            pushed = 1;
        }
    }
    if (camera_end_sphere(camera)) {
        pushed = 1;
    }
    x = d->f2C;
    if (x - e->f30 < 1.5f) {
        e->h34 = 0x683;
        e->f30 = x - 1.5f;
    }
    if (p->p54 != 0 && (p->p54->h86 == 4 || p->p54->h86 == 0x51)) {
        if (p->w454 < 8) {
            e->h34 = 0x589;
        }
    }
    if (e->h3A != 0 || (!pushed && ((e->h34 > 0 && e->h34 < 0x683) ||
                                 (r->p134->f100 < 0.3f && r->p134->f104 < 0.3f)))) {
        if (timer_tick_short(&e->h34)) {
            e->h3A = 0;
        }
        if (e->h3A != 0) {
            if (timer_tick_short(&e->h34)) {
                e->h3A = 0;
            }
        }
        e->f30 = cosine_ease(0.0f, e->f30, (f32)e->h34 / 1667.0f);
    } else {
        if (e->h34 >= 0x684) {
            timer_tick_short(&e->h34);
        } else {
            e->h34 = 0x683;
        }
    }
    vec_set_length(d, d, d->f2C - e->f30);

    set = 0;
    vec_add_ab(&v10, d, &c->pos);
    if (!(camera_line_coll_flags_mp[camera->idx] & 0x20)) {
        camera_line_coll_flags_mp[camera->idx] |= 0x20;
        set = 1;
    }
    if (r->w100 != 0x31 && D_001D7B50_sda == -1 && e->h4E == 0 &&
        coll_line(&c->pos, &v10, camera_line_coll_flags_mp[camera->idx], r->pF0, 0) &&
        !point_in_camera_collider(&coll_hit_point_mp)) {
        if (++e->h4C >= 25) {
            camera_reset_follow_mp(camera->idx, 1);
        }
    } else {
        e->h4C = 0;
    }

    vec_sub_ba(&v30, &camera->pos, &v10);
    distance = vec_length(&v30);
    vec_sub_ab(&v20, &camera->pos, &c->pos);
    vec_set_length(&v20, &v20, 1.0f);
    if ((30.0f < distance && p->w454 >= 9) ||
        (r->w11C > 0 && vec3_dot(&v20, &r->v80) > 0.0f && distance < 20.0f &&
         coll_line(&camera->pos, &v10, camera_line_coll_flags_mp[camera->idx], r->pF0, 0))) {
        camera_reset_follow_mp(camera->idx, 0);
    }
    if (set) {
        camera_line_coll_flags_mp[camera->idx] &= ~0x20;
    }
    for (j = 0; j < saved_count; j++) {
        camera_arm_hidden_coll_mobys[j]->w98 = camera_arm_hidden_coll_mobys[j]->p24->w10;
    }
}
/* localdecomp:end func_L39_0056CFF8 */
