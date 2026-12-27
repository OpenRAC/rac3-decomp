#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/particle.h"

#include "vu0.h"
extern u32 colour_from_floats(f32 r, f32 g, f32 b, f32 a);

/* localdecomp:start func_L01_00464E10 */

/* It is freed when the moby is gone or the alpha runs out. */
void particle_update_moby_fading_glow_us(Particle *particle) {
    extern void particle_free_us(Particle *);
    extern u32 colour_from_floats(f32 r, f32 g, f32 b, f32 a);
    f32 alpha_step;
    f32 red;
    f32 green;
    f32 blue;
    f32 spin_phase;
    f32 alpha;
    f32 temp_f3;
    MobyFadingGlowData *data;
    struct Moby *moby;

    if (particle != 0) {
        moby = (particle->data.moby_fading_glow.moby);
        data = &particle->data.moby_fading_glow;
        if ((moby == 0) || (((moby->state) & 0xF0) == 0xF0) || ((*(vu0_q *)&particle->position) = (vu0_q) (*(vu0_q *)&moby->position), temp_f3 = (data->alpha_step), alpha = (data->alpha) + temp_f3, (data->alpha) = alpha, (alpha < 0.0f))) {
            particle_free_us(particle);
            return;
        }
        if (alpha > 0.6f) {
            alpha_step = -temp_f3;
            (data->alpha_step) = alpha_step;
            (data->alpha) = (f32) (alpha + alpha_step);
        }
        red = (data->red) + -0.0174f;
        (data->red) = red;
        if (red < 0.0f) {
            (data->red) = 0.0f;
        }
        green = (data->green) + -0.01446f;
        (data->green) = green;
        if (green < 0.0f) {
            (data->green) = 0.0f;
        }
        blue = (data->blue) + -0.0015f;
        (data->blue) = blue;
        if (blue < 0.0f) {
            (data->blue) = 0.0f;
        }
        (particle->color) = colour_from_floats((data->red), (data->green), (data->blue), (data->alpha));
        spin_phase = (data->spin_phase) + 0.0011f;
        (data->spin_phase) = spin_phase;
        if (spin_phase > 1.0f) {
            (data->spin_phase) = (f32) (spin_phase - 1.0f);
        }
        (particle->spin) = (s8) (s32) ((data->spin_phase) * 255.0f);
        (particle->size) = (f32) (((particle->data.moby_fading_glow.moby->scale) * 100000.0f * 30.0f) + 50000.0f);
    }
}
/* localdecomp:end func_L01_00464E10 */
