#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005D2720 */
#include "vu0.h"
extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);
extern void vec_set_length(void *, void *, f32);
extern void vec_copy_unless_flag_mp(void *, void *);
extern void gravity_up_mp(s32, void *, void *);
extern s32 non_flat_gravity_mp;
__asm__(".extern D_L39_002429BC, 16");

/* Updates a type 97 particle: steps its alpha, moves it by its velocity, pulls that velocity
   down (along the planet's up where gravity is not along z), and advances its roll and size.
   Frees it when its lifetime ends. */
void particle_update_planet_gravity_mp(Particle *particle) {
    SpriteData *data;
    vu0_v4 velocity;
    vu0_v4 up;
    s32 color;
    if (timer_tick_short(&particle->timer) != 0) {
        particle_free(particle);
        return;
    }
    data = &particle->data.sprite;
    color = particle->color;
    particle->color = (color & 0xFFFFFF) | (((color >> 24) + data->alpha_step) << 24);
    velocity.x = data->velocity[0];
    velocity.w = 0.0f;
    velocity.y = data->velocity[1];
    velocity.z = data->velocity[2];
    vec_add_ab(&particle->position, &particle->position, &velocity);
    vec_copy_unless_flag_mp(&particle->position, &particle->position);
    if (non_flat_gravity_mp == 0) {
        data->velocity[2] = data->velocity[2] - data->gravity;
    } else {
        gravity_up_mp(0, &particle->position, &up);
        vec_set_length(&up, &up, -data->gravity);
        vec_add_ab(&particle->position, &particle->position, &up);
    }
    particle->spin += data->spin;
    particle->size += data->size_step;
}
/* localdecomp:end func_L39_005D2720 */
