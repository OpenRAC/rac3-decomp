#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_movie.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
extern void galactic_ranger_hover_us(struct Moby *, struct GalacticRangerHoverVars *);
#undef U8
#undef U16
#undef S16
#undef S32
#undef F32
#undef PTR
#undef Q128
#include "vu0.h"

/* localdecomp:start func_L01_003CA2A8 */
extern struct Hero hero_us;
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void vec_set_length_us(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern f32 vec3_dot_us(void *, void *);
extern f32 vec_length_xy_us(void *);
extern void approach_eased_speed_us(f32 *, f32, f32, f32, f32);
extern f32 raycast_down_height_us(void *, s32, void *, f32);

/*
 * Flies the ranger one frame: steers its velocity (pvars +0x230) towards a point circling its home
 * position, limiting the turn and speed, sets the climb rate by state and the hero's height, moves
 * it and records the ground height.
 */
void galactic_ranger_hover_us(struct Moby *obj, struct GalacticRangerHoverVars *q) {
    vu0_v4 t;
    vu0_v4 d;
    vu0_v4 u;
    vu0_v4 n;
    f32 x;
    f32 old;
    f32 l;
    f32 ad;
    struct Hero *h;

    t.x = fast_cos_us(q->unk_488) * q->unk_48C;
    t.y = fast_sin_us(q->unk_488) * q->unk_48C;
    t.z = 0.0f;
    vec_add_ab(&t, &t, &q->unk_4B0);
    old = q->unk_230.z;
    vec_sub_ab(&d, &t, &obj->position);
    q->unk_230.z = 0.0f;
    d.z = 0.0f;
    vec_set_length_us(&u, &d, 1.0f);
    vec3_cross_us(&n, &u, &obj->matrix[2]);
    vec_set_length_us(&n, &n, 1.0f);
    x = vec3_dot_us(&n, &q->unk_230);
    if (0.000972222246f < x) {
        x = 0.000972222246f;
    } else if (x < -0.000972222246f) {
        x = -0.000972222246f;
    }
    vec_set_length_us(&n, &n, x);
    vec_sub_ba(&q->unk_230, &q->unk_230, &n);
    l = vec_length_xy_us(&d);
    x = vec_length_xy_us(&q->unk_230);
    approach_eased_speed_us(&x, l, 0.00194444449f, 0.00111111114f, 0.100000009f);
    vec_set_length_us(&u, &d, 0.00194444449f);
    vec_add_ab(&q->unk_230, &q->unk_230, &u);
    if (x < vec_length_xy_us(&q->unk_230)) {
        vec_set_length_us(&q->unk_230, &q->unk_230, x);
    }
    if (obj->state == 0x13) {
        q->unk_230.z = old + 0.027777778f;
        if (-0.0833333358f < q->unk_230.z)
            q->unk_230.z = -0.0833333358f;
    } else {
        q->unk_230.z = old;
        h = &hero_us;
        if (h->state == 0xB0 && (ad = fabs_asm(h->pos.z - obj->position.z)) < 2.25f) {
            if (obj->position.z < h->pos.z) {
                q->unk_230.z = old - 0.013888889f;
                if (q->unk_230.z < -0.216666669f)
                    q->unk_230.z = -0.216666669f;
            } else {
                q->unk_230.z = old + 0.013888889f;
                if (-0.150000006f < q->unk_230.z)
                    q->unk_230.z = -0.150000006f;
            }
        } else if (h->state == 0xB0 && 10.0f < ad) {
            if (obj->position.z < h->pos.z) {
                q->unk_230.z = old + 0.013888889f;
                if (-0.150000006f < q->unk_230.z)
                    q->unk_230.z = -0.150000006f;
            } else {
                q->unk_230.z = old - 0.013888889f;
                if (q->unk_230.z < -0.216666669f)
                    q->unk_230.z = -0.216666669f;
            }
        } else {
            q->unk_230.z = q->unk_230.z - 0.013888889f;
            if (q->unk_230.z < -0.183333337f)
                q->unk_230.z = -0.183333337f;
        }
    }
    vec_add_ba(&obj->position, &obj->position, &q->unk_230);
    q->ground_z = raycast_down_height_us(&obj->position, 0, 0, 0.5f);
}
/* localdecomp:end func_L01_003CA2A8 */
