#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/*
 * NTSC-U version of `particle_spawn_fading_split_smoke` in
 * src/levels/shared/particles/particle_update_fire_puff.c: rand() is `random_next_us` here,
 * spawn timer 18 - rand() % 15 (PAL 15 - rand() % 12).
 */

/* localdecomp:start func_L01_004665A0 */
extern Particle *particle_alloc(s32);
extern u32 colour_from_floats(f32, f32, f32, f32);
extern f32 rand_range_us(f32, f32);
extern s32 random_next_us();
extern u8 *D_L01_00221148_004665A0[];

/* Allocates a type 0x2A particle with particle_alloc, copies in two vectors, sets a grey colour,
 * random phase, a random frame byte and a lifetime (random for kinds below 5), and returns it (null
 * when none is free). */
Particle *particle_spawn_fading_split_smoke_us(vu0_v4 *a, vu0_v4 *b, u8 kind, s32 arg) {
    Particle *particle = particle_alloc(0x2A);
    SplitSmokeData *data;
    f32 r;
    if (particle != 0) {
        particle->position = *a;
        data = &particle->data.split_smoke;
        particle->data.split_smoke.velocity = *b;
        particle->color = colour_from_floats(0.7f, 0.7f, 0.7f, 0.08f);
        particle->shape = 0;
        particle->draw_range = 0x44;
        particle->blend = 0x44;
        r = rand_range_us(0.0f, 1.0f);
        data->spin_phase = r;
        particle->spin = (s32)(r * 256.0f);
        particle->texture = D_L01_00221148_004665A0[0][random_next_us() & 7];
        data->flags = kind;
        data->age = 0;
        data->settled_frames = 0;
        if (kind < 5) {
            particle->size = rand_range_us(7000.0f, 10000.0f);
            particle->timer = 18 - random_next_us() % 15;
        } else {
            particle->timer = 18;
            particle->size = 10000.0f;
        }
        data->skip_moby = arg;
    }
    return particle;
}
/* localdecomp:end func_L01_004665A0 */
