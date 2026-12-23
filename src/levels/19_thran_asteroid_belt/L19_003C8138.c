#include "common.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } V_3C8138 __attribute__((aligned(16)));

/* localdecomp:start func_L19_003C8138 */
extern u8 *func_L01_00447490(u8 *, s32, s32);
extern void func_0038CE20(void *, void *, f32);
extern void func_003A52A0(s32, s32, u8 *);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void func_003C2880(void *);

/* When the moby takes a hit it throws debris along two of its matrix axes, plays its sound and
   is removed. */
void func_L19_003C8138(u8 *moby) {
    V_3C8138 axes[3];
    V_3C8138 axis_sum;

    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_0038CE20(&axes[0], moby + 0xC0, 0.02f);
        func_0038CE20(&axes[1], moby + 0xE0, 0.02f);
        vec_add_ab(&axis_sum, &axes[0], &axes[1]);
        axes[2] = axis_sum;
        axes[0] = axis_sum;
        func_003A52A0(0, 0, moby);
        func_L01_00451FE0(moby, 0xFF, axes, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L19_003C8138 */
