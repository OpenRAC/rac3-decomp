#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/*
 * NTSC-U version of `particle_spawn_fire_puff`. Constants changed from PAL to NTSC-U: 0.00584 ->
 * 0.00405556.
 */
#include "structs/vector.h"

/* localdecomp:start func_L01_00462190 */

extern u8 *D_L01_00221154_00462190[];

/*
 * Spawns a type-0x0F particle, the fire and smoke puffs that shrink, lerp to an end colour and
 * fall (open-rac-engine docs/research/effects.md). A texture or render byte of -1 takes the
 * default.
 */
Particle *particle_spawn_fire_puff_us(vu0_v4 *position, vu0_v4 *velocity, s32 rgba, s32 rgba_end, s32 life, s32 sheds, s32 texture, s32 render, s32 w, f32 size) {
    extern Particle *particle_alloc(s32);
    extern u8 random_next_us(void);
    Particle *particle;
    FirePuffData *data;
    if (life == 0) return 0;
    particle = particle_alloc(15);
    if (particle != 0) {
        particle->position = *position;
        particle->color = rgba;
        particle->position.w = w;
        particle->draw_range = 0xA4;
        if (render != -1) particle->blend = render;
        else particle->blend = 0x48;
        particle->shape = 0;
        particle->size = size;
        particle->spin = random_next_us();
        if (texture == -1) particle->texture = *D_L01_00221154_00462190[0];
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
/* localdecomp:end func_L01_00462190 */
