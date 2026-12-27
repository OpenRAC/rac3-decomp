#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"

#include "structs/particle.h"
#include "vu0.h"

/* localdecomp:start func_L39_005C5838 */
extern u8 *D_L39_00296954[];

/*
 * Spawns a type-0x0F particle, the fire and smoke puffs that shrink, lerp to an end colour and
 * fall (open-rac-engine docs/research/effects.md). A texture or render byte of -1 takes the
 * default.
 */
Particle *particle_spawn_fire_smoke_us(vu0_v4 *position, vu0_v4 *velocity, s32 rgba, s32 rgba_end, s32 life, s32 sheds, s32 texture, s32 render, s32 w, f32 size) {
    extern Particle *part_alloc_us(s32);
    extern u8 mp_rand_us(void);
    Particle *particle;
    FirePuffData *data;
    if (life == 0) return 0;
    particle = part_alloc_us(15);
    if (particle != 0) {
        particle->position = *position;
        particle->color = rgba;
        particle->position.w = w;
        particle->draw_range = 0xA4;
        if (render != -1) particle->blend = render;
        else particle->blend = 0x48;
        particle->shape = 0;
        particle->size = size;
        particle->spin = mp_rand_us();
        if (texture == -1) particle->texture = *D_L39_00296954[0];
        else particle->texture = texture;
        particle->timer = life;
        data = &particle->data.fire_puff;
        data->total_life = life;
        data->start_size = size;
        data->start_color = rgba;
        data->end_color = rgba_end;
        data->sheds = sheds;
        particle->data.fire_puff.velocity = *velocity;
        data->velocity.w = 0.00405555591f;
    }
    return particle;
}
/* localdecomp:end func_L39_005C5838 */
