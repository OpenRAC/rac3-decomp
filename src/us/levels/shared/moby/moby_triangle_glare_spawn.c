#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"
#include "structs/globals_moby.h"

/* localdecomp:start func_L11_00347DA0 */
#include "vu0.h"
__asm__(".extern D_L11_001DD200, 4");
__asm__(".extern D_L11_001DD208, 4");
__asm__(".extern D_L11_001DD210, 4");
extern s32 triangle_glare_color_us;
extern s32 triangle_glare_life_min_us;
extern f32 triangle_glare_gravity_min_us;
extern s32 triangle_glare_tail_color_us;
extern s32 triangle_glare_life_max_us;
extern f32 triangle_glare_gravity_max_us;
extern struct TriangleGlareCorners triangle_glare_corners_us;
extern u8 D_L11_001D66B0_00347DA0[8];
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern void vec_scale_us(void *, void *, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 *particle_spawn_glare_us(void *, void *, s32, f32);

/* Spawns one glare particle at a random point inside a triangle of three points given in the
   moby's frame, with a random life and size. */
void moby_triangle_glare_spawn_us(u8 *m) {
    f32 w[3];
    vu0_v4 a;
    vu0_v4 b;
    struct TriangleGlareCorners axes;
    f32 scale;
    f32 sum;
    s32 n;
    s32 i;
    s32 j;
    s32 *p;

    scale = -(rand_range_us(triangle_glare_gravity_min_us, triangle_glare_gravity_max_us) * 0.00027777778f);
    n = rand_int_us(triangle_glare_life_min_us, triangle_glare_life_max_us);
    for (i = 0; i < 3; i++) {
        w[i] = rand_range_us(0.0f, 1.0f);
    }
    sum = 1.0f / (w[0] + w[1] + w[2]);
    for (j = 0; j < 3; j++) {
        w[j] *= sum;
    }
    axes = triangle_glare_corners_us;
    vec_scale_us(&a, &axes.unk_00, w[0]);
    vec_scale_us(&b, &axes.unk_10, w[1]);
    vec_add_ba(&a, &a, &b);
    vec_scale_us(&b, &axes.unk_20, w[2]);
    vec_add_ba(&a, &a, &b);
    vec_rotate_by_matrix_us(&a, &a, m + 0xC0);
    vec_add_ba(&a, &a, m + 0x10);
    p = particle_spawn_glare_us(&a, D_L11_001D66B0_00347DA0, n, scale);
    if (p != 0) {
        p[1] = triangle_glare_color_us;
        p[3] = triangle_glare_tail_color_us;
    }
}
/* localdecomp:end func_L11_00347DA0 */
