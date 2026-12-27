#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005D1690 */

extern u8 *mp_ember_particle_textures_us[];
extern Particle *part_alloc_us(s32);
extern s32 colour_lerp_us(s32, s32, f32);
extern s32 rand_below_mp_us(s32);
extern s32 rand_int_mp_us(s32, s32);
extern f32 rand_range_mp_us(f32, f32);

/* Spawns a type 109 particle (probably an orange ember) with random roll, lifetime, alpha and
   shade. `blend` is its blend mode. Returns the particle, or 0 if none is free. */
Particle *particle_spawn_ember_mp_us(void *a0, void *a1, s32 a2, f32 f) {
    Particle *particle;
    DarkeningSmokeData *data;

    particle = part_alloc_us(0x6D);
    if (particle != 0) {
        vu0_q pos = *(vu0_q *)a0;
        s32 value = 0x44;
        do {
            particle->blend = a2;
            *(vu0_q *)&particle->position = pos;
            particle->shape = 0;
            data = &particle->data.darkening_smoke;
            particle->draw_range = value;
            particle->spin = rand_below_mp_us(0xFF);
            particle->timer = rand_int_mp_us(5, 0x32);
            *(vu0_q *)&data->velocity = *(vu0_q *)a1;
            particle->size = f * 210000.0f * 2.5f;
            data->alpha = rand_int_mp_us(0x40, 0x80);
            particle->texture = *mp_ember_particle_textures_us[0];
            particle->color = colour_lerp_us(0x103080, 0, rand_range_mp_us(0.0f, 0.5f)) | (data->alpha << 24);
        } while (0);
    }
    return particle;
}
/* localdecomp:end func_L39_005D1690 */
