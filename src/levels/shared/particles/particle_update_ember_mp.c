#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005D3CA0 */
#include "vu0.h"

extern void vec_copy_unless_flag_mp(vu0_q *, vu0_q *);
extern void vec_scale(void *, void *, f32);
extern void gravity_up_mp(void *, void *, void *);
extern s32 colour_lerp(f32, s32, s32);
extern void particle_free(Particle *);

/* Updates a type 109 particle: it moves, grows, slows, is pushed up or down along the up
   direction depending on its red channel, darkens toward black, and is freed when its alpha
   counts down to 0. */
void particle_update_ember_mp(Particle *particle) {
    vu0_v4 up;
    s32 red;
    vu0_v4 *position = &particle->position;
    DarkeningSmokeData *data = &particle->data.darkening_smoke;

    vec_copy_unless_flag_mp(position, position);
    if (--data->alpha < 0) {
        data->alpha = 0;
    }
    particle->spin++;
    vec_add_ba(position, &data->velocity, position);
    particle->size += 1575.0f;
    vec_scale(&data->velocity, &data->velocity, 0.99f);
    gravity_up_mp(0, position, &up);
    red = particle->rgba[0];
    if (red < 0x20) {
        vec_scale(&up, &up, 0.0015f);
        vec_add_ab(&data->velocity, &data->velocity, &up);
    } else {
        vec_scale(&up, &up, -0.00075f);
        vec_add_ab(&data->velocity, &data->velocity, &up);
    }
    particle->color = colour_lerp(0.025f, particle->color & 0xFFFFFF, 0) | (data->alpha << 24);
    if (data->alpha == 0) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L39_005D3CA0 */
