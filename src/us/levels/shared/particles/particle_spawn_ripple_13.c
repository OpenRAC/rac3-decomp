#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005CA760 */
extern Particle *func_003CD108_005CA760(s32);
extern s32 rand_below_mp_us(s32);
extern f32 func_L39_005B25C8_005CA760(void);
extern f32 rand_range_mp_us(f32, f32);
extern f32 func_0038D098_005CA760(f32);
extern f32 func_0038D0B0_005CA760(f32);
extern s32 mp_rand_us(void);
extern u8 *ripple_textures_mp_us[];

/* Allocates a particle (class 0x2D) at the position with the given colour (or a random-alpha grey
 * when -1), a size scaled by length and a small random 2D drift, and returns it (or 0). */
Particle *particle_spawn_ripple_mp_us(vu0_v4 *position, s32 a1, s32 color, f32 length, f32 f13) {
    Particle *particle = func_003CD108_005CA760(0x2D);
    RippleData *data;
    f32 angle, mag;
    s32 c;
    if (particle) {
        particle->position = *position;
        if (color == -1) {
            c = ((rand_below_mp_us(6) + 0x14) << 24) | 0x808080;
        } else {
            c = color;
        }
        particle->color = c;
        particle->draw_range = 0x21;
        data = &particle->data.ripple;
        particle->blend = 0x48;
        particle->shape = 1;
        particle->texture = *ripple_textures_mp_us[0];
        particle->spin = mp_rand_us();
        particle->timer = 4;
        particle->size = length * 210000.0f;
        angle = func_L39_005B25C8_005CA760();
        mag = rand_range_mp_us(0.0015f, 0.0025f);
        particle->data.ripple.velocity.x = func_0038D098_005CA760(angle) * mag;
        data->velocity.y = func_0038D0B0_005CA760(angle) * mag;
        data->surface_height = a1;
        data->growth = f13;
        data->velocity.z = 0;
    }
    return particle;
}
/* localdecomp:end func_L39_005CA760 */
