#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

#include "vu0.h"
#include "structs/hero.h"

/* localdecomp:start func_L01_00466DB8 */
void particle_update_rising_fade_us(Particle *particle)
{
    extern void particle_free_us(Particle *);
    RisingFadeData *data = &particle->data.rising_fade;
    s32 time, life;
    f32 factor, r, g, b, total;
    u8 blue, green, red, alpha;
    ++particle->timer;
    time = particle->timer;
    life = data->total_life;
    if (time > life) {
        particle_free_us(particle);
        return;
    }
    total = life;
    factor = (f32)time / total;
    factor = 1.0f - factor;
    g = data->rgba[0] + -0.001f * factor;
    b = data->rgba[1] + -0.0011f * factor;
    r = data->rgba[2] + -0.00111f * factor;
    red = r;
    green = g;
    blue = b;
    if (time < 30) {
        factor = (f32)time / 30.0f;
        alpha = data->rgba[3] * factor;
    } else {
        factor = (f32)(time - 30) / (f32)(life - 30);
        factor = 1.0f - factor;
        alpha = data->rgba[3] * factor;
    }
    particle->color = (alpha << 24) | (red << 16) | (blue << 8) | green;
    particle->spin++;
    vec_add_ab(&particle->position, &particle->position, &data->velocity);
    data->velocity.z += 0.0005f;
}
/* localdecomp:end func_L01_00466DB8 */
