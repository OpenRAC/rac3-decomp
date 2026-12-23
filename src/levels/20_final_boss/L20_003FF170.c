#include "common.h"

/* localdecomp:start func_L20_003FF170 */
extern void func_003C2F58(u8 *a0, s32 a1, u8 *a2);
extern s32 func_003D3CB0(u8 *a, u8 *b, s32 flags, u8 *moby, s32 e);
extern u8 *D_L20_001E9BD8[];

/* Casts a line from point 0 of the companion moby to the point at pvars +0x220. Returns 0 only
   when it hits a class 0x1E02 moby that is not the target (pvars +0x230). */
s32 func_L20_003FF170(u8 *moby) {
    u8 muzzle[16];
    u8 *pvars;
    u8 *hit_moby;

    pvars = *(u8 **)(moby + 104);
    func_003C2F58(*(u8 **)(pvars + 0x3EC), 0, muzzle);
    if (func_003D3CB0(muzzle, pvars + 0x220, 0, moby, 0) == 0) {
        return 1;
    }
    hit_moby = D_L20_001E9BD8[0];
    if (hit_moby == 0) {
        return 1;
    }
    if (*(s16 *)(hit_moby + 0xAA) != 0x1E02) {
        return 1;
    }
    return (s32)hit_moby == *(s32 *)(pvars + 0x230);
}
/* localdecomp:end func_L20_003FF170 */
