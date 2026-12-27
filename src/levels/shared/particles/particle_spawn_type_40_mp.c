#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005CB428 */

extern u8 *mp_particle_type_40_textures[];
extern Particle *part_alloc(s32);
extern s32 mp_rand(void);
extern u32 colour_from_floats(f32, f32, f32, f32);
extern f32 rand_angle_mp(void);
extern f32 rand_range_mp(f32, f32);

/* Spawns a type 40 particle with a random one of eight textures and a size proportional to
   `scale`/32; kinds below 5 get a random size and lifetime, others fixed ones. */
Particle *particle_spawn_type_40_mp(vu0_v4 *position, vu0_v4 *velocity, u8 kind, s32 user_arg, u8 scale, s32 c) {
    Particle *particle = part_alloc(0x28);
    SplitSmokeData *data;
    f32 random_turn;
    if (particle != 0) {
        particle->position = *position;
        data = &particle->data.split_smoke;
        particle->data.split_smoke.velocity = *velocity;
        particle->color = colour_from_floats(0.7f, 0.7f, 0.7f, 0.08f);
        particle->shape = 0;
        particle->draw_range = ((c >> 5) << 4) + 4;
        particle->blend = 0x44;
        random_turn = rand_angle_mp();
        data->spin_phase = random_turn;
        particle->spin = random_turn * 256.0f;
        particle->texture = mp_particle_type_40_textures[0][mp_rand() & 7];
        data->scale = scale;
        data->flags = kind;
        data->age = 0;
        data->settled_frames = 0;
        if (kind < 5) {
            f32 size_factor = data->scale * 0.03125f;
            particle->size = rand_range_mp(size_factor * 21000.0f, size_factor * 30000.0f);
            particle->timer = 15 - mp_rand() % 12;
        } else {
            particle->size = data->scale * 0.03125f * 30000.0f;
            particle->timer = 15;
        }
        data->skip_moby = user_arg;
    }
    return particle;
}
/* localdecomp:end func_L39_005CB428 */
