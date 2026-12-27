#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L30_0034D1E8 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ vu0_v4 v;
} SphereMoveGroundMotion;
typedef struct {
    /* 0x00 */ u8 pad[8];
    /* 0x08 */ SphereMoveGroundMotion *p;
} SphereMoveGroundVars;
typedef struct {
    /* 0x00 */ u8 pad[8];
    /* 0x08 */ struct Moby *moby;
    /* 0x0C */ u8 pad2[4];
    /* 0x10 */ vu0_v4 pos;
} SphereMoveHit;
extern f32 vec_length(void *v);
extern f32 vec3_dot(void *a, void *b);
extern void vec_set_length(void *d, void *s, f32 len);
extern s32 coll_line(void *a, void *b, s32 n, void *o, s32 e);
extern s32 coll_sphere_push(void *a, s32 n, void *o, f32 r);
extern void vec_split_along(void *v, void *n, void *a, void *b);
extern s32 moby_is_vidcomic_platform(u8 *a0);
extern void velocity_limit_damp(void *vel, f32 max, f32 damp, f32 drop);
extern SphereMoveHit sphere_move_coll_output;
extern vu0_v4 sphere_move_surround_contact __attribute__((section(".sdata")));
extern vu0_v4 sphere_move_side_contact __attribute__((section(".sdata")));
extern vu0_v4 sphere_move_ground_contact __attribute__((section(".sdata")));
extern u8 sphere_move_surround_hit;
extern u8 sphere_move_side_hit;
extern u8 sphere_move_ground_hit;
extern u8 sphere_move_on_platform;
extern f32 sphere_move_probe_margin;
__asm__(".extern D_L30_001DD4A8, 4");
__asm__(".extern D_L30_001DD4B4, 1");

/* Moves a sphere through the world by its velocity, with optional gravity and damping, probing
   below, to the side and all around, and pushing it out of what it touches. Returns 1 when it
   has landed. */
s32 sphere_move_collide(void *skip_moby, vu0_v4 *position, vu0_v4 *velocity, vu0_v4 *gravity, s32 move, s32 down, s32 side,
                      s32 sphere, f32 radius, f32 drop_height, f32 maxa, f32 maxb, f32 damp, f32 drop) {
    vu0_v4 start, cur, d, t30, t40, t50, a, b, t80, t90, tA0;
    s32 landed = 0;
    struct Moby *ground_moby = 0;

    if (0.0f < vec_length(gravity)) {
        vec_set_length(&t90, gravity, -drop_height);
    } else {
        qzero(&t90);
    }
    vec_add_ab(&start, &t90, position);
    cur = start;
    if (move) {
        if (0.0f < vec_length(gravity)) {
            vec_split_along(velocity, gravity, &a, &b);
        } else {
            b = *velocity;
            qzero(&a);
        }
        velocity_limit_damp(&a, maxa, damp, drop);
        velocity_limit_damp(&b, maxb, damp, drop);
        vec_add_ba(velocity, &a, &b);
        vec_add_ab(&cur, &cur, velocity);
    }
    qzero(&tA0);
    sphere_move_ground_hit = 0;
    sphere_move_on_platform = 0;
    if (down) {
        vec_set_length(&t80, gravity, radius + sphere_move_probe_margin);
        vec_add_ab(&t80, &t80, &cur);
        sphere_move_ground_hit = coll_line(&cur, &t80, 2, skip_moby, 0) != 0;
        if (sphere_move_ground_hit) {
            vu0_v4 *hp = &sphere_move_coll_output.pos;
            s32 hit;
            sphere_move_ground_contact = *hp;
            ground_moby = sphere_move_coll_output.moby;
            vec_sub_ba(&t40, &sphere_move_ground_contact, &cur);
            hit = 0;
            if (vec3_dot(velocity, gravity) >= 0.0f || vec_length(velocity) < 0.001f) {
                hit = 1;
            }
            landed = hit;
        } else {
            qzero(&sphere_move_ground_contact);
        }
    }
    if (!landed && move) {
        vec_add_ab(velocity, velocity, gravity);
    } else {
        vec_split_along(velocity, gravity, &a, &b);
        *velocity = b;
        if (ground_moby != 0 && moby_is_vidcomic_platform((u8 *)ground_moby) != 0 && (ground_moby->mode_flags & 0x20)) {
            SphereMoveGroundMotion *p = ((SphereMoveGroundVars *)ground_moby->pvar)->p;
            if (p != 0 && 0.0f < vec_length(&p->v)) {
                tA0 = p->v;
            }
            sphere_move_on_platform = 1;
        }
    }
    sphere_move_side_hit = 0;
    if (side) {
        if (down) {
            vec_split_along(velocity, gravity, &a, &b);
        } else {
            b = *velocity;
        }
        if (0.001f < vec_length(&b)) {
            vec_set_length(&t80, &b, radius);
            vec_add_ab(&t80, &t80, &cur);
            sphere_move_side_hit = coll_line(&cur, &t80, 2, skip_moby, 0) != 0;
            if (sphere_move_side_hit) {
                vu0_v4 *hp = &sphere_move_coll_output.pos;
                sphere_move_side_contact = *hp;
                vec_sub_ba(&t50, &sphere_move_side_contact, &cur);
                vec_sub_ab(velocity, velocity, &b);
            } else {
                qzero(&sphere_move_side_contact);
            }
        }
    }
    sphere_move_surround_hit = 0;
    if (sphere) {
        sphere_move_surround_hit = coll_sphere_push(&cur, 2, skip_moby, radius + sphere_move_probe_margin) != 0;
        if (sphere_move_surround_hit) {
            vu0_v4 *hp = &sphere_move_coll_output.pos;
            sphere_move_surround_contact = *hp;
            vec_sub_ba(&t30, &sphere_move_surround_contact, &cur);
        } else {
            qzero(&sphere_move_surround_contact);
        }
    }
    if (sphere_move_surround_hit) {
        if (vec_length(&t30) < radius) {
            vec_set_length(&t90, &t30, vec_length(&t30) - radius);
            vec_add_ab(&cur, &cur, &t90);
        }
    }
    if (sphere_move_side_hit) {
        if (vec_length(&t50) < radius) {
            vec_set_length(&t90, &t50, vec_length(&t50) - radius);
            vec_add_ab(&cur, &cur, &t90);
        }
    }
    if (landed || (sphere_move_ground_hit && vec_length(&t40) < radius)) {
        vec_set_length(&t90, &t40, vec_length(&t40) - radius);
        vec_add_ab(&cur, &cur, &t90);
    }
    vec_sub_ba(&d, &cur, &start);
    vec_add_ab(position, position, &d);
    return landed;
}
/* localdecomp:end func_L30_0034D1E8 */
