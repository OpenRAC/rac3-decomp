#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
#include "common.h"
#include "structs/shared_particles_records.h"
#include "structs/particles_types.h"
/* localdecomp:start func_L01_0046F548 */
#include "vu0.h"


/* Update of particle type 0x6C: moves it by its acceleration direction and its eased velocity,
   spins it and blends color and size. In mode 0 it goes from color 0x103080 to its own color;
   when that life ends it runs 20 more frames in mode 1, fading out, and is then freed. */
void particle_update_fire_smoke_us(Particle *particle) {
    extern void func_L01_004C6EC8_0046F548(void *, void *);
    extern s32 colour_lerp_us(s32, s32, f32);
    extern f32 float_squared(f32);
    extern void vec_scale_us(void *, void *, f32);
    extern void vec_set_length_us(void *, void *, f32);
    extern s32 timer_tick_short_us(void *);
    extern void particle_free_us(Particle *);
    vu0_v4 movement, accel, velocity, impulse;
    FireSmokeData *data = &particle->data.fire_smoke;
    s32 extra = (s32)particle + 0x30;
    s32 rgb, alpha, mode, spin;
    f32 scale0, scale1, base0, base1, size0, size1, speed, t, applied;
    accel.w = 0.0f;
    accel.x = particle->data.fire_smoke.drift[0];
    accel.y = data->drift[1];
    accel.z = data->drift[2];
    velocity.x = *(f32 *)&((ParticleUpdateFireSmokeVelocityDataView *)extra)->unk_00;
    velocity.y = ((struct ParticleUpdateFireSmokeExtra *)extra)->unk_04;
    velocity.z = ((struct ParticleUpdateFireSmokeExtra *)extra)->unk_08;
    velocity.w = 0.0f;
    base0 = (f32)data->start_size * 0.0078125f;
    base1 = (f32)data->end_size * 0.0078125f;
    scale0 = (f32)data->start_speed * 0.0078125f;
    scale1 = (f32)data->end_speed * 0.0078125f;
    rgb = data->gray_and_alpha & 15;
    rgb = rgb | ((rgb << 16) | (rgb << 8));
    alpha = (data->gray_and_alpha >> 4) | 0x70;
    spin = data->state_and_spin >> 4;
    mode = data->state_and_spin & 15;
    speed = (f32)data->drift_scale * 0.0078125f;
    size0 = base0 * 210000.0f;
    size1 = base1 * 210000.0f;

    func_L01_004C6EC8_0046F548(&particle->position, &particle->position);
    t = 1.0f - (f32)particle->timer / (f32)data->total_life;
    if (mode == 0) {
        particle->color = colour_lerp_us(0x103080, rgb, t) | (alpha << 24);
        particle->size = size0 + (size1 - size0) * t;
        applied = scale0 + (scale1 - scale0) * t;
        vec_scale_us(&movement, &velocity, speed * float_squared(t));
    } else {
        f32 fade = float_squared(t);
        applied = scale1;
        particle->color = rgb | ((s32)((f32)alpha - (f32)alpha * fade) << 24);
        vec_scale_us(&movement, &velocity, speed);
    }
    vec_set_length_us(&impulse, &accel, applied);
    vec_add_ba(&particle->position, &particle->position, &impulse);
    vec_add_ab(&particle->position, &movement, &particle->position);
    particle->spin += spin;
    if (timer_tick_short_us(&particle->timer)) {
        if (mode == 0) {
            data->total_life = 20;
            data->state_and_spin |= 1;
            particle->timer = 20;
        } else particle_free_us(particle);
    }
}
/* localdecomp:end func_L01_0046F548 */
