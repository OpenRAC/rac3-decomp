#include "common.h"

/* localdecomp:start func_L08_003D0D08 */
extern u8 *D_L08_001E1D90[];
extern u8 *D_L08_001DEA84;
extern f32 D_L08_001DEBD0;

/* Returns 1 unless the halfword at +0x86 of the first record of D_L08_001E1D90 is 0x13; in that
   case follows entry index of the table at D_L08_001DEA84 to a record and returns 1 when its
   +0x14 is 3, or is 1 while D_L08_001DEBD0 is 1.0. */
s32 func_L08_003D0D08(s32 index) {
    u8 *record;

    if (*(s16 *)(D_L08_001E1D90[0] + 0x86) != 0x13) {
        return 1;
    }
    record = (u8 *)(*(s32 *)(*(s32 *)(*(u8 **)(D_L08_001DEA84 + index * 32 + 0x1C) + 4) + 0x70) + 0x40);
    if (*(s16 *)(record + 0x14) == 1 && 1.0f == D_L08_001DEBD0) {
        return 1;
    }
    return *(s16 *)(record + 0x14) == 3;
}
/* localdecomp:end func_L08_003D0D08 */
