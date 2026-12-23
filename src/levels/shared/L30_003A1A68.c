#include "common.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union { u128_t q; f32 f[4]; } Vec4;

/* localdecomp:start func_L30_003A1A68 */
extern f32 D_L30_001DE9C4;
extern f32 D_L30_001DE9C8;
extern f32 D_L30_001DE9CC;
extern f32 D_L30_001DE9D0;
extern void func_0038CE20(Vec4 *, void *, f32);
extern void func_L01_00451FE0(f32, f32, f32, f32, u8 *, s32, Vec4 *, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
/* Throws the moby's debris pieces, with a velocity of 0.75 times the one at the start of its
   pvars. */
void func_L30_003A1A68(u8 *moby) {
    Vec4 velocity;
    func_0038CE20(&velocity, *(void **)(moby + 104), 0.75f);
    func_L01_00451FE0(D_L30_001DE9C4, D_L30_001DE9C8, D_L30_001DE9CC, D_L30_001DE9D0, moby, 7, &velocity, 255, -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, 0, 3);
}
/* localdecomp:end func_L30_003A1A68 */
