#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/effects_types.h"

extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);

/* localdecomp:start func_L40_003DA4A0 */
#include "vu0.h"

extern void vec_scale_us(void *, void *, f32);
extern void offset_down_gravity_us(void *, void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern s32 rand_int_mp_us(s32, s32);


/* Starts a four-piece effect on a moby aimed at moby a1: sets state 3 and a 300-frame timer, and
 * positions each piece in a ring around the line between them with a random 20 to 80 timer. */
void orb_trail_init_us(s32 held_model, u8 *a1) {
    struct Moby *a0 = (struct Moby *)held_model;
    vu0_v4 side;
    vu0_v4 off;
    vu0_v4 dir;
    vu0_v4 base;
    vu0_v4 up;
    vu0_v4 half;
    vu0_v4 pos;
    struct OrbTrailVars *vars;
    u8 **pp;
    u8 *p;
    OrbTrailParticleLife *q;
    Vec3f *src;
    Vec3f *d;
    Vec3f *e;
    s32 i;
    s32 r;

    vars = a0->pvar;
    vars->target = a1;
    a0->state = 3;
    vars->timer = 300;
    vec_scale_us(&base, a1 + 0x250, -0.75f);
    vec_add_ba(&base, a1 + 0xA0, &base);
    vec_scale_us(&side, a1 + 0x250, -5.0f);
    vec_sub_ab(&dir, &base, &a0->position);
    offset_down_gravity_us(&a0->position, &dir, &dir, 0.5f);
    vec3_cross_us(&up, &dir, &side);
    vec3_cross_us(&side, &up, &dir);
    vec_rotate_axis_us(&side, &side, &dir, -1.5707964f);
    vec_set_length_us(&side, &side, 5.0f);
    vec_scale_us(&half, &dir, 0.5f);
    a0->update_dist = 0xFF;
    pp = (u8 **)vars->slot;
    for (i = 0; i < 4; i++, pp++) {
        p = *pp;
        if (p != 0) {
            q = (OrbTrailParticleLife *)(p + 0x20);
            vec_rotate_axis_us(&off, &side, &dir, i * DEG_TO_RAD(25.7f));
            vec_add_ab(&pos, &half, &off);
            d = (Vec3f *)(p + 0x24);
            d->x = pos.x;
            d->y = pos.y;
            d->z = pos.z;
            e = (Vec3f *)(p + 0x30);
            src = (Vec3f *)(*pp + 0x10);
            e->x = src->x;
            e->y = src->y;
            e->z = src->z;
            r = rand_int_mp_us(20, 80);
            q->ticks = r;
            q->ticks2 = r;
        }
    }
}
/* localdecomp:end func_L40_003DA4A0 */
