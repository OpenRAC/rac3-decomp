#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/particle.h"
#include "common.h"
#include "vu0.h"
extern void particle_free_us(Particle *);

/* localdecomp:start func_L01_004690E0 */

extern u8 *point_glow_textures_us[];
extern u8 D_L01_001E2A40_004690E0[];
extern s32 timer_tick_short_us(s16 *);
extern void moby_point_position_us(void *, s32, void *);
extern void vec_set_length_us(void *, void *, f32);

/* Update of particle type 0x3D, a glow on a moby's point pulled toward the camera: eases its size
   toward 159600, cycles 16 texture entries, pulses its alpha and frees it when the alpha runs
   out, its timer ends or the moby is gone. */
void particle_point_glow_update_us(Particle *particle) {
    PointGlowData *data;
    vu0_v4 a;
    vu0_v4 b;

    if (particle == 0) {
        return;
    }
    data = &particle->data.point_glow;
    if (timer_tick_short_us(&particle->timer) != 0 || particle->data.point_glow.moby == 0 || (s8)particle->data.point_glow.moby->state < 0) {
        particle_free_us(particle);
        return;
    }
    data->frame = (data->frame + 1) & 0xF;
    if (particle->size < 159600.0f) {
        particle->size += 3989.99976f;
        if (159600.0f < particle->size) {
            particle->size = 159600.0f;
        }
    } else if (159600.0f < particle->size) {
        particle->size -= 15959.999f;
        if (particle->size < 159600.0f) {
            particle->size = 159600.0f;
        }
    }
    data->spin_phase += 0.00100000005f;
    particle->spin = (s32)(data->spin_phase * 255.0f);
    particle->texture = point_glow_textures_us[0][data->frame];
    if (particle->size <= 159600.0f || data->alpha_step > 0.0f) {
        data->alpha += data->alpha_step;
    }
    if (particle->size <= 159600.0f) {
        if (0.3f < data->alpha) {
            data->alpha_step = -data->alpha_step;
            data->alpha += data->alpha_step;
        } else if (data->alpha < 0.0f) {
            particle_free_us(particle);
            return;
        }
    } else {
        if (0.15f < data->alpha) {
            data->alpha_step = -data->alpha_step;
            data->alpha += data->alpha_step;
        } else if (data->alpha < 0.0f) {
            particle_free_us(particle);
            return;
        }
    }
    particle->color = (particle->color & 0xFFFFFF) + ((s32)(data->alpha * 256.0f) << 24);
    data->camera_pull += (1.0f - data->camera_pull) * 0.174999997f;
    moby_point_position_us(data->moby, data->point, &a);
    vec_sub_ba(&b, D_L01_001E2A40_004690E0, &a);
    vec_set_length_us(&b, &b, data->camera_pull);
    vec_add_ab(&particle->position, &a, &b);
}
/* localdecomp:end func_L01_004690E0 */
