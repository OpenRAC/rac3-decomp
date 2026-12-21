#include "common.h"

/* declared by functions of L39_00510BA8.c, which this file was cut from */
extern void func_L39_004F74E8(void *, s32, s32);
typedef struct { s32 cap; s32 n; long *d; } S_00510EF0;

/* localdecomp:start func_L39_00512778 */
/* bigint_window_size: Chooses the window size for an exponent from its bit length: 2 up to 0x12 bits, then 3, 4, 5 and 6 from 0x13, 0x50, 0x17E and 0x3FC bits.
 * Parameter arg0 is the bit length. Returns the size. */
s32 func_L39_00512778(s32 bits)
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
typedef struct { s32 cap; s32 n; unsigned long *d; } S_005127B8;

/* bigint_next_window: Reads the next window of an exponent from bit i downwards: it skips the zero bits, then takes up to w bits and trims trailing zeros. It gives the number of bits consumed and the odd window value.
 * Parameters: a the exponent, i the current bit, w the window size, skip receives the bits consumed, val receives the window value. Returns 0. */
s32 func_L39_005127B8(S_005127B8 *a, s32 i, s32 w, s32 *skip, s32 *val) {
    unsigned long *d = a->d;
    unsigned long v;
    s32 k = i / 64;
    s32 j = i - k * 64;
    s32 zeros = 0;

    v = d[k];
    v <<= 63 - j;
    k--;
    while (!(v & 0x8000000000000000)) {
        i--;
        j--;
        zeros++;
        if (i < 0) {
            *skip = zeros;
            *val = v >> 63;
            return 0;
        }
        if (j < 0) {
            v = d[k];
            k--;
            j = 63;
        } else {
            v <<= 1;
        }
    }
    if (j + 1 < w) {
        if (k >= 0) {
            v |= d[k] >> (j + 1);
        } else {
            w = j + 1;
        }
    }
    v >>= 64 - w;
    while (!(v & 1)) {
        v >>= 1;
        w--;
    }
    *skip = zeros + w;
    *val = v;
    return 0;
}
/* localdecomp:end func_L39_005127B8 */
