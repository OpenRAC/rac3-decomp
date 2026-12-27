#include "common.h"
#include "names/us/boot_elf.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/moby_types.h"
#include "structs/moby.h"

/* NTSC-U version of `moby_sway_update`: the cooldown reload 8 -> 10 (60 Hz). */
/* localdecomp:start func_U_003C6C00 */
extern struct Hero hero_us;
extern s32 mem_set_us(void *, s32, s32);
extern void vec_to_moby_space();
extern s32 timer_tick(void *);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern void mat3_from_euler_vu0();
extern void matrix_multiply();
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void moby_offset_down_gravity(void *, void *, void *, f32);
extern s32 moby_moving_collision();
extern void moby_record_motion();
static __inline__ void vsub_003C6C00(vu0_v4 *d, vu0_v4 *a, vu0_v4 *b) {
    vu0_q p, q;
    __asm__("lqc2 %0, %1" : "=j"(p) : "m"(*a));
    __asm__("lqc2 %0, %1" : "=j"(q) : "m"(*b));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(p) : "j"(p), "j"(q));
    __asm__("sqc2 %1, %0" : "=m"(*d) : "j"(p));
}
/* Updates a bobbing moby for one tick: a load (load_pos, or the hero standing on it) tilts and
   pushes its spring, idle bobbing is added, and the moby is turned and moved about its pivot. Its
   motion is recorded for anything riding it. */
void moby_sway_update(struct Moby *o, MobySway *c, vu0_v4 *tgt) {
    vu0_v4 a, b;
    f32 cc[4] __attribute__((aligned(16)));
    vu0_v4 e, g, f, h[3], i, k, l;
    s32 n;
    f32 *pe;
    s32 r;
    s32 m;
    a = o->position;
    b = o->rotation;
    mem_set_us(cc, 0, 0x10);
    if (tgt != 0 || ((struct Moby *)hero_us.ground_moby == o && hero_us.ground_frames >= 2)) {
        if (tgt != 0) vsub_003C6C00(&e, tgt, &o->position);
        else vsub_003C6C00(&e, &hero_us.pos, &o->position);
        vec_to_moby_space(o, &e, &e, 0);
        vsub_003C6C00(&e, &e, &c->position);
        cc[0] = -e.y * c->unk_6C;
        cc[1] = e.x * c->ground_offset;
        cc[2] = -c->shadow_depth;
        if (c->pose_key == 0) {
            for (m = 0; m < 3; m++) c->tilt_rate[m] += cc[m] * c->unk_78[m];
            c->pose_key = 10;
        }
    } else {
        timer_tick(&c->pose_key);
    }
    pe = &e.x;
    for (n = 0; n < 3; n++) {
        c->tilt_rate[n] += c->tilt_stiffness[n] * (cc[n] - c->tilt[n]);
        c->tilt_rate[n] -= c->unk_54[n] * c->tilt_rate[n];
        c->tilt[n] += c->tilt_rate[n];
        c->bob_angle[n] = angle_add(c->bob_angle[n], c->bob_rate[n]);
        pe[n] = c->bob_size[n] * fast_sin(c->bob_angle[n]);
    }
    *(vu0_q *)&f = 0;
    f.x = c->tilt[0] + e.x;
    f.y = c->tilt[1] + e.y;
    g = f;
    if (c->max_tilt_x < g.x) g.x = c->max_tilt_x;
    else if (g.x < -c->max_tilt_x) g.x = -c->max_tilt_x;
    if (g.y > c->max_tilt_y) g.y = c->max_tilt_y;
    else if (g.y < -c->max_tilt_y) g.y = -c->max_tilt_y;
    mat3_from_euler_vu0(h, &g);
    mat3_from_euler_vu0(o->matrix, c->unk_20);
    matrix_multiply(o->matrix, o->matrix, h);
    f = c->position;
    f.z = f.z + e.z;
    vec_rotate_by_matrix(&i, &f, o->matrix);
    {
        vu0_q t1, t2, t3, t4, w, t5, t6, t7, t8;
        __asm__("lqc2 %0, %1" : "=j"(t1) : "m"(i));
        __asm__("lqc2 %0, %1" : "=j"(t2) : "m"(o->position));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(t3) : "j"(t1), "j"(t2));
        __asm__("lqc2 %0, %1" : "=j"(t4) : "m"(c->bsphere));
        __asm__("sqc2 %1, %0" : "=m"(i) : "j"(t3));
        __asm__("lqc2 %0, %1" : "=j"(w) : "m"(o->position));
        __asm__("lqc2 %0, %1" : "=j"(t5) : "m"(i));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(t6) : "j"(t4), "j"(t5));
        __asm__("sqc2 %1, %0" : "=m"(k) : "j"(t6));
        __asm__("lqc2 %0, %1" : "=j"(t7) : "m"(k));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(t8) : "j"(w), "j"(t7));
        __asm__("sqc2 %1, %0" : "=m"(o->position) : "j"(t8));
    }
    {
        f32 v = -c->tilt[2];
        if (c->max_tilt_z < v) v = c->max_tilt_z;
        else if (v < -c->max_tilt_z) v = -c->max_tilt_z;
        moby_offset_down_gravity(o, &o->position, &o->position, v);
    }
    r = moby_moving_collision(o);
    if (r != 0) {
        vu0_q x, y;
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(a));
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(o->position));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(l) : "j"(x));
        moby_record_motion(r, &l, &b, &o->rotation);
    }
}
/* localdecomp:end func_U_003C6C00 */
