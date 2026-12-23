#include "common.h"

LINKER_REMNANT("asm/levels", func_L04_0046FF78);

/* localdecomp:start func_L04_0046FFA0 */
extern u8 D_001A4BE0[];
extern s32 D_L04_001D6694;
extern s32 D_L04_001DF940;
extern f32 func_0038CF00(u8 *a0, u8 *a1);
/* Returns whether the moby may act on the nearby hero now: false in certain hero states or
   cameras, when he is not grounded, or when he is farther than 2r; otherwise true once the
   counter at D_L04_001DF940 has reached a1. */
s32 func_L04_0046FFA0(u8 *moby, s32 min_count, f32 radius) {
    u8 *hero_data = D_001A4BE0;
    if (*(s32 *)(hero_data + 9668) == 28) {
        return 0;
    }
    if (*(s32 *)(hero_data + 9668) == 49) {
        return 0;
    }
    if (*(s32 *)(hero_data + 10320) == 0) {
        return 0;
    }
    if (*(s32 *)(hero_data + 864) == 0) {
        return 0;
    }
    if (*(s16 *)(hero_data + 878) != 0) {
        return 0;
    }
    if (*(s32 *)(hero_data + 9676) == 3) {
        return 0;
    }
    if (D_L04_001D6694 != 0) {
        return 0;
    }
    if (func_0038CF00(moby + 16, hero_data + 128) > radius * 2.0f) {
        return 0;
    }
    return D_L04_001DF940 >= min_count;
}
/* localdecomp:end func_L04_0046FFA0 */

/* localdecomp:start func_L04_00470060 */
extern char D_00143230[];

/* from rac2-decomp's func_L01_003246A0, renamed */
void func_L04_00470060(int index) {
    char *table = D_00143230;
    char *entry;
    table = table + 0xC;
    entry = table + index * 16;
    if (*(int *)entry == 0)
        *(int *)entry = 1;
}
/* localdecomp:end func_L04_00470060 */
