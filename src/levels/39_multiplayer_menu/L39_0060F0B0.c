#include "common.h"

/* localdecomp:start func_L39_0060F0B0 */
/*
 * If arg1 is not negative, stores it in the word at +0x41D8 of the structure that *arg0 points
 * to.
 */
void func_L39_0060F0B0(void **owner, s32 value) {
    if (value >= 0) {
        *(s32 *)((u8 *)(*owner) + 0x41D8) = value;
    }
}
/* localdecomp:end func_L39_0060F0B0 */
