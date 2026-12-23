#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_0050B2B8 */
typedef struct {
    unsigned long *d;
    s32 top;
    s32 dmax;
    s32 neg;
    s32 flags;
} BigNum;
typedef struct {
    s32 tos;
    BigNum bn[1];
} BigNumCtx;
typedef struct {
    s32 use_word;
    s32 ri_bits;
    s32 ri;
    BigNum RR;
    BigNum N;
    BigNum Ni;
    unsigned long n0;
} Mont_0050B2B8;

struct BN_0050B748;
extern struct BN_0050B748 *bn_expand(struct BN_0050B748 *, s32);
extern void bn_sqr_normal(unsigned long *, unsigned long *, s32, unsigned long *);
extern void bn_mul_normal(unsigned long *, unsigned long *, s32, unsigned long *, s32);
extern void bn_mont_reduce_words(unsigned long *, unsigned long *, unsigned long *, s32, unsigned long);
extern void bn_fix_top(void *);

/* BN_mod_mul_montgomery: Montgomery multiplication: r = a * b * R^-1 mod N (a squaring when a
   and b are the same), followed by the Montgomery reduction. Parameters: r the result, a and b
   the factors, mont the Montgomery context, ctx the temporaries. Returns 1 on success, 0 on
   failure. */
s32 BN_mod_mul_montgomery(BigNum *r, BigNum *a, BigNum *b, Mont_0050B2B8 *mont, BigNumCtx *ctx) {
    BigNum *product, *sqr_scratch;
    s32 ok;
    s32 i, num_words, product_words;

    ok = 0;
    num_words = mont->ri;
    product = &ctx->bn[ctx->tos++];
    sqr_scratch = &ctx->bn[ctx->tos++];

    product_words = num_words * 2;
    if (((product_words <= product->dmax) ? product : (BigNum *)bn_expand((struct BN_0050B748 *)product, product_words)) == 0) goto err;
    if (((num_words * 2 <= r->dmax) ? r : (BigNum *)bn_expand((struct BN_0050B748 *)r, num_words * 2)) == 0) goto err;

    if (a == b) {
        if (((num_words * 2 <= sqr_scratch->dmax) ? sqr_scratch : (BigNum *)bn_expand((struct BN_0050B748 *)sqr_scratch, num_words * 2)) == 0) goto err;
        bn_sqr_normal(product->d, a->d, a->top, sqr_scratch->d);
    } else {
        bn_mul_normal(product->d, a->d, a->top, b->d, b->top);
    }
    for (i = a->top + b->top; i < num_words * 2; i++) product->d[i] = 0;
    product->top = product_words;
    product->neg = 0;
    ok = 1;
    bn_mont_reduce_words(r->d, product->d, mont->N.d, num_words, mont->n0);
    r->neg = 0;
    r->top = num_words;
    bn_fix_top(r);
err:
    ctx->tos -= 2;
    return ok;
}
/* localdecomp:end func_L39_0050B2B8 */

/* localdecomp:start func_L39_0050B4C0 */
typedef struct {
    unsigned long *d;
    s32 top;
    s32 dmax;
    s32 neg;
    s32 flags;
} BN_0050B4C0;
typedef struct {
    s32 tos;
    BN_0050B4C0 bn[1];
} Ctx_0050B4C0;
typedef struct {
    s32 use_word;
    s32 ri_bits;
    s32 ri;
    BN_0050B4C0 RR;
    BN_0050B4C0 N;
    BN_0050B4C0 Ni;
    unsigned long n0;
} Mont_0050B4C0;

extern void *BN_copy(void *, void *);
extern unsigned long func_001306F8(unsigned long, unsigned long);
extern unsigned long bn_mul_add_words(unsigned long *, unsigned long *, s32, unsigned long);
extern void bn_fix_top(void *);
extern s32 BN_rshift(struct BN_0050B748 *, struct BN_0050B748 *, s32);
extern s32 BN_ucmp(BN_0050B4C0 *, BN_0050B4C0 *);
extern s32 BN_usub(BN_0050B4C0 *, BN_0050B4C0 *, BN_0050B4C0 *);

/* OpenSSL BN_from_montgomery */
/* BN_from_montgomery: Montgomery reduction: converts a big number out of Montgomery form (r = a * R^-1 mod N), word by word, with a final conditional subtraction of N.
 * Parameters: ret the result, a the input, mont the Montgomery context. Returns 1 on success, 0 on failure. */
s32 BN_from_montgomery(BN_0050B4C0 *ret, BN_0050B4C0 *a, Mont_0050B4C0 *mont, Ctx_0050B4C0 *ctx) {
    BN_0050B4C0 *modulus, *work;
    unsigned long *ap, *mod_digits, *low_pos, *high_pos, n0, word, carry;
    s32 ri_words, mod_words, work_words, i;
    s32 ok;

    ok = 0;
    work = &ctx->bn[ctx->tos];
    if (!BN_copy(work, a)) goto err1;
    modulus = &mont->N;
    ri_words = mont->ri;
    mod_words = modulus->top;
    if ((ri_words == 0) || (mod_words == 0)) {
        work->top = 0;
        return 1;
    }
    work_words = mod_words + ri_words + 1;
    if (((work_words <= work->dmax) ? work : (BN_0050B4C0 *)bn_expand((struct BN_0050B748 *)work, work_words)) == 0) goto err1;
    if (((work_words <= ret->dmax) ? ret : (BN_0050B4C0 *)bn_expand((struct BN_0050B748 *)ret, work_words)) == 0) goto err1;

    work->neg = a->neg ^ modulus->neg;
    mod_digits = modulus->d;
    low_pos = work->d;
    high_pos = &work->d[mod_words];
    for (i = work->top; i < work_words; i++) work->d[i] = 0;
    work->top = work_words;

    carry = 0;
    n0 = mont->n0;
    for (i = 0; i < mod_words; i++) {
        word = bn_mul_add_words(low_pos, mod_digits, mod_words, func_001306F8(low_pos[0], n0));
        low_pos++;
        word += carry;
        carry = word < carry;
        *high_pos += word;
        carry += *high_pos < word;
        high_pos++;
    }
    *high_pos = carry;
    bn_fix_top(work);
    BN_rshift((struct BN_0050B748 *)ret, (struct BN_0050B748 *)work, mont->ri * 64);
    if (BN_ucmp(ret, &mont->N) >= 0) BN_usub(ret, ret, &mont->N);
    ok = 1;
err1:
    return ok;
}
/* localdecomp:end func_L39_0050B4C0 */

/* localdecomp:start func_L39_0050B6F0 */
typedef struct {
    s32 use_word;
    s32 ri_bits;
    s32 ri;
    BigNum RR;
    BigNum N;
    BigNum Ni;
    unsigned long n0;
    s32 flags;
} MontgomeryCtx;

extern void BN_free(void *);
extern void CRYPTO_free(void *);

/* OpenSSL BN_MONT_CTX_free */
/* BN_MONT_CTX_free: Frees a Montgomery context: its three big numbers, and the structure when it was heap allocated. A null pointer is ignored.
 * Parameter mont is the context. */
void BN_MONT_CTX_free(MontgomeryCtx *mont) {
    BN_free(&mont->RR);
    BN_free(&mont->N);
    BN_free(&mont->Ni);
    if (mont->flags & 1) CRYPTO_free(mont);
}
/* localdecomp:end func_L39_0050B6F0 */

/* localdecomp:start func_L39_0050B748 */
typedef struct BN_0050B748 {
    unsigned long *d;
    s32 top;
    s32 dmax;
    s32 neg;
} BN_0050B748;
extern s32 BN_set_word(BN_0050B748 *, unsigned long);
extern BN_0050B748 *bn_expand(BN_0050B748 *, s32);
extern void bn_fix_top(void *);

/* BN_rshift (OpenSSL 0.9.x bn_shift.c) */
/* BN_rshift: Shifts a big number right: r = a >> n. Whole words are dropped first, the rest by shifting each word and carrying the low bits down.
 * Parameters: r the result, a the source, n the shift in bits. Returns 1, or 0 on failure. */
s32 BN_rshift(BN_0050B748 *r, BN_0050B748 *a, s32 n) {
    s32 i, j, word_shift, carry_shift, bit_shift;
    unsigned long *dst, *src;
    unsigned long word, low_bits;

    word_shift = n / 64;
    bit_shift = n % 64;
    carry_shift = 64 - bit_shift;
    if (word_shift > a->top) {
        BN_set_word(r, 0);
        return 1;
    }
    if (r != a) {
        if (((a->top - word_shift + 2 <= r->dmax) ? r : bn_expand(r, a->top - word_shift + 2)) == 0) {
            return 0;
        }
        r->neg = a->neg;
    }
    src = &a->d[word_shift];
    dst = r->d;
    j = a->top - word_shift;
    r->top = j;
    if (bit_shift == 0) {
        for (i = j + 1; i > 0; i--) {
            *(dst++) = *(src++);
        }
    } else {
        word = *(src++);
        for (i = 1; i < j; i++) {
            low_bits = word >> bit_shift;
            word = *(src++);
            *(dst++) = low_bits | (word << carry_shift);
        }
        *(dst++) = word >> bit_shift;
        *dst = 0;
    }
    bn_fix_top(r);
    return 1;
}
/* localdecomp:end func_L39_0050B748 */

/* localdecomp:start func_L39_0050B8C8 */
typedef struct {
    unsigned long *d;
    s32 top;
    s32 dmax;
    s32 neg;
    s32 flags;
} BN_0050B8C8;
typedef struct {
    s32 tos;
    BN_0050B8C8 bn[1];
} Ctx_0050B8C8;

extern void bn_sqr_normal(unsigned long *, unsigned long *, s32, unsigned long *);
extern void *BN_copy(void *, void *);

/* OpenSSL BN_sqr */
/* BN_sqr: Squares a big number: r = a * a, using bn_sqr_normal on a buffer in the context.
 * Parameters: r the result, a the number, ctx the temporaries. Returns 1 on success, 0 on failure. */
s32 BN_sqr(BN_0050B8C8 *r, BN_0050B8C8 *a, Ctx_0050B8C8 *ctx) {
    s32 product_words, num_words;
    BN_0050B8C8 *tmp, *product;
    unsigned long scratch4[8];
    unsigned long scratch8[16];

    tmp = &ctx->bn[ctx->tos];
    product = (a != r) ? r : &ctx->bn[ctx->tos + 1];

    num_words = a->top;
    if (num_words <= 0) {
        r->top = 0;
        return 1;
    }
    product_words = num_words + num_words;
    if (((product_words <= product->dmax) ? product : (BN_0050B8C8 *)bn_expand((void *)product, product_words)) == 0) return 0;
    product->top = product_words;
    product->neg = 0;

    if (num_words == 4) {
        bn_sqr_normal(product->d, a->d, 4, scratch4);
    } else if (num_words == 8) {
        bn_sqr_normal(product->d, a->d, 8, scratch8);
    } else {
        if (((product_words <= tmp->dmax) ? tmp : (BN_0050B8C8 *)bn_expand((void *)tmp, product_words)) == 0) return 0;
        bn_sqr_normal(product->d, a->d, num_words, tmp->d);
    }

    if ((product_words > 0) && (product->d[product_words - 1] == 0)) product->top--;
    if (product != r) BN_copy(r, product);
    return 1;
}
/* localdecomp:end func_L39_0050B8C8 */

/* localdecomp:start func_L39_0050BA58 */
extern unsigned long bn_mul_words(unsigned long *, unsigned long *, s32, unsigned long);
extern unsigned long bn_mul_add_words(unsigned long *, unsigned long *, s32, unsigned long);
extern unsigned long bn_add_words(unsigned long *rp, unsigned long *ap, unsigned long *bp, s32 n);
extern void bn_sqr_words(unsigned long *, unsigned long *, s32);

/* OpenSSL bn_sqr_normal */
/* bn_sqr_normal: Squares an array of digits: r[0..2n) = a[0..n)^2, by summing the cross products once, doubling and adding the squares of the digits.
 * Parameters: r the result, a the digits, n their count, tmp scratch space. */
void bn_sqr_normal(unsigned long *r, unsigned long *a, s32 n, unsigned long *tmp) {
    s32 i, j, result_words;
    unsigned long *digit_pos, *out_pos;
    unsigned long digit;

    result_words = n * 2;
    digit_pos = a;
    out_pos = r;
    out_pos[0] = out_pos[result_words - 1] = 0;
    out_pos++;
    j = n;

    if (--j > 0) {
        digit = *digit_pos++;
        out_pos[j] = bn_mul_words(out_pos, digit_pos, j, digit);
        out_pos += 2;
    }

    for (i = n - 2; i > 0; i--) {
        j--;
        digit = *digit_pos++;
        out_pos[j] = bn_mul_add_words(out_pos, digit_pos, j, digit);
        out_pos += 2;
    }

    bn_add_words(r, r, r, result_words);
    bn_sqr_words(tmp, a, n);
    bn_add_words(r, r, tmp, result_words);
}
/* localdecomp:end func_L39_0050BA58 */

/* localdecomp:start func_L39_0050BB88 */
typedef struct BN_0050BB88 {
    unsigned long *d;
    s32 top;
    s32 dmax;
    s32 neg;
    s32 flags;
} BN_0050BB88;
typedef struct CTX_0050BB88 {
    s32 tos;
    BN_0050BB88 bn[1];
} CTX_0050BB88;
extern s32 bn_exp_recipe_build();
extern u8 bn_exp_recipe_3[];
extern u8 bn_exp_recipe_17[];
extern u8 bn_exp_recipe_65537[];

/* Chooses a window size for an exponent from its length (and uses a fixed recipe table for the
   common exponents 3, 17 and 0x10001), then builds the recipe with bn_exp_recipe_build. Returns
   the recipe length, or 0. Parameters: exp the exponent, out_recipe receives the recipe pointer,
   limit (not used), ctx the temporaries. */
s32 bn_exp_recipe_select(BN_0050BB88 *exp, u8 **out_recipe, s32 limit, CTX_0050BB88 *ctx) {
    BN_0050BB88 *scratch;
    u8 *recipe;
    s32 num_words;
    s32 window_bits, table_size;
    s32 i;
    s32 recipe_len;
    s32 needed_words;

    scratch = &ctx->bn[ctx->tos];
    recipe = 0;
    num_words = exp->top;
    i = num_words * 64;
    if (num_words == 0) {
        return 0;
    }
    if (num_words == 1) {
        if (exp->d[0] == 0x10001) {
            recipe = bn_exp_recipe_65537;
        } else if (exp->d[0] == 17) {
            recipe = bn_exp_recipe_17;
        } else if (exp->d[0] == 3) {
            recipe = bn_exp_recipe_3;
        }
        window_bits = 1;
        table_size = 1;
        i = 64;
    } else if (i >= 256) {
        window_bits = 5;
        table_size = 16;
        i = 13;
    } else if (i >= 128) {
        window_bits = 4;
        table_size = 8;
        i = 16;
    } else {
        window_bits = 3;
        table_size = 4;
        i = 22;
    }
    needed_words = (num_words * i + 5) / 4;
    if (recipe == 0) {
        if (scratch->dmax < needed_words) {
            bn_expand((BN_0050B748 *)scratch, needed_words);
        }
        recipe = (u8 *)scratch->d;
        recipe_len = bn_exp_recipe_build(recipe + 4, exp, window_bits) + 2;
        recipe[2] = window_bits;
        recipe[3] = table_size;
        recipe[0] = recipe_len >> 8;
        recipe[1] = recipe_len;
    } else {
        recipe_len = 8;
    }
    *out_recipe = recipe;
    return recipe_len + 2;
}
/* localdecomp:end func_L39_0050BB88 */

/* localdecomp:start func_L39_0050BD10 */
typedef struct {
    unsigned long *d;
    s32 top;
} BN_0050BD10;

extern u8 *bn_exp_zero_run_tables[];

/* Turns an exponent into a recipe of (table value, squaring count) byte pairs for the windowed
   exponentiation, scanning the exponent from the low end with a window of window_bits bits (at
   most 6). The pairs are built backwards and then moved to the start. Returns the recipe length.
   Parameters: recipe the buffer, exp the exponent, window_bits the window size. */
s32 bn_exp_recipe_build(u8 *recipe, BN_0050BD10 *exp, s32 window_bits) {
    u8 *zeros_table;
    s32 mask;
    u8 *write_pos;
    unsigned long *next_word_ptr;
    s32 words_left;
    unsigned long cur_word, next_word, bits_window;
    s32 on_last_word;
    u32 squarings, bit_pos;
    s32 window_value, zeros;
    s32 length;
    s32 end_offset;

    if (window_bits > 6) window_bits = 6;
    zeros_table = bn_exp_zero_run_tables[window_bits];
    mask = (1 << window_bits) - 1;
    bit_pos = 0;
    next_word = 0;
    end_offset = ((exp->top * 64 + window_bits - 1) / window_bits) * 2 + 2;
    write_pos = &recipe[end_offset];
    *write_pos = 0;
    write_pos--;
    *write_pos = 0;
    write_pos--;
    next_word_ptr = exp->d;
    words_left = exp->top;
    bits_window = *next_word_ptr++;
    cur_word = bits_window;
    on_last_word = words_left < 2;
    if (!on_last_word) next_word = *next_word_ptr++;
    squarings = 0;
    for (;;) {
        for (;;) {
            window_value = (s32)bits_window & mask;
            if ((zeros = zeros_table[window_value]) == 0) break;
            squarings += zeros;
            if (squarings >= 256) {
                *write_pos-- = squarings;
                squarings -= 256;
                *write_pos-- = 0;
            }
            bit_pos += zeros;
            if (bit_pos >= 64) {
                if (on_last_word) break;
                words_left--;
                on_last_word = words_left < 2;
                cur_word = next_word;
                next_word = on_last_word ? 0 : *next_word_ptr++;
                bit_pos -= 64;
            }
            if (bit_pos == 0) bits_window = cur_word; else bits_window = (cur_word >> bit_pos) | (next_word << (64 - bit_pos));
        }
        if (window_value == 0) break;
        *write_pos-- = squarings;
        squarings = window_bits;
        *write_pos-- = window_value;
        bit_pos += squarings;
        if (bit_pos >= 64) {
            if (on_last_word) break;
            words_left--;
            on_last_word = words_left < 2;
            cur_word = next_word;
            next_word = on_last_word ? 0 : *next_word_ptr++;
            bit_pos -= 64;
        }
        if (bit_pos == 0) bits_window = cur_word; else bits_window = (cur_word >> bit_pos) | (next_word << (64 - bit_pos));
    }
    write_pos++;
    length = 2;
    while (*write_pos) {
        recipe[0] = write_pos[0];
        length += 2;
        recipe[1] = write_pos[1];
        write_pos += 2;
        recipe += 2;
    }
    recipe[0] = 0;
    recipe[1] = 0;
    return length;
}
/* localdecomp:end func_L39_0050BD10 */

/* localdecomp:start func_L39_0050BEE0 */
extern unsigned long bn_sub_words(unsigned long *, unsigned long *, unsigned long *, s32);

/* Montgomery reduction on a double length word array: for each word it adds the multiple of N
   that clears it (bn_mul_add_words with the factor n0 * word), then keeps the upper half and
   subtracts N once when it is not below N. The result goes to r. Parameters: r the result, input
   the product (2 * num_words words), modulus, num_words its word count, n0 the Montgomery
   constant. */
void bn_mont_reduce_words(unsigned long *r, unsigned long *input, unsigned long *modulus, s32 num_words, unsigned long n0) {
    unsigned long *low_pos, *high_pos;
    unsigned long word, carry;
    s32 i;

    low_pos = input;
    high_pos = &input[num_words];
    carry = 0;
    for (i = 0; i < num_words; i++) {
        word = bn_mul_add_words(low_pos, modulus, num_words, func_001306F8(low_pos[0], n0));
        low_pos++;
        word += carry;
        carry = word < carry;
        *high_pos += word;
        carry += *high_pos < word;
        high_pos++;
    }
    i = num_words - 1;
    if (carry == 0) {
        if (low_pos[i] == modulus[i] && i > 0) {
            do {
                i--;
            } while (i > 0 && low_pos[i] == modulus[i]);
        }
        carry = low_pos[i] >= modulus[i];
    }
    if (carry) {
        bn_sub_words(r, low_pos, modulus, num_words);
    } else {
        for (i = 0; i < num_words; i++) r[i] = low_pos[i];
    }
}
/* localdecomp:end func_L39_0050BEE0 */

/* localdecomp:start func_L39_0050C0B8 */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 references;
} S_0050C0B8;

extern void *CRYPTO_malloc(s32);

/* RSA_new: Allocates an RSA key (0x34 bytes) with every part empty, the words at +8 and +0x28
   set to 1 and the reference count set to 1. Returns the key (the allocation is not checked). */
S_0050C0B8 *RSA_new(void) {
    S_0050C0B8 *rsa = CRYPTO_malloc(sizeof(S_0050C0B8));
    rsa->f0 = 0;
    rsa->f4 = 0;
    rsa->f8 = 1;
    rsa->fC = 0;
    rsa->f10 = 0;
    rsa->f14 = 0;
    rsa->f18 = 0;
    rsa->f1C = 0;
    rsa->f20 = 0;
    rsa->f24 = 0;
    rsa->f2C = 0;
    rsa->f28 = 1;
    rsa->references = 1;
    return rsa;
}
/* localdecomp:end func_L39_0050C0B8 */

/* localdecomp:start func_L39_0050C110 */
typedef struct {
    s32 pad;
    void *meth;
    void *engine;
    void *n;
    void *e;
    void *d;
    void *p;
    void *q;
    void *dmp1;
    void *dmq1;
    void *f28;
    void *mont;
    s32 references;
} DsaKey;

extern s32 crypto_add_lock(void *, s32, s32, char *, s32);
extern void BN_clear_free(void *);
extern void CRYPTO_free(void *);
extern char dsa_lib_source_path[];

/* RSA_free: Drops a reference to an RSA key and, at zero, frees its parts n, e, d, p, q, dmp1
   and dmq1 (cleared first), the Montgomery context and the key. A null pointer is ignored.
   Parameter rsa is the key. */
void RSA_free(DsaKey *rsa) {
    if (rsa == 0) return;
    if (crypto_add_lock(&rsa->references, -1, 8, dsa_lib_source_path, 0x45) > 0) return;
    if (rsa->n != 0) BN_clear_free(rsa->n);
    if (rsa->e != 0) BN_clear_free(rsa->e);
    if (rsa->d != 0) BN_clear_free(rsa->d);
    if (rsa->p != 0) BN_clear_free(rsa->p);
    if (rsa->q != 0) BN_clear_free(rsa->q);
    if (rsa->dmp1 != 0) BN_clear_free(rsa->dmp1);
    if (rsa->dmq1 != 0) BN_clear_free(rsa->dmq1);
    if (rsa->mont != 0) BN_MONT_CTX_free((MontgomeryCtx *)rsa->mont);
    CRYPTO_free(rsa);
}
/* localdecomp:end func_L39_0050C110 */

