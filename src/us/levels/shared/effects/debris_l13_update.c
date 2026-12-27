#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L13_003359E0 */
#include "vu0.h"

typedef struct {
    vu0_v4 velocity;      /* 0x00 */
    vu0_v4 spin;     /* 0x10 */
    vu0_v4 center_offset;     /* 0x20 */
    s32 timer;      /* 0x30 */
    s32 flags;      /* 0x34 */
    f32 gravity;        /* 0x38 */
} DebrisL13Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;     /* 0x10 */
    u8 state;       /* 0x20 */
    u8 pad21[2];
    u8 alpha;       /* 0x23 */
    u8 pad24[0x10];
    u16 flags;      /* 0x34 */
    u8 pad36[0x32];
    DebrisL13Vars *vars; /* 0x68 */
    u8 pad6C[0x54];
    struct { vu0_v4 r[4]; } mtx; /* 0xC0 */
} M_00336530;

extern u8 D_L13_001D66B0_003359E0[] __attribute__((section(".sdata")));
extern vu0_v4 coll_hit_normal_l13_us;
extern s32 timer_tick_us(void *);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void matrix_multiply_us(void *, void *, void *);
extern s32 coll_sphere_push(void *, f32, s32, void *);
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec_length_us(void *);
extern f32 vec3_dot_us(void *, void *);
extern void vec_reflect(void *, void *, void *);
extern void vec3_cross_us(void *, void *, void *);
extern void quaternion_from_axis_angle_us(void *, void *, f32);
extern void mat4_from_quat_frontbin_us(void *, void *);
extern void matrix_to_angles_us(void *, void *);
extern void moby_remove_us(void *);
extern void explosion_l13_fireball_burst_us(void *, void *, f32, f32, s32);
extern void blast_pieces_spawn_us(void *, void *, void *, f32, f32, s32, s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32);

/* Update of a tumbling debris piece: it falls and spins about its center, bouncing off the world,
   until it blows up (state 2) or times out and fades (states 1 and 3). */
void debris_l13_update_us(M_00336530 *m) {
    DebrisL13Vars *v = m->vars;
    vu0_v4 p;
    vu0_v4 rot[3];
    vu0_v4 q;
    vu0_v4 d;
    vu0_v4 t;
    vu0_v4 mtx[4];
    vu0_v4 s;
    vu0_v4 axis;
    f32 r;
    f32 len;
    f32 dot;

    switch (m->state) {
    case 0:
        moby_remove_us(m);
        return;
    case 1:
        if (timer_tick_us(&v->timer)) {
            m->state = 3;
            v->timer = 10;
            m->flags |= 0x2000;
            return;
        }
        break;
    case 2:
        vec_rotate_by_matrix_us(&p, &v->center_offset, &m->mtx);
        vec_add_ab(&p, &p, &m->pos);
        if (v->flags & 2) {
            explosion_l13_fireball_burst_us(m, &p, 0.3f, 10.0f, -1);
        } else {
            blast_pieces_spawn_us(m, D_L13_001D66B0_003359E0, &p, 0.0f, 0.0f, 5, 3, 5, -1, 1.0f, 0.5f, 9.0f, 0.333f, 0.0f, 0, 0, -1, 0, 0x1010001);
        }
        moby_remove_us(m);
        return;
    case 3:
        if (timer_tick_us(&v->timer)) {
            moby_remove_us(m);
            return;
        }
        m->alpha = (s32)(((f32)v->timer / 10.0f) * 128.0f);
        break;
    }

    mat3_from_euler_vu0_us(rot, &v->spin);
    vec_rotate_by_matrix_us(&p, &v->center_offset, &m->mtx);
    matrix_multiply_us(&m->mtx, rot, &m->mtx);
    vec_rotate_by_matrix_us(&q, &v->center_offset, &m->mtx);
    vec_sub_ba(&d, &q, &p);
    vec_sub_ab(&m->pos, &m->pos, &d);
    vec_add_ba(&m->pos, &m->pos, &v->velocity);
    r = v->center_offset.w;
    v->velocity.z = v->velocity.z - v->gravity;
    vec_rotate_by_matrix_us(&t, &v->center_offset, &m->mtx);
    vec_add_ab(&t, &t, &m->pos);
    if (coll_sphere_push(&t, r, 0, m)) {
        vec_set_length_us(&coll_hit_normal_l13_us, &coll_hit_normal_l13_us, 1.0f);
        len = vec_length_us(v);
        dot = vec3_dot_us(v, &coll_hit_normal_l13_us);
        if (dot < 0.0f) {
            vec_reflect(v, v, &coll_hit_normal_l13_us);
            vec_set_length_us(&s, &coll_hit_normal_l13_us, dot * 0.5f);
            vec_add_ba(v, v, &s);
            vec_set_length_us(v, v, len);
            vec3_cross_us(&axis, &coll_hit_normal_l13_us, v);
            vec_set_length_us(&axis, &axis, 1.0f);
            quaternion_from_axis_angle_us(&axis, &axis, vec_length_us(&v->spin));
            mat4_from_quat_frontbin_us(&axis, mtx);
            matrix_to_angles_us(mtx, &v->spin);
        }
    }
}
/* localdecomp:end func_L13_003359E0 */
