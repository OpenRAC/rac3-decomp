#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
#include "vu0.h"

/*
 * NTSC-U version of `particle_spawn_glare` in
 * src/levels/shared/particles/particle_on_moby_update.c: spin starts 15 below the life, not 12.
 */
/* localdecomp:start func_L01_0046CF70 */

extern u8 *glare_textures_us[];
extern void vec_set_length_us(void *, void *, f32);
extern Particle *particle_alloc(s32 size);

/* Spawns a glare (particle type 0x5A), a white two-ended streak flying with the given velocity; w
   is the gravity. It fades out over its last (life - 15) frames. Returns the particle, or 0. */
Particle *particle_spawn_glare_us(vu0_q *head, vu0_q *tail, s32 life, f32 w)
{
    Particle *particle = particle_alloc(0x5A);
    vu0_v4 tmp;
    vu0_v4 *q;

    if (particle != 0) {
        particle->color = 0x7FFFFFFF;
        particle->tail_color = 0x7FFFFFFF;
        particle->draw_range = 0x22;
        particle->blend = 0x48;
        particle->shape = 3;
        q = &particle->data.glare.velocity;
        particle->texture = *glare_textures_us[0];
        *(vu0_q *)&*q = *tail;
        q->w = w;
        *(vu0_q *)&particle->position = *head;
        vec_set_length_us(&tmp, q, 0.9f);
        vec_sub_ab(&particle->data.glare.tail, head, &tmp);
        particle->timer = life;
        particle->position.w = 0.05f;
        particle->data.glare.tail.w = 2.0f;
        particle->spin = particle->timer - 15;
    }
    return particle;
}
/* localdecomp:end func_L01_0046CF70 */
