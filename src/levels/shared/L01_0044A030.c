#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_v4 a;
    vu0_v4 b;
} Scratch_0044A030;
extern s32 func_003C2B88(void *, s32);
extern f32 func_00382538(void);
extern void func_00382760(void *, f32, f32, f32);
extern void func_00382580(void *, f32, f32);
extern s32 func_00382498(s32, s32);
extern s32 func_00382468(s32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CDF8(void *, void *, void *, f32);
extern u8 *func_L01_004713C8_0044A030(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 func_L01_00447938_0044A030(void *, s32, void *, void *, f32);

/* localdecomp:start func_L01_0044A030 */
extern u8 *D_L01_00221098_0044A030[];

/* Sprays sprite particles from a moby's volumes like func_L01_00449BA8, with the texture picked
   by index and offset, the random speed scaled by strength, and type as the blend mode (0 picks
   one at random). */
void func_L01_0044A030(void *moby, vu0_v4 *drift, void *mask, s32 colour, s32 min_life, s32 max_life, s32 texture_list, s32 texture_slot, f32 strength, s32 type) {
    vu0_v4 a, b, c, d;
    vu0_v4 points[8];
    s32 count;
    s32 n, i;
    f32 r1, r2;
    u8 *particle;
    Scratch_0044A030 *volume;

    count = func_003C2B88(moby, 0);
    if (count) {
        volume = (Scratch_0044A030 *)0x70000000;
        for (n = 0; n < count; n++, volume++) {
            if (volume->b.w == 0.0f) {
                *(vu0_q *)&a = *(vu0_q *)&volume->a;
                a.w = 1.0f;
                func_00382580(&b, 0.0f, volume->a.w);
                vec_add_ba(&a, &a, &b);
                r1 = func_00382538();
                r2 = func_00382538();
                func_00382760(&c, strength * 0.020000001f, r1, r2);
                vec_add_ab(&c, &c, drift);
                c.z += 0.004f;
                particle = func_L01_004713C8_0044A030(&a, &c, (func_00382498(min_life, max_life) * 5 + 2) / 6, colour, 1, 0x2F, 0, 84000.0f, 168000.0f, 0.0f, 1);
                if (particle) {
                    particle[3] = type ? type : (func_00382468(2) ? 0x48 : 0x44);
                    particle[2] = D_L01_00221098_0044A030[texture_list][texture_slot];
                }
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
                func_00382760(&d, strength * 0.020000001f, r1, r2);
                vec_add_ab(&d, &d, drift);
                d.z += 0.004f;
                particle = func_L01_004713C8_0044A030(&c, &d, (func_00382498(min_life, max_life) * 5 + 2) / 6, colour, 1, 0x2F, 0, 63000.00390625f, 126000.0078125f, 0.0f, 1);
                if (particle) {
                    particle[3] = type ? type : (func_00382468(3) ? 0x48 : 0x44);
                    particle[2] = D_L01_00221098_0044A030[texture_list][texture_slot];
                }
            }
        }
    } else {
        count = func_L01_00447938_0044A030(moby, 8, points, mask, 6.0f);
        if (count) {
            for (i = 0; i < count; i++) {
                r1 = func_00382538();
                r2 = func_00382538();
                func_00382760(&a, 0.036000002f, r1, r2);
                vec_add_ab(&a, &a, drift);
                a.z += 0.008f;
                particle = func_L01_004713C8_0044A030(&points[i], &a, (func_00382498(12, 18) * 5 + 2) / 6, colour, 1, 0x2F, 0, 84000.0f, 168000.0f, 0.0f, 1);
                if (particle) {
                    particle[3] = type ? type : (func_00382468(2) ? 0x48 : 0x44);
                    particle[2] = D_L01_00221098_0044A030[texture_list][texture_slot];
                }
            }
        }
    }
}
/* localdecomp:end func_L01_0044A030 */

LINKER_REMNANT("asm/levels", func_L01_0044A530);
