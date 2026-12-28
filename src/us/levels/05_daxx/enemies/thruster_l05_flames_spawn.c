#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `thruster_l05_flames_spawn` in
 * src/levels/05_daxx/enemies/orbit_boss_beams_draw.c. Constants changed from PAL to NTSC-U: 0.02
 * -> 0.0166667.
 */
extern s32 func_00382468(s32);
extern f32 angle_add_us(f32, f32);
extern void thruster_l05_flames_spawn_us(u8 *, f32, f32);

/* localdecomp:start func_L05_003B0598 */
extern s32 func_00382498(s32, s32);
extern f32 rand_range_us(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern void particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Spawns 4 to 8 flame particles from the given moby, each with a random speed, direction rotated
 * around a base angle, random life and a random sign, scaled by the size argument. */
void thruster_l05_flames_spawn_us(u8 *p, f32 a, f32 b) {
    f32 v[4];
    s32 n;
    s32 n2;
    s32 sg;
    f32 s1;
    f32 t2;
    f32 t3;
    f32 t4;
    f32 t5;

    s32 r;
    r = func_00382498(4, 8);
    if (r > 0) {
        n = r;
        do {
            n--;
            s1 = rand_range_us(15.0f, 20.0f) * NTSC_FRAME_TIME;
            t2 = rand_range_us(-DEG_TO_RAD(30.0f), DEG_TO_RAD(30.0f));
            t3 = angle_add_us(a, t2);
            t4 = rand_range_us(-DEG_TO_RAD(30.0f), DEG_TO_RAD(30.0f));
            func_00382760(v, s1, t3, t4);
            t5 = rand_range_us(2.5f, 3.0f) * b;
            n2 = func_00382498(4, 10);
            sg = func_00382468(2) != 0 ? 1 : -1;
            particle_spawn_flame(p, v, n2, 0x204080, sg, 110, 32, 0, t5 * 210000.0f, t5 * 0.75f * 210000.0f, 0.0f);
        } while (n != 0);
    }
}
/* localdecomp:end func_L05_003B0598 */
