#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

#include "vu0.h"
extern s32 rand_below_us(s32);
extern Particle *particle_alloc(s32);

/* localdecomp:start func_L01_004633E8 */

extern u8 *D_L01_00221174_004633E8[];
extern f32 rand_range_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);

/*
 * A type 0x17 particle, the dark smoke: it appears at position jittered by up to jitter, grows by
 * a factor from grow_min to grow_max a frame and fades in before it fades out.
 */
Particle *particle_spawn_smoke_us(vu0_v4 *position, s32 spin_rate, vu0_v4 *drift, u32 rgba, s32 fade_start,
                                f32 jitter, f32 grow_min, f32 grow_max, f32 size) {
    Particle *particle = particle_alloc(0x17);
    SmokeData *data;

    if (particle != 0) {
        particle->position = *position;
        particle->shape = 0;
        particle->draw_range = 0x74;
        particle->blend = 0x48;
        particle->color = rgba | 0x20000000;
        data = &particle->data.smoke;
        particle->size = size;
        particle->spin = 0;
        particle->texture = *D_L01_00221174_004633E8[0];
        particle->position.x += rand_range_signed_us(0.0f, jitter);
        particle->position.y += rand_range_signed_us(0.0f, jitter);
        particle->position.z += rand_range_signed_us(0.0f, jitter);
        particle->position.w = fade_start;
        particle->timer = 10;
        data->state = 0;
        data->color = rgba;
        if (rand_below_us(2) != 0) data->spin = spin_rate;
        else data->spin = -spin_rate;
        data->growth = rand_range_us(grow_min, grow_max);
        data->drift = *drift;
        data->drift.w = 30.0f;
    }
    return particle;
}
/* localdecomp:end func_L01_004633E8 */
