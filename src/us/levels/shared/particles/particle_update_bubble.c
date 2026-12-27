#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

#include "vu0.h"
extern s32 rand_below_us(s32);
extern s32 timer_tick_short_us(s16 *);
#include "structs/hero.h"

/* localdecomp:start func_L01_004651D0 */
extern f32 D_L01_001E2A58_004651D0[];
/* Updates a type-0x22 bubble: grows it, damps its sideways speed, raises it and wobbles it across
   the camera's view. */
void particle_update_bubble_us(Particle *particle) {
    extern s32 timer_tick_short_us(s16 *);
    extern void particle_free_us(Particle *);
    extern s32 rand_below_us(s32);
    extern f32 vec_length_xy_us(void *);
    extern void set_vector_length_xy_us(void *, void *, f32);
    extern void approach_float_us(f32 *, f32, f32);
    extern f32 angle_add_us(f32, f32);
    extern f32 fast_sin_us(f32);
    extern f32 fast_cos_us(f32);
    BubbleData *data = &particle->data.bubble;
    f32 velocity[4] __attribute__((aligned(16)));
    f32 angle, radius;
    s32 alpha;
    if (timer_tick_short_us(&particle->timer)) { particle_free_us(particle); return; }
    if (particle->position.z > data->surface_z) {
        data->velocity[2] = 0;
        if (particle->timer > 12) particle->timer = 12;
    }
    if (particle->position.z + 0.8666666746139526f > data->surface_z) {
        if (rand_below_us(20) == 0 && particle->timer > 12) particle->timer = 12;
    }
    if (particle->timer < 14) {
        alpha = (u32)particle->color >> 24;
        particle->color = ((alpha * particle->timer / 14) << 24) | (particle->color & 0xFFFFFF);
    }
    particle->size += 840.0000610351562f;
    if (particle->size > data->wobble_size) particle->size = data->wobble_size;
    velocity[0] = data->velocity[0];
    velocity[1] = data->velocity[1];
    velocity[2] = data->velocity[2];
    set_vector_length_xy_us(velocity, velocity, vec_length_xy_us(velocity) * 0.9700000286102295f);
    vec_add_ba(&particle->position, &particle->position, velocity);
    approach_float_us(&velocity[2], 0.021666666492819786f, 0.0013888889225199819f);
    data->velocity[1] = velocity[1];
    data->velocity[0] = velocity[0];
    data->velocity[2] = velocity[2];
    data->wobble_phase = angle_add_us(data->wobble_phase, data->wobble_speed);
    angle = angle_add_us(D_L01_001E2A58_004651D0[0], 1.5707963705062866f);
    radius = fast_sin_us(data->wobble_phase) * data->wobble_amplitude;
    velocity[0] = fast_cos_us(angle) * radius;
    velocity[1] = fast_sin_us(angle) * radius;
    velocity[2] = 0.0f;
    vec_add_ab(&particle->position, &particle->position, velocity);
}
/* localdecomp:end func_L01_004651D0 */
