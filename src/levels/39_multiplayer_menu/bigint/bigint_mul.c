#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_005128F8.c, which this file was cut from */
extern void mem_set_checked(void *, s32, s32);
typedef struct {
    s32 cap;
    s32 count;
    unsigned long *words;
} S_00512A40_Big;
extern s32 bigint_mul(void *, void *, void *);

/* localdecomp:start func_L39_00513350 */
typedef struct { s32 cap; s32 n; unsigned long *d; } BigNum;

extern void bn_mul_add_word(unsigned long, void *, s32, s32, void *, s32);

/* Multiplies two big numbers, product = lhs * rhs, schoolbook style with one row of word
   multiply-adds per word of lhs, then trims the length. Parameters: lhs_ptr and rhs_ptr the
   factors, product_ptr receives the product. Returns 0 or the grow error. */
s32 bigint_mul(void *lhs_ptr, void *rhs_ptr, void *product_ptr) {
    BigNum *lhs = lhs_ptr;
    BigNum *rhs = rhs_ptr;
    BigNum *product = product_ptr;
    s32 rhs_words = rhs->n;
    s32 lhs_words = lhs->n;
    s32 len = rhs_words + lhs_words;
    s32 i;
    s32 err;
    unsigned long *product_words;

    if (product->cap < len) {
        err = bigint_grow_discard(len, (S_00512A40_Big *)product);
        if (err != 0) {
            return err;
        }
    }
    product_words = product->d;
    mem_set_checked(product_words, 0, len * 8);
    for (i = 0; i < lhs_words; i++) {
        bn_mul_add_word(lhs->d[i], rhs, 0, rhs_words, product, i);
    }
    while (len > 0 && product_words[--len] == 0) {
    }
    len++;
    product->n = len;
    return 0;
}
/* localdecomp:end func_L39_00513350 */
