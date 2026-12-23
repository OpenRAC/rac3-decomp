#include "common.h"

typedef struct {
    unsigned long *f0;
    s32 f4;
} BitSet_004FCA98;

/* localdecomp:start func_L39_004FCA98 */
extern void func_L39_004FC318(void *p);

/* BN_mask_bits: Truncates a big number to its low n bits (r mod 2^n). Returns 0 when it already has fewer than n bits, else 1.
 * Parameters: s the big number, a1 the bit count. */
s32 func_L39_004FCA98(BitSet_004FCA98 *a0, s32 n) {
    BitSet_004FCA98 *a = a0;
    s32 word = n / 64;
    s32 bit = n % 64;

    if (word >= a->f4) {
        return 0;
    }
    if (bit == 0) {
        a->f4 = word;
    } else {
        a->f4 = word + 1;
        *(a->f0 + word) &= ~((unsigned long)-1 << bit);
    }
    func_L39_004FC318(a);
    return 1;
}
/* localdecomp:end func_L39_004FCA98 */
