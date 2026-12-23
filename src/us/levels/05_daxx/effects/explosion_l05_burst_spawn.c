#include "common.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L05_003AFC08 (src/levels/05_daxx/L05_003AFC08.c) */
#include "vu0.h"

/* localdecomp:start func_L05_003ADCF0 */
/* `daxx_explosion_burst_spawn`: from the staged near miss. func_L01_0032FE90 takes its float second and
   `particle_spawn_spinning_sprite` its int after the three floats (the order of the argument moves); the fabs
   is include/vu0.h's fabs_asm, which retail's abs.s after func_003886E8 is scheduled as. */
extern void func_0037E2F0(void *, f32, f32);
extern s32 func_0037E1D8(s32);
extern s32 func_0037E208(s32, s32);
extern f32 func_0037E250(f32, f32);
extern void func_003886E8(void *, void *, f32);
extern void fire_burst_spawn(void *, void *, s32, s32, s32, s32, void *, s32, f32, f32, f32);
extern u8 *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern void func_L01_0032FE90(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 particle_texture_lists_l05_us[];
__asm__(".extern D_L05_002207D8, 16");

/* Spawns a burst of explosion effects at p scaled by x: a shock particle, an optional flash by
 * chance of 1 in cnt, and n pairs of random-direction debris particles in two sizes. */
void daxx_explosion_burst_spawn(f32 x, u8 *p, s32 n, u8 *a, s32 cnt) {
    u8 loc[0x10];
    u8 *r;
    s32 k;
    f32 f22, f21, f20, f23, t;
    s32 v;

    func_0037E2F0(loc, 0.016666668f, 0.033333335f);
    fire_burst_spawn(p, loc, 60, 7, 5, n, a, 0, -1e+05f, x * 3.5f, -5.0f);
    if (cnt > 0) {
        if (func_0037E1D8(cnt) == 0) {
            func_L01_0032FE90(p, x, 0, 2, 2, 2, 1, 2, 1, 0.0f, 0.0f, 0.0f,
                0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        }
    }
    if (n > 0) {
        u8 *tb = particle_texture_lists_l05_us;
        cnt = n;
        v = 0xF2;
        do {
            func_0037E2F0(loc, 0.016666668f, 0.033333335f);
            k = func_0037E208(-2, 2);
            f22 = x * 3.0f;
            t = func_0037E250(-6.0f, -10.0f);
            f23 = f22 * 2.1e+05f;
            r = particle_spawn_spinning_sprite(p, loc, 60, k, 0x7F407FFF, 0x407FFF, f23, f23, t, 0);
            if (r != 0) {
                r[9] = (u8)v;
                r[2] = ((u8 *)*(u8 **)(tb + 0x184))[3];
            }
            func_003886E8(loc, loc, 2.0f);
            *(f32 *)(loc + 8) = fabs_asm(*(f32 *)(loc + 8));
            k = func_0037E208(-2, 2);
            f21 = (f22 * 0.4f) * 2.1e+05f;
            f20 = (f22 * 0.04f) * 2.1e+05f;
            t = func_0037E250(24.0f, 4e+01f);
            r = particle_spawn_spinning_sprite(p, loc, 60, k, 0x7F0048FF, 0x48FF, f21, f20, t, 0);
            if (r != 0) {
                r[9] = (u8)v;
                r[2] = ((u8 *)*(u8 **)(tb + 0x184))[3];
            }
            cnt--;
        } while (cnt != 0);
    }
}
/* localdecomp:end func_L05_003ADCF0 */
