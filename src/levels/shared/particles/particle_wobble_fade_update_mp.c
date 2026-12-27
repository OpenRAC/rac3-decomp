#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005D4A80 */
#include "vu0.h"

__asm__(".extern D_L39_0024112C, 16");
extern s32 frame_count_mp;
extern f32 game_camera[];
extern void vec_copy_unless_flag_mp(void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern void vec_set_length(void *, void *, f32);
extern s32 timer_tick_short(void *);
extern void particle_free(void *);

/* Updates a type 121 particle: damps and pulls its velocity, wobbles it every tenth tick, fades
   it over the last frames of its life and spins it. Frees it when its lifetime ends. */
void particle_wobble_fade_update_mp(Particle *particle) {
    vu0_v4 wobble;
    f32 strength;
    SwayingData *data = &particle->data.swaying;
    vu0_v4 *position = &particle->position;

    vec_copy_unless_flag_mp(position, position);
    vec_scale(&data->velocity, &data->velocity, 0.9f);
    data->velocity.z = data->velocity.z - data->velocity.w;
    vec_add_ab(&particle->position, &particle->position, &particle->data.swaying.velocity);
    vec_copy_unless_flag_mp(position, position);
    if (frame_count_mp % 10 == 0) {
        data->sway_phase = angle_add(data->sway_phase, 1.0f);
        strength = fast_sin(data->sway_phase) * 0.0075f;
        vec_set_length(&wobble, game_camera, strength);
        vec_add_ab(&particle->data.swaying.velocity, &particle->data.swaying.velocity, &wobble);
    }
    if (particle->timer < data->fade_frames) {
        particle->color = ((s32)((f32)particle->timer / (f32)data->fade_frames * 128.0f) << 24) | 0x204040;
    } else {
        particle->color = 0x4F204040;
    }
    particle->spin += data->spin;
    if (timer_tick_short(&particle->timer) != 0) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L39_005D4A80 */
