#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/effects_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L07_003D6A10 */
#include "vu0.h"

extern void rand_direction_us(void *, f32, f32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern void fire_burst_spawn_us(f32, f32, void *, void *, s32, s32, s32, s32, s32, s32, f32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern void func_L01_0032FE90_003D6A10(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 explosion_l07_flame_speed_us;
__asm__(".extern D_L07_001DE910, 4");
extern s32 explosion_l07_flame_life_us;
__asm__(".extern D_L07_001DE914, 4");
extern f32 explosion_l07_spark_speed_us;
__asm__(".extern D_L07_001DE918, 4");
extern f32 explosion_l07_red_spark_speed_scale_us;
__asm__(".extern D_L07_001DE91C, 4");
extern f32 explosion_l07_spark_size_us;
__asm__(".extern D_L07_001DE920, 4");
extern s32 explosion_l07_spark_life_us;
__asm__(".extern D_L07_001DE924, 4");
extern f32 D_L07_001DE928_003D6A10;
__asm__(".extern D_L07_001DE928_003D6A10, 4");
extern f32 explosion_l07_red_spark_gravity_us;
__asm__(".extern D_L07_001DE92C, 4");
extern u8 D_L07_0021EC98_003D6A10[];


/* Emits a burst at p: one glow effect, with a 1 in cnt chance of an explosion, and n pairs of
   spinning sparks. x scales the sizes. */
void explosion_l07_burst_spawn_us(f32 x, void *p, s32 n, s32 a, s32 cnt) {
    u8 loc[0x10];
    struct Particle *r;

    rand_direction_us(loc, explosion_l07_flame_speed_us * 0.5f * 0.016666668f, explosion_l07_flame_speed_us * 0.016666668f);
    fire_burst_spawn_us(-1e+05f, x * 3.5f, p, loc, explosion_l07_flame_life_us, 7, 5, n, a, 0, -5.0f);
    if (cnt > 0) {
        if (rand_below_us(cnt) == 0) {
            func_L01_0032FE90_003D6A10(p, x, 0, 2, 2, 2, 1, 2, 1, 0.0f, 0.0f, 0.0f,
                0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        }
    }
    if (n > 0) {
        ExplosionL07BurstSpawnTextures *tb = D_L07_0021EC98_003D6A10;
        s32 i = n;
        do {
            rand_direction_us(loc, explosion_l07_spark_speed_us * 0.5f * 0.016666668f, explosion_l07_spark_speed_us * 0.016666668f);
            {
                s32 j = rand_int_us(-2, 2);
                f32 s = explosion_l07_spark_size_us * x * 210000.0f;
                f32 t = rand_range_us(D_L07_001DE928_003D6A10 * 0.6f, D_L07_001DE928_003D6A10);
                r = particle_spawn_spinning_sprite(p, loc, explosion_l07_spark_life_us, j, 0x7F407FFF, 0x407FFF, s, s, t, 0);
            }
            if (r != 0) {
                r->draw_range = 0xF2;
                r->texture = (tb->unk_184)[3];
            }
            vec_scale_us(loc, loc, explosion_l07_red_spark_speed_scale_us);
            ((vu0_v4 *)loc)->z = fabs_asm(((vu0_v4 *)loc)->z);
            {
                s32 j = rand_int_us(-2, 2);
                f32 u = explosion_l07_spark_size_us * x;
                f32 s0 = u * 0.4f * 210000.0f;
                f32 s1 = u * 0.04f * 210000.0f;
                f32 t = rand_range_us(explosion_l07_red_spark_gravity_us * 0.6f, explosion_l07_red_spark_gravity_us);
                r = particle_spawn_spinning_sprite(p, loc, explosion_l07_spark_life_us, j, 0x7F0048FF, 0x48FF, s0, s1, t, 0);
            }
            if (r != 0) {
                r->draw_range = 0xF2;
                r->texture = (tb->unk_184)[3];
            }
            i--;
        } while (i != 0);
    }
}
/* localdecomp:end func_L07_003D6A10 */
