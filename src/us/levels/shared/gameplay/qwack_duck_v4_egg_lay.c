#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

#include "vu0.h"

/* localdecomp:start func_L01_0039EF18 */

extern void gravity_up(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern f32 rand_range_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 rand_int_us(s32, s32);
extern u8 *moby_1c59_piece_spawn_us(void *, void *, s32, s32, s32);

/* Lays one egg from a Qwack-O-Ray V4 duck: spawns it just above the duck along the level's up,
   thrown in a random backward direction, and sets the delay of 60 to 120 frames (at 60 per
   second) before the next. */
void qwack_duck_v4_egg_lay_us(struct Moby *o) {
    vu0_v4 v;
    vu0_v4 c;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 e;
    vu0_v4 d;
    struct QwackDuckV4Vars *p;
    struct Moby *r;
    f32 z;
    f32 ang;
    f32 el;
    f32 spd;

    p = o->pvar;
    gravity_up(&o->position, &a);
    z = 0.0f;
    b.x = a.z;
    b.y = a.z;
    b.z = -(a.x + a.y);
    vec_set_length_us(&v, &b, 1.0f);
    vec3_cross_us(&c, &v, &a);
    a.w = z;
    c.w = z;
    v.w = z;
    spd = rand_range_us(160.0f, 200.0f);
    ang = angle_add_us(o->rotation.z, spd * DEG_TO_RAD(1.0f));
    el = rand_range_us(DEG_TO_RAD(10.0f), DEG_TO_RAD(50.0f));
    spd = rand_range_us(2.0f, 5.0f);
    dir_from_angles_us(&e, spd * NTSC_FRAME_TIME, ang, el);
    e.w = z;
    vec_rotate_by_matrix_us(&e, &e, &v);
    p->timer_A0 = rand_int_us(0x3C, 0x78);
    gravity_up(&o->position, &d);
    vec_set_length_us(&d, &d, 0.2f);
    vec_add_ba(&d, &o->position, &d);
    r = moby_1c59_piece_spawn_us(&d, &e, 0, 0, 0);
    if (r != 0) {
        r->parent = o->parent;
    }
}
/* localdecomp:end func_L01_0039EF18 */
