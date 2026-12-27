#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/particle.h"

/* localdecomp:start func_L07_003B7490 */
extern u8 *particle_texture_lists_l07_us[];
/* Throws a burst of 120 flame particles in random directions from above the moby. */
void arena_boss_flame_burst_us(struct Moby *obj) {
    extern void vec_jitter_us(void *, f32);
    extern f32 rand_range_us(f32, f32);
    extern f32 rand_angle_us(void);
    extern void dir_from_angles_us(void *, f32, f32, f32);
    extern s32 rand_int_us(s32, s32);
    extern s32 colour_lerp_us(s32, s32, f32);
    extern s32 rand_below_us(s32);
    extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    vu0_q pos, vel;
    f32 speed, angle, pitch, x, y, z;
    s32 time, color;
    s32 i;
    struct Particle *particle;
    i = 119;
    do {
        pos = *(vu0_q *)&obj->position;
        vec_jitter_us(&pos, 2.0f);
        speed = rand_range_us(0.083333336f, 0.16666667f);
        angle = rand_angle_us();
        pitch = rand_range_us(0.0f, 0.785398006439209f);
        dir_from_angles_us(&vel, speed, angle, pitch);
        vec_jitter_us(&vel, 0.050000004f);
        time = rand_int_us(40, 80);
        color = colour_lerp_us(0x808080, 0xFFFFFF, rand_range_us(0.0f, 1.0f));
        x = rand_range_us(210000.0f, 315000.0f);
        y = rand_range_us(630000.0f, 1050000.0f);
        z = rand_range_us(0.0013888889f, 0.0027777778f);
        particle = particle_spawn_flame(&pos, &vel, time, color, rand_below_us(2) ? 3 : -3, 96, 0, x, y, z, 0);
        if (particle) {
            u8 value = particle_texture_lists_l07_us[0x7C][1];
            particle->blend = 68;
            particle->texture = value;
        }
    } while (--i >= 0);
}
/* localdecomp:end func_L07_003B7490 */
