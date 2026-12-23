#include "common.h"

/* localdecomp:start func_L14_0035F928 */
typedef int u128_t __attribute__((mode(TI)));
extern s32 D_L14_001E9158[];
extern void func_003C2F58(u8 *a0, s32 a1, u8 *a2);
extern s32 func_003D3CB0(u8 *a0, u128_t *a1, s32 a2, u8 *a3, s32 t0);
/* Returns 1 if the line from joint 0 to the target position is clear, or the only thing in the
   way is the target moby itself. */
s32 func_L14_0035F928(u8 *moby) {
    u8 muzzle_pos[16];
    u128_t target_pos;
    u8 *pvars;
    s32 hit_moby;
    pvars = *(u8 **)(moby + 104);
    func_003C2F58(moby, 0, muzzle_pos);
    target_pos = *(u128_t *)(pvars + 544);
    if (func_003D3CB0(muzzle_pos, &target_pos, 16, moby, 0) == 0) {
        return 1;
    }
    hit_moby = D_L14_001E9158[0];
    if (hit_moby != 0) {
        if (hit_moby == *(s32 *)(pvars + 560)) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L14_0035F928 */
