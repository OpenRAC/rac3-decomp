#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/*
 * NTSC-U version of `tether_spark_spawn` in
 * src/levels/shared/gameplay/pickups/bolt_coin_spin_init.c: particle life 3 instead of 2.
 */
/* localdecomp:start func_L01_002FE070 */
extern f32 zero_vector_us_l01;
extern u8 *hydra_glow_textures_us[];
extern s32 rand_below_us(s32);
extern f32 rand_range_signed_us(f32, f32);
extern struct Particle *particle_spawn_ember_us(f32 *, f32 *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* Spawns sparks at pos: half the time a large ember at the point, and half the time a smaller one
   jittered by up to 0.04 units. The second argument is not used. */
void tether_spark_spawn_us(f32 *pos, f32 size) {
    f32 point[4];
    struct Particle *p;
    size *= 210000.0f;
    if (rand_below_us(2)) {
        s32 rotation = (s32)rand_range_signed_us(1.0f, -1.0f);
        p = particle_spawn_ember_us(pos, &zero_vector_us_l01, 3, 6, 0x20FF40, rotation, size * 6.0f, 500.0f, 1.0f, 0.0f, 2.0f);
        if (p) p->texture = hydra_glow_textures_us[0][1];
    }
    point[0] = pos[0] + rand_range_signed_us(0.0f, 0.04f);
    point[1] = pos[1] + rand_range_signed_us(0.0f, 0.04f);
    point[2] = pos[2] + rand_range_signed_us(0.0f, 0.04f);
    if (rand_below_us(2)) {
        s32 rotation = (s32)rand_range_signed_us(1.0f, -1.0f);
        p = particle_spawn_ember_us(point, &zero_vector_us_l01, 3, 127, 0x20FF40, rotation, size * 2.4f, 500.0f, 1.0f, 0.0f, 2.0f);
        if (p) {
            p->blend = rand_below_us(2) ? 72 : 68;
            p->texture = hydra_glow_textures_us[0][0];
        }
    }
}
/* localdecomp:end func_L01_002FE070 */
