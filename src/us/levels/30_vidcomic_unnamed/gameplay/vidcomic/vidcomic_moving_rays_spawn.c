#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/particle.h"

/* localdecomp:start func_L30_003B1E58 */
extern struct {
    u8 p0[0x188];
    u8 *f188;
} D_L30_0021F098;
extern f32 D_001DED5C_sda;
__asm__(".extern D_001DED5C_sda, 4");
extern s32 D_001DED54_sda;
__asm__(".extern D_001DED54_sda, 4");
extern s32 D_001DED58_sda_003B1E58;
__asm__(".extern D_001DED58_sda_003B1E58, 4");
extern s32 D_001DED4C_sda;
__asm__(".extern D_001DED4C_sda, 4");
extern s32 D_001DED50_sda;
__asm__(".extern D_001DED50_sda, 4");
extern f32 D_001DED60_sda;
__asm__(".extern D_001DED60_sda, 4");
extern f32 D_001DED64_sda;
__asm__(".extern D_001DED64_sda, 4");
extern f32 D_001DED68_sda;
__asm__(".extern D_001DED68_sda, 4");
extern f32 D_001DED6C_sda;
__asm__(".extern D_001DED6C_sda, 4");
extern void rand_direction_us(void *, f32, f32);
extern f32 rand_range_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern struct Particle *particle_spawn_moving_ray(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32);

/* Spawns count particles near obj with random downward-leaning velocities, lifetimes and parameters
 * from small-data globals, calling `particle_spawn_moving_ray` and setting a byte on each from a global
 * table. */
void vidcomic_moving_rays_spawn_us(u8 *obj, s32 count) {
    f32 a[4] __attribute__((aligned(16)));
    f32 b[4] __attribute__((aligned(16)));
    struct Particle *p;
    s32 lifetime;
    s32 i;

    for (i = 0; i < count; i++) {
        rand_direction_us(a, 0.1f, 1.5f);
        vec_set_length_us(b, a, rand_range_us(D_001DED5C_sda * 0.7f, D_001DED5C_sda) * 0.016666668f);
        b[1] = -fabs_asm(b[1]);
        if (rand_below_us(3) != 0) {
            b[2] = fabs_asm(b[2]);
        }
        rand_direction_us(a, 0.1f, 1.5f);
        vec_add_ab(a, a, obj + 0x10);
        lifetime = rand_int_us(D_001DED54_sda, D_001DED58_sda_003B1E58);
        p = particle_spawn_moving_ray(a, b, lifetime, D_001DED60_sda, D_001DED64_sda, D_001DED68_sda, D_001DED6C_sda,
                              D_001DED4C_sda, D_001DED50_sda, rand_int_us(D_001DED54_sda - 5, D_001DED54_sda), 0);
        if (p != 0) {
            p->texture = *D_L30_0021F098.f188;
        }
    }
}
/* localdecomp:end func_L30_003B1E58 */
