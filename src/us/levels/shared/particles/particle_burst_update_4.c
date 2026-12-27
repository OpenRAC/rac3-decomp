#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

#include "vu0.h"
extern void vec_scale_us(void *, void *, f32);
extern void vec_copy_unless_flag(void *, void *);
extern s32 timer_tick_short_us(s16 *);
extern int timer_tick_short_us(s16 *);
extern f32 fast_sin_us(f32);

/* localdecomp:start func_L01_0046E860 */

extern f32 camera_position_z_us[];
extern s32 ambient_particle_count_us;
extern s32 D_L01_001E0334_0046E860;
__asm__(".extern D_L01_001E0334_0046E860, 4");
extern f32 ambient_particle_wind_us;
__asm__(".extern D_L01_001E0340, 16");
extern s32 D_L01_001DFBC0_0046E860;
extern vu0_v4 D_L01_001E2A70;
extern void particle_free_us(Particle *);

/* Update of particle type 0x68, a drifting ambient particle: fades in, and fades out once it is 7
   below the camera or its optional timer ends, then frees itself and lowers a shared count.
   Without the timer it also sways. */
void particle_ambient_drift_update_us(Particle *particle)
{
    AmbientData *data;
    vu0_v4 tmp;
    s32 n;
    s32 w;
    f32 d;

    data = &particle->data.ambient;
    d = particle->position.z - camera_position_z_us[0];
    if (d < -7.0f || (data->timed != 0 && timer_tick_short_us(&particle->timer) != 0)) {
        n = data->max_alpha - 1;
        data->max_alpha = n;
        if (n <= 0) {
            particle_free_us(particle);
            D_L01_001E0334_0046E860 = ambient_particle_count_us - 1;
            return;
        }
        particle->color = (particle->color & 0xFFFFFF) + (n << 24);
    } else {
        w = particle->color;
        if ((w >> 24) < data->max_alpha) {
            particle->color = w + 0x1000000;
        }
    }
    if (((s32)particle & 0x80) == 0) {
        particle->spin = particle->spin + 2;
    } else {
        particle->spin = particle->spin - 2;
    }
    vec_add_ba(&particle->position, &particle->position, &data->velocity);
    vec_add_ab(&particle->position, &particle->position, &ambient_particle_wind_us);
    vec_copy_unless_flag(&particle->position, &particle->position);
    if (data->timed == 0) {
        d = fast_sin_us((f32)(D_L01_001DFBC0_0046E860 & (particle->timer - 1)) / (f32)particle->timer * 6.2831855f);
        vec_scale_us(&tmp, &D_L01_001E2A70, d * 0.016666668f);
        vec_add_ba(&particle->position, &tmp, &particle->position);
    }
}
/* localdecomp:end func_L01_0046E860 */
