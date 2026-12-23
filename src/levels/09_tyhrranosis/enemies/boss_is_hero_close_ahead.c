#include "common.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L09_003BF2F8.c, which this file was cut from */
extern void func_0038CE20(void *, void *, f32);

/* localdecomp:start func_L09_003BF9B8 */
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
__asm__(".extern D_001A4C60, 16");
extern u8 D_001A4C60[];

/* Returns 1 if the hero is less than 5 units ahead of the moby along its forward axis, or
   anywhere behind that point. */
s32 func_L09_003BF9B8(u8 *boss) {
    u8 *forward = boss + 0xC0;
    vu0_v4 points[2];

    func_0038CE20(points, forward, 5.0f);
    vec_add_ba(points, boss + 0x10, points);
    vec_sub_ba(&points[1], points, D_001A4C60);
    *(s32 *)((u8 *)points + 0x18) = 0;
    return func_0038CE68(forward, &points[1]) > 0.0f;
}
/* localdecomp:end func_L09_003BF9B8 */
