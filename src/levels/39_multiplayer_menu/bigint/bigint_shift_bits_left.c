#include "common.h"

/* localdecomp:start func_L39_00514EB8 */
typedef struct S_00514EB8 {
    s32 cap;
    s32 n;
    u64 *d;
} S_00514EB8;
extern s32 func_L39_00514CF8(s32, S_00514EB8 *);
extern s32 func_L39_00512948(s32, S_00514EB8 *);

/* Shifts a big number left by a number of bits: whole words first (bigint_shift_words_left),
   then the rest by shifting each word and carrying the high bits into the next one, adding a
   word when the top overflows. Parameters: bits the shift, num the number. Returns 0 or an
   error. */
s32 func_L39_00514EB8(s32 bits, S_00514EB8 *num) {
    s32 err;
    s32 word_count;
    s32 down_shift;
    u64 carry;
    u64 *data;

    if (bits <= 0) {
        return 0;
    }
    if (bits >= 64) {
        word_count = bits / 64;
        err = func_L39_00514CF8(word_count, num);
        if (err != 0) {
            return err;
        }
        bits -= word_count * 64;
        if (bits == 0) {
            return 0;
        }
    }
    word_count = num->n;
    down_shift = 64 - bits;
    carry = num->d[word_count - 1] >> down_shift;
    if (carry != 0) {
        if (num->cap < word_count + 1) {
            err = func_L39_00512948(word_count + 2, num);
            if (err != 0) {
                return err;
            }
        }
        num->d[word_count] = carry;
        num->n++;
    }
    data = num->d;
    word_count--;
    if (word_count == 0) {
        data[0] <<= bits;
        return 0;
    }
    data[word_count] <<= bits;
    while (word_count-- > 0) {
        data[word_count + 1] |= data[word_count] >> down_shift;
        data[word_count] <<= bits;
    }
    return 0;
}
/* localdecomp:end func_L39_00514EB8 */
