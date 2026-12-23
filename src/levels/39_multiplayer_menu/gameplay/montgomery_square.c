#include "common.h"

/* declared by functions of L39_005128F8.c, which this file was cut from */
extern void func_L39_004F74E8(void *, s32, s32);
extern s32 func_L39_00510F60(void *, void *);

/* localdecomp:start func_L39_00512F78 */
typedef struct {
    s32 cap;
    s32 size;
    unsigned long *data;
} S_00512F78;

extern void func_L39_004F74E8(void *, s32, s32);
extern s32 func_L39_00512A40(s32, void *);
extern void func_L39_00515258(unsigned long, void *, s32, s32, void *, s32);
extern unsigned long func_1306F8(unsigned long, unsigned long);
extern s32 func_L39_00515030();
extern s32 func_L39_00515180(s32, void *);
extern s32 func_L39_00514EB8(s32, void *);
extern void func_L39_00515438(void *, void *);
extern s32 func_L39_00510F60(void *, void *);
extern s32 func_L39_00514AA0(void *, void *);

/* Montgomery squaring, result = value * value * R^-1 mod modulus: it computes the cross products
   once, doubles them, adds the squares and then reduces word by word with the constant minv; a
   final subtraction of the modulus keeps the result below it. Parameters: value the number,
   modulus the modulus, minv its Montgomery constant, result receives the square. Returns 0 or an
   error. */
s32 func_L39_00512F78(S_00512F78 *value, S_00512F78 *modulus, unsigned long minv, S_00512F78 *result) {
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
        err = func_L39_00512A40(product_words + 3, result);
        if (err != 0) {
            return err;
        }
    }
    result_words = result->data;
    last = value_words - 1;
    func_L39_004F74E8(result_words, 0, modulus_words * 16 + 24);
    result->size = 1;
    for (i = 0; i < last; i++) {
        func_L39_00515258(value->data[i], value, i + 1, value->size - i - 1, result, i * 2 + 1);
    }
    err = func_L39_00515180(product_words, result);
    if (err != 0) {
        return err;
    }
    err = func_L39_00514EB8(1, result);
    if (err != 0) {
        return err;
    }
    func_L39_00515438(value, result);
    for (i = 0; i < modulus_words; i++) {
        func_L39_00515258(func_1306F8(result_words[i], minv), modulus, 0, modulus_words, result, i);
    }
    result->size = product_words + 1;
    func_L39_00515030(modulus_words, result);
    func_L39_00515180(modulus_words, result);
    comparison = func_L39_00510F60(modulus, result);
    if (comparison < 0) {
        err = func_L39_00514AA0(modulus, result);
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

extern void func_L39_004F74E8(void *, s32, s32);
extern s32 func_L39_00512A40(s32, void *);
extern void func_L39_00515258(unsigned long, void *, s32, s32, void *, s32);
extern unsigned long func_1306F8(unsigned long, unsigned long);
extern s32 func_L39_00515030();
extern s32 func_L39_00515180(s32, void *);
extern s32 func_L39_00510F60(void *, void *);
extern s32 func_L39_00514AA0(void *, void *);

/* Montgomery multiplication, result = multiplicand * multiplier * R^-1 mod modulus, interleaving
   the multiply and the reduction word by word with the constant minv, and subtracting the
   modulus at the end when needed. Parameters: multiplicand and multiplier the factors, modulus
   the modulus, minv its constant, result receives the product. Returns 0 or an error. */
s32 func_L39_00513178(S_00513178 *multiplicand, S_00513178 *multiplier, S_00513178 *modulus, unsigned long minv, S_00513178 *result) {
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
        err = func_L39_00512A40(product_words + 3, result);
        if (err != 0) {
            return err;
        }
    }
    result_words = result->data;
    i = 0;
    func_L39_004F74E8(result_words, 0, modulus_words * 16 + 24);
    result->size = 1;
    multiplicand_words = multiplicand->size;
    multiplicand_data = multiplicand->data;
    for (; i < multiplicand_words; i++) {
        func_L39_00515258(multiplicand_data[i], multiplier, 0, multiplier->size, result, i);
        func_L39_00515258(func_1306F8(result_words[i], minv), modulus, 0, modulus_words, result, i);
    }
    for (; i < modulus_words; i++) {
        func_L39_00515258(func_1306F8(result_words[i], minv), modulus, 0, modulus_words, result, i);
    }
    result->size = product_words + 1;
    func_L39_00515030(modulus_words, result);
    func_L39_00515180(modulus_words, result);
    if (func_L39_00510F60(result, modulus) >= 0) {
        err = func_L39_00514AA0(modulus, result);
        if (err != 0) {
            return err;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_00513178 */
