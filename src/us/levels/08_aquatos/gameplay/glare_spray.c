#include "common.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L08_003BE9C0 (src/levels/08_aquatos/L08_003BE9C0.c) */
/* localdecomp:start func_L08_003BC888 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003BE9C0;
__asm__(".extern D_L08_001DE858, 4");
__asm__(".extern D_L08_001DE85C, 4");
__asm__(".extern D_L08_001DE860, 4");
__asm__(".extern D_L08_001DE864, 4");
extern s32 glare_spray_count;
extern s32 glare_spray_life_max;
extern f32 glare_spray_scatter_radius;
extern f32 glare_spray_speed_max;
extern void func_0037E2F0(void *, f32, f32);
extern f32 func_0037E250(f32, f32);
extern void func_00388830(void *out, void *v, f32 r);
extern s32 func_0037E208(s32, s32);
extern void *particle_spawn_glare_us(void *, void *, s32, f32);

void glare_spray_us(V4_003BE9C0 *at, V4_003BE9C0 *offset, f32 scale) {
    V4_003BE9C0 pos;
    V4_003BE9C0 v;
    f32 r;
    s32 i;
    s32 n;

    pos = *at;
    for (i = 0; i < glare_spray_count; i++) {
        r = glare_spray_scatter_radius * scale;
        func_0037E2F0(&v, r * 0.5f, r);
        vec_add_ab(&v, &v, offset);
        func_00388830(&v, &v, func_0037E250(glare_spray_speed_max * 0.5f, glare_spray_speed_max) * 0.016666668f);
        n = func_0037E208((f32)glare_spray_life_max * 0.5f, glare_spray_life_max);
        particle_spawn_glare_us(&pos, &v, n, func_0037E250(10.0f, 15.0f) * 0.00027777778f);
    }
}
/* localdecomp:end func_L08_003BC888 */
