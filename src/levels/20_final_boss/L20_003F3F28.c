#include "common.h"

/* localdecomp:start func_L20_003F3F28 */
extern f32 func_0038CF38(f32 *, f32 *);
extern f32 D_L20_001E2E80[];
__asm__(".extern D_L20_001E2E80, 16");
extern f32 func_003C4138(f32 *, f32, f32);
extern f32 D_L20_001DF408;
__asm__(".extern D_L20_001DF408, 4");

/* Eases the value D_L20_001DF408 according to the moby's x-y distance from the point
   D_L20_001E2E80 (probably the camera): toward 0 within 1 unit, 0.5 between 1 and 2, and 2
   beyond that. */
void func_L20_003F3F28(u8 *moby) {
    f32 distance = func_0038CF38((f32 *)(moby + 0x10), D_L20_001E2E80);

    if (distance <= 2.0f && 1.0f < distance) {
        func_003C4138(&D_L20_001DF408, 0.5f, 0.2f);
    } else if (distance <= 1.0f) {
        func_003C4138(&D_L20_001DF408, 0.0f, 0.2f);
    } else {
        func_003C4138(&D_L20_001DF408, 2.0f, 0.1f);
    }
}
/* localdecomp:end func_L20_003F3F28 */
