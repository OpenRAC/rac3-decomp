#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005D3B70 */

extern u8 *mp_ember_particle_textures[];
extern Particle *part_alloc(s32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 rand_below_mp(s32);
extern s32 rand_int_mp(s32, s32);
extern f32 rand_range_mp(f32, f32);

/* Spawns a type 109 particle (probably an orange ember) with random roll, lifetime, alpha and
   shade. `blend` is its blend mode. Returns the particle, or 0 if none is free. */
Particle *particle_spawn_ember_mp(void *position, void *velocity, s32 blend, f32 size) {
    Particle *particle;
    DarkeningSmokeData *data;

    particle = part_alloc(0x6D);
    if (particle != 0) {
        vu0_q pos = *(vu0_q *)position;
        s32 value = 0x44;
        do {
            particle->blend = blend;
            *(vu0_q *)&particle->position = pos;
            particle->shape = 0;
            data = &particle->data.darkening_smoke;
            particle->draw_range = value;
            particle->spin = rand_below_mp(0xFF);
            particle->timer = (rand_int_mp(5, 0x32) * 5 + 2) / 6;
            *(vu0_q *)&data->velocity = *(vu0_q *)velocity;
            particle->size = size * 210000.0f * 2.5f;
            data->alpha = rand_int_mp(0x40, 0x80);
            particle->texture = *mp_ember_particle_textures[0];
            particle->color = colour_lerp(0x103080, 0, rand_range_mp(0.0f, 0.5f)) | (data->alpha << 24);
        } while (0);
    }
    return particle;
}
/* localdecomp:end func_L39_005D3B70 */
