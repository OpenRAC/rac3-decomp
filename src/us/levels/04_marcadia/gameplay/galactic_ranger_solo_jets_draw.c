#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "pvars/marcadia.h"
#include "structs/moby.h"

#include "vu0.h"

extern void vec_scale_us(f32 *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);

/* localdecomp:start func_L04_003CD430 */
extern void copy_memory_aligned_us(void *, void *, s32);
extern f32 rand_angle_us(void);
extern void matrix_from_angles_us(void *, void *);
extern s32 colour_lerp_us(s32, s32, f32);
extern void fx_ring_fan_us(void *, s32, f32, s32, s32, s32);
extern void moby_point_position_us(void *, s32, void *);
extern f32 rand_range_us(f32, f32);

/* Draws the moby's two-point exhaust or jet effect: builds three randomly jittered scaled matrices
 * and draws a fx_ring_fan at joints 1 and 2 for each, shrinking them over time in states 0x13 and
 * 0x11. */
void galactic_ranger_solo_jets_draw_us(struct Moby *obj) {
    vu0_v4 r;
    vu0_v4 a;
    vu0_v4 p;
    vu0_v4 m1[4];
    vu0_v4 m2[4];
    vu0_v4 m3[4];
    struct GalacticRangerSoloVars *v = obj->pvar;
    f32 t;
    f32 k0;
    f32 k1;
    s32 i;
    s32 col;

    vec_scale_us((f32 *)&a, obj->matrix, -0.1f);
    a.z = a.z - 0.15f;
    qzero(&r);
    r.z = rand_angle_us();
    matrix_from_angles_us(m1, &r);
    copy_memory_aligned_us(m2, m1, 0x40);
    copy_memory_aligned_us(m3, m1, 0x40);
    if (obj->state == 0x13) {
        if (v->timer_2F4 >= 7)
            return;
        t = (f32)v->timer_2F4 / 6.0f;
        k1 = 1.0f - t * 0.5f;
        k0 = 1.0f - t * 0.9f;
        vec_scale_us((f32 *)&m1[0], &m1[0], rand_range_us(0.9f, 1.1f) * 0.55f * k0);
        vec_scale_us((f32 *)&m1[1], &m1[1], rand_range_us(0.9f, 1.1f) * 0.55f * k0);
        vec_scale_us((f32 *)&m1[2], &m1[2], rand_range_us(0.8f, 1.2f) * 0.45f * k1);
        vec_scale_us((f32 *)&m2[0], &m2[0], rand_range_us(0.9f, 1.1f) * 0.3f * k0);
        vec_scale_us((f32 *)&m2[1], &m2[1], rand_range_us(0.9f, 1.1f) * 0.3f * k0);
        vec_scale_us((f32 *)&m2[2], &m2[2], rand_range_us(0.8f, 1.2f) * 0.9f * k1);
        vec_scale_us((f32 *)&m3[0], &m3[0], rand_range_us(0.9f, 1.1f) * 0.15f * k0);
        vec_scale_us((f32 *)&m3[1], &m3[1], rand_range_us(0.9f, 1.1f) * 0.15f * k0);
        vec_scale_us((f32 *)&m3[2], &m3[2], rand_range_us(0.8f, 1.2f) * k1);
    } else {
        vec_scale_us((f32 *)&m1[0], &m1[0], rand_range_us(0.9f, 1.1f) * 0.55f);
        vec_scale_us((f32 *)&m1[1], &m1[1], rand_range_us(0.9f, 1.1f) * 0.55f);
        vec_scale_us((f32 *)&m1[2], &m1[2], rand_range_us(0.8f, 1.2f) * 0.45f);
        vec_scale_us((f32 *)&m2[0], &m2[0], rand_range_us(0.9f, 1.1f) * 0.3f);
        vec_scale_us((f32 *)&m2[1], &m2[1], rand_range_us(0.9f, 1.1f) * 0.3f);
        vec_scale_us((f32 *)&m2[2], &m2[2], rand_range_us(0.8f, 1.2f) * 0.9f);
        vec_scale_us((f32 *)&m3[0], &m3[0], rand_range_us(0.9f, 1.1f) * 0.15f);
        vec_scale_us((f32 *)&m3[1], &m3[1], rand_range_us(0.9f, 1.1f) * 0.15f);
        vec_scale_us((f32 *)&m3[2], &m3[2], rand_range_us(0.8f, 1.2f));
    }
    for (i = 0; i < 2; i++) {
        moby_point_position_us(obj, i + 1, &p);
        vec_sub_ab(&m1[3], &p, &m1[2]);
        vec_add_ab(&m1[3], &m1[3], &a);
        fx_ring_fan_us(m1, 0x1E, 0.0f, 0x7F00307F, 5, 1);
        vec_sub_ab(&m2[3], &p, &m2[2]);
        vec_add_ab(&m2[3], &m2[3], &a);
        fx_ring_fan_us(m2, 0x1E, 0.0f, 0x7F00607F, 5, 1);
        vec_sub_ab(&m3[3], &p, &m3[2]);
        vec_add_ab(&m3[3], &m3[3], &a);
        fx_ring_fan_us(m3, 0x1E, 0.0f, 0x7F00307F, 6, 1);
    }
    if (obj->state == 0x11) {
        if (v->timer_2F4 >= 16)
            return;
        t = (f32)v->timer_2F4 / 15.0f;
        k0 = t * -0.70000005f + 1.2f;
        k1 = t * 1.6f + 0.15f;
        vec_set_length_us(&m1[0], &m1[0], k0 * rand_range_us(0.95f, 1.05f));
        vec_set_length_us(&m1[1], &m1[1], k0 * rand_range_us(0.95f, 1.05f));
        vec_set_length_us(&m1[2], &m1[2], k1 * rand_range_us(0.95f, 1.05f));
        if (t < 0.8f)
            col = 0x7F20307F;
        else
            col = colour_lerp_us(0x7F20307F, 0x7F000000, (t - 0.8f) * 5.0f);
        for (i = 0; i < 2; i++) {
            moby_point_position_us(obj, i + 1, &p);
            vec_sub_ab(&m1[3], &p, &m1[2]);
            vec_add_ab(&m1[3], &m1[3], &a);
            fx_ring_fan_us(m1, 0x1E, 0.0f, col, 4, 1);
        }
    }
}
/* localdecomp:end func_L04_003CD430 */
