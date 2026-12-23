#include "common.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L11_00348CA0 (src/levels/shared/L11_00348CA0.c) */
/* localdecomp:start func_L11_00347DA0 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00348CA0;
typedef struct { V4_00348CA0 r[3]; } GlareTriangle;
__asm__(".extern D_L11_001DD200, 4");
__asm__(".extern D_L11_001DD208, 4");
__asm__(".extern D_L11_001DD210, 4");
extern s32 triangle_glare_color_us;
extern s32 triangle_glare_life_min_us;
extern f32 triangle_glare_gravity_min_us;
extern s32 triangle_glare_tail_color_us;
extern s32 triangle_glare_life_max_us;
extern f32 triangle_glare_gravity_max_us;
extern GlareTriangle triangle_glare_corners_us;
extern u8 D_L11_001D66B0_00347DA0[8];
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E208(s32, s32);
extern void func_003886E8(void *, void *, f32);
extern void func_003888C8(void *, void *, void *);
extern s32 *particle_spawn_glare_us(void *, void *, s32, f32);

void moby_triangle_glare_spawn_us(u8 *m) {
    f32 w[3];
    V4_00348CA0 a;
    V4_00348CA0 b;
    GlareTriangle axes;
    f32 scale;
    f32 sum;
    s32 n;
    s32 i;
    s32 j;
    s32 *p;

    scale = -(func_0037E250(triangle_glare_gravity_min_us, triangle_glare_gravity_max_us) * 0.00027777778f);
    n = func_0037E208(triangle_glare_life_min_us, triangle_glare_life_max_us);
    for (i = 0; i < 3; i++) {
        w[i] = func_0037E250(0.0f, 1.0f);
    }
    sum = 1.0f / (w[0] + w[1] + w[2]);
    for (j = 0; j < 3; j++) {
        w[j] *= sum;
    }
    axes = triangle_glare_corners_us;
    func_003886E8(&a, &axes.r[0], w[0]);
    func_003886E8(&b, &axes.r[1], w[1]);
    vec_add_ba(&a, &a, &b);
    func_003886E8(&b, &axes.r[2], w[2]);
    vec_add_ba(&a, &a, &b);
    func_003888C8(&a, &a, m + 0xC0);
    vec_add_ba(&a, &a, m + 0x10);
    p = particle_spawn_glare_us(&a, D_L11_001D66B0_00347DA0, n, scale);
    if (p != 0) {
        p[1] = triangle_glare_color_us;
        p[3] = triangle_glare_tail_color_us;
    }
}
/* localdecomp:end func_L11_00347DA0 */
