#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L07_003C9FC8 */
/* from rac3-decomp's `whip_wave_rocks` (same shape) */
#include "vu0.h"
extern s32 D_001D545C_003C9FC8;
extern s32 D_L07_001DE6CC_003C9FC8;
extern s32 D_L07_001DE6D0_003C9FC8;
__asm__(".extern D_L07_001DE6CC_003C9FC8, 4");
__asm__(".extern D_L07_001DE6D0_003C9FC8, 4");
extern u8 *D_L07_0021EC98_003C9FC8[];
extern void vec_random_direction_length(f32 *, f32, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern struct Particle *particle_spawn_sprite_us(void *, f32 *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Throws two dust or chip particles from the point pos, colored by the level. */
void impact_dust_spray_us(void *a0) {
    f32 v[4];
    s32 i;
    f32 size;
    s32 color;
    struct Particle *particle;

    for (i = 0; i < 2; i++) {
        vec_random_direction_length(v, 0.06666667f, 0.09166667f);
        v[2] = fabs_asm(v[2]) + rand_range_us(2.0f, 3.5f) * 0.016666668f;
        size = rand_range_us(0.06f, 0.22f);
        color = rand_below_us(3) ? D_L07_001DE6D0_003C9FC8 : D_L07_001DE6CC_003C9FC8;
        switch (D_001D545C_003C9FC8) {
        case 41:
        case 45:
        case 47:
            color = rand_below_us(3) ? 0x605129 : 0x5A523E;
            break;
        case 12:
        case 18:
        case 40:
        case 42:
        case 43:
        case 44:
            color = rand_below_us(3) ? 0x263438 : 0x273538;
            break;
        }
        particle = particle_spawn_sprite_us(a0, v, rand_int_us(90, 150), color, -2, 127, 127,
                                     size * 210000.0f, size * 210000.0f, 0.0043333336f, 0);
        if (particle != 0) {
            particle->texture = D_L07_0021EC98_003C9FC8[97][rand_below_us(3) + 10];
            particle->blend = 0x44;
        }
    }
}
/* localdecomp:end func_L07_003C9FC8 */
