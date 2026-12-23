#include "common.h"

/* declared by functions of L39_00537998.c, which this file was cut from */
typedef int u128_t __attribute__((mode(TI)));
extern u8 D_L39_0025F760[];
extern s32 func_003D3CB0(f32 *, u8 *, s32, u8 *, s32);
extern void func_0038CE20(f32 *, void *, f32);

/* localdecomp:start func_L39_0053C110 */
#include "vu0.h"

__asm__(".extern D_L39_0024ADA8, 4");
extern s32 D_L39_0024ADA8;

/* Looks for the surface under pos along the shot's up direction. Writes the hit point to the
   output and returns 1, or copies pos and returns 0. */
s32 func_L39_0053C110(u8 *moby, u128_t *out, u128_t *pos) {
    vu0_v4 below;
    vu0_v4 above;
    vu0_v4 gravity;

    gravity = *(vu0_v4 *)(*(u8 **)(moby + 0x68) + 0x20);
    func_0038CE20((f32 *)&below, &gravity, -30.0f);
    vec_add_ba(&below, &below, pos);
    func_0038CE20((f32 *)&above, &gravity, 0.5f);
    vec_add_ab(&above, &above, pos);
    if (func_003D3CB0((f32 *)&above, (u8 *)&below, D_L39_0024ADA8 | 2, 0, 0)) {
        *out = *(u128_t *)D_L39_0025F760;
        return 1;
    }
    *out = *pos;
    return 0;
}
/* localdecomp:end func_L39_0053C110 */
