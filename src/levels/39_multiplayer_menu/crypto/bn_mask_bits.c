#include "common.h"
#include "names/levels/level_39.h"
#include "structs/crypto_types.h"


/* localdecomp:start func_L39_004FCA98 */
extern void bn_fix_top(void *p);

/*
 * Truncates a big number to its low n bits (r mod 2^n). Returns 0 when it already has fewer than n
 * bits, else 1. Parameters: s the big number, a1 the bit count.
 */
s32 BN_mask_bits(BigNumTopView *a0, s32 n) {
    BigNumTopView *a = a0;
    s32 word = n / 64;
    s32 bit = n % 64;

    if (word >= a->top) {
        return 0;
    }
    if (bit == 0) {
        a->top = word;
    } else {
        a->top = word + 1;
        *(a->unk_00 + word) &= ~((unsigned long)-1 << bit);
    }
    bn_fix_top(a);
    return 1;
}
/* localdecomp:end func_L39_004FCA98 */
