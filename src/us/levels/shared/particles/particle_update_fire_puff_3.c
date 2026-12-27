#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/particle.h"

#include "vu0.h"
extern s32 timer_tick_short_us(s16 *);

/* localdecomp:start func_L01_00462CD8 */
void particle_update_homing_flicker_us(Particle *particle)
{
    extern f32 fast_sin_us(f32);
    extern f32 fast_cos_us(f32);
    extern void vec4_transform_us(void *, void *, void *);
    extern void moby_point_position_us(void *, s32, void *);
    extern void vec_set_length_us(void *, void *, f32);
    extern f32 angle_add_us(f32, f32);
    extern f32 vec_local_axis_offset(void *, void *, void *, s32);
    extern s32 timer_tick_short_us(s16 *);
    extern void particle_free_us(Particle *);
    vu0_v4 target, local, delta;
    vu0_q matrix[4];
    HomingFlickerData *data = &particle->data.homing_flicker;
    f32 f;
    if (data->radius != 0.0f) {
        vu0_v4 *source = data->axes;
        vu0_v4 *position = &particle->position;
        matrix[0] = *(vu0_q *)&source[0];
        matrix[1] = *(vu0_q *)&source[1];
        matrix[2] = *(vu0_q *)&source[2];
        local.y = fast_sin_us(data->angle) * data->radius;
        local.z = fast_cos_us(data->angle) * data->radius;
        local.x = 0.0f;
        local.w = 0.0f;
        vec4_transform_us(&delta, &local, matrix);
        vec_sub_ba(position, position, &delta);
        data->speed += 0.060010001f;
        moby_point_position_us(data->moby, 0, &target);
        vec_sub_ab(&local, &target, position);
        vec_set_length_us(&local, &local, data->speed);
        vec_add_ba(position, position, &local);
        data->angle = angle_add_us(data->angle, 0.5235988f);
        data->radius *= 0.9f;
        local.y = fast_sin_us(data->angle) * data->radius;
        local.z = fast_cos_us(data->angle) * data->radius;
        local.x = 0.0f;
        local.w = 0.0f;
        vec4_transform_us(&delta, &local, matrix);
        vec_add_ab(position, position, &delta);
        if (vec_local_axis_offset(&target, &data->moby->matrix[0].x, position, 1) > 0.0f) {
            particle_free_us(particle);
            return;
        }
    }
    data->alpha += data->alpha_step * 0.011f;
    if (data->alpha <= 0.0f || timer_tick_short_us(&particle->timer)) {
        particle_free_us(particle);
    } else {
        f = data->alpha;
        if (f >= 1.0f) {
            f32 step = -data->alpha_step;
            data->alpha_step = step;
            data->alpha = f + step * 0.011f;
        }
        particle->size += -2940.0f;
        particle->color = (particle->color & 0xFFFFFF) | ((s32)(data->alpha * 255.0f) << 24);
        data->spin_phase += 0.006f;
        if (data->spin_phase > 1.0f) data->spin_phase -= 1.0f;
        particle->spin = (s32)(data->spin_phase * 255.0f);
    }
}
/* localdecomp:end func_L01_00462CD8 */
