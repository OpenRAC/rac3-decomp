#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_32.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

#include "vu0.h"
extern void vec_scale_us(void *, void *, f32);

/* localdecomp:start func_L32_003A13D8 */

extern f32 D_L32_001DE85C_003A13D8;
__asm__(".extern D_L32_001DE85C_003A13D8, 4");
extern s32 D_L32_001DE860_003A13D8;
__asm__(".extern D_L32_001DE860_003A13D8, 4");
extern s32 D_L32_001DE864_003A13D8;
__asm__(".extern D_L32_001DE864_003A13D8, 4");
extern f32 D_L32_001DE868_003A13D8;
__asm__(".extern D_L32_001DE868_003A13D8, 4");
extern f32 D_L32_001DE86C_003A13D8;
__asm__(".extern D_L32_001DE86C_003A13D8, 4");
extern f32 ring_spark_size_us;
__asm__(".extern D_L32_001DE874, 4");
extern s32 D_L32_001DE878_003A13D8;
__asm__(".extern D_L32_001DE878_003A13D8, 4");
extern f32 D_L32_001DE880_003A13D8;
__asm__(".extern D_L32_001DE880_003A13D8, 4");
extern s32 D_L32_001DE888_003A13D8;
__asm__(".extern D_L32_001DE888_003A13D8, 4");
extern u8 *D_L32_0021F918_003A13D8[];
extern f32 rand_range_us(f32, f32);
extern void fire_burst_spawn_us(void *, void *, f32, s32, f32, s32, f32, s32, s32, s32, s32);
extern void rand_direction_us(void *, f32, f32);
extern s32 rand_int_us(s32, s32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 rand_below_us(s32);

/* Sprays a burst at a point: one flash moving roughly along dir, then count spinning sprites with
   randomized velocities and lifetimes. */
void vidcomic4_ring_boss_spark_burst_us(void *point, void *direction, s32 count, s32 color, f32 scale) {
    vu0_v4 v;
    struct Particle *p;
    s32 i;
    s32 r;
    f32 size;

    vec_scale_us(&v, direction, rand_range_us(D_L32_001DE85C_003A13D8 * 0.5f, D_L32_001DE85C_003A13D8) * 0.016666668f);
    fire_burst_spawn_us(point, &v, -100000.0f, D_L32_001DE864_003A13D8, scale * D_L32_001DE868_003A13D8, 7,
                      D_L32_001DE880_003A13D8, 5, D_L32_001DE860_003A13D8, color, 0);
    for (i = 0; i < count; i++) {
        rand_direction_us(&v, D_L32_001DE86C_003A13D8 * 0.5f * 0.016666668f, D_L32_001DE86C_003A13D8 * 0.016666668f);
        r = rand_int_us(-2, 2);
        size = ring_spark_size_us * scale * 210000.0f;
        p = particle_spawn_spinning_sprite(point, &v, D_L32_001DE878_003A13D8, r, 0x7F407FFF, 0x407FFF, size, size,
                              rand_range_us(D_L32_001DE880_003A13D8 * 0.6f, D_L32_001DE880_003A13D8), 0);
        if (p != 0) {
            p->draw_range = 0xF2;
            p->blend = rand_below_us(D_L32_001DE888_003A13D8) ? 0x44 : 0x48;
            p->texture = D_L32_0021F918_003A13D8[97][3];
        }
    }
}
/* localdecomp:end func_L32_003A13D8 */
