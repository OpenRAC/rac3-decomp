#include "common.h"

/* localdecomp:start func_L39_005B49A8 */
typedef struct S_005B49A8 {
    /* 0x00 */ u8 pad0[0x7F];
    /* 0x7F */ u8 counter;
    /* 0x80 */ u8 pad80[0x31];
    /* 0xB1 */ u8 unk_B1;
    /* 0xB2 */ s16 unk_B2;
} S_005B49A8;
extern S_005B49A8 *D_L39_0024C100_005B49A8[] __attribute__((section(".sdata")));
/* Increments the moby's byte +0x7F when its +0xB2 is not negative and bit 0x80 of +0xB1 is
   clear. The loop over the two D_L39_0024C100 entries that follows has no effect. */
void func_L39_005B49A8(S_005B49A8 *moby) {
    s32 i;

    if (moby->unk_B2 >= 0 && !(moby->unk_B1 & 0x80)) {
        moby->counter++;
        for (i = 1; i >= 0; i--) {
            if (moby == D_L39_0024C100_005B49A8[i]) {
                break;
            }
        }
    }
}
/* localdecomp:end func_L39_005B49A8 */
