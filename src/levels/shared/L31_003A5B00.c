#include "common.h"

/* localdecomp:start func_L31_003A5B00 */
/* Returns the side-view heading from the moby towards pos: 0 if pos has the larger x, pi
   otherwise. */
f32 func_L31_003A5B00(void *moby, f32 *pos) {
    if (pos[0] > *(f32 *)((u8 *)moby + 0x10)) {
        return 0.0f;
    }
    return 3.1415927f;
}
/* localdecomp:end func_L31_003A5B00 */

/* localdecomp:start func_L31_003A5B30 */
#include "vu0.h"
extern f32 D_L31_001DE980;
__asm__(".extern D_L31_001DE980, 4");
extern f32 D_L31_001DE9A0;
__asm__(".extern D_L31_001DE9A0, 4");
extern f32 D_L31_001DE9B0;
__asm__(".extern D_L31_001DE9B0, 4");
extern vu0_v4 D_L31_001E91A0;
extern u8 *D_L31_001ED200[];
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_003D4D00(void *, s32, void *, void *, f32);
extern s32 func_L30_003445B8(u8 *);
extern s32 func_L30_00343830(u8 *, void *, void *, f32);

/* Returns 1 if there is something to stand on just ahead of the enemy: ground near its own
   height, or a suitable moby there. */
s32 func_L31_003A5B30(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    vu0_v4 top;
    vu0_v4 bottom;
    vu0_v4 probe;
    vu0_v4 hit_point;
    f32 half_height;
    f32 ahead_x;
    f32 step;
    f32 x;
    s32 found_count;
    s32 i;
    u8 *other;

    top = *(vu0_v4 *)(moby + 0x10);
    x = top.x;
    if (*(f32 *)(moby + 0x10) < *(f32 *)(vars + 0x180)) {
        step = D_L31_001DE980;
        ahead_x = x + step;
    } else {
        step = -D_L31_001DE980;
        ahead_x = x + step;
    }
    top.x = ahead_x;
    bottom = top;
    probe = top;
    half_height = D_L31_001DE9A0 * 0.5f;
    top.z += half_height;
    bottom.z -= half_height;
    if (func_003D3CB0(&top, &bottom, 2, moby, 0) != 0
        && fabs_asm(D_L31_001E91A0.z - *(f32 *)(moby + 0x18)) < D_L31_001DE9B0) {
        return 1;
    }
    found_count = func_003D4D00(&probe, 0, moby, 0, D_L31_001DE9B0);
    if (found_count != 0) {
        for (i = 0; i < found_count; i++) {
            other = D_L31_001ED200[i];
            if (func_L30_003445B8(other) != 0 && func_L30_00343830(other, &hit_point, &probe, D_L31_001DE9B0) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L31_003A5B30 */
