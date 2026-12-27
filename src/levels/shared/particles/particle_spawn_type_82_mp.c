#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005D0378 */
extern Particle *part_alloc(s32);
extern u32 colour_from_floats(f32, f32, f32, f32);
extern f32 rand_range_mp(f32, f32);
extern s32 mp_rand();
extern u8 *mp_particle_type_82_textures[];
/* Spawns a type 82 particle with a random one of eight textures; kinds below 5 get a random size
   and lifetime, others fixed ones. Returns the particle, or 0 if none is free. */
Particle *particle_spawn_type_82_mp(vu0_v4 *position, vu0_v4 *velocity, u8 kind, s32 user_arg) {
    Particle *particle = part_alloc(0x52);
    SplitSmokeData *data;
    f32 random_turn;
    if (particle != 0) {
        particle->position = *position;
        data = &particle->data.split_smoke;
        particle->data.split_smoke.velocity = *velocity;
        particle->color = colour_from_floats(0.7f, 0.7f, 0.7f, 0.08f);
        particle->shape = 0;
        particle->draw_range = 0x44;
        particle->blend = 0x44;
        random_turn = rand_range_mp(0.0f, 1.0f);
        data->spin_phase = random_turn;
        particle->spin = (s32)(random_turn * 256.0f);
        particle->texture = mp_particle_type_82_textures[0][mp_rand() & 7];
        data->flags = kind;
        data->age = 0;
        data->settled_frames = 0;
        if (kind < 5) {
            particle->size = rand_range_mp(7000.0f, 10000.0f);
            particle->timer = 15 - mp_rand() % 12;
        } else {
            particle->timer = 15;
            particle->size = 10000.0f;
        }
        data->skip_moby = user_arg;
    }
    return particle;
}
/* localdecomp:end func_L39_005D0378 */
