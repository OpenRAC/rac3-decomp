#include "common.h"

/* localdecomp:start func_L39_005128F8 */
extern void func_L39_004F74E8(void *, s32, s32);
extern void func_L39_004F7620(void *);
typedef struct S_005128F8 { s32 n; s32 cap; void *data; } S_005128F8;

/* Clears and frees the word array of a big number and resets the record to empty. Parameter num
   is the record. */
void func_L39_005128F8(S_005128F8 *num) {
    if (num->data != 0) {
        func_L39_004F74E8(num->data, 0, num->n << 3);
        func_L39_004F7620(num->data);
        num->data = 0;
    }
    num->n = 0;
    num->cap = 0;
}
/* localdecomp:end func_L39_005128F8 */

/* localdecomp:start func_L39_00512948 */
typedef struct { s32 cap; s32 count; unsigned long *data; } S_00512948;
extern void *func_L39_004F7590(s32);
extern void func_L39_004F7510(void *, void *, s32);
extern void func_L39_004F74E8(void *, s32, s32);
extern void func_L39_004F7620(void *);
/* Makes room for words_needed words in a big number, keeping its current words (copies them to a
   new array). Returns 0, or 0x100 when out of memory (the number is then freed). Parameters:
   words_needed the words wanted, num the number. */
s32 func_L39_00512948(s32 words_needed, S_00512948 *num) {
    unsigned long *new_data;
    s32 size = words_needed * 8;

    if (num->cap >= words_needed) {
        return 0;
    }
    if (num->data == 0) {
        num->cap = words_needed;
        num->data = func_L39_004F7590(size);
        if (num->data == 0) {
            num->cap = 0;
            return 0x100;
        }
        return 0;
    }
    new_data = func_L39_004F7590(size);
    if (new_data != 0) {
        func_L39_004F7510(new_data, num->data, num->count * 8);
        func_L39_004F74E8(num->data, 0, num->cap * 8);
        func_L39_004F7620(num->data);
        num->cap = words_needed;
        num->data = new_data;
        return 0;
    }
    func_L39_004F74E8(num->data, 0, num->cap * 8);
    func_L39_004F7620(num->data);
    num->cap = 0;
    num->count = 0;
    num->data = 0;
    return 0x100;
}
/* localdecomp:end func_L39_00512948 */

/* localdecomp:start func_L39_00512A40 */
typedef struct {
    s32 cap;
    s32 count;
    unsigned long *words;
} S_00512A40_Big;

extern void *func_L39_004F7590(s32);
extern void func_L39_004F74E8(void *, s32, s32);
extern void func_L39_004F7620(void *);

/* Makes room for words_needed words in a big number without keeping its words: the old array is
   cleared and freed, and the length is set to 0. Returns 0, or 0x100 when out of memory.
   Parameters: words_needed the words wanted, num the number. */
s32 func_L39_00512A40(s32 words_needed, S_00512A40_Big *num) {
    unsigned long *new_words;
    s32 status;
    s32 size = words_needed * 8;

    if (num->cap >= words_needed) {
        return 0;
    }
    if (num->words == 0) {
        num->cap = words_needed;
        num->words = func_L39_004F7590(size);
        if (num->words == 0) {
            num->cap = 0;
            return 0x100;
        }
        return 0;
    }
    new_words = func_L39_004F7590(size);
    if (new_words != 0) {
        func_L39_004F74E8(num->words, 0, num->cap * 8);
        func_L39_004F7620(num->words);
        num->cap = words_needed;
        num->words = new_words;
        status = 0;
    } else {
        func_L39_004F74E8(num->words, 0, num->cap * 8);
        func_L39_004F7620(num->words);
        num->cap = 0;
        num->words = 0;
        status = 0x100;
    }
    num->count = 0;
    return status;
}
/* localdecomp:end func_L39_00512A40 */

/* localdecomp:start func_L39_00512B20 */
extern void func_L39_005128E8(s32 *);
extern s32 func_L39_00513350(void *, void *, void *);
extern s32 func_L39_00513808(void *, void *, void *);
/* Multiplies two big numbers and reduces the product by a third: result = (factor_a * factor_b)
   mod modulus, through a temporary. Parameters: factor_a, factor_b, modulus, result. Returns 0
   or an error. */
s32 func_L39_00512B20(void *factor_a, void *factor_b, void *modulus, void *result) {
    s32 product[4];
    s32 status;
    func_L39_005128E8(product);
    status = func_L39_00513350(factor_a, factor_b, product);
    if (status == 0) status = func_L39_00513808(product, modulus, result);
    func_L39_005128F8((S_005128F8 *)product);
    return status;
}
/* localdecomp:end func_L39_00512B20 */

/* localdecomp:start func_L39_00512BA8 */
typedef struct { s32 cap; s32 n; long *d; } S_00512BA8;
extern void func_L39_005128E8(s32 *);
extern s32 func_L39_00510F60(void *, void *);
extern s32 func_L39_005141B0(void *, void *, void *, void *, void *);

/* Checks that value has an inverse modulo modulus: it runs the extended Euclid step
   (func_L39_005141B0) and returns 0x10B when the greatest common divisor is not 1. A value not
   below the modulus gives 0x107 (zero modulus) or 0x108. Parameters: value, modulus, ctx the
   temporaries. */
s32 func_L39_00512BA8(void *value, S_00512BA8 *modulus, void *ctx) {
    S_00512BA8 coeff;
    S_00512BA8 gcd;

    s32 status;

    func_L39_005128E8((s32 *)&coeff);
    func_L39_005128E8((s32 *)&gcd);
    for (;;) {
        if (func_L39_00510F60(value, modulus) >= 0) {
            status = modulus->d[modulus->n - 1] == 0 ? 0x107 : 0x108;
            break;
        }
        status = func_L39_005141B0(value, modulus, ctx, &coeff, &gcd);
        if (status != 0) break;
        if (gcd.n != 1 || gcd.d[0] != 1) status = 0x10B;
        break;
    }
    func_L39_005128F8((S_005128F8 *)&coeff);
    func_L39_005128F8((S_005128F8 *)&gcd);
    return status;
}
/* localdecomp:end func_L39_00512BA8 */
