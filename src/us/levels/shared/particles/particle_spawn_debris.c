#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
#include "common.h"
#include "vu0.h"
extern u8 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern f32 rand_range_us(f32, f32);
extern Particle *particle_alloc(s32);
#include "structs/hero.h"

/* localdecomp:start func_U_L01_00471F78 */
extern u8 *D_L01_002212B0[];
extern u8 *D_L01_00221174_00471F78[];
extern u8 *particle_sprite_textures_us[];
/* Spawns a type 0x7E particle, a piece of debris at pos with velocity vel, one of three textures,
   a size and a floor height; the flag says whether it makes a puff where it lands. Returns it or
   0. */
Particle *particle_spawn_debris_us(vu0_v4 *pos, vu0_v4 *vel, s32 unused, u8 alpha, f32 size, f32 endsize) {
    extern Particle *particle_alloc(s32);
    extern u8 rand_int_us(s32, s32);
    extern s32 rand_below_us(s32);
    extern f32 rand_range_us(f32, f32);
    Particle *particle = particle_alloc(126);
    DebrisData *data;
    s32 n;
    if (particle != 0) {
        particle->shape = 0;
        particle->draw_range = 0x42;
        particle->blend = 0x44;
        data = &particle->data.debris;
        n = rand_int_us(0,2);
        if (n == 0) particle->texture = *D_L01_002212B0[0];
        else if (n == 1) particle->texture = *D_L01_00221174_00471F78[0];
        else if (n == 2) particle->texture = particle_sprite_textures_us[0][10];
        particle->size = size * 210000.0f;
        particle->spin = rand_below_us(255);
        particle->timer = (rand_int_us(100,120));
        data->state = 0;
        data->inverse_life = 1.0f / particle->timer;
        data->floor_z = endsize;
        data->landing_puff = alpha;
        particle->position = *pos;
        data->velocity = *vel;
        data->velocity.w = rand_range_us(1.6f,6.0f) * 0.00027777778450399637f;
    }
    return particle;
}
/* localdecomp:end func_U_L01_00471F78 */
