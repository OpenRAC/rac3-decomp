#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
#include "common.h"
#include "vu0.h"
extern Particle *particle_alloc(s32);
extern u8 random_next_us(void);
extern u32 colour_from_floats(f32 r, f32 g, f32 b, f32 a);
#include "structs/hero.h"

/* localdecomp:start func_L01_00465BB8 */
extern u8 *particle_split_smoke_textures_us[];
extern u32 colour_from_floats(f32, f32, f32, f32);
extern f32 rand_angle_us(void);
extern f32 rand_range_us(f32, f32);

/* Spawns a type-0x28 puff of grey translucent smoke at a position with a velocity, sized by
   scale; flags steer how its update moves and collides it, and skip_moby is left out of its
   collision tests. Returns it, or 0 if the pool is full. */
Particle *particle_spawn_scaled_smoke_us(vu0_v4 *position, vu0_v4 *velocity, u8 type, s32 value, u8 size, s32 render) {
    Particle *particle = particle_alloc(0x28);
    SplitSmokeData *data;
    if (particle) {
        particle->position = *position;
        data = &particle->data.split_smoke;
        data->velocity = *velocity;
        particle->color = colour_from_floats(0.7f, 0.7f, 0.7f, 0.08f);
        particle->shape = 0;
        particle->draw_range = ((render >> 5) << 4) + 4;
        particle->blend = 0x44;
        data->spin_phase = rand_angle_us();
        particle->spin = (s32)(data->spin_phase * 256.0f);
        particle->texture = particle_split_smoke_textures_us[0][random_next_us() & 7];
        data->scale = size;
        data->flags = type;
        data->age = 0;
        data->settled_frames = 0;
        if (type < 5) {
            particle->size = rand_range_us((data->scale * 0.03125f) * 21000.0f, (data->scale * 0.03125f) * 30000.0f);
            particle->timer = 18 - ((s32 (*)(void))random_next_us)() % 15;
        } else {
            particle->size = (data->scale * 0.03125f) * 30000.0f;
            particle->timer = 18;
        }
        data->skip_moby = value;
    }
    return particle;
}
/* localdecomp:end func_L01_00465BB8 */
