#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_006455B0 */
typedef struct {
    u8 pad0[0xA0];
    f32 x;
    f32 y;
    f32 floor;
    u8 padAC[0x140 - 0xAC];
    f32 vx;
    f32 vy;
    u8 pad148[0x2C0 - 0x148];
    f32 z;
    u8 pad2C4[0x358 - 0x2C4];
    s32 counter;
} Emit;

extern f32 rand_range_mp_us(f32, f32);
extern f32 func_L39_005B25C8_006455B0(void);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern s32 rand_int_mp_us(s32, s32);
extern s32 rand_below_mp_us(s32);
extern void particle_spawn_falling_us(f32 *, f32 *, s32, s32);

/* Counts up an emitter state and, once the count passes the threshold, spawns a particle at a
 * jittered position ahead of the state's motion with random velocity and life, via
 * `particle_spawn_falling_us`. */
void hero_water_drips_mp_us(Emit *state, int period, int threshold)
{
    f32 position[4];
    f32 velocity[4];
    f32 angle;
    f32 radius;
    int lifetime;
    state->counter++;
    if (threshold < state->counter) {
        position[0] = state->x + rand_range_mp_us(-0.15f, 0.15f) + state->vx * 8.0f;
        position[1] = state->y + rand_range_mp_us(-0.15f, 0.15f) + state->vy * 8.0f;
        position[2] = state->z + 0.1f;
        angle = func_L39_005B25C8_006455B0();
        radius = rand_range_mp_us(0.0f, 0.0500000045f);
        velocity[0] = fast_cos_us(angle) * radius + state->vx * 0.75f;
        velocity[1] = fast_sin_us(angle) * radius + state->vy * 0.75f;
        velocity[2] = rand_range_mp_us(0.0500000045f, 0.108333342f);
        lifetime = rand_int_mp_us(90, 120);
        if (state->z - state->floor < 0.25f)
            particle_spawn_falling_us(position, velocity, 3, lifetime);
        else
            particle_spawn_falling_us(position, velocity, 1, lifetime);
        state->counter = rand_below_mp_us(period);
    }
}
/* localdecomp:end func_L39_006455B0 */
