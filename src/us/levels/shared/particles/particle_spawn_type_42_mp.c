#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005C9A58 */

extern Particle *part_alloc_us(s32);
extern u32 colour_from_floats(f32, f32, f32, f32);
extern f32 rand_range_mp_us(f32, f32);
extern s32 mp_rand_us(void);
extern u8 *mp_particle_type_40_textures_us __attribute__((section(".data")));

/* Spawns a type 42 particle with a random one of eight textures; kinds below 5 get a random size
   and lifetime, others fixed ones. */
Particle *particle_spawn_type_42_mp_us(vu0_v4 *a0, vu0_v4 *a1, u8 a2, s32 a3) {
    Particle *particle = part_alloc_us(0x2A);
    SplitSmokeData *data;
    f32 r;
    if (particle) {
        particle->position = *a0;
        data = &particle->data.split_smoke;
        particle->data.split_smoke.velocity = *a1;
        particle->color = colour_from_floats(0.7f, 0.7f, 0.7f, 0.08f);
        particle->shape = 0;
        particle->draw_range = 0x44;
        particle->blend = 0x44;
        r = rand_range_mp_us(0.0f, 1.0f);
        data->spin_phase = r;
        particle->spin = (s32)(r * 256.0f);
        particle->texture = mp_particle_type_40_textures_us[mp_rand_us() & 7];
        data->flags = a2;
        data->age = 0;
        data->settled_frames = 0;
        if (a2 < 5) {
            particle->size = rand_range_mp_us(7000.0f, 10000.0f);
            particle->timer = 18 - mp_rand_us() % 15;
        } else {
            particle->timer = 18;
            particle->size = 10000.0f;
        }
        data->skip_moby = a3;
    }
    return particle;
}
/* localdecomp:end func_L39_005C9A58 */
