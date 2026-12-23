#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L20_003FEF08 */
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
__asm__(".extern D_001DF650, 4");
__asm__(".extern D_001DF660, 4");
extern f32 soldier_bot_l20_ahead_min_distance;
extern f32 soldier_bot_l20_ahead_angle_degrees;

/* Returns 1 if the target moby (pvars +0x230) is farther than a set distance and lies within a
   set angle of the direction this moby faces. */
s32 soldier_bot_l20_target_ahead(void *moby) {
    s32 result = 0;
    void *pvars = *(void **)((u8 *)moby + 0x68);
    f32 distance;

    distance = vec_distance_xy((u8 *)moby + 0x10, *(void **)((u8 *)pvars + 0x230) + 0x10);
    if (soldier_bot_l20_ahead_min_distance < distance) {
        void *target = *(void **)((u8 *)pvars + 0x230);
        f32 angle_off = angle_between(*(f32 *)((u8 *)moby + 0xF8),
                              fast_atan2(*(f32 *)((u8 *)target + 0x10) - *(f32 *)((u8 *)moby + 0x10),
                                            *(f32 *)((u8 *)target + 0x14) - *(f32 *)((u8 *)moby + 0x14)));
        if (angle_off < soldier_bot_l20_ahead_angle_degrees * 0.017453292f) {
            result = 1;
        }
    }
    return result;
}
/* localdecomp:end func_L20_003FEF08 */
