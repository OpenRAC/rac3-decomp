#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L05_003AFC08 */
/* func_L05_003AFC08: from the staged near miss. func_L01_003303B8 takes its float second and
   func_L01_00475C60 its int after the three floats (the order of the argument moves); the fabs
   is include/vu0.h's fabs_asm, which retail's abs.s after func_0038CE20 is scheduled as. */
extern void func_00382580(void *, f32, f32);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_003D8E60(void *, void *, s32, s32, s32, s32, void *, s32, f32, f32, f32);
extern u8 *func_L01_00475C60(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern void func_L01_003303B8(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 D_L05_00220758[];
__asm__(".extern D_L05_00220758, 16");

void func_L05_003AFC08(f32 scale, u8 *position, s32 count, u8 *flame_size, s32 cnt) {
    u8 velocity[0x10];
    u8 *particle;
    s32 spin;
    f32 size, f21, f20, f23, t;
    s32 v;

    /* Fire burst at p: a shared flame effect, sometimes (1 in cnt) an explosion, then n pairs of
       spinning orange and red sprites. */
    func_00382580(velocity, 0.020000001f, 0.040000003f);
    func_L01_003D8E60(position, velocity, 60, 7, 5, count, flame_size, 0, -1e+05f, scale * 3.5f, -5.0f);
    if (cnt > 0) {
        if (func_00382468(cnt) == 0) {
            func_L01_003303B8(position, scale, 0, 2, 2, 2, 1, 2, 1, 0.0f, 0.0f, 0.0f,
                0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        }
    }
    if (count > 0) {
        u8 *texture_table = D_L05_00220758;
        /* cnt is reused as the loop counter. */
        cnt = count;
        v = 0xF2;
        do {
            func_00382580(velocity, 0.020000001f, 0.040000003f);
            spin = func_00382498(-2, 2);
            size = scale * 3.0f;
            t = func_003824E0(-6.0f, -10.0f);
            f23 = size * 2.1e+05f;
            particle = func_L01_00475C60(position, velocity, 50, spin, 0x7F407FFF, 0x407FFF, f23, f23, t, 0);
            if (particle != 0) {
                particle[9] = (u8)v;
                particle[2] = ((u8 *)*(u8 **)(texture_table + 0x184))[3];
            }
            func_0038CE20(velocity, velocity, 2.0f);
            *(f32 *)(velocity + 8) = fabs_asm(*(f32 *)(velocity + 8));
            spin = func_00382498(-2, 2);
            f21 = (size * 0.4f) * 2.1e+05f;
            f20 = (size * 0.04f) * 2.1e+05f;
            t = func_003824E0(24.0f, 4e+01f);
            particle = func_L01_00475C60(position, velocity, 50, spin, 0x7F0048FF, 0x48FF, f21, f20, t, 0);
            if (particle != 0) {
                particle[9] = (u8)v;
                particle[2] = ((u8 *)*(u8 **)(texture_table + 0x184))[3];
            }
            cnt--;
        } while (cnt != 0);
    }
}
/* localdecomp:end func_L05_003AFC08 */
