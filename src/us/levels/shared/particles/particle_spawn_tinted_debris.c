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
#include "structs/hero.h"

/* localdecomp:start func_L01_00472700 */
extern u8 *tinted_debris_textures_us[];
/* Spawns a type 0x80 particle, debris like type 0x7E with its own three textures: position,
   velocity, size, a floor height and whether it makes a puff where it lands. Returns it or 0. */
Particle *particle_spawn_tinted_debris_us(vu0_v4 *pos, vu0_v4 *vel, s32 unused, u8 flag, f32 scale, f32 value) {
    extern Particle *particle_alloc(s32);
    extern u8 rand_int_us(s32, s32);
    extern s32 rand_below_us(s32);
    extern f32 rand_range_us(f32, f32);
    Particle *particle = particle_alloc(128);
    DebrisData *data;
    s32 choice;
    if (particle != 0) {
        particle->blend=72;
        particle->shape=0;
        particle->draw_range=66;
        data=&particle->data.debris;
        choice=rand_int_us(0,3);
        if (choice==0) particle->texture=tinted_debris_textures_us[0][0];
        else if (choice==1) particle->texture=tinted_debris_textures_us[0][1];
        else if (choice>=2) particle->texture=tinted_debris_textures_us[0][2];
        particle->size=scale*210000.0f;
        particle->spin=rand_below_us(255);
        particle->timer=(rand_int_us(100,120));
        data->state=0;
        data->inverse_life=1.0f / particle->timer;
        data->floor_z=value;
        data->landing_puff=flag;
        particle->position = *pos;
        data->velocity = *vel;
        data->velocity.w=rand_range_us(1.6f,6.0f)*0.000277777785f;
    }
    return particle;
}
/* localdecomp:end func_L01_00472700 */
