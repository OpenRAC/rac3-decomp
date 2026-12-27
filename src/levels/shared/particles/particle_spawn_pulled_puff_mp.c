#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005D2930 */
extern u8 *particle_type_99_textures_mp[];
extern Particle *part_alloc(s32);
extern float rand_range_mp(float, float);
extern s32 rand_below_mp(s32);
extern s32 rand_int_mp(s32, s32);
extern float rand_angle_mp(void);

/* Spawns a type 99 particle (probably smoke) with random size, roll, spin and pull. The lifetime
   is given in 60ths of a second and converted to 50 Hz frames. */
Particle *particle_spawn_pulled_puff_mp(vu0_v4 *position, vu0_v4 *velocity, s32 lifetime) {
    Particle *particle = part_alloc(0x63);
    SwayingData *data;
    if (particle) {
        data = &particle->data.swaying;
        particle->draw_range = 0x42;
        particle->blend = 0x44;
        particle->shape = 0;
        particle->texture = *particle_type_99_textures_mp[0];
        particle->size = rand_range_mp(0.05f, 0.2f) * 210000.0f;
        particle->spin = rand_below_mp(255);
        particle->timer = (lifetime * 5 + 2) / 6;
        particle->position = *position;
        data->velocity = *velocity;
        data->velocity.w = rand_range_mp(0.6f, 2.6f) * 0.00040000002f;
        data->double_size = particle->size * 2.0f;
        data->spin = rand_int_mp(0, 3);
        data->fade_frames = ((lifetime / 2) * 5 + 2) / 6;
        data->sway_phase = rand_angle_mp();
    }
    return particle;
}
/* localdecomp:end func_L39_005D2930 */
