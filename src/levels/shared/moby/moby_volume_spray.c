#include "common.h"

/* localdecomp:start func_L01_00449BA8 */
#include "vu0.h"

typedef struct {
    vu0_v4 a;
    vu0_v4 b;
} Scratch_00449BA8;
typedef struct { u8 pad0[0x1A0]; u8 *tex; } S_221098_00449BA8;
extern S_221098_00449BA8 D_L01_00221098_00449BA8;
extern s32 func_003C2B88(void *, s32);
extern f32 func_00382538(void);
extern void func_00382760(void *, f32, f32, f32);
extern void func_00382580(void *, f32, f32);
extern s32 func_00382498(s32, s32);
extern s32 func_00382468(s32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CDF8(void *, void *, void *, f32);
extern u8 *func_L01_004713C8_00449BA8(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 func_L01_00447938_00449BA8(void *, s32, void *, void *, f32);

/* Sprays sprite particles from a moby's volumes: one per volume record, or else from up to 8
   random points inside them. Each gets a small random velocity added to drift and a life between
   min_life and max_life (in 60ths). */
void func_L01_00449BA8(void *moby, vu0_v4 *drift, void *mask, s32 colour, s32 min_life, s32 max_life) {
    vu0_v4 a, b, c, d;
    vu0_v4 points[8];
    s32 count;
    s32 n;
    s32 i;
    f32 r1, r2;
    u8 *particle;
    Scratch_00449BA8 *volume;

    count = func_003C2B88(moby, 0);
    if (count) {
        volume = (Scratch_00449BA8 *)0x70000000;
        for (n = 0; n < count; n++, volume++) {
            if (volume->b.w == 0.0f) {
                *(vu0_q *)&a = *(vu0_q *)&volume->a;
                a.w = 1.0f;
                r1 = func_00382538();
                r2 = func_00382538();
                func_00382760(&c, 0.008f, r1, r2);
                vec_add_ab(&c, &c, drift);
                c.z += 0.008f;
                func_00382580(&b, 0.0f, volume->a.w);
                vec_add_ab(&a, &a, &b);
                particle = func_L01_004713C8_00449BA8(&a, &c, (func_00382498(min_life, max_life) * 5 + 2) / 6, colour, func_00382468(10), 0x2F, 0, 63000.00390625f, 105000.0f, 0.0f, 1);
            } else {
                *(vu0_q *)&a = *(vu0_q *)&volume->a;
                *(vu0_q *)&b = *(vu0_q *)&volume->b;
                a.w = 1.0f;
                b.w = 1.0f;
                func_0038CDF8(&c, &a, &b, func_003824E0(0.0f, 1.0f));
                c.x += func_003824E0(-volume->a.w * 0.4f, volume->a.w * 0.4f);
                c.y += func_003824E0(-volume->a.w * 0.4f, volume->a.w * 0.4f);
                c.z += func_003824E0(-volume->a.w * 0.4f, volume->a.w * 0.4f);
                r1 = func_00382538();
                r2 = func_00382538();
                func_00382760(&d, 0.008f, r1, r2);
                vec_add_ab(&d, &d, drift);
                d.z += 0.008f;
                particle = func_L01_004713C8_00449BA8(&c, &d, (func_00382498(min_life, max_life) * 5 + 2) / 6, colour, func_00382468(10), 0x2F, 0, 63000.00390625f, 105000.0f, 0.0f, 1);
            }
            if (particle) {
                particle[3] = 0x48;
                particle[2] = D_L01_00221098_00449BA8.tex[func_00382468(4)];
            }
        }
    } else {
        count = func_L01_00447938_00449BA8(moby, 8, points, mask, 6.0f);
        if (count) {
            for (i = 0; i < count; i++) {
                r1 = func_00382538();
                r2 = func_00382538();
                func_00382760(&a, 0.008f, r1, r2);
                vec_add_ab(&a, &a, drift);
                a.z += 0.008f;
                particle = func_L01_004713C8_00449BA8(&points[i], &a, (func_00382498(min_life, max_life) * 5 + 2) / 6, colour, func_00382468(10), 0x2F, 0, 42000.0f, 84000.0f, 0.0f, 1);
                if (particle) {
                    particle[3] = 0x48;
                    particle[2] = D_L01_00221098_00449BA8.tex[func_00382468(4)];
                }
            }
        }
    }
}
/* localdecomp:end func_L01_00449BA8 */
