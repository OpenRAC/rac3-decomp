#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005C9070 */

extern u8 *mp_particle_type_40_textures_us[];
extern Particle *part_alloc_us(s32);
extern s32 mp_rand_us(void);
extern u32 colour_from_floats(f32, f32, f32, f32);
extern f32 func_L39_005B25C8_005C9070(void);
extern f32 rand_range_mp_us(f32, f32);

/* Allocates a particle (probably alloc_part_slot) at a position with a velocity, gives it a grey
 * translucent colour, a random spin and texture, and a size and life that depend on the kind
 * arguments; returns it or 0. */
Particle *particle_spawn_type_40_mp_us(vu0_v4 *pos, vu0_v4 *vec, u8 a, s32 w, u8 b, s32 c) {
    Particle *particle = part_alloc_us(0x28);
    SplitSmokeData *data;
    f32 r;
    if (particle != 0) {
        particle->position = *pos;
        data = &particle->data.split_smoke;
        particle->data.split_smoke.velocity = *vec;
        particle->color = colour_from_floats(0.7f, 0.7f, 0.7f, 0.08f);
        particle->shape = 0;
        particle->draw_range = ((c >> 5) << 4) + 4;
        particle->blend = 0x44;
        r = func_L39_005B25C8_005C9070();
        data->spin_phase = r;
        particle->spin = r * 256.0f;
        particle->texture = mp_particle_type_40_textures_us[0][mp_rand_us() & 7];
        data->scale = b;
        data->flags = a;
        data->age = 0;
        data->settled_frames = 0;
        if (a < 5) {
            f32 t = data->scale * 0.03125f;
            particle->size = rand_range_mp_us(t * 21000.0f, t * 30000.0f);
            particle->timer = 18 - mp_rand_us() % 15;
        } else {
            particle->size = data->scale * 0.03125f * 30000.0f;
            particle->timer = 18;
        }
        data->skip_moby = w;
    }
    return particle;
}
/* localdecomp:end func_L39_005C9070 */
