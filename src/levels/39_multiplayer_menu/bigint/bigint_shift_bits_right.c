#include "common.h"
#include "names/levels/level_39.h"
#include "structs/bigint_types.h"

/* declared by functions of L39_00515030.c, which this file was cut from */

/* localdecomp:start func_L39_00515088 */
/*
 * Differs: retail hoists v0=0 into the prologue, expands bits/64 as (bits<0 ? bits+63 : bits)
 * (slti/movn) where ours is slt -1<bits, and does not re-set a1 before the call.
 */
/*
 * Shifts a big number right by a number of bits: whole words first (bigint_shift_words_right),
 * then the rest by shifting each word and pulling in the low bits of the next word. The top word
 * is dropped when it becomes zero. Parameters: bits the shift, s the number. Returns 0 or an
 * error.
 */
s32 bigint_shift_bits_right(s32 bits, BigNum *s) {
    s32 words;
    s32 ret;
    s32 i;
    s32 last;
    s32 rest;
    unsigned long *d;

    if (bits <= 0) {
        return 0;
    }
    if (bits >= 0x40) {
        words = bits / 64;
        ret = bigint_shift_words_right(words, s);
        if (ret != 0) {
            return ret;
        }
        bits -= words * 64;
        if (bits == 0) {
            return 0;
        }
    }
    rest = 64 - bits;
    last = s->timer - 1;
    d = s->d;
    for (i = 0; i < last; i++) {
        d[i] = (d[i] >> bits) | (d[i + 1] << rest);
    }
    d[last] >>= bits;
    if (d[last] == 0 && last != 0) {
        s->timer--;
    }
    return 0;
}
/* localdecomp:end func_L39_00515088 */
