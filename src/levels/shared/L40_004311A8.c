#include "common.h"

/* localdecomp:start func_L40_004311A8 */
#include "vu0.h"
extern void func_00382580(void *, f32, f32);
extern s32 func_0038DC20(f32 *, f32);
extern void func_L40_00430DD0(f32, u8 *, s32, s32, s32);
extern s32 D_L40_00247A0C;
__asm__(".extern D_L40_00247A0C, 4");

/* explosion_cluster_effect: Spawns a cluster of explosion bursts round an object when it is in view (sphere test): D_L40_00247A0C bursts, each at a random point near a random base point above the object.
 * @param a0 the object.
 * @param f12 height of the base point.
 * @param f13 spread of the base point.
 * @param f14 spread of each burst.
 * @param f15 scale.
 * @param a1 sprite pairs per burst.
 * @param a2 frustum radius (0x1FF means 0xFF).
 * @param a3 chance 1 in a3 of a full explosion per burst.
 */
void func_L40_004311A8(u8 *obj, f32 f12, f32 f13, f32 f14, f32 f15, s32 a1, s32 a2, s32 a3) {
    vu0_v4 sphere;
    vu0_v4 base;
    vu0_v4 pos;
    f32 radius;
    s32 i;
    s32 radius_arg;

    radius_arg = a2;
    if (radius_arg == 0x1FF) {
        radius_arg = 0xFF;
    }
    *(vu0_q *)&sphere = *(vu0_q *)(obj + 0x10);
    sphere.w = f15 + f15;
    radius = 128.0f;
    if (radius_arg > 0x80) {
        radius = (f32)radius_arg;
    }
    if (func_0038DC20(&sphere.x, radius) >= 0) {
        func_00382580(&base, f13 * 0.8f, f13 * 1.2f);
        base.z += f12;
        vec_add_ba(&base, &base, obj + 0x10);
        for (i = 0; i < D_L40_00247A0C; i++) {
            func_00382580(&pos, f14 * 0.7f, f14 * 1.3f);
            vec_add_ab(&pos, &base, &pos);
            func_L40_00430DD0(f15 * 0.75f, (u8 *)&pos, a1, radius_arg, a3);
        }
    }
}
/* localdecomp:end func_L40_004311A8 */
