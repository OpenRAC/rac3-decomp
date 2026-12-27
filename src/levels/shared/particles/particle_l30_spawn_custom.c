#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L30_00442950 */

extern u8 *particle_texture_list_l30[];
extern Particle *particle_alloc(s32 type);
extern s32 rand_int(s32, s32);
extern void particle_update_custom_extended(Particle *a0);

/* Spawns a type 0x78 particle, which runs its own routine each frame (the function at
   handler+0x14), with a life rounded to a multiple of 4 frames and a random seed; runs the
   routine once at once with bit 0 of the state byte set. Returns it, or 0. */
Particle *particle_l30_spawn_custom(s32 context, s32 handler, s32 life, s32 texture_index) {
    Particle *particle = particle_alloc(0x78);
    CustomStreakState *data;
    s32 seed_high;
    s32 seed_low;

    if (particle == 0) {
        return 0;
    }
    data = &particle->data.custom_streak.state;
    particle->color = 0x80808080;
    particle->draw_range = 0x22;
    particle->tail_color = 0x80808080;
    particle->shape = 3;
    particle->texture = particle_texture_list_l30[0][texture_index];
    data->context = context;
    data->routine = handler;
    particle->blend = 0x48;
    data->total_life = life / 4;
    if (data->total_life == 0) {
        data->total_life = life / 4 + 1;
    }
    particle->timer = data->total_life << 2;
    data->unk_0C = 0;
    seed_high = rand_int(0, 0x100);
    seed_low = rand_int(0, 0x100);
    data->flags = 1;
    data->seed = (seed_high << 8) + seed_low;
    particle_update_custom_extended(particle);
    data->flags &= 0xFE;
    return particle;
}
/* localdecomp:end func_L30_00442950 */
