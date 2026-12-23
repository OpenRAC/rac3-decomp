#include "common.h"
#include "vu0.h"

/* declared by functions of L32_003A0BB8.c, which this file was cut from */
extern f32 D_L32_001DE6C8;

/* localdecomp:start func_L32_003A1BF0 */
extern f32 D_L32_001DE6FC;
extern f32 D_L32_001DE6C8;
extern f32 D_L32_001DE700;
__asm__(".extern D_L32_001DE6FC, 4");
__asm__(".extern D_L32_001DE6C8, 4");
__asm__(".extern D_L32_001DE700, 4");
extern u8 D_L32_001D66B0[] __attribute__((section(".sdata")));
extern f32 func_0038CEA8(void *);
extern void func_003C4360(void *, f32, f32, f32, f32);
extern s32 func_L30_0034D1E8(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);

/* Moves the ring boss towards a point: splits the speed between the x and z velocity (pvars
   +0x60 and +0x68) by the direction to the target, then moves its sphere with collision. */
void func_L32_003A1BF0(void *moby, void *target, f32 speed_z, f32 side_scale) {
    vu0_v4 delta;
    u8 *pvars;
    f32 speed_x;

    vec_sub_ab(&delta, target, (u8 *)moby + 0x10);
    pvars = *(u8 **)((u8 *)moby + 0x68);
    if (func_0038CEA8(&delta) > 0.0f) {
        speed_x = speed_z * __builtin_fabsf(delta.x / func_0038CEA8(&delta));
        speed_z = speed_z * __builtin_fabsf(delta.z / func_0038CEA8(&delta));
    } else {
        speed_x = speed_z;
    }
    func_003C4360(pvars + 0x60, delta.x, speed_x, speed_x, D_L32_001DE6FC);
    func_003C4360(pvars + 0x68, delta.z, speed_z, speed_z, 2.0000002f);
    func_L30_0034D1E8(moby, (u8 *)moby + 0x10, pvars + 0x60, D_L32_001D66B0, D_L32_001DE6C8, 0.0f, side_scale,
                      side_scale * D_L32_001DE6FC, D_L32_001DE700, 0.0f, 1, 0, 0, 1);
}
/* localdecomp:end func_L32_003A1BF0 */
