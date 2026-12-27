#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/particle.h"
#include "vu0.h"

/* localdecomp:start func_L01_0046E030 */


extern struct Hero hero_us;
extern s32 D_L01_001DFBC0_0046E030;
extern vu0_v4 game_camera_us;
extern s32 timer_tick_short_us(s16 *);
extern void particle_free_us(void *);
extern void vec_copy_unless_flag(void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec_distance_us(void *, void *);
extern f32 rand_range_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_sin_us(f32);

/* Update of particle type 0x63, probably smoke: drifts and slows with a slight sway, is pushed
   aside and spun when the moving hero is within 1.05 units, and fades out. Two color sets are
   chosen by the length of the fade. */
void particle_pushable_smoke_update_us(Particle *particle) {
    SwayingData *data = &particle->data.swaying;
    vu0_v4 d;
    vu0_v4 t;
    s32 h;
    vu0_v4 *hp;

    vec_copy_unless_flag(&particle->position, &particle->position);
    vec_scale_us(&data->velocity, &data->velocity, 0.9f);
    data->velocity.z = data->velocity.z - data->velocity.w;
    vec_add_ab(&particle->position, &particle->position, &data->velocity);
    hp = &hero_us.pos;
    if (vec_distance_us(&particle->position, hp) < 1.05f) {
        if (hero_us.speed_own_a != 0.0f) {
            t = *hp;
            vec_sub_ab(&d, &particle->position, &t);
            vec_set_length_us(&d, &d, hero_us.speed_own_a * 0.2f + rand_range_us(0.1f, 2.0f) * 0.016666668f * 0.15f);
            particle->spin += (s32)((f32)data->spin * hero_us.speed_own_a * 0.5f);
            vec_add_ab(&particle->position, &particle->position, &d);
        }
    }
    if (D_L01_001DFBC0_0046E030 % 10 == 0) {
        f32 sway;
        data->sway_phase = angle_add_us(data->sway_phase, 1.0f);
        sway = fast_sin_us(data->sway_phase) * 0.0075f;
        vec_set_length_us(&d, &game_camera_us, sway);
        vec_add_ab(&data->velocity, &data->velocity, &d);
    }
    h = data->fade_frames;
    if (h >= 0xA0) {
        if (particle->timer < h) {
            particle->color = ((s32)((f32)particle->timer / (f32)h * 128.0f) << 24) | 0x353535;
        } else {
            particle->color = 0x9F353535;
        }
    } else {
        if (particle->timer < h) {
            particle->color = ((s32)((f32)particle->timer / (f32)h * 64.0f) << 24) | 0x909090;
        } else {
            particle->color = 0x40909090;
        }
    }
    particle->spin += data->spin;
    if (timer_tick_short_us(&particle->timer) != 0) {
        particle_free_us(particle);
    }
}
/* localdecomp:end func_L01_0046E030 */
