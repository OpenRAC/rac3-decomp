#include "common.h"

/* localdecomp:start func_L39_00634E58 */
extern void func_L39_006321F0(void *, void *, s32, f32, f32, f32);
extern s32 func_003D3CB0(void *, void *, s32, s32, s32);
extern f32 func_0038CF00(void *, void *);
extern u8 D_L39_0025F760[];

/* Tests a line at the given height from just inside the hero's radius to reach ahead of him.
   Returns 1 on a hit, storing the distance to the hit point in *distance_out if it is set, else
   0. */
s32 func_L39_00634E58(u8 *hero, f32 height, f32 reach, f32 *distance_out) {
    f32 zero = 0.0f;
    f32 start[4];
    f32 end[4];
    func_L39_006321F0(hero, start, 1, *(f32 *)(hero + 0x1F4) - 0.02f, zero, height);
    func_L39_006321F0(hero, end, 1, reach, zero, height);
    if (func_003D3CB0(start, end, 2, 0, 0)) {
        if (distance_out != 0) {
            *distance_out = func_0038CF00(start, D_L39_0025F760);
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_00634E58 */
