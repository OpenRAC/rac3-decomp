#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_005128F8.c, which this file was cut from */
extern void mem_set_checked(void *, s32, s32);
extern s32 bigint_compare(void *, void *);

/* localdecomp:start func_L39_00512F78 */
typedef struct {
    s32 cap;
    s32 size;
    unsigned long *data;
} BigNum;

extern void mem_set_checked(void *, s32, s32);
extern s32 bigint_grow_discard(s32, void *);
extern void bn_mul_add_word(unsigned long, void *, s32, s32, void *, s32);
extern unsigned long func_1306F8(unsigned long, unsigned long);
extern s32 bigint_shift_words_right();
extern s32 bigint_trim(s32, void *);
extern s32 bigint_shift_bits_left(s32, void *);
extern void bigint_square_words(void *, void *);
extern s32 bigint_compare(void *, void *);
extern s32 bigint_sub_in_place(void *, void *);

/* Montgomery squaring, result = value * value * R^-1 mod modulus: it computes the cross products
   once, doubles them, adds the squares and then reduces word by word with the constant minv; a
   final subtraction of the modulus keeps the result below it. Parameters: value the number,
   modulus the modulus, minv its Montgomery constant, result receives the square. Returns 0 or an
   error. */
s32 montgomery_square(BigNum *value, BigNum *modulus, unsigned long minv, BigNum *result) {
    s32 modulus_words;
    s32 product_words;
    s32 value_words;
    s32 last;
    s32 i;
    s32 err;
    s32 comparison;
    unsigned long *result_words;

    modulus_words = modulus->size;
    product_words = modulus_words * 2;
    value_words = value->size;
    if (result->cap < product_words + 3) {
        err = bigint_grow_discard(product_words + 3, result);
        if (err != 0) {
            return err;
        }
    }
    result_words = result->data;
    last = value_words - 1;
    mem_set_checked(result_words, 0, modulus_words * 16 + 24);
    result->size = 1;
    for (i = 0; i < last; i++) {
        bn_mul_add_word(value->data[i], value, i + 1, value->size - i - 1, result, i * 2 + 1);
    }
    err = bigint_trim(product_words, result);
    if (err != 0) {
        return err;
    }
    err = bigint_shift_bits_left(1, result);
    if (err != 0) {
        return err;
    }
    bigint_square_words(value, result);
    for (i = 0; i < modulus_words; i++) {
        bn_mul_add_word(func_1306F8(result_words[i], minv), modulus, 0, modulus_words, result, i);
    }
    result->size = product_words + 1;
    bigint_shift_words_right(modulus_words, result);
    bigint_trim(modulus_words, result);
    comparison = bigint_compare(modulus, result);
    if (comparison < 0) {
        err = bigint_sub_in_place(modulus, result);
        if (err != 0) {
            return err;
        }
    } else if (comparison == 0) {
        result->data[0] = 0;
        result->size = 1;
    }
    return 0;
}
/* localdecomp:end func_L39_00512F78 */

/* localdecomp:start func_L39_00513178 */
typedef struct {
    s32 cap;
    s32 size;
    unsigned long *data;
} S_00513178;

extern void mem_set_checked(void *, s32, s32);
extern s32 bigint_grow_discard(s32, void *);
extern void bn_mul_add_word(unsigned long, void *, s32, s32, void *, s32);
extern unsigned long func_1306F8(unsigned long, unsigned long);
extern s32 bigint_shift_words_right();
extern s32 bigint_trim(s32, void *);
extern s32 bigint_compare(void *, void *);
extern s32 bigint_sub_in_place(void *, void *);

/* Montgomery multiplication, result = multiplicand * multiplier * R^-1 mod modulus, interleaving
   the multiply and the reduction word by word with the constant minv, and subtracting the
   modulus at the end when needed. Parameters: multiplicand and multiplier the factors, modulus
   the modulus, minv its constant, result receives the product. Returns 0 or an error. */
s32 montgomery_multiply(S_00513178 *multiplicand, S_00513178 *multiplier, S_00513178 *modulus, unsigned long minv, S_00513178 *result) {
    s32 modulus_words;
    s32 product_words;
    s32 i;
    s32 multiplicand_words;
    s32 err;
    unsigned long *multiplicand_data;
    unsigned long *result_words;

    modulus_words = modulus->size;
    product_words = modulus_words * 2;
    if (result->cap < product_words + 3) {
        err = bigint_grow_discard(product_words + 3, result);
        if (err != 0) {
            return err;
        }
    }
    result_words = result->data;
    i = 0;
    mem_set_checked(result_words, 0, modulus_words * 16 + 24);
    result->size = 1;
    multiplicand_words = multiplicand->size;
    multiplicand_data = multiplicand->data;
    for (; i < multiplicand_words; i++) {
        bn_mul_add_word(multiplicand_data[i], multiplier, 0, multiplier->size, result, i);
        bn_mul_add_word(func_1306F8(result_words[i], minv), modulus, 0, modulus_words, result, i);
    }
    for (; i < modulus_words; i++) {
        bn_mul_add_word(func_1306F8(result_words[i], minv), modulus, 0, modulus_words, result, i);
    }
    result->size = product_words + 1;
    bigint_shift_words_right(modulus_words, result);
    bigint_trim(modulus_words, result);
    if (bigint_compare(result, modulus) >= 0) {
        err = bigint_sub_in_place(modulus, result);
        if (err != 0) {
            return err;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_00513178 */
