#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L22_003B72F0 */
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;

extern void func_L22_003B6EE8(u8 *a0, s32 a1);
extern void func_L01_004450F0(u8 *a0, s32 a1, s32 a2);

/* Sends the talking creature walking to a point: if forced, or if it is in state group 1, ends
   any conversation view, stores the point and the final yaw in its pvars and switches it to
   state 30. */
void func_L22_003B72F0(u8 *moby, Vec4 *pos, s32 force, f32 yaw) {
    Vec4 dest;
    u8 *vars;

    dest = *pos;
    vars = *(u8 **)(moby + 104);
    if (force != 0 || moby[149] == 1) {
        func_L22_003B6EE8(moby, 0);
        *(Vec4 *)(vars + 1296) = dest;
        *(f32 *)(vars + 1320) = yaw;
        func_L01_004450F0(moby, 30, 6);
    }
}
/* localdecomp:end func_L22_003B72F0 */
