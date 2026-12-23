#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00515180 */
typedef struct { s32 cap; s32 n; long *d; } S_00515180;

/* Sets the length of a big number so that its top word is not zero, starting the search at word
   index top_index (the length never goes below 1). Parameters: top_index the highest word index
   to look at, num the number. Returns 0. */
s32 bigint_trim(s32 top_index, S_00515180 *num) {
    long *words = num->d;
    while (words[top_index] == 0 && top_index > 0) top_index--;
    num->n = top_index + 1;
    return 0;
}
/* localdecomp:end func_L39_00515180 */

/* localdecomp:start func_L39_005151E8 */
typedef struct { s32 cap; s32 n; long *d; } S_005151E8;
/* Counts the leading zero bits of the top word of a big number (64 when the top word is zero).
   Used to normalize a divisor. Parameters: num the number, zero_count receives the count.
   Returns 0. */
s32 bigint_leading_zero_bits(S_005151E8 *num, s32 *zero_count) {
    long top_word = num->d[num->n - 1];
    s32 count = 0;
    if (top_word != 0) {
        if (top_word >= 0) {
            do {
                top_word <<= 1;
                count++;
            } while (!(top_word & 0x8000000000000000L));
        }
        *zero_count = count;
        return 0;
    }
    *zero_count = 0x40;
    return 0;
}
/* localdecomp:end func_L39_005151E8 */

LINKER_REMNANT("asm/levels", func_L39_00515250);

/* localdecomp:start func_L39_00515258 */
typedef struct {
    s32 cap;
    s32 size;
    unsigned long *data;
} BigNum;

extern unsigned long func_1306F8(unsigned long, unsigned long);

/* Multiplies word_count words of source by multiplier and adds them into dest with carry:
   dest[dest_offset + i] += multiplier * source[source_offset + i], then the final carry is added
   upwards. The 64-bit products are built from four 32-bit products. Parameters: multiplier the
   multiplier word, source and source_offset the source number and first word, word_count the
   number of words, dest and dest_offset the destination and its first word. */
void bn_mul_add_word(unsigned long multiplier, void *source, s32 source_offset, s32 word_count, void *dest, s32 dest_offset) {
    unsigned long *ap;
    unsigned long *rp;
    unsigned long carry;
    unsigned long xl;
    unsigned long xh;
    unsigned long yl;
    unsigned long yh;
    unsigned long hh;
    unsigned long lh;
    unsigned long mid;
    unsigned long lo;
    unsigned long old_word;
    s32 i;

    carry = 0;
    ap = ((BigNum *)source)->data + source_offset;
    rp = ((BigNum *)dest)->data + dest_offset;
    for (i = 0; i < word_count; i++) {
        xl = multiplier & 0xFFFFFFFF;
        xh = multiplier >> 32;
        yl = ap[i] & 0xFFFFFFFF;
        yh = ap[i] >> 32;
        lo = func_1306F8(xl, yl);
        hh = func_1306F8(xh, yh);
        lh = func_1306F8(xl, yh);
        mid = lh + func_1306F8(yl, xh);
        if (mid < lh) {
            hh += 0x100000000;
        }
        hh += mid >> 32;
        mid <<= 32;
        lo = lo + mid;
        if (lo < mid) {
            hh++;
        }
        old_word = rp[i];
        lo += old_word;
        if (lo < old_word) {
            hh++;
        }
        lo += carry;
        if (lo < carry) {
            hh++;
        }
        rp[i] = lo;
        carry = hh;
    }
    rp[i] += carry;
    if (rp[i] < carry) {
        i++;
        while (rp[i] == 0xFFFFFFFFFFFFFFFF) {
            rp[i] = 0;
            i++;
        }
        rp[i]++;
    }
}
/* localdecomp:end func_L39_00515258 */
