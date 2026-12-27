#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "pvars/marcadia.h"
#include "structs/hero.h"
#include "structs/moby.h"

#include "vu0.h"
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec3_dot_us(void *, void *);
extern f32 vec_length_xy_us(void *);

/* localdecomp:start func_L04_003CD0D8 */
extern struct Hero hero_us;
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void vec3_cross_us(void *, void *, void *);
extern void approach_eased_speed_us(f32 *, f32, f32, f32, f32);
extern f32 raycast_down_height_us(void *, s32, void *, f32);

/*
 * Steers a moby's velocity toward a point on a circle around a centre (angle, radius +0x31C) with
 * clamped acceleration and a speed limit, and adjusts its vertical speed according to its state.
 */
void galactic_ranger_solo_hover_us(struct Moby *obj, struct GalacticRangerSoloVars *q) {
    vu0_v4 t;
    vu0_v4 d;
    vu0_v4 u;
    vu0_v4 n;
    f32 x;
    f32 old;
    f32 l;
    struct Hero *h;

    t.x = fast_cos_us(q->angle) * q->unk_31C;
    t.y = fast_sin_us(q->angle) * q->unk_31C;
    t.z = 0.0f;
    vec_add_ab(&t, &t, &q->position);
    old = q->walker.velocity.z;
    vec_sub_ab(&d, &t, &obj->position);
    q->walker.velocity.z = 0.0f;
    d.z = 0.0f;
    vec_set_length_us(&u, &d, 1.0f);
    vec3_cross_us(&n, &u, &obj->matrix[2]);
    vec_set_length_us(&n, &n, 1.0f);
    x = vec3_dot_us(&n, &q->walker.velocity);
    if (0.0011111111380159855f < x) {
        x = 0.0011111111380159855f;
    } else if (x < -0.0011111111380159855f) {
        x = -0.0011111111380159855f;
    }
    vec_set_length_us(&n, &n, x);
    vec_sub_ba(&q->walker.velocity, &q->walker.velocity, &n);
    l = vec_length_xy_us(&d);
    x = vec_length_xy_us(&q->walker.velocity);
    approach_eased_speed_us(&x, l, 0.002222222276031971f, 0.0011111111380159855f, 0.11666667461395264f);
    vec_set_length_us(&u, &d, 0.002222222276031971f);
    vec_add_ab(&q->walker.velocity, &q->walker.velocity, &u);
    if (x < vec_length_xy_us(&q->walker.velocity)) {
        vec_set_length_us(&q->walker.velocity, &q->walker.velocity, x);
    }
    if (obj->state == 0x12) {
        q->walker.velocity.z = old + 0.02777777798473835f;
        if (-0.0833333358168602f < q->walker.velocity.z)
            q->walker.velocity.z = -0.0833333358168602f;
    } else {
        q->walker.velocity.z = old;
        h = &hero_us;
        if (h->state == 0xB0 && fabs_asm(h->pos.z - obj->position.z) < 2.25f) {
            if (obj->position.z < h->pos.z) {
                q->walker.velocity.z = old - 0.013888888992369175f;
                if (q->walker.velocity.z < -0.21666666865348816f)
                    q->walker.velocity.z = -0.21666666865348816f;
            } else {
                q->walker.velocity.z = old + 0.013888888992369175f;
                if (-0.15000000596046448f < q->walker.velocity.z)
                    q->walker.velocity.z = -0.15000000596046448f;
            }
        } else {
            q->walker.velocity.z = q->walker.velocity.z - 0.013888888992369175f;
            if (q->walker.velocity.z < -0.18333333730697632f)
                q->walker.velocity.z = -0.18333333730697632f;
        }
    }
    vec_add_ba(&obj->position, &obj->position, &q->walker.velocity);
    q->walker.ground_z = raycast_down_height_us(&obj->position, 0, 0, 0.5f);
}
/* localdecomp:end func_L04_003CD0D8 */
