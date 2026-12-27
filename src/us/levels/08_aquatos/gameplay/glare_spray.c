#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L08_003BC888 */
#include "vu0.h"
__asm__(".extern D_L08_001DE858, 4");
__asm__(".extern D_L08_001DE85C, 4");
__asm__(".extern D_L08_001DE860, 4");
__asm__(".extern D_L08_001DE864, 4");
extern s32 glare_spray_count;
extern s32 glare_spray_life_max;
extern f32 glare_spray_scatter_radius;
extern f32 glare_spray_speed_max;
extern void rand_direction_us(void *, f32, f32);
extern f32 rand_range_us(f32, f32);
extern void vec_set_length_us(void *out, void *v, f32 r);
extern s32 rand_int_us(s32, s32);
extern void *particle_spawn_glare_us(void *, void *, s32, f32);

/* Sprays `glare_spray_count` glare streaks from a point, each in a random direction added to the
   base velocity, with random speed and life scaled from the level's tuning values. */
void glare_spray_us(vu0_v4 *at, vu0_v4 *offset, f32 scale) {
    vu0_v4 pos;
    vu0_v4 v;
    f32 r;
    s32 i;
    s32 n;

    pos = *at;
    for (i = 0; i < glare_spray_count; i++) {
        r = glare_spray_scatter_radius * scale;
        rand_direction_us(&v, r * 0.5f, r);
        vec_add_ab(&v, &v, offset);
        vec_set_length_us(&v, &v, rand_range_us(glare_spray_speed_max * 0.5f, glare_spray_speed_max) * 0.016666668f);
        n = rand_int_us((f32)glare_spray_life_max * 0.5f, glare_spray_life_max);
        particle_spawn_glare_us(&pos, &v, n, rand_range_us(10.0f, 15.0f) * 0.00027777778f);
    }
}
/* localdecomp:end func_L08_003BC888 */
