#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005D2AA0 */
#include "vu0.h"
extern s32 frame_count_mp;
extern vu0_v4 game_camera;
extern void vec_copy_unless_flag_mp(void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern void vec_set_length(void *, void *, f32);
extern s32 timer_tick_short(void *);
extern void particle_free(s32);

/* Updates a type 99 particle: damps and pulls its velocity, wobbles it every tenth tick, and
   fades it over the last part of its life, in dark or light gray depending on the fade length.
   Frees it when its lifetime ends. */
void particle_update_gray_wobble_mp(Particle *particle) {
    SwayingData *data = &particle->data.swaying;
    vu0_v4 wobble;
    f32 phase;
    f32 strength;

    vec_copy_unless_flag_mp(&particle->position, &particle->position);
    vec_scale(&data->velocity, &data->velocity, 0.9f);
    data->velocity.z -= data->velocity.w;
    vec_add_ab(&particle->position, &particle->position, &particle->data.swaying.velocity);
    if (frame_count_mp % 10 == 0) {
        phase = angle_add(data->sway_phase, 1.0f);
        data->sway_phase = phase;
        strength = fast_sin(phase) * 0.0075f;
        vec_set_length(&wobble, &game_camera, strength);
        vec_add_ab(&particle->data.swaying.velocity, &particle->data.swaying.velocity, &wobble);
    }
    if (data->fade_frames >= 160) {
        if (particle->timer < data->fade_frames) {
            particle->color = ((s32)((f32)particle->timer / (f32)data->fade_frames * 128.0f) << 24) | 0x353535;
        } else {
            particle->color = 0x9F353535;
        }
    } else {
        if (particle->timer < data->fade_frames) {
            particle->color = ((s32)((f32)particle->timer / (f32)data->fade_frames * 64.0f) << 24) | 0x909090;
        } else {
            particle->color = 0x40909090;
        }
    }
    particle->spin += data->spin;
    if (timer_tick_short(&particle->timer)) {
        particle_free((s32)particle);
    }
}
/* localdecomp:end func_L39_005D2AA0 */
