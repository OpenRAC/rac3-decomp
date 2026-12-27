#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/particles/particle_glow_update.h"
#include "structs/particle.h"
#include "vu0.h"

/* localdecomp:start func_L01_00470A28 */
extern s32 frame_counter;
__asm__(".extern D_L01_001DFB40_00470A28, 4");
extern s32 colour_lerp_forward(s32, s32, f32);
extern f32 rand_range(f32, f32), vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern void particle_spawn_fire_puff(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
extern void vec_copy_unless_flag(void *, void *);
extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);

/* Update of the glow (particle type 0x5B): lerps its color over its life, moves it under gravity
   and with moving platforms, and either sheds a fire puff on odd frames or damps its velocity.
   Frees it when its timer runs out. */
void particle_glow_update(Particle *particle)
{
    vu0_v4 old_pos;
    vu0_v4 puff_velocity;
    FirePuffData *data = &particle->data.fire_puff;
    vu0_v4 *pos;
    f32 speed;

    if (timer_tick_short(&particle->timer)) {
        particle_free(particle);
        return;
    }
    pos = &particle->position;
    particle->color = colour_lerp_forward(data->end_color, data->start_color, (f32)particle->timer / (f32)data->total_life);
    vec_add_ab(&particle->position, &particle->position, &data->velocity);
    data->velocity.z -= data->velocity.w;
    old_pos = particle->position;
    if (particle->position.w != 0.0f) {
        if (particle->position.w == 2.0f) {
            vec_copy_unless_flag(pos, pos);
        }
        particle->position.w = 2.0f;
    }
    if (data->sheds && (frame_counter & 1)) {
        vu0_v4 random_dir = {0.0f, 0.0f, 0.0f, 0.0f};
        random_dir.x = rand_range(-1.0f, 1.0f);
        random_dir.y = rand_range(-1.0f, 1.0f);
        random_dir.z = rand_range(-1.0f, 1.0f);
        puff_velocity = random_dir;
        speed = vec_length(&data->velocity);
        vec_set_length(&puff_velocity, &puff_velocity, speed * rand_range(0.15f, 0.25f));
        vec_add_ba(&puff_velocity, &puff_velocity, &data->velocity);
        vec_scale(&puff_velocity, &puff_velocity, rand_range(0.75f, 0.95f));
        particle_spawn_fire_puff(pos, &puff_velocity, particle->color, data->end_color, (rand_int(15, 30) * 5 + 2) / 6, 0,
                          particle->texture, particle->blend, (s32)particle->position.w, particle->size);
    } else {
        vec_scale(&data->velocity, &data->velocity, 0.96f);
    }
}
/* localdecomp:end func_L01_00470A28 */
