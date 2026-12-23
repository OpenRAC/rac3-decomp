#include "common.h"

/* localdecomp:start func_L39_00511188 */
typedef struct {
    s32 cap;
    s32 count;
    unsigned long *words;
} S_00511188_Big;

extern s32 func_L39_00512948(s32, S_00511188_Big *);

/* bigint_add_word: Adds one 64 bit word to a big number in place, carrying upwards and growing the number by one word when the carry runs out.
 * Parameters: w the word, b the number. Returns 0 or the grow error. */
s32 func_L39_00511188(unsigned long addend, S_00511188_Big *b) {
    unsigned long *words = b->words;
    s32 i;
    s32 num_words;
    s32 status;

    words[0] += addend;
    if (words[0] >= addend) {
        return 0;
    }
    num_words = b->count;
    for (i = 1; i < num_words; i++) {
        if (++words[i] != 0) {
            return 0;
        }
    }
    num_words++;
    if (b->cap < num_words) {
        status = func_L39_00512948(num_words + 1, b);
        if (status != 0) {
            return status;
        }
    }
    b->words[i] = 1;
    b->count = num_words;
    return 0;
}
/* localdecomp:end func_L39_00511188 */

/* localdecomp:start func_L39_00511268 */
typedef struct {
    s32 cap;
    s32 n;
    unsigned long *d;
} S_00511268;

extern s32 func_L39_00512A40(s32, S_00511268 *);
extern s32 func_L39_00515180(s32, S_00511268 *);
extern void func_L39_004F7510(void *, void *, s32);

/* bigint_sub: Subtracts two big numbers: r = a - b, with borrow propagation. When b is larger than a it returns 0x109. The result length is trimmed.
 * Parameters: a, b the operands, r the result. */
s32 func_L39_00511268(S_00511268 *a, S_00511268 *b, S_00511268 *r)
{
    s32 a_words, b_words, i, j, borrow, status;
    unsigned long *a_digits, *b_digits, *r_digits;
    unsigned long t1, t2, t3;

    b_words = b->n;
    a_words = a->n;
    b_digits = b->d;
    a_digits = a->d;
    if (a_words < b_words) {
        return 0x109;
    }
    if (r->cap < a_words) {
        status = func_L39_00512A40(a_words + 1, r);
        if (status != 0) {
            return status;
        }
    }
    r_digits = r->d;
    t1 = a_digits[0] - b_digits[0];
    r_digits[0] = t1;
    borrow = a_digits[0] < t1;
    for (i = 1; i < b_words; i++) {
        t1 = a_digits[i] - b_digits[i];
        r_digits[i] = t1;
        if (!borrow) {
            borrow = a_digits[i] < t1;
        } else {
            t2 = t1 - 1;
            r_digits[i] = t2;
            borrow = a_digits[i] <= t2;
        }
    }
    if (i == a_words) {
        if (borrow) {
            return 0x109;
        }
        return func_L39_00515180(a_words - 1, r);
    }
    if (!borrow) {
        func_L39_004F7510(r_digits + i, a_digits + i, (a_words - i) * 8);
        r->n = a_words;
        return 0;
    }
    for (j = i; j < a_words; j++) {
        t3 = a_digits[j] - borrow;
        r_digits[j] = t3;
        borrow = a_digits[j] < t3;
    }
    if (borrow) {
        return 0x109;
    }
    while (r->d[a_words - 1] == 0 && a_words >= 2) {
        a_words--;
    }
    r->n = a_words;
    return 0;
}
/* localdecomp:end func_L39_00511268 */

/* localdecomp:start func_L39_00511480 */
typedef struct {
    s32 unk0;
    s32 count;
    unsigned long *words;
} S_00511480_Big;

/* bigint_sub_word: Subtracts one 64 bit word from a big number in place, borrowing from higher words and shrinking its length when the top word becomes zero. Underflow gives 0x109.
 * Parameters: arg0 the word, arg1 the number. */
s32 func_L39_00511480(unsigned long subtrahend, S_00511480_Big *num) {
    unsigned long *words = num->words;
    s32 i;
    s32 top_index;

    if (words[0] >= subtrahend) {
        words[0] -= subtrahend;
        return 0;
    }
    words[0] -= subtrahend;
    top_index = num->count - 1;
    i = 1;
    if (i <= top_index) {
        if (--words[i] == (unsigned long)-1) {
            while (++i <= top_index) {
                if (--words[i] != (unsigned long)-1) {
                    break;
                }
            }
        }
    }
    if (i < top_index) {
        return 0;
    }
    if (i > top_index) {
        return 0x109;
    }
    if (words[i] == 0) {
        num->count--;
    }
    return 0;
}
/* localdecomp:end func_L39_00511480 */
