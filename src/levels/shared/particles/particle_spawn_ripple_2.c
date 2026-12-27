#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005CCB70 */
extern Particle *part_alloc(s32);
extern s32 rand_below_mp(s32);
extern f32 rand_angle_mp(void);
extern f32 rand_range_mp(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 mp_rand(void);
extern u8 *ripple_textures[];
/* Spawns a type 45 particle that lasts 4 frames with a small random horizontal velocity; a color
   of -1 picks gray with a random low alpha. Returns the particle, or 0 if none is free. */
Particle *particle_spawn_ripple_mp(vu0_v4 *position, s32 a1, s32 color, f32 size, f32 f13) {
    Particle *particle = part_alloc(0x2D);
    RippleData *data;
    f32 angle, speed;
    s32 rgba;
    if (particle) {
        particle->position = *position;
        if (color == -1) {
            rgba = ((rand_below_mp(6) + 0x14) << 24) | 0x808080;
        } else {
            rgba = color;
        }
        particle->color = rgba;
        particle->draw_range = 0x21;
        data = &particle->data.ripple;
        particle->blend = 0x48;
        particle->shape = 1;
        particle->texture = *ripple_textures[0];
        particle->spin = mp_rand();
        particle->timer = 4;
        particle->size = size * 210000.0f;
        angle = rand_angle_mp();
        speed = rand_range_mp(0.0015f, 0.0025f);
        particle->data.ripple.velocity.x = fast_cos(angle) * speed;
        data->velocity.y = fast_sin(angle) * speed;
        data->surface_height = a1;
        data->growth = f13;
        data->velocity.z = 0;
    }
    return particle;
}
/* localdecomp:end func_L39_005CCB70 */
