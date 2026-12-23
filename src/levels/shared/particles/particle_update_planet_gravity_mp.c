#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005D2720 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_005D2720;
typedef struct {
    f32 vx;
    f32 vy;
    f32 vz;
    f32 gravity;
    f32 size_step;
    u8 alpha_step;
    u8 spin;
} PlanetGravityParticleData;
extern s32 timer_tick_short(u8 *);
extern void particle_free(u8 *);
extern void vec_set_length(void *, void *, f32);
extern void vec_copy_unless_flag_mp(void *, void *);
extern void gravity_up_mp(s32, void *, void *);
extern s32 non_flat_gravity_mp;
__asm__(".extern D_L39_002429BC, 16");

/* Updates a type 97 particle: steps its alpha, moves it by its velocity, pulls that velocity
   down (along the planet's up where gravity is not along z), and advances its roll and size.
   Frees it when its lifetime ends. */
void particle_update_planet_gravity_mp(u8 *particle) {
    PlanetGravityParticleData *data;
    V4_005D2720 velocity;
    V4_005D2720 up;
    s32 color;
    if (timer_tick_short(particle + 10) != 0) {
        particle_free(particle);
        return;
    }
    data = (PlanetGravityParticleData *)(particle + 32);
    color = *(s32 *)(particle + 4);
    *(s32 *)(particle + 4) = (color & 0xFFFFFF) | (((color >> 24) + data->alpha_step) << 24);
    velocity.x = data->vx;
    velocity.w = 0.0f;
    velocity.y = data->vy;
    velocity.z = data->vz;
    vec_add_ab(particle + 0x10, particle + 0x10, &velocity);
    vec_copy_unless_flag_mp(particle + 0x10, particle + 0x10);
    if (non_flat_gravity_mp == 0) {
        data->vz = data->vz - data->gravity;
    } else {
        gravity_up_mp(0, particle + 0x10, &up);
        vec_set_length(&up, &up, -data->gravity);
        vec_add_ab(particle + 0x10, particle + 0x10, &up);
    }
    particle[8] += data->spin;
    *(f32 *)(particle + 12) += data->size_step;
}
/* localdecomp:end func_L39_005D2720 */
