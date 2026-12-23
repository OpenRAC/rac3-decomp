#include "common.h"

/* localdecomp:start func_L04_004BB4F8 */
typedef struct {
    f32 x, y, z, w;
} V_4B77C8;

extern u8 D_L04_001E2840[];
extern f32 func_L01_004464C8(V_4B77C8 *, s32, s32, u8 *);
extern f32 func_L01_0040E548(V_4B77C8 *, u8 *);

/* Returns whether the camera is farther than r from the segment a0-a1. */
s32 func_L04_004BB4F8(s32 start, s32 end, f32 radius) {
    V_4B77C8 nearest;
    func_L01_004464C8(&nearest, start, end, D_L04_001E2840);
    return radius * radius < func_L01_0040E548(&nearest, D_L04_001E2840);
}
/* localdecomp:end func_L04_004BB4F8 */
