#include "common.h"
#include "names/levels/data_11.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L11_00348CA0 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00348CA0;
typedef struct { V4_00348CA0 r[3]; } GlareTriangle;
__asm__(".extern D_L11_001DD1D0, 4");
__asm__(".extern D_L11_001DD1D8, 4");
__asm__(".extern D_L11_001DD1E0, 4");
extern s32 triangle_glare_color;
extern s32 triangle_glare_life_min;
extern f32 triangle_glare_gravity_min;
extern s32 triangle_glare_tail_color;
extern s32 triangle_glare_life_max;
extern f32 triangle_glare_gravity_max;
extern GlareTriangle triangle_glare_corners;
extern u8 zero_vector[8];
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern void vec_scale(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 *particle_spawn_glare(void *, void *, s32, f32);

/* Spawns one glare particle at a random point inside a triangle of three points given in the
   moby's frame, with a random life and size. */
void moby_triangle_glare_spawn(u8 *moby) {
    f32 weight[3];
    V4_00348CA0 pos;
    V4_00348CA0 corner;
    GlareTriangle triangle;
    f32 scale;
    f32 sum;
    s32 life;
    s32 i;
    s32 j;
    s32 *particle;

    scale = -(rand_range(triangle_glare_gravity_min, triangle_glare_gravity_max) * 0.00040000002f);
    life = (rand_int(triangle_glare_life_min, triangle_glare_life_max) * 5 + 2) / 6;
    for (i = 0; i < 3; i++) {
        weight[i] = rand_range(0.0f, 1.0f);
    }
    sum = 1.0f / (weight[0] + weight[1] + weight[2]);
    for (j = 0; j < 3; j++) {
        weight[j] *= sum;
    }
    triangle = triangle_glare_corners;
    vec_scale(&pos, &triangle.r[0], weight[0]);
    vec_scale(&corner, &triangle.r[1], weight[1]);
    vec_add_ba(&pos, &pos, &corner);
    vec_scale(&corner, &triangle.r[2], weight[2]);
    vec_add_ba(&pos, &pos, &corner);
    vec_rotate_by_matrix(&pos, &pos, moby + 0xC0);
    vec_add_ba(&pos, &pos, moby + 0x10);
    particle = particle_spawn_glare(&pos, zero_vector, life, scale);
    if (particle != 0) {
        particle[1] = triangle_glare_color;
        particle[3] = triangle_glare_tail_color;
    }
}
/* localdecomp:end func_L11_00348CA0 */
