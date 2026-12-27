#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005D5840 */
#include "vu0.h"

extern s32 timer_tick_short(void *);
extern void particle_free(void *);
extern s32 colour_lerp(s32, s32, f32);
extern void vec_copy_unless_flag_mp(void *, void *);
extern void gravity_up_mp(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 non_flat_gravity_mp;
__asm__(".extern D_L39_002429BC, 16");

/* Updates a type 127 particle: blends its color over its life, moves it by its velocity, applies
   gravity, and advances its roll and size. Frees it when its lifetime ends. */
void particle_update_blend_gravity_mp(Particle *particle) {
    vu0_v4 up;
    SpinningSpriteData *data;
    vu0_v4 *position;

    if (timer_tick_short(&particle->timer)) {
        particle_free(particle);
        return;
    }
    data = &particle->data.spinning_sprite;
    position = &particle->position;
    particle->color = colour_lerp(data->end_color, data->start_color, (f32)particle->timer * data->velocity.w);
    vec_add_ab(&particle->position, &particle->position, &particle->data.spinning_sprite.velocity);
    vec_copy_unless_flag_mp(position, position);
    if (non_flat_gravity_mp == 0) {
        data->velocity.z -= (f32)data->gravity * 0.0078125f * 0.00040000002f;
    } else {
        gravity_up_mp(0, position, &up);
        vec_set_length(&up, &up, -((f32)data->gravity * 0.0078125f * 0.00040000002f));
        vec_add_ab(&particle->position, &particle->position, &up);
    }
    particle->spin += data->spin;
    particle->size += data->size_step;
}
/* localdecomp:end func_L39_005D5840 */
