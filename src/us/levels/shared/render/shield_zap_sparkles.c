#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/particle.h"
/* localdecomp:start func_L01_00342DB8 */

extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern f32 rand_angle_us(void);
extern void dir_from_angles_us(f32 *out, f32 length, f32 a, f32 b);
extern f32 rand_range_signed_us(f32, f32);
/* The floats are declared among the ints (the registers are the same under EABI: ints and floats
   count separately) because gcc emits the argument moves in prototype order, and retail sets $f13
   before $a2 and $f14 before $t2. */
extern struct Particle *particle_spawn_sparkle(f32 *pos, s32 life, f32 size_end, f32 size, s32 colour, s32 roll,
                             s32 spin, f32 *velocity, f32 z, s32 n);

/*
 * The Shield Charger's zap at the point on the shell toward the enemy: eight pairs of 0x35
 * sparkles, each pair from one f = rand(1, 6): half f shrinking to 0.1 f in the shield's colour,
 * and 0.4 f to 0.04 f in grey 0x7F, spinning opposite ways; both jittered +-0.1, 0.5-6 u/s any
 * way, life 20 frames, render byte +9 0x74.
 */
void shield_zap_sparkles_us(vu0_q *at, s32 colour)
{
    f32 velocity[4];
    f32 pos[4];
    s32 i;
    s32 spin;
    f32 f;
    f32 speed;
    f32 a;
    struct Particle *sparkle;

    for (i = 0; i < 8; i++) {
        f = rand_range_us(1.0f, 6.0f);
        spin = rand_below_us(2);
        /* 1 or -1 */
        if (spin == 0) {
            spin--;
        }
        speed = rand_range_us(0.5f, 6.0f) * 0.0166666675f;
        a = rand_angle_us();
        dir_from_angles_us(velocity, speed, a, rand_angle_us());
        *(vu0_q *)pos = *at;
        pos[0] += rand_range_signed_us(0.0f, 0.1f);
        pos[1] += rand_range_signed_us(0.0f, 0.1f);
        pos[2] += rand_range_signed_us(0.0f, 0.1f);
        sparkle = particle_spawn_sparkle(pos, 20, f * 0.1f, f, colour | 0x7F000000, 0, spin, velocity, 0.0f, 1);
        if (sparkle != 0) {
            sparkle->draw_range = 0x74;
        }
        sparkle = particle_spawn_sparkle(pos, 20, f * 0.04f, f * 0.4f, 0x7F7F7F7F, 1, -spin, velocity, 0.0f, 1);
        if (sparkle != 0) {
            sparkle->draw_range = 0x74;
        }
    }
}
/* localdecomp:end func_L01_00342DB8 */
