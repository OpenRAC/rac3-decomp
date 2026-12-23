#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_00510BA8.c, which this file was cut from */
extern void mem_set_checked(void *, s32, s32);
typedef struct { s32 cap; s32 n; long *d; } S_00510EF0;

/* localdecomp:start func_L39_00512778 */
/* Chooses the window size for an exponent from its bit length: 2 up to 0x12 bits, then 3, 4, 5
   and 6 from 0x13, 0x50, 0x17E and 0x3FC bits. Parameter bits is the bit length. Returns the
   size. */
s32 bigint_window_size(s32 bits)
{
    if (bits >= 0x3FC) {
        return 6;
    }
    if (bits >= 0x17E) {
        return 5;
    }
    if (bits >= 0x50) {
        return 4;
    }
    if (bits >= 0x13) {
        return 3;
    }
    return 2;
}
/* localdecomp:end func_L39_00512778 */

/* localdecomp:start func_L39_005127B8 */
typedef struct { s32 cap; s32 n; unsigned long *d; } BigNum;

/* Reads the next window of an exponent from bit downwards: it skips the zero bits, then takes up
   to window_bits bits and trims trailing zeros. Parameters: exponent, bit the current bit,
   window_bits the window size, skip receives the bits consumed, val receives the odd window
   value. Returns 0. */
s32 bigint_next_window(BigNum *exponent, s32 bit, s32 window_bits, s32 *skip, s32 *val) {
    unsigned long *words = exponent->d;
    unsigned long window;
    s32 word_index = bit / 64;
    s32 bit_in_word = bit - word_index * 64;
    s32 zeros = 0;

    window = words[word_index];
    window <<= 63 - bit_in_word;
    word_index--;
    while (!(window & 0x8000000000000000)) {
        bit--;
        bit_in_word--;
        zeros++;
        if (bit < 0) {
            *skip = zeros;
            *val = window >> 63;
            return 0;
        }
        if (bit_in_word < 0) {
            window = words[word_index];
            word_index--;
            bit_in_word = 63;
        } else {
            window <<= 1;
        }
    }
    if (bit_in_word + 1 < window_bits) {
        if (word_index >= 0) {
            window |= words[word_index] >> (bit_in_word + 1);
        } else {
            window_bits = bit_in_word + 1;
        }
    }
    window >>= 64 - window_bits;
    while (!(window & 1)) {
        window >>= 1;
        window_bits--;
    }
    *skip = zeros + window_bits;
    *val = window;
    return 0;
}
/* localdecomp:end func_L39_005127B8 */
