#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

#include "vu0.h"

/* localdecomp:start func_L01_0046D330 */
extern s32 D_L01_001DFBC0_0046D330;
__asm__(".extern D_L01_001DFBC0_0046D330, 4");
extern s32 func_L01_00444338_0046D330(s32, s32, f32);
extern f32 rand_range_us(f32, f32), vec_length_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_scale_us(void *, void *, f32);
extern s32 rand_int_us(s32, s32);
extern void particle_spawn_fire_puff_us(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
extern void vec_copy_unless_flag(void *, void *);
extern s32 timer_tick_short_us(s16 *);
extern void particle_free_us(Particle *);

/* Update of the glow (particle type 0x5B): lerps its color over its life, moves it under gravity
   and with moving platforms, and either sheds a fire puff on odd frames or damps its velocity.
   Frees it when its timer runs out. */
void particle_glow_update_us(Particle *particle)
{
    vu0_v4 old;
    vu0_v4 vec;
    FirePuffData *data = &particle->data.fire_puff;
    vu0_v4 *pos;
    f32 length;

    if (timer_tick_short_us(&particle->timer)) {
        particle_free_us(particle);
        return;
    }
    pos = &particle->position;
    particle->color = func_L01_00444338_0046D330(data->end_color, data->start_color, (f32)particle->timer / (f32)data->total_life);
    vec_add_ab(&particle->position, &particle->position, &data->velocity);
    data->velocity.z -= data->velocity.w;
    old = particle->position;
    if (particle->position.w != 0.0f) {
        if (particle->position.w == 2.0f) {
            vec_copy_unless_flag(pos, pos);
        }
        particle->position.w = 2.0f;
    }
    if (data->sheds && (D_L01_001DFBC0_0046D330 & 1)) {
        vu0_v4 r = {0.0f, 0.0f, 0.0f, 0.0f};
        r.x = rand_range_us(-1.0f, 1.0f);
        r.y = rand_range_us(-1.0f, 1.0f);
        r.z = rand_range_us(-1.0f, 1.0f);
        vec = r;
        length = vec_length_us(&data->velocity);
        vec_set_length_us(&vec, &vec, length * rand_range_us(0.15f, 0.25f));
        vec_add_ba(&vec, &vec, &data->velocity);
        vec_scale_us(&vec, &vec, rand_range_us(0.75f, 0.95f));
        particle_spawn_fire_puff_us(pos, &vec, particle->color, data->end_color, rand_int_us(15, 30), 0,
                          particle->texture, particle->blend, (s32)particle->position.w, particle->size);
    } else {
        vec_scale_us(&data->velocity, &data->velocity, 0.96f);
    }
}
/* localdecomp:end func_L01_0046D330 */
