#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/effects_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L05_003AFC08 */
/*
 * `explosion_spawn` takes its float second and `particle_spawn_spinning_sprite` its int after the
 * three floats (the order of the argument moves); the fabs is include/vu0.h's fabs_asm, which
 * retail's abs.s after `vec_scale` is scheduled as.
 */
extern void rand_direction(void *, f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void vec_scale(void *, void *, f32);
extern void fire_burst_spawn(void *, void *, s32, s32, s32, s32, void *, s32, f32, f32, f32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern void explosion_spawn(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 particle_texture_lists_daxx[];


__asm__(".extern D_L05_00220758, 16");

/* Spawns the flames, the explosion and the sparks of a burst at `position`. */
void explosion_l05_burst_spawn(f32 scale, u8 *position, s32 count, u8 *flame_size, s32 cnt) {
    u8 velocity[0x10];
    struct Particle *particle;
    s32 spin;
    f32 size, f21, f20, f23, t;
    s32 v;

    /* Fire burst at p: a shared flame effect, sometimes (1 in cnt) an explosion, then n pairs of
       spinning orange and red sprites. */
    rand_direction(velocity, 0.020000001f, 0.040000003f);
    fire_burst_spawn(position, velocity, 60, 7, 5, count, flame_size, 0, -1e+05f, scale * 3.5f, -5.0f);
    if (cnt > 0) {
        if (rand_below(cnt) == 0) {
            explosion_spawn(position, scale, 0, 2, 2, 2, 1, 2, 1, 0.0f, 0.0f, 0.0f,
                0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        }
    }
    if (count > 0) {
        ExplosionL05BurstSpawnTextureTable *texture_table = particle_texture_lists_daxx;
        /* cnt is reused as the loop counter. */
        cnt = count;
        v = 0xF2;
        do {
            rand_direction(velocity, 0.020000001f, 0.040000003f);
            spin = rand_int(-2, 2);
            size = scale * 3.0f;
            t = rand_range(-6.0f, -10.0f);
            f23 = size * 2.1e+05f;
            particle = particle_spawn_spinning_sprite(position, velocity, 50, spin, 0x7F407FFF, 0x407FFF, f23, f23, t, 0);
            if (particle != 0) {
                particle->draw_range = v;
                particle->texture = ((u8 *)texture_table->unk_184)[3];
            }
            vec_scale(velocity, velocity, 2.0f);
            ((vu0_v4 *)velocity)->z = fabs_asm(((vu0_v4 *)velocity)->z);
            spin = rand_int(-2, 2);
            f21 = (size * 0.4f) * 2.1e+05f;
            f20 = (size * 0.04f) * 2.1e+05f;
            t = rand_range(24.0f, 4e+01f);
            particle = particle_spawn_spinning_sprite(position, velocity, 50, spin, 0x7F0048FF, 0x48FF, f21, f20, t, 0);
            if (particle != 0) {
                particle->draw_range = v;
                particle->texture = ((u8 *)texture_table->unk_184)[3];
            }
            cnt--;
        } while (cnt != 0);
    }
}
/* localdecomp:end func_L05_003AFC08 */
