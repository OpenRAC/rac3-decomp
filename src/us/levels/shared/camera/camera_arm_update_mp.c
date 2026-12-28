#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/camera_types.h"
extern u8 mp_game_cameras_us[];
extern vu0_v4 coll_hit_point_mp_us;
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec3_dot_us(void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern s32 point_in_camera_collider(void *);

/* localdecomp:start func_L39_0056C308 */
#include "vu0.h"


typedef struct {
    u8 pad0[0x80];
    vu0_v4 unk_80; /* 0x80 */
    u8 pad90[0xF0 - 0x90];
    void *unk_F0; /* 0xF0 */
    u8 padF4[0x100 - 0xF4];
    s32 unk_100; /* 0x100 */
    u8 pad104[0x11C - 0x104];
    s32 unk_11C; /* 0x11C */
    u8 pad120[0x134 - 0x120];
    struct { u8 pad[0x100]; f32 f100; f32 f104; } *unk_134; /* 0x134 */
} R_0056CFF8;

typedef struct {
    u8 pad0[0x20];
    vu0_v4 unk_20; /* 0x80 */
    vu0_v4 unk_30; /* 0x90 */
} T_0056CFF8;

typedef struct {
    u8 pad0[0x54];
    struct { u8 pad[0x86]; s16 h86; } *unk_54; /* 0x54 */
    u8 pad58[0x60 - 0x58];
    T_0056CFF8 t;   /* 0x60 */
    u8 padA0[0x150 - 0xA0];
    R_0056CFF8 r;   /* 0x150 */
    u8 pad290[0x454 - 0x290];
    s32 unk_454;       /* 0x454 */
    u8 pad458[0x460 - 0x458];
} P_0056CFF8;

extern s32 camera_line_coll_flags_mp_us[] __attribute__((section(".sdata")));
extern CameraArmSweepView *coll_query_moby_list_us[];
extern CameraArmSweepView *camera_arm_hidden_coll_mobys_us[];
extern f32 D_L39_0024B7B8 __attribute__((section(".sdata")));
extern s32 D_001D7B10_sda;
__asm__(".extern D_L39_0024B7B8, 4");
__asm__(".extern D_001D7B10_sda, 4");

extern void vec3_lerp_us(void *, void *, void *, f32);
extern s32 ball_damage_us(void *, s32, void *, void *, f32);
extern void camera_set_arm_sweep(s32, f32, f32, f32);
extern s32 moby_damageable(char *);
extern f32 fast_asin_us(f32);
extern void vec3_cross_us(void *, void *, void *);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern s32 camera_arm_sweep_mp_us(u8 *);
extern s32 camera_obstacle_none(void *);
extern s32 camera_end_sphere(void *);
extern s32 timer_tick_short_us(void *);
extern f32 cosine_ease_us(f32, f32, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void camera_reset_follow_mp(s32, s32);
extern f32 vec_length_us(void *);

/* Updates the camera arm: avoids nearby mobys, runs the collision sweep, eases the arm back out
   when clear, and asks for a camera reset when the view stays blocked or is left far behind. */
void camera_arm_update_mp_us(FollowCameraObject *self) {
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
    P_0056CFF8 *p = &((P_0056CFF8 *)mp_game_cameras_us)[self->idx];
    CameraFollowVars *base = self->base;
    R_0056CFF8 *r = &p->r;
    CameraArmUpdateView *c = &base->c;
    CameraArmState *e;
    CameraArm *d = &base->d;
    T_0056CFF8 *t;
    f32 len;
    s32 flag = 0;
    s32 nsaved = 0;
    s32 n;
    s32 i;
    s32 j;
    f32 x;
    s32 set;
    f32 dist;

    e = &base->e;
    t = &p->t;
    len = d->unk_2C - e->unk_30 + 1.5f;

    vec3_lerp_us(&v0, &c->pos, p, 0.5f);
    n = ball_damage_us(&v0, 1, r->unk_F0, 0, len * 0.5f);
    if (n > 0) {
        for (i = 0; i < n; i++) {
            CameraArmSweepView *m = coll_query_moby_list_us[i];
            if (m->o_class == 0x191F || m->o_class == 0x1920) {
                camera_set_arm_sweep(self->idx, -1.0f, -1.0f, D_L39_0024B7B8);
            }
            if (m->unk_98 != 0 && (!moby_damageable((char *)m) || m->o_class == 0xB6B)) {
                if (m->o_class != 0x477 && m->o_class != 0xB && m->o_class != 0x1AD6 && m->o_class != 0x1ADA &&
                    m->o_class != 0x1944 && m->o_class != 0x18DE && m->o_class != 0x1F89 && m->o_class != 0x1CAA &&
                    m->o_class != 0x109E && m->o_class != 0x109F) {
                    camera_arm_hidden_coll_mobys_us[nsaved++] = m;
                    m->unk_98 = 0;
                } else {
                    vec_sub_ab(&v10, &m->pos, &c->pos);
                    vec_scale_us(&v20, &t->unk_30, vec3_dot_us(&t->unk_30, &v10));
                    vec_sub_ab(&v30, &v10, &v20);
                    vec_set_length_us(&v30, &v30, 1.0f);
                    if (fabs_asm(1.5707964f - fast_asin_us(vec3_dot_us(&v30, d) / (d->unk_2C - e->unk_30))) < DEG_TO_RAD(25.0f)) {
                        vec3_cross_us(&v40, d, &t->unk_30);
                        vec_set_length_us(&v40, &v40, 1.0f);
                        if (vec3_dot_us(&v40, &v10) > 0.0f) {
                            vec_rotate_axis_us(d, d, &t->unk_20, -DEG_TO_RAD(1.0f));
                        } else {
                            vec_rotate_axis_us(d, d, &t->unk_20, DEG_TO_RAD(1.0f));
                        }
                    }
                }
            }
        }
    }

    if (e->unk_4E == 0) {
        if (camera_arm_sweep_mp_us((u8 *)self)) {
            flag = 1;
        }
        if (camera_obstacle_none(self)) {
            flag = 1;
        }
    }
    if (camera_end_sphere(self)) {
        flag = 1;
    }
    x = d->unk_2C;
    if (x - e->unk_30 < 1.5f) {
        e->timer = 0x7D0;
        e->unk_30 = x - 1.5f;
    }
    if (p->unk_54 != 0 && (p->unk_54->h86 == 4 || p->unk_54->h86 == 0x51)) {
        if (p->unk_454 < 10) {
            e->timer = 0x6A4;
        }
    }
    if (e->unk_3A != 0 || (!flag && ((e->timer > 0 && e->timer < 0x7D0) ||
                                 (r->unk_134->f100 < 0.3f && r->unk_134->f104 < 0.3f)))) {
        if (timer_tick_short_us(&e->timer)) {
            e->unk_3A = 0;
        }
        if (e->unk_3A != 0) {
            if (timer_tick_short_us(&e->timer)) {
                e->unk_3A = 0;
            }
        }
        e->unk_30 = cosine_ease_us(0.0f, e->unk_30, (f32)e->timer / 2000.0f);
    } else {
        if (e->timer >= 0x7D1) {
            timer_tick_short_us(&e->timer);
        } else {
            e->timer = 0x7D0;
        }
    }
    vec_set_length_us(d, d, d->unk_2C - e->unk_30);

    set = 0;
    vec_add_ab(&v10, d, &c->pos);
    if (!(camera_line_coll_flags_mp_us[self->idx] & 0x20)) {
        camera_line_coll_flags_mp_us[self->idx] |= 0x20;
        set = 1;
    }
    if (r->unk_100 != 0x31 && D_001D7B10_sda == -1 && e->unk_4E == 0 &&
        coll_line_us(&c->pos, &v10, camera_line_coll_flags_mp_us[self->idx], r->unk_F0, 0) &&
        !point_in_camera_collider(&coll_hit_point_mp_us)) {
        if (++e->counter >= 30) {
            camera_reset_follow_mp(self->idx, 1);
        }
    } else {
        e->counter = 0;
    }

    vec_sub_ba(&v30, &self->pos, &v10);
    dist = vec_length_us(&v30);
    vec_sub_ab(&v20, &self->pos, &c->pos);
    vec_set_length_us(&v20, &v20, 1.0f);
    if ((30.0f < dist && p->unk_454 >= 9) ||
        (r->unk_11C > 0 && vec3_dot_us(&v20, &r->unk_80) > 0.0f && dist < 20.0f &&
         coll_line_us(&self->pos, &v10, camera_line_coll_flags_mp_us[self->idx], r->unk_F0, 0))) {
        camera_reset_follow_mp(self->idx, 0);
    }
    if (set) {
        camera_line_coll_flags_mp_us[self->idx] &= ~0x20;
    }
    for (j = 0; j < nsaved; j++) {
        camera_arm_hidden_coll_mobys_us[j]->unk_98 = camera_arm_hidden_coll_mobys_us[j]->unk_24->w10;
    }
}
/* localdecomp:end func_L39_0056C308 */
