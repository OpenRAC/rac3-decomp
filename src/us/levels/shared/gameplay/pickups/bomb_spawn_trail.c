#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "common.h"

#include "vu0.h"
/* localdecomp:start func_L01_002FB318 */
extern s32 D_L01_001DFBC0_002FB318;
/* Every 8 frames, spawns one trail particle behind a flying bomb, with jittered velocity, random
   colors and random fade times. */
void bomb_spawn_trail_us(struct Moby *moby) {
    extern void vec_scale_us(f32 *, struct BombVars *, f32);
    extern void vec_random_direction_length(f32 *, f32, f32);
    extern f32 rand_range_us(f32, f32);
    extern u32 colour_lerp_us(u32, u32, f32);
    extern void offset_down_gravity_us(u8 *, f32 *, f32 *, f32);
    extern void particle_spawn_three_phase_us(u8 *, f32 *, f32 *, u32, u32, s32, s32, s32, s32);
    f32 velocity[4] __attribute__((aligned(16)));
    f32 sphere[4] __attribute__((aligned(16)));
    f32 jitter[4] __attribute__((aligned(16)));
    struct BombVars *vars = moby->pvar;
    s32 i;
    u32 start, end;
    s32 a, b, c;
    if ((D_L01_001DFBC0_002FB318 & 7) != 0) return;
    {
    f32 *jitter_p = jitter;
    f32 *velocity_p = velocity;
    f32 *sphere_p = sphere;
    for (i = 0; i >= 0; i--) {
        vec_scale_us(velocity, vars, 0.5f);
        vec_random_direction_length(jitter_p, 0.0f, (1.0f / 60.0f));
        vec_add_ab(velocity, jitter, velocity);
        qzero(sphere);
        velocity[3] = rand_range_us(0.25f, 0.15f);
        sphere[3] = rand_range_us(0.15f, 0.05f);
        start = colour_lerp_us(0x804080FF, 0x8040FFFF, rand_range_us(0.0f, 1.0f));
        end = colour_lerp_us(0x80104040, 0x80002080, rand_range_us(0.0f, 1.0f));
        a = (s32)(rand_range_us(0.0f, 1.0f) + 1.0f);
        b = (s32)((rand_range_us(-0.5f, 0.5f) + 1.0f) * 30.0f);
        c = (s32)((rand_range_us(-0.5f, 0.5f) + 1.0f) * 10.0f);
        offset_down_gravity_us(&moby->position, sphere_p, sphere_p, (f32)b * 0.0011111111f);
        particle_spawn_three_phase_us(&moby->position, velocity_p, sphere_p, start, end, a, b, c, 0x10019);
    }
    }
}
/* localdecomp:end func_L01_002FB318 */
