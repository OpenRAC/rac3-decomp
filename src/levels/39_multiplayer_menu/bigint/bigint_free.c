#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_005128F8 */
extern void mem_set_checked(void *, s32, s32);
extern void lib_free(void *);
typedef struct S_005128F8 { s32 n; s32 cap; void *data; } S_005128F8;

/* Clears and frees the word array of a big number and resets the record to empty. Parameter num
   is the record. */
void bigint_free(S_005128F8 *num) {
    if (num->data != 0) {
        mem_set_checked(num->data, 0, num->n << 3);
        lib_free(num->data);
        num->data = 0;
    }
    num->n = 0;
    num->cap = 0;
}
/* localdecomp:end func_L39_005128F8 */

/* localdecomp:start func_L39_00512948 */
typedef struct { s32 cap; s32 count; unsigned long *data; } BigNum;
extern void *lib_malloc(s32);
extern void mem_copy_checked(void *, void *, s32);
extern void mem_set_checked(void *, s32, s32);
extern void lib_free(void *);
/* Makes room for words_needed words in a big number, keeping its current words (copies them to a
   new array). Returns 0, or 0x100 when out of memory (the number is then freed). Parameters:
   words_needed the words wanted, num the number. */
s32 bigint_grow_keep(s32 words_needed, BigNum *num) {
    unsigned long *new_data;
    s32 size = words_needed * 8;

    if (num->cap >= words_needed) {
        return 0;
    }
    if (num->data == 0) {
        num->cap = words_needed;
        num->data = lib_malloc(size);
        if (num->data == 0) {
            num->cap = 0;
            return 0x100;
        }
        return 0;
    }
    new_data = lib_malloc(size);
    if (new_data != 0) {
        mem_copy_checked(new_data, num->data, num->count * 8);
        mem_set_checked(num->data, 0, num->cap * 8);
        lib_free(num->data);
        num->cap = words_needed;
        num->data = new_data;
        return 0;
    }
    mem_set_checked(num->data, 0, num->cap * 8);
    lib_free(num->data);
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

extern void *lib_malloc(s32);
extern void mem_set_checked(void *, s32, s32);
extern void lib_free(void *);

/* Makes room for words_needed words in a big number without keeping its words: the old array is
   cleared and freed, and the length is set to 0. Returns 0, or 0x100 when out of memory.
   Parameters: words_needed the words wanted, num the number. */
s32 bigint_grow_discard(s32 words_needed, S_00512A40_Big *num) {
    unsigned long *new_words;
    s32 status;
    s32 size = words_needed * 8;

    if (num->cap >= words_needed) {
        return 0;
    }
    if (num->words == 0) {
        num->cap = words_needed;
        num->words = lib_malloc(size);
        if (num->words == 0) {
            num->cap = 0;
            return 0x100;
        }
        return 0;
    }
    new_words = lib_malloc(size);
    if (new_words != 0) {
        mem_set_checked(num->words, 0, num->cap * 8);
        lib_free(num->words);
        num->cap = words_needed;
        num->words = new_words;
        status = 0;
    } else {
        mem_set_checked(num->words, 0, num->cap * 8);
        lib_free(num->words);
        num->cap = 0;
        num->words = 0;
        status = 0x100;
    }
    num->count = 0;
    return status;
}
/* localdecomp:end func_L39_00512A40 */

/* localdecomp:start func_L39_00512B20 */
extern void bigint_init(s32 *);
extern s32 bigint_mul(void *, void *, void *);
extern s32 bigint_mod(void *, void *, void *);
/* Multiplies two big numbers and reduces the product by a third: result = (factor_a * factor_b)
   mod modulus, through a temporary. Parameters: factor_a, factor_b, modulus, result. Returns 0
   or an error. */
s32 bigint_mul_mod(void *factor_a, void *factor_b, void *modulus, void *result) {
    s32 product[4];
    s32 status;
    bigint_init(product);
    status = bigint_mul(factor_a, factor_b, product);
    if (status == 0) status = bigint_mod(product, modulus, result);
    bigint_free((S_005128F8 *)product);
    return status;
}
/* localdecomp:end func_L39_00512B20 */

/* localdecomp:start func_L39_00512BA8 */
typedef struct { s32 cap; s32 n; long *d; } S_00512BA8;
extern void bigint_init(s32 *);
extern s32 bigint_compare(void *, void *);
extern s32 bigint_ext_gcd(void *, void *, void *, void *, void *);

/* Checks that value has an inverse modulo modulus: it runs the extended Euclid step
   (`bigint_ext_gcd`) and returns 0x10B when the greatest common divisor is not 1. A value not
   below the modulus gives 0x107 (zero modulus) or 0x108. Parameters: value, modulus, ctx the
   temporaries. */
s32 bigint_check_inverse_exists(void *value, S_00512BA8 *modulus, void *ctx) {
    S_00512BA8 coeff;
    S_00512BA8 gcd;

    s32 status;

    bigint_init((s32 *)&coeff);
    bigint_init((s32 *)&gcd);
    for (;;) {
        if (bigint_compare(value, modulus) >= 0) {
            status = modulus->d[modulus->n - 1] == 0 ? 0x107 : 0x108;
            break;
        }
        status = bigint_ext_gcd(value, modulus, ctx, &coeff, &gcd);
        if (status != 0) break;
        if (gcd.n != 1 || gcd.d[0] != 1) status = 0x10B;
        break;
    }
    bigint_free((S_005128F8 *)&coeff);
    bigint_free((S_005128F8 *)&gcd);
    return status;
}
/* localdecomp:end func_L39_00512BA8 */
