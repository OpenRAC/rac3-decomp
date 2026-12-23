#include "common.h"

/* localdecomp:start func_L39_00598770 */
/*
 * Stores arg0 in the word D_L39_0025F4D4. Nothing in src/ calls this setter and nothing reads
 * the word either, so its meaning is unknown.
 */
extern s32 D_L39_0025F4D4[];

void func_L39_00598770(s32 value) {
    D_L39_0025F4D4[0] = value;
}
/* localdecomp:end func_L39_00598770 */
