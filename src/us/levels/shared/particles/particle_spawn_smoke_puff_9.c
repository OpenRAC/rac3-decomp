#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
#include "vu0.h"

/* localdecomp:start func_L01_00461E08 */
extern u8 *D_L01_0022114C_00461E08[];
/* Spawns a type 13 particle scattered around pos, with a random spin direction and a random
   per-frame size factor between low and high. */
Particle *particle_spawn_dust_us(vu0_v4 *pos, s32 spin, s32 color, f32 jitter, f32 low, f32 high, f32 rate, f32 size) {
    extern Particle *particle_alloc(s32);
    extern f32 rand_range_signed_us(f32, f32);
    extern s32 func_L01_00440848(s32);
    extern f32 func_L01_004408C0(f32, f32);
    Particle *particle = particle_alloc(13);
    if (particle != 0) {
        DustData *data;
        particle->position = *pos;
        particle->draw_range = 0x44;
        particle->blend = 0x48;
        particle->size = size;
        particle->color = color;
        particle->shape = 0;
        particle->spin = 0;
        particle->texture = *D_L01_0022114C_00461E08[0];
        data = &particle->data.dust;
        particle->position.x += rand_range_signed_us(0.0f, jitter);
        particle->position.y += rand_range_signed_us(0.0f, jitter);
        particle->position.z += rand_range_signed_us(0.0f, jitter);
        particle->timer = 10;
        data->fading_out = 0;
        if (func_L01_00440848(2)) data->spin = spin;
        else data->spin = -spin;
        data->rgb = color & 0xFFFFFF;
        data->growth = func_L01_004408C0(low, high);
        data->rise_speed = rate;
    }
    return particle;
}
/* localdecomp:end func_L01_00461E08 */
