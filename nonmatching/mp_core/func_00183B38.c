/* PAL mp_core near miss for src/mp_core/183B38.c, flags `@ee296 @newas -Os -G0`
 * (the file's). 40 differing words (tools/check.py). Retail's first word, at
 * 00183B38, is `addiu $sp, $sp, 0x20`, which frees a frame nothing allocated; no C
 * function begins that way, so every word after it is shifted. The rest is the
 * 64-byte struct copy with ldl/ldr, an unfilled `beqz` delay slot and the return value
 * set in each `jr` slot. With SN's `-O1 -G0` the body after that word uses retail's
 * registers (still 40 words, shifted). func_00183BDC in the same file is a one-line getter. */
#include "common.h"

typedef struct {
    u8 bytes[0x40];
} Block_183B38;

extern Block_183B38 D_001A3318;

s32 func_00183B38(Block_183B38 *out) {
    if (out == 0) {
        return -1;
    }
    *out = D_001A3318;
    return 0;
}
