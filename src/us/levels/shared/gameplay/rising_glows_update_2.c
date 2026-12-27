#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/moby.h"
extern f32 rand_range_us(f32, f32);
extern void rising_glows_advance_us(void *);
extern f32 fast_sin_us(f32);
extern f32 D_L11_001DCFD8_0033C658[2], D_L11_001DCFE0_0033C658[2];

/* localdecomp:start func_L11_0033C658 */
#include "vu0.h"
extern s32 rand_below_us(s32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern f32 rand_angle_us(void);
extern f32 fast_cos_us(f32);
extern s32 rand_int_us(s32, s32);
extern void particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern f32 D_L11_001DCFD8_0033C658[2], D_L11_001DCFE0_0033C658[2], D_L11_001DCFF8_0033C658[2], D_L11_001DD000_0033C658[2], rising_glows_particle_radius_range_us[2];
extern s32 rising_glows_particle_life_range_us[2];
__asm__(".extern D_L11_001DD010, 8");
__asm__(".extern D_L11_001DD000_0033C658, 8");
extern s32 rising_glows_particle_color_a_us, rising_glows_particle_color_b_us, rising_glows_particle_chance_us;

/* Advances the four glows' phases, giving each a new speed and distance when it wraps, and now
   and then spawns a drifting particle from a random point of a circle around the moby, moving
   along its up axis. */
void rising_glows_advance_us(void *arg) {
    struct Moby *a0 = arg;
    vu0_v4 w;
    vu0_v4 v;
    f32 *p;
    s32 i;
    s32 n;
    s32 tex;
    f32 a;
    f32 r;
    f32 sc;

    p = (a0->pvar + 0x30);
    for (i = 3; i >= 0; i--) {
        p[-4] += p[0];
        if (1.0f <= p[-4]) {
            p[-4] = 0.0f;
            p[0] = rand_range_us(D_L11_001DCFD8_0033C658[0], D_L11_001DCFD8_0033C658[1]) * 0.016666668f;
            p[-8] = rand_range_us(D_L11_001DCFE0_0033C658[0], D_L11_001DCFE0_0033C658[1]);
        }
        p++;
    }
    if (rand_below_us(rising_glows_particle_chance_us) == 0) {
        return;
    }
    qzero(&v);
    v.z = rand_range_us(D_L11_001DCFF8_0033C658[0], D_L11_001DCFF8_0033C658[1]) * 0.016666668f;
    vec_rotate_by_matrix_us(&v, &v, a0->matrix);
    a = rand_angle_us();
    r = rand_range_us(rising_glows_particle_radius_range_us[0], rising_glows_particle_radius_range_us[1]);
    w.x = fast_cos_us(a) * r;
    w.y = fast_sin_us(a) * r;
    w.z = 0.0f;
    vec_rotate_by_matrix_us(&w, &w, a0->matrix);
    vec_add_ba(&w, &w, &a0->position);
    n = rand_int_us(rising_glows_particle_life_range_us[0], rising_glows_particle_life_range_us[1]);
    sc = rand_range_us(D_L11_001DD000_0033C658[0], D_L11_001DD000_0033C658[1]);
    tex = rand_below_us(2) ? rising_glows_particle_color_a_us : rising_glows_particle_color_b_us;
    particle_spawn_drift(&w, &v, tex, sc, n, rand_below_us(0xFF) & 0xFF, 0, 0x40, 0);
}
/* localdecomp:end func_L11_0033C658 */
