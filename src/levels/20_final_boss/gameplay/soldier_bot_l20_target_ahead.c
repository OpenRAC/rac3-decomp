#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L20_003FEF08 */
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
__asm__(".extern D_001DF650, 4");
__asm__(".extern D_001DF660, 4");
extern f32 D_001DF650;
extern f32 D_001DF660;

/* Returns 1 if the target moby (pvars +0x230) is farther than a set distance and lies within a
   set angle of the direction this moby faces. */
s32 func_L20_003FEF08(void *moby) {
    s32 result = 0;
    void *pvars = *(void **)((u8 *)moby + 0x68);
    f32 distance;

    distance = func_0038CF38((u8 *)moby + 0x10, *(void **)((u8 *)pvars + 0x230) + 0x10);
    if (D_001DF650 < distance) {
        void *target = *(void **)((u8 *)pvars + 0x230);
        f32 angle_off = func_0038DBA0(*(f32 *)((u8 *)moby + 0xF8),
                              func_0038D160(*(f32 *)((u8 *)target + 0x10) - *(f32 *)((u8 *)moby + 0x10),
                                            *(f32 *)((u8 *)target + 0x14) - *(f32 *)((u8 *)moby + 0x14)));
        if (angle_off < D_001DF660 * 0.017453292f) {
            result = 1;
        }
    }
    return result;
}
/* localdecomp:end func_L20_003FEF08 */
