#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

#include "vu0.h"
#include "structs/moby.h"
#include "structs/effects_types.h"

/* localdecomp:start func_L05_003ADCF0 */
/*
 * `explosion_spawn_us` takes its float second and `particle_spawn_spinning_sprite` its int after
 * the three floats (the order of the argument moves); the fabs is include/vu0.h's fabs_asm, which
 * retail's abs.s after `vec_scale_us` is scheduled as.
 */
extern void rand_direction_us(void *, f32, f32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern void fire_burst_spawn_us(void *, void *, s32, s32, s32, s32, void *, s32, f32, f32, f32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern void explosion_spawn_us(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 particle_texture_lists_l05_us[];


__asm__(".extern D_L05_002207D8, 16");

/* Spawns a burst of explosion effects at p scaled by x: a shock particle, an optional flash by
 * chance of 1 in cnt, and n pairs of random-direction debris particles in two sizes. */
void daxx_explosion_burst_spawn(f32 x, u8 *p, s32 n, u8 *a, s32 cnt) {
    u8 loc[0x10];
    struct Particle *r;
    s32 k;
    f32 f22, f21, f20, f23, t;
    s32 v;

    rand_direction_us(loc, 0.016666668f, 0.033333335f);
    fire_burst_spawn_us(p, loc, 60, 7, 5, n, a, 0, -1e+05f, x * 3.5f, -5.0f);
    if (cnt > 0) {
        if (rand_below_us(cnt) == 0) {
            explosion_spawn_us(p, x, 0, 2, 2, 2, 1, 2, 1, 0.0f, 0.0f, 0.0f,
                0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        }
    }
    if (n > 0) {
        ExplosionL05BurstSpawnTextureTable *tb = particle_texture_lists_l05_us;
        cnt = n;
        v = 0xF2;
        do {
            rand_direction_us(loc, 0.016666668f, 0.033333335f);
            k = rand_int_us(-2, 2);
            f22 = x * 3.0f;
            t = rand_range_us(-6.0f, -10.0f);
            f23 = f22 * 2.1e+05f;
            r = particle_spawn_spinning_sprite(p, loc, 60, k, 0x7F407FFF, 0x407FFF, f23, f23, t, 0);
            if (r != 0) {
                r->draw_range = v;
                r->texture = ((u8 *)tb->unk_184)[3];
            }
            vec_scale_us(loc, loc, 2.0f);
            ((vu0_v4 *)loc)->z = fabs_asm(((vu0_v4 *)loc)->z);
            k = rand_int_us(-2, 2);
            f21 = (f22 * 0.4f) * 2.1e+05f;
            f20 = (f22 * 0.04f) * 2.1e+05f;
            t = rand_range_us(24.0f, 4e+01f);
            r = particle_spawn_spinning_sprite(p, loc, 60, k, 0x7F0048FF, 0x48FF, f21, f20, t, 0);
            if (r != 0) {
                r->draw_range = v;
                r->texture = ((u8 *)tb->unk_184)[3];
            }
            cnt--;
        } while (cnt != 0);
    }
}
/* localdecomp:end func_L05_003ADCF0 */
