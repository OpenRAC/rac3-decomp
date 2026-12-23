#include "common.h"

/* localdecomp:start func_L39_005B49A8 */
typedef struct S_005B49A8 { u8 pad0[0x7F]; u8 x7F; u8 pad80[0x31]; u8 xB1; s16 xB2; } S_005B49A8;
extern S_005B49A8 *D_L39_0024C100_005B49A8[] __attribute__((section(".sdata")));
/* Increments the moby's byte +0x7F when its +0xB2 is not negative and bit 0x80 of +0xB1 is
   clear. The loop over the two D_L39_0024C100 entries that follows has no effect. */
void func_L39_005B49A8(S_005B49A8 *moby) {
    s32 i;

    if (moby->xB2 >= 0 && !(moby->xB1 & 0x80)) {
        moby->x7F++;
        for (i = 1; i >= 0; i--) {
            if (moby == D_L39_0024C100_005B49A8[i]) {
                break;
            }
        }
    }
}
/* localdecomp:end func_L39_005B49A8 */
