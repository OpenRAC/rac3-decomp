#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_0050B060 */
/* log: BN_num_bits_word (64-bit BN_ULONG) with a 16-entry nibble table */
extern s8 bn_nibble_bit_lengths[];

/* BN_num_bits_word: Number of significant bits of a word: narrows to a byte by range tests, then looks up the bit count of the byte in the table `bn_nibble_bit_lengths`.
 * Parameter l is the word. */
s32 BN_num_bits_word(u64 l) {
    s32 n;

    if (l & 0xFFFFFFFF00000000ULL) {
        if (l & 0xFFFF000000000000ULL) {
            n = (l & 0xFF00000000000000ULL) ? 56 : 48;
        } else {
            n = (l & 0x0000FF0000000000ULL) ? 40 : 32;
        }
    } else {
        if (l & 0xFFFF0000ULL) {
            n = (l & 0xFF000000ULL) ? 24 : 16;
        } else {
            n = (l & 0xFF00ULL) ? 8 : 0;
        }
    }
    l >>= n;
    if (l & 0xF0) {
        return bn_nibble_bit_lengths[(s32)(l >> 4)] + n + 4;
    }
    return bn_nibble_bit_lengths[(s32)l] + n;
}
/* localdecomp:end func_L39_0050B060 */

/* localdecomp:start func_L39_0050B140 */
/* log: BN_set_bit (64-bit words), bn_wexpand inlined as a macro would leave it */
typedef struct {
    u64 *d;
    s32 top;
    s32 dmax;
    s32 neg;
    s32 flags;
} BigNum;

extern BigNum *bn_expand(BigNum *, s32);

/* BN_set_bit: Sets bit n of a big number, growing it (and zeroing the new words) when n is beyond its length.
 * Parameters: a the big number, n the bit. Returns 1, or 0 when it cannot grow. */
s32 BN_set_bit(BigNum *a, s32 n) {
    s32 i, j, k;

    i = n / 64;
    j = n % 64;
    if (a->top <= i) {
        if (((i + 1 <= a->dmax) ? a : bn_expand(a, i + 1)) == 0) {
            return 0;
        }
        for (k = a->top; k < i + 1; k++) {
            a->d[k] = 0;
        }
        a->top = i + 1;
    }
    a->d[i] |= ((u64)1) << j;
    return 1;
}
/* localdecomp:end func_L39_0050B140 */

/* localdecomp:start func_L39_0050B258 */
typedef struct S_0050B258 {
    u64 *bits;
    s32 count;
} S_0050B258;

/* BN_is_bit_set: Tests bit n of a big number (0 for a negative or too large n).
 * Parameters: s the big number, n the bit. Returns 1 or 0. */
s32 BN_is_bit_set(S_0050B258 *a, s32 n) {
    s32 w;
    s32 b;

    if (n < 0) {
        return 0;
    }
    w = n / 64;
    b = n % 64;
    if (w >= a->count) {
        return 0;
    }
    return (a->bits[w] & ((u64)1 << b)) ? 1 : 0;
}
/* localdecomp:end func_L39_0050B258 */
