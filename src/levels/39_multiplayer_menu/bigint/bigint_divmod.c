#include "common.h"

/* declared by functions of L39_005128F8.c, which this file was cut from */
typedef struct S_005128F8 { s32 n; s32 cap; void *data; } S_005128F8;
typedef struct {
    s32 cap;
    s32 count;
    unsigned long *words;
} S_00512A40_Big;
extern void func_L39_005128E8(s32 *);
extern s32 func_L39_00513808(void *, void *, void *);
extern s32 func_L39_00510F60(void *, void *);

/* localdecomp:start func_L39_00513470 */
typedef struct { s32 cap; s32 n; long *d; } BN_00513470;
/* defined later in this file, on S_00515030 (the same layout) */
extern s32 func_L39_00515030();

extern void func_L39_005128F8(void *);
extern s32 func_L39_00514EB8(s32, void *);
extern s32 func_L39_00510F60(void *, void *);
extern s32 func_L39_00510EF0(void *, void *);
extern s32 func_L39_00512A40(s32, void *);
extern s32 func_L39_00514AA0(void *, void *);
extern s32 func_L39_00511188(long, void *);
extern s32 func_L39_00513AD8(long, void *);
extern s32 func_L39_00513B90(void *, void *, void *, void *);
extern s32 func_L39_00514CF8(s32, void *);
extern void func_L39_00515088(s32, void *);
extern s32 func_L39_00511480(s32, void *);
extern s32 func_L39_005151E8(void *, s32 *);

/* Big number division: quotient = dividend / divisor and remainder = dividend mod divisor. Both
   operands are first shifted so the divisor's top word has its top bit set (and shifted back
   afterwards), then the quotient is built one word at a time by estimating a digit from the top
   words and correcting it. A zero divisor gives 0x106. Parameters: dividend, divisor, quotient
   and remainder the numbers. Returns 0 or an error. */
s32 func_L39_00513470(BN_00513470 *dividend, BN_00513470 *divisor, BN_00513470 *quotient, BN_00513470 *remainder) {
    BN_00513470 digit;
    BN_00513470 digit_product;
    s32 shift;
    s32 err;
    s32 dividend_words;
    s32 divisor_words;
    s32 i;

    func_L39_005128E8((s32 *)&digit);
    func_L39_005128E8((s32 *)&digit_product);
    do {
        if (quotient->cap <= 0) {
            if ((err = func_L39_00512A40(2, quotient)) != 0) break;
        }
        *quotient->d = 0;
        quotient->n = 1;
        if (func_L39_00510F60(dividend, divisor) < 0) {
            err = func_L39_00510EF0(dividend, remainder);
            break;
        }
        if ((err = func_L39_005151E8(divisor, &shift)) != 0) break;
        err = 0x106;
        if (shift == 0x40) break;
        if (shift > 0) {
            if ((err = func_L39_00514EB8(shift, divisor)) != 0) break;
            if ((err = func_L39_00514EB8(shift, dividend)) != 0) break;
        }
        dividend_words = dividend->n;
        divisor_words = divisor->n;
        if ((err = func_L39_00510EF0(dividend, remainder)) != 0) break;
        if (divisor_words < dividend_words) {
            if ((err = func_L39_00515030(dividend_words - divisor_words, remainder)) != 0) break;
        } else {
            *quotient->d = 1;
            quotient->n = 1;
            if ((err = func_L39_00514AA0(divisor, remainder)) != 0) break;
        }
        if ((err = func_L39_00512A40(dividend_words, &digit_product)) != 0) break;
        if ((err = func_L39_00512A40(2, &digit)) != 0) break;
        for (i = dividend_words - divisor_words - 1; i >= 0; i--) {
            if (func_L39_00510F60(remainder, divisor) >= 0) {
                if ((err = func_L39_00514AA0(divisor, remainder)) != 0) break;
                if ((err = func_L39_00511188(1, quotient)) != 0) break;
            }
            if ((err = func_L39_00513AD8(dividend->d[i], remainder)) != 0) break;
            if ((err = func_L39_00514CF8(1, quotient)) != 0) break;
            if (divisor_words < remainder->n) {
                if ((err = func_L39_00513B90(remainder, divisor, &digit, &digit_product)) != 0) break;
                while (func_L39_00510F60(&digit_product, remainder) > 0) {
                    if ((err = func_L39_00511480(1, &digit)) != 0) break;
                    if ((err = func_L39_00514AA0(divisor, &digit_product)) != 0) break;
                }
                if (err != 0) break;
                if ((err = func_L39_00511188(*digit.d, quotient)) != 0) break;
                if ((err = func_L39_00514AA0(&digit_product, remainder)) != 0) break;
            }
        }
        if (err != 0) break;
        if (shift > 0) {
            func_L39_00515088(shift, remainder);
            func_L39_00515088(shift, dividend);
            func_L39_00515088(shift, divisor);
        }
        if (func_L39_00510F60(remainder, divisor) < 0) break;
        if ((err = func_L39_00514AA0(divisor, remainder)) != 0) break;
        err = func_L39_00511188(1, quotient);
    } while (0);
    func_L39_005128F8(&digit);
    func_L39_005128F8(&digit_product);
    return err;
}
/* localdecomp:end func_L39_00513470 */

/* localdecomp:start func_L39_00513808 */
/* Big number remainder: rem = dividend mod divisor, the same algorithm as bigint_divmod without
   keeping the quotient. A zero divisor gives 0x107. Parameters: dividend, divisor and rem the
   numbers. Returns 0 or an error. */
s32 func_L39_00513808(void *dividend, void *divisor, void *rem) {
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

    func_L39_005128E8((s32 *)&digit);
    func_L39_005128E8((s32 *)&digit_product);
    do {
        if (func_L39_00510F60(num, den) < 0) {
            err = func_L39_00510EF0(num, result);
            break;
        }
        if ((err = func_L39_005151E8(den, &shift)) != 0) break;
        err = 0x107;
        if (shift == 0x40) break;
        if (shift > 0) {
            if ((err = func_L39_00514EB8(shift, den)) != 0) break;
            if ((err = func_L39_00514EB8(shift, num)) != 0) break;
        }
        num_words = num->n;
        den_words = den->n;
        if ((err = func_L39_00510EF0(num, result)) != 0) break;
        if (den_words < num_words) {
            if ((err = func_L39_00515030(num_words - den_words, result)) != 0) break;
        } else {
            if ((err = func_L39_00514AA0(den, result)) != 0) break;
        }
        if ((err = func_L39_00512A40(num_words, &digit_product)) != 0) break;
        if ((err = func_L39_00512A40(2, &digit)) != 0) break;
        for (i = num_words - den_words - 1; i >= 0; i--) {
            if (func_L39_00510F60(result, den) >= 0) {
                if ((err = func_L39_00514AA0(den, result)) != 0) break;
            }
            if ((err = func_L39_00513AD8(num->d[i], result)) != 0) break;
            if (den_words < result->n) {
                if ((err = func_L39_00513B90(result, den, &digit, &digit_product)) != 0) break;
                while (func_L39_00510F60(&digit_product, result) > 0) {
                    if ((err = func_L39_00514AA0(den, &digit_product)) != 0) break;
                }
                if (err != 0) break;
                if ((err = func_L39_00514AA0(&digit_product, result)) != 0) break;
            }
        }
        if (err != 0) break;
        if (shift > 0) {
            func_L39_00515088(shift, result);
            func_L39_00515088(shift, num);
            func_L39_00515088(shift, den);
        }
        if (func_L39_00510F60(result, den) < 0) break;
        err = func_L39_00514AA0(den, result);
    } while (0);
    func_L39_005128F8(&digit);
    func_L39_005128F8(&digit_product);
    return err;
}
/* localdecomp:end func_L39_00513808 */

/* localdecomp:start func_L39_00513AD8 */
typedef struct { s32 cap; s32 count; unsigned long *data; } S_00513AD8;
extern s32 func_L39_004F7538(void *, void *, s32);
extern s32 func_L39_00512948(s32, S_00513AD8 *);
/* Multiplies a big number by 2^64 and puts low_word in the lowest word (a one-word shift up),
   growing the number when needed. A number whose top word is zero just becomes low_word.
   Parameters: low_word the new low word, num the number. Returns 0 or the grow error. */
s32 func_L39_00513AD8(long low_word, void *num) {
    S_00513AD8 *big = num;
    s32 words = big->count;
    unsigned long *word_data = big->data;
    s32 bytes = words * 8;
    s32 needed_words = words + 1;
    unsigned long *dest = big->data;
    s32 err;
    if (word_data[words - 1] != 0) {
        if (big->cap < needed_words) {
            err = func_L39_00512948(words + 2, big);
            if (err != 0) {
                return err;
            }
            dest = big->data;
        }
        func_L39_004F7538(dest + 1, dest, bytes);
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
} S_00513B90;
extern void func_L39_00513D50(unsigned long, unsigned long, unsigned long, unsigned long *, unsigned long *);
extern s32 func_L39_00513350(void *, void *, void *, s32);

/* Estimates one quotient digit of a division from the top words of the dividend and the divisor
   (using the 128 by 64 bit division) and multiplies it back by the divisor. When the dividend is
   not longer than the divisor, both results are zero. Parameters: dividend_ptr and divisor_ptr
   the numbers, digit_ptr receives the digit, product_ptr receives digit times divisor. Returns 0
   or an error. */
s32 func_L39_00513B90(void *dividend_ptr, void *divisor_ptr, void *digit_ptr, void *product_ptr) {
    S_00513B90 *dividend = dividend_ptr;
    S_00513B90 *divisor = divisor_ptr;
    S_00513B90 *digit = digit_ptr;
    S_00513B90 *product = product_ptr;
    S_00513B90 dividend_top;
    S_00513B90 divisor_top;
    unsigned long digit_word;
    unsigned long rem_word;
    s32 dividend_words, divisor_words;
    s32 dividend_excess, dividend_skip, divisor_excess, divisor_skip;
    s32 err;

    func_L39_005128E8((s32 *) &dividend_top);
    func_L39_005128E8((s32 *) &divisor_top);
    goto test;
body:
    if ((err = func_L39_00510EF0(dividend, &dividend_top)) != 0) goto end;
    if ((err = func_L39_00510EF0(divisor, &divisor_top)) != 0) goto end;
    dividend_excess = dividend_words - 3;
    if (dividend_excess >= 0) dividend_skip = dividend_excess; else dividend_skip = 0;
    func_L39_00515030(dividend_skip, &dividend_top);
    divisor_excess = divisor_words - 2;
    if (divisor_excess >= 0) divisor_skip = divisor_excess; else divisor_skip = 0;
    func_L39_00515030(divisor_skip, &divisor_top);
    func_L39_00513D50(divisor_top.words[divisor_top.count - 1], dividend_top.words[dividend_top.count - 1], dividend_top.words[dividend_top.count - 2], &digit_word, &rem_word);
    digit->words[0] = digit_word;
    digit->count = 1;
    func_L39_00513350(digit, divisor, product, 1);
    goto end;
test:
    divisor_words = divisor->count;
    dividend_words = dividend->count;
    if (divisor_words < dividend_words) goto body;
    if (product->cap <= 0) {
        if ((err = func_L39_00512A40(2, product)) != 0) goto end;
    }
    product->words[0] = 0;
    product->count = 1;
    if (digit->cap <= 0) {
        if ((err = func_L39_00512A40(2, digit)) != 0) goto end;
    }
    digit->words[0] = 0;
    digit->count = 1;
    err = 0;
end:
    func_L39_005128F8(&dividend_top);
    func_L39_005128F8(&divisor_top);
    return err;
}
/* localdecomp:end func_L39_00513B90 */
