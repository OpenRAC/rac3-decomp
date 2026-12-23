#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_005128F8.c, which this file was cut from */
typedef struct S_005128F8 { s32 n; s32 cap; void *data; } S_005128F8;
typedef struct {
    s32 cap;
    s32 count;
    unsigned long *words;
} S_00512A40_Big;
extern void bigint_init(s32 *);
extern s32 bigint_mod(void *, void *, void *);
extern s32 bigint_compare(void *, void *);

/* localdecomp:start func_L39_00513470 */
typedef struct { s32 cap; s32 n; long *d; } BN_00513470;
/* defined later in this file, on S_00515030 (the same layout) */
extern s32 bigint_shift_words_right();

extern void bigint_free(void *);
extern s32 bigint_shift_bits_left(s32, void *);
extern s32 bigint_compare(void *, void *);
extern s32 bigint_copy(void *, void *);
extern s32 bigint_grow_discard(s32, void *);
extern s32 bigint_sub_in_place(void *, void *);
extern s32 bigint_add_word(long, void *);
extern s32 bigint_shift_in_word(long, void *);
extern s32 bigint_estimate_quotient_digit(void *, void *, void *, void *);
extern s32 bigint_shift_words_left(s32, void *);
extern void bigint_shift_bits_right(s32, void *);
extern s32 bigint_sub_word(s32, void *);
extern s32 bigint_leading_zero_bits(void *, s32 *);

/* Big number division: quotient = dividend / divisor and remainder = dividend mod divisor. Both
   operands are first shifted so the divisor's top word has its top bit set (and shifted back
   afterwards), then the quotient is built one word at a time by estimating a digit from the top
   words and correcting it. A zero divisor gives 0x106. Parameters: dividend, divisor, quotient
   and remainder the numbers. Returns 0 or an error. */
s32 bigint_divmod(BN_00513470 *dividend, BN_00513470 *divisor, BN_00513470 *quotient, BN_00513470 *remainder) {
    BN_00513470 digit;
    BN_00513470 digit_product;
    s32 shift;
    s32 err;
    s32 dividend_words;
    s32 divisor_words;
    s32 i;

    bigint_init((s32 *)&digit);
    bigint_init((s32 *)&digit_product);
    do {
        if (quotient->cap <= 0) {
            if ((err = bigint_grow_discard(2, quotient)) != 0) break;
        }
        *quotient->d = 0;
        quotient->n = 1;
        if (bigint_compare(dividend, divisor) < 0) {
            err = bigint_copy(dividend, remainder);
            break;
        }
        if ((err = bigint_leading_zero_bits(divisor, &shift)) != 0) break;
        err = 0x106;
        if (shift == 0x40) break;
        if (shift > 0) {
            if ((err = bigint_shift_bits_left(shift, divisor)) != 0) break;
            if ((err = bigint_shift_bits_left(shift, dividend)) != 0) break;
        }
        dividend_words = dividend->n;
        divisor_words = divisor->n;
        if ((err = bigint_copy(dividend, remainder)) != 0) break;
        if (divisor_words < dividend_words) {
            if ((err = bigint_shift_words_right(dividend_words - divisor_words, remainder)) != 0) break;
        } else {
            *quotient->d = 1;
            quotient->n = 1;
            if ((err = bigint_sub_in_place(divisor, remainder)) != 0) break;
        }
        if ((err = bigint_grow_discard(dividend_words, &digit_product)) != 0) break;
        if ((err = bigint_grow_discard(2, &digit)) != 0) break;
        for (i = dividend_words - divisor_words - 1; i >= 0; i--) {
            if (bigint_compare(remainder, divisor) >= 0) {
                if ((err = bigint_sub_in_place(divisor, remainder)) != 0) break;
                if ((err = bigint_add_word(1, quotient)) != 0) break;
            }
            if ((err = bigint_shift_in_word(dividend->d[i], remainder)) != 0) break;
            if ((err = bigint_shift_words_left(1, quotient)) != 0) break;
            if (divisor_words < remainder->n) {
                if ((err = bigint_estimate_quotient_digit(remainder, divisor, &digit, &digit_product)) != 0) break;
                while (bigint_compare(&digit_product, remainder) > 0) {
                    if ((err = bigint_sub_word(1, &digit)) != 0) break;
                    if ((err = bigint_sub_in_place(divisor, &digit_product)) != 0) break;
                }
                if (err != 0) break;
                if ((err = bigint_add_word(*digit.d, quotient)) != 0) break;
                if ((err = bigint_sub_in_place(&digit_product, remainder)) != 0) break;
            }
        }
        if (err != 0) break;
        if (shift > 0) {
            bigint_shift_bits_right(shift, remainder);
            bigint_shift_bits_right(shift, dividend);
            bigint_shift_bits_right(shift, divisor);
        }
        if (bigint_compare(remainder, divisor) < 0) break;
        if ((err = bigint_sub_in_place(divisor, remainder)) != 0) break;
        err = bigint_add_word(1, quotient);
    } while (0);
    bigint_free(&digit);
    bigint_free(&digit_product);
    return err;
}
/* localdecomp:end func_L39_00513470 */

/* localdecomp:start func_L39_00513808 */
/* Big number remainder: rem = dividend mod divisor, the same algorithm as bigint_divmod without
   keeping the quotient. A zero divisor gives 0x107. Parameters: dividend, divisor and rem the
   numbers. Returns 0 or an error. */
s32 bigint_mod(void *dividend, void *divisor, void *rem) {
    BN_00513470 *num = dividend;
    BN_00513470 *den = divisor;
    BN_00513470 *result = rem;
    BN_00513470 digit;
    BN_00513470 digit_product;
    s32 shift;
    s32 err;
    s32 num_words;
    s32 den_words;
    s32 i;

    bigint_init((s32 *)&digit);
    bigint_init((s32 *)&digit_product);
    do {
        if (bigint_compare(num, den) < 0) {
            err = bigint_copy(num, result);
            break;
        }
        if ((err = bigint_leading_zero_bits(den, &shift)) != 0) break;
        err = 0x107;
        if (shift == 0x40) break;
        if (shift > 0) {
            if ((err = bigint_shift_bits_left(shift, den)) != 0) break;
            if ((err = bigint_shift_bits_left(shift, num)) != 0) break;
        }
        num_words = num->n;
        den_words = den->n;
        if ((err = bigint_copy(num, result)) != 0) break;
        if (den_words < num_words) {
            if ((err = bigint_shift_words_right(num_words - den_words, result)) != 0) break;
        } else {
            if ((err = bigint_sub_in_place(den, result)) != 0) break;
        }
        if ((err = bigint_grow_discard(num_words, &digit_product)) != 0) break;
        if ((err = bigint_grow_discard(2, &digit)) != 0) break;
        for (i = num_words - den_words - 1; i >= 0; i--) {
            if (bigint_compare(result, den) >= 0) {
                if ((err = bigint_sub_in_place(den, result)) != 0) break;
            }
            if ((err = bigint_shift_in_word(num->d[i], result)) != 0) break;
            if (den_words < result->n) {
                if ((err = bigint_estimate_quotient_digit(result, den, &digit, &digit_product)) != 0) break;
                while (bigint_compare(&digit_product, result) > 0) {
                    if ((err = bigint_sub_in_place(den, &digit_product)) != 0) break;
                }
                if (err != 0) break;
                if ((err = bigint_sub_in_place(&digit_product, result)) != 0) break;
            }
        }
        if (err != 0) break;
        if (shift > 0) {
            bigint_shift_bits_right(shift, result);
            bigint_shift_bits_right(shift, num);
            bigint_shift_bits_right(shift, den);
        }
        if (bigint_compare(result, den) < 0) break;
        err = bigint_sub_in_place(den, result);
    } while (0);
    bigint_free(&digit);
    bigint_free(&digit_product);
    return err;
}
/* localdecomp:end func_L39_00513808 */

/* localdecomp:start func_L39_00513AD8 */
typedef struct { s32 cap; s32 count; unsigned long *data; } S_00513AD8;
extern s32 mem_move_checked(void *, void *, s32);
extern s32 bigint_grow_keep(s32, S_00513AD8 *);
/* Multiplies a big number by 2^64 and puts low_word in the lowest word (a one-word shift up),
   growing the number when needed. A number whose top word is zero just becomes low_word.
   Parameters: low_word the new low word, num the number. Returns 0 or the grow error. */
s32 bigint_shift_in_word(long low_word, void *num) {
    S_00513AD8 *big = num;
    s32 words = big->count;
    unsigned long *word_data = big->data;
    s32 bytes = words * 8;
    s32 needed_words = words + 1;
    unsigned long *dest = big->data;
    s32 err;
    if (word_data[words - 1] != 0) {
        if (big->cap < needed_words) {
            err = bigint_grow_keep(words + 2, big);
            if (err != 0) {
                return err;
            }
            dest = big->data;
        }
        mem_move_checked(dest + 1, dest, bytes);
        big->data[0] = low_word;
        big->count++;
        return 0;
    }
    word_data[0] = low_word;
    big->count = 1;
    return 0;
}
/* localdecomp:end func_L39_00513AD8 */

/* localdecomp:start func_L39_00513B90 */
typedef struct {
    s32 cap;
    s32 count;
    unsigned long *words;
    s32 fC;
} BigNum;
extern void div_128_by_64(unsigned long, unsigned long, unsigned long, unsigned long *, unsigned long *);
extern s32 bigint_mul(void *, void *, void *, s32);

/* Estimates one quotient digit of a division from the top words of the dividend and the divisor
   (using the 128 by 64 bit division) and multiplies it back by the divisor. When the dividend is
   not longer than the divisor, both results are zero. Parameters: dividend_ptr and divisor_ptr
   the numbers, digit_ptr receives the digit, product_ptr receives digit times divisor. Returns 0
   or an error. */
s32 bigint_estimate_quotient_digit(void *dividend_ptr, void *divisor_ptr, void *digit_ptr, void *product_ptr) {
    BigNum *dividend = dividend_ptr;
    BigNum *divisor = divisor_ptr;
    BigNum *digit = digit_ptr;
    BigNum *product = product_ptr;
    BigNum dividend_top;
    BigNum divisor_top;
    unsigned long digit_word;
    unsigned long rem_word;
    s32 dividend_words, divisor_words;
    s32 dividend_excess, dividend_skip, divisor_excess, divisor_skip;
    s32 err;

    bigint_init((s32 *) &dividend_top);
    bigint_init((s32 *) &divisor_top);
    goto test;
body:
    if ((err = bigint_copy(dividend, &dividend_top)) != 0) goto end;
    if ((err = bigint_copy(divisor, &divisor_top)) != 0) goto end;
    dividend_excess = dividend_words - 3;
    if (dividend_excess >= 0) dividend_skip = dividend_excess; else dividend_skip = 0;
    bigint_shift_words_right(dividend_skip, &dividend_top);
    divisor_excess = divisor_words - 2;
    if (divisor_excess >= 0) divisor_skip = divisor_excess; else divisor_skip = 0;
    bigint_shift_words_right(divisor_skip, &divisor_top);
    div_128_by_64(divisor_top.words[divisor_top.count - 1], dividend_top.words[dividend_top.count - 1], dividend_top.words[dividend_top.count - 2], &digit_word, &rem_word);
    digit->words[0] = digit_word;
    digit->count = 1;
    bigint_mul(digit, divisor, product, 1);
    goto end;
test:
    divisor_words = divisor->count;
    dividend_words = dividend->count;
    if (divisor_words < dividend_words) goto body;
    if (product->cap <= 0) {
        if ((err = bigint_grow_discard(2, product)) != 0) goto end;
    }
    product->words[0] = 0;
    product->count = 1;
    if (digit->cap <= 0) {
        if ((err = bigint_grow_discard(2, digit)) != 0) goto end;
    }
    digit->words[0] = 0;
    digit->count = 1;
    err = 0;
end:
    bigint_free(&dividend_top);
    bigint_free(&divisor_top);
    return err;
}
/* localdecomp:end func_L39_00513B90 */
