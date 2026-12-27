#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/hero_types.h"

typedef unsigned long u64l;


typedef struct {
    u8 pad0[0x80];
    f32 x;
    f32 y;
    u8 pad88[0x110 - 0x88];
    f32 vx;
    f32 vy;
    u8 pad118[0x350 - 0x118];
    f32 z;
    u8 pad354[0x9C6 - 0x354];
    s16 counter;
    u8 pad9C8[0x2848 - 0x9C8];
    f32 amount;
} HeroWaterDrops;

void func_L01_004E0160(JointSpringBytes *);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 rand_range_us(f32, f32);
/* localdecomp:start func_L01_004E1C58 */
extern struct Hero D_001A4BE0_004E5A20;
extern f32 rand_angle_us(void);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern void particle_spawn_falling_us(f32 *, f32 *, s32, s32);

/* Counts up the hero's emitter counter and, once it passes the threshold, spawns a particle at a
 * random offset ahead of the hero with random velocity and lifetime, then rerolls the counter below
 * period. */
void hero_water_drops_us(int period, int threshold)
{
    HeroWaterDrops *state = &D_001A4BE0_004E5A20;
    f32 position[4];
    f32 velocity[4];
    f32 angle;
    f32 radius;
    int lifetime;
    state->counter++;
    if (threshold < state->counter) {
        position[0] = state->x + rand_range_us(-0.15f, 0.15f) + state->vx * 8.0f;
        position[1] = state->y + rand_range_us(-0.15f, 0.15f) + state->vy * 8.0f;
        position[2] = state->z + 0.1f;
        angle = rand_angle_us();
        radius = rand_range_us(0.0f, 0.0500000045f);
        velocity[0] = fast_cos_us(angle) * radius + state->vx * 0.75f;
        velocity[1] = fast_sin_us(angle) * radius + state->vy * 0.75f;
        velocity[2] = rand_range_us(0.0500000045f,0.108333342f);
        lifetime = rand_int_us(90, 120);
        if (state->amount < 0.25f)
            particle_spawn_falling_us(position, velocity, 3, lifetime);
        else
            particle_spawn_falling_us(position, velocity, 1, lifetime);
        D_001A4BE0_004E5A20.spray_count = rand_below_us(period);
    }
}
/* localdecomp:end func_L01_004E1C58 */
