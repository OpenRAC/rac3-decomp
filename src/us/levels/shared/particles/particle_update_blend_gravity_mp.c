#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005D32D0 */
#include "vu0.h"

extern s32 timer_tick_short_us(void *);
extern void particle_free_us(void *);
extern s32 colour_lerp_us(s32, s32, f32);
extern void vec_copy_unless_flag_mp(void *, void *);
extern void gravity_up_mp(void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern s32 non_flat_gravity_mp_us;
__asm__(".extern D_L39_00242B3C, 16");

/* Updates a type 127 particle: blends its color over its life, moves it by its velocity, applies
   gravity, and advances its roll and size. Frees it when its lifetime ends. */
void particle_update_blend_gravity_mp_us(Particle *particle) {
    vu0_v4 v;
    SpinningSpriteData *data;
    vu0_v4 *q;

    if (timer_tick_short_us(&particle->timer)) {
        particle_free_us(particle);
        return;
    }
    data = &particle->data.spinning_sprite;
    q = &particle->position;
    particle->color = colour_lerp_us(data->end_color, data->start_color, (f32)particle->timer * data->velocity.w);
    vec_add_ab(&particle->position, &particle->position, &particle->data.spinning_sprite.velocity);
    vec_copy_unless_flag_mp(q, q);
    if (non_flat_gravity_mp_us == 0) {
        data->velocity.z -= (f32)data->gravity * 0.0078125f * 0.00027777778450399637f;
    } else {
        gravity_up_mp(0, q, &v);
        vec_set_length_us(&v, &v, -((f32)data->gravity * 0.0078125f * 0.00027777778450399637f));
        vec_add_ab(&particle->position, &particle->position, &v);
    }
    particle->spin += data->spin;
    particle->size += data->size_step;
}
/* localdecomp:end func_L39_005D32D0 */
