#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005D04C0 */
extern u8 *particle_type_99_textures_mp_us[];
extern Particle *part_alloc_us(s32);
extern float rand_range_mp_us(float, float);
extern s32 rand_below_mp_us(s32);
extern s32 rand_int_mp_us(s32, s32);
extern float func_L39_005B25C8_005D04C0(void);

/* Allocates a particle (type 0x63) with `part_alloc_us` (probably alloc_part_slot), sets position,
 * velocity, lifetime and random size, spin and timers in its motion block. Returns the particle or
 * 0. */
Particle *particle_spawn_pulled_puff_mp_us(vu0_v4 *position, vu0_v4 *velocity, s32 lifetime) {
    Particle *particle = part_alloc_us(0x63);
    SwayingData *data;
    if (particle) {
        data = &particle->data.swaying;
        particle->draw_range = 0x42;
        particle->blend = 0x44;
        particle->shape = 0;
        particle->texture = *particle_type_99_textures_mp_us[0];
        particle->size = rand_range_mp_us(0.05f, 0.2f) * 210000.0f;
        particle->spin = rand_below_mp_us(255);
        particle->timer = lifetime;
        particle->position = *position;
        data->velocity = *velocity;
        data->velocity.w = rand_range_mp_us(0.6f, 2.6f) * 0.00027777778450399637f;
        data->double_size = particle->size * 2.0f;
        data->spin = rand_int_mp_us(0, 3);
        data->fade_frames = lifetime / 2;
        data->sway_phase = func_L39_005B25C8_005D04C0();
    }
    return particle;
}
/* localdecomp:end func_L39_005D04C0 */
