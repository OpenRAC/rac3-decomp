/* NTSC-U counterpart of func_L01_004EF268 (src/levels/shared/L01_004E8EE0.c). */
#include "common.h"
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
#include "vu0.h"
#include "vu0.h"
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
#include "vu0.h"
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
#include "vu0.h"
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
#include "vu0.h"
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
#include "vu0.h"
extern u8 D_001A4BE0[];
#include "vu0.h"
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];

/* localdecomp:start func_L01_004EB490 */
#include "vu0.h"
extern u8 D_001A4BE0[];
void func_L01_004EB490(void) {
    extern f32 func_003887A0(void *);
    extern f32 func_00388A28(f32, f32);
    extern void func_0012FE98(void *, void *);
    extern void func_003886E8(void *, void *, f32);
    Vec4 v;
    u8 *h = D_001A4BE0;
    f32 dot;
    if (*(s16 *)(h + 0x36E) != 0 &&
        *(f32 *)(h + 0x33C) < 0.15f &&
        *(f32 *)(h + 0x118) > 0.0f &&
        h[0x2A7] != 0 &&
        *(f32 *)(h + 0x258) > 0.0f) {
        f32 len = func_003887A0(h + 0x250);
        if (func_00388A28(*(f32 *)(h + 0x258), len) >= 0.87266463f) {
            v.q = *(u128_t *)(h + 0x250);
            v.f[2] = 0.0f;
            func_0012FE98(&v, &v);
            dot = -*(f32 *)(h + 0xF0) * v.f[0] - *(f32 *)(h + 0xF4) * v.f[1];
            if (dot > 0.0f) {
                func_003886E8(&v, &v, dot);
                vec_add_ab(h + 0xF0, h + 0xF0, &v);
                *(f32 *)(h + 0xF8) -= 0.0300000012f;
            }
        }
    }
}

/* localdecomp:end func_L01_004EB490 */
