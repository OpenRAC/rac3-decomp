#include "common.h"

/* localdecomp:start func_L39_00550638 */
typedef int u128_t __attribute__((mode(TI)));
extern s32 *D_001D5A10_sda;
extern s32 func_L39_005BE900(void *, s32, f32);
extern f32 func_L01_0040E548(void *, void *);
extern u8 *func_L39_0061BF38(s32);

/* Returns 1 when the point passes the camera view test and lies within 6 units of any local
   player's hero; returns 0 if the moby's byte at +0x31 is clear. Sets the point's w to 0.5. */
s32 func_L39_00550638(u8 *moby, f32 *point)
{
    u128_t view_point;
    s32 i;

    if (moby[0x31] == 0)
        return 0;
    view_point = *(u128_t *)point;
    point[3] = 0.5f;
    if (func_L39_005BE900(&view_point, 0, 36.0f) == 0)
        return 0;
    for (i = 0; i < *D_001D5A10_sda; i++) {
        if (func_L01_0040E548(func_L39_0061BF38(i) + 0xA0, point) < 36.0f)
            return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_00550638 */
