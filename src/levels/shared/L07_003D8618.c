#include "common.h"

/* localdecomp:start func_L07_003D8618 */
#include "vu0.h"

extern void func_00382580(void *, f32, f32);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_003D8E60(f32, f32, void *, void *, s32, s32, s32, s32, s32, s32, f32);
extern u8 *func_L01_00475C60(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern void func_L01_003303B8(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 D_L07_001DE8D0;
__asm__(".extern D_L07_001DE8D0, 4");
extern s32 D_L07_001DE8D4;
__asm__(".extern D_L07_001DE8D4, 4");
extern f32 D_L07_001DE8D8;
__asm__(".extern D_L07_001DE8D8, 4");
extern f32 D_L07_001DE8DC;
__asm__(".extern D_L07_001DE8DC, 4");
extern f32 D_L07_001DE8E0;
__asm__(".extern D_L07_001DE8E0, 4");
extern s32 D_L07_001DE8E4;
__asm__(".extern D_L07_001DE8E4, 4");
extern f32 D_L07_001DE8E8;
__asm__(".extern D_L07_001DE8E8, 4");
extern f32 D_L07_001DE8EC;
__asm__(".extern D_L07_001DE8EC, 4");
extern u8 D_L07_0021EC98[];

/* Emits a burst at p: one glow effect, with a 1 in cnt chance of an explosion, and n pairs of
   spinning sparks. x scales the sizes. */
void func_L07_003D8618(f32 scale, void *pos, s32 count, s32 a, s32 explosion_odds) {
    u8 velocity[0x10];
    u8 *particle;

    func_00382580(velocity, D_L07_001DE8D0 * 0.5f * 0.020000001f, D_L07_001DE8D0 * 0.020000001f);
    func_L01_003D8E60(-1e+05f, scale * 3.5f, pos, velocity, D_L07_001DE8D4, 7, 5, count, a, 0, -5.0f);
    if (explosion_odds > 0) {
        if (func_00382468(explosion_odds) == 0) {
            func_L01_003303B8(pos, scale, 0, 2, 2, 2, 1, 2, 1, 0.0f, 0.0f, 0.0f,
                0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        }
    }
    if (count > 0) {
        u8 *textures = D_L07_0021EC98;
        do {
            func_00382580(velocity, D_L07_001DE8D8 * 0.5f * 0.020000001f, D_L07_001DE8D8 * 0.020000001f);
            {
                s32 k = (D_L07_001DE8E4 * 5 + 2) / 6;
                s32 j = func_00382498(-2, 2);
                f32 s = D_L07_001DE8E0 * scale * 210000.0f;
                f32 t = func_003824E0(D_L07_001DE8E8 * 0.6f, D_L07_001DE8E8);
                particle = func_L01_00475C60(pos, velocity, k, j, 0x7F407FFF, 0x407FFF, s, s, t, 0);
            }
            if (particle != 0) {
                particle[9] = 0xF2;
                particle[2] = (*(u8 **)(textures + 0x184))[3];
            }
            func_0038CE20(velocity, velocity, D_L07_001DE8DC);
            *(f32 *)(velocity + 8) = fabs_asm(*(f32 *)(velocity + 8));
            {
                s32 k = (D_L07_001DE8E4 * 5 + 2) / 6;
                s32 j = func_00382498(-2, 2);
                f32 u = D_L07_001DE8E0 * scale;
                f32 s0 = u * 0.4f * 210000.0f;
                f32 s1 = u * 0.04f * 210000.0f;
                f32 t = func_003824E0(D_L07_001DE8EC * 0.6f, D_L07_001DE8EC);
                particle = func_L01_00475C60(pos, velocity, k, j, 0x7F0048FF, 0x48FF, s0, s1, t, 0);
            }
            if (particle != 0) {
                particle[9] = 0xF2;
                particle[2] = (*(u8 **)(textures + 0x184))[3];
            }
            count--;
        } while (count != 0);
    }
}
/* localdecomp:end func_L07_003D8618 */

/* localdecomp:start func_L07_003D89A8 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_003D89A8;

extern s32 func_0038DC20(void *, f32);
extern void func_00382580(void *, f32, f32);
extern void func_L07_003D8618(f32, void *, s32, s32, s32);
extern s32 D_L07_001DE8F0;
__asm__(".extern D_L07_001DE8F0, 4");

/* If a sphere at the moby is in view, scatters D_L07_001DE8F0 bursts around a random point near
   it. height raises that point, spread scatters it, jitter scatters the bursts and size sets how
   big they are. */
void func_L07_003D89A8(f32 height, f32 spread, f32 jitter, f32 size, u8 *moby, s32 n, s32 col, s32 cnt) {
    V4_003D89A8 sphere;
    V4_003D89A8 centre;
    V4_003D89A8 burst_pos;
    f32 f;
    s32 i;

    col = (col == 0x1FF) ? 0xFF : col;
    sphere = *(V4_003D89A8 *)(moby + 0x10);
    sphere.w = size + size;
    f = 128.0f;
    if (col > 0x80) {
        f = (f32)col;
    }
    if (func_0038DC20(&sphere, f) >= 0) {
        func_00382580(&centre, spread * 0.8f, spread * 1.2f);
        centre.z += height;
        vec_add_ba(&centre, &centre, moby + 0x10);
        for (i = 0; i < D_L07_001DE8F0; i++) {
            func_00382580(&burst_pos, jitter * 0.75f, jitter * 1.25f);
            vec_add_ab(&burst_pos, &centre, &burst_pos);
            func_L07_003D8618(size * 0.75f, &burst_pos, n, col, cnt);
        }
    }
}
/* localdecomp:end func_L07_003D89A8 */
