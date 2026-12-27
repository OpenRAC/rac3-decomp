#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/system/modexp_engine_free.h"
#include "structs/crypto_types.h"


/* declared by functions of L39_004FB668.c, which this file was cut from */
extern void *CRYPTO_malloc(s32);

/* localdecomp:start func_L39_004FF440 */
typedef struct {
    /* 0x00 */ char _p[0x10];
    /* 0x10 */ s32 mont;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
} S_004FF440;
extern void BN_MONT_CTX_free(s32);
extern void CRYPTO_free(void *);
/*
 * Frees a modular exponentiation engine: its Montgomery record, the modulus copy and the recipe,
 * then the engine itself. Returns 0. Parameter p is the engine.
 */
s32 modexp_engine_free(S_004FF440 *engine) {
    BN_MONT_CTX_free(engine->mont);
    if (engine->unk_14 != 0) CRYPTO_free((void *)engine->unk_14);
    if (engine->unk_18 != 0) CRYPTO_free((void *)engine->unk_18);
    CRYPTO_free(engine);
    return 0;
}
/* localdecomp:end func_L39_004FF440 */

/* localdecomp:start func_L39_004FF4A0 */
typedef struct {
    s32 *unk_00;
    s32 pad4[3];
    u8 *mont;
    void *unk_14;
} S_004FF4A0;
/* aliases: L39_004FF440.c defines `BN_MONT_CTX_set` and declares `bn_zero_extend` later, with types not yet declared here */
extern s32 BN_MONT_CTX_set_004FF4A0(u8 *, s32 *, void *);
extern s32 bn_zero_extend_004FF4A0(u8 *, s32);
extern s32 bn_exp_recipe_select(s32 *, s32 *, s32, void *);
extern void mp_memcpy(void *, s32, s32);

/* modexp_engine_ctrl: Control call of the exponentiation engine. Command 1 sets the modulus (BN_MONT_CTX_set) and widens the modulus buffers to the engine word count. Command 3 loads the exponent recipe from a big number: it is converted to a byte string and kept in the engine (f14), replacing a previous one.
 * Parameters: arg0 the engine, arg1 the modulus or recipe source, cmd the command, arg3 the recipe size limit, ctx temporaries. Returns 0 on success, 1 on failure or for an unknown command. */
s32 modexp_engine_ctrl(S_004FF4A0 *engine, s32 *bn, s32 command, s32 limit, void *ctx) {
    s32 src;
    s32 size;
    u8 *mont;
    s32 status;
    void *recipe;

    if (command == 1) {
        mont = engine->mont;
        status = BN_MONT_CTX_set_004FF4A0(mont, bn, ctx);
        size = *engine->unk_00;
        if (bn[1] < size) {
            bn_zero_extend_004FF4A0(mont + 0xC, size);
            bn_zero_extend_004FF4A0(mont + 0x20, size);
        }
        return status == 0;
    }
    if (command == 3) {
        size = bn_exp_recipe_select(bn, &src, limit, ctx);
        if (size >= 2) {
            if (engine->unk_14 != 0) {
                CRYPTO_free(engine->unk_14);
            }
            recipe = CRYPTO_malloc(size);
            engine->unk_14 = recipe;
            if (recipe == 0) {
                return 1;
            }
            mp_memcpy(recipe, src, size);
            return 0;
        }
    }
    return 1;
}
/* localdecomp:end func_L39_004FF4A0 */

/* localdecomp:start func_L39_004FF5A0 */
typedef unsigned long BnWord;
typedef struct {
    /* 0x00 */ BnWord *d;
    /* 0x04 */ s32 top;
    /* 0x08 */ s32 dmax;
    /* 0x0C */ s32 neg;
    /* 0x10 */ s32 flags;
} BN_004FF5A0;
typedef struct {
    s32 use_word;
    s32 unk_04;
    s32 ri;
    BN_004FF5A0 RR;
    BN_004FF5A0 N;
    char _p[0x48 - 0x34];
    BnWord mont_n;
} Mont;
typedef struct ModExpProgress {
    /* 0x00 */ s32 (*fn)(struct ModExpProgress *, s32, s32);
} ModExpProgress;
typedef struct {
    /* 0x000 */ s32 tos;
    /* 0x004 */ BN_004FF5A0 bn[13];
    /* 0x108 */ s32 unk_108;
    /* 0x10C */ ModExpProgress *progress;
} BnCtx;
typedef struct {
    /* 0x00 */ char _p[0x10];
    /* 0x10 */ Mont *mont;
    /* 0x14 */ unsigned char *rec;
} ModExpEngine;

/* aliases: this file declares `BN_copy` and `bn_zero_extend` later, with BN_004FFBB0 */
extern void *BN_copy_004FF5A0(BN_004FF5A0 *, BN_004FF5A0 *);
extern s32 bn_zero_extend_004FF5A0(BN_004FF5A0 *, s32);
extern s32 BN_mod(void *, void *, s32, void *);
extern void *bn_expand(BN_004FF5A0 *, s32);
extern void bn_mul_normal(BnWord *, BnWord *, s32, BnWord *, s32);
extern void bn_mont_reduce_words(BnWord *, BnWord *, BnWord *, s32, BnWord);
extern void bn_sqr_normal(BnWord *, BnWord *, s32, BnWord *);
extern void bn_fix_top(BN_004FF5A0 *);

/*
 * Computes result = base^exp mod N for the engine using a recipe string: brings the base into the
 * Montgomery domain, walks the recipe (multiply by a table entry, then a run of squarings), calls
 * the context's progress callback after each table multiplication, and converts the result back.
 * Works directly on word arrays sized by the modulus length. Parameters: engine, result, base, exp
 * the exponent (or 0 to use the recipe stored in the engine), ctx temporaries with the callback.
 * Returns 0, or the callback's nonzero value when it aborts; returns 1 when there is no recipe at
 * all. A failed reduction or recipe conversion also returns 0.
 */
s32 modexp_engine_exp(ModExpEngine *engine, BN_004FF5A0 *result, BN_004FF5A0 *base, BN_004FF5A0 *exp, BnCtx *ctx) {
    BnWord *powers[16];
    unsigned char *recipe;
    s32 tos;
    s32 table_size;
    BN_004FF5A0 *reduced_base;
    Mont *mont;
    ModExpProgress *progress;
    s32 ticks;
    BN_004FF5A0 *modulus;
    s32 words;
    s32 ret;
    BN_004FF5A0 *work;
    s32 i, operand, squarings;
    BnWord *product, *base_squared, *accumulator, *mod_words;
    BnWord mont_n0;

    ret = 0;
    mont = engine->mont;
    modulus = &mont->N;
    progress = ctx->progress;
    words = mont->N.top;
    tos = ctx->tos;
    ticks = 0;

    if (base->top == words && base->d[words - 1] < modulus->d[words - 1]) {
        reduced_base = base;
    } else if (base->top >= words) {
        reduced_base = &ctx->bn[ctx->tos++];
        if (!BN_mod(reduced_base, base, (s32)modulus, ctx)) {
            goto err;
        }
    } else {
        reduced_base = &ctx->bn[ctx->tos++];
        BN_copy_004FF5A0(reduced_base, base);
    }
    bn_zero_extend_004FF5A0(reduced_base, words);

    if (exp != 0) {
        if (bn_exp_recipe_select((s32 *)exp, (s32 *)&recipe, 0, ctx) < 2) {
            goto err;
        }
        ctx->tos++;
    } else {
        if (engine->rec == 0) {
            return 1;
        }
        recipe = engine->rec;
    }

    table_size = recipe[3];
    recipe += 4;
    work = &ctx->bn[ctx->tos++];
    if (result->dmax < words) {
        bn_expand(result, words);
    }
    if (work->dmax < words * (table_size + 6)) {
        bn_expand(work, words * (table_size + 6));
    }
    product = work->d;
    base_squared = product + words * 2;
    accumulator = product + words * 4;
    powers[0] = product + words * 6;
    mod_words = mont->N.d;
    mont_n0 = mont->mont_n;

    bn_mul_normal(product, reduced_base->d, words, mont->RR.d, words);
    bn_mont_reduce_words(powers[0], product, mod_words, words, mont_n0);
    if (table_size > 1) {
        bn_sqr_normal(product, powers[0], words, base_squared);
        bn_mont_reduce_words(base_squared, product, mod_words, words, mont_n0);
        for (i = 1; i < table_size; i++) {
            powers[i] = powers[i - 1] + words;
            bn_mul_normal(product, powers[i - 1], words, base_squared, words);
            bn_mont_reduce_words(powers[i], product, mod_words, words, mont_n0);
        }
    }

    operand = *recipe++;
    squarings = *recipe++;
    mp_memcpy(accumulator, (s32)powers[operand >> 1], words * 8);
    if (squarings != 0) do {
        for (i = 0; i < squarings; i++) {
            bn_sqr_normal(product, accumulator, words, base_squared);
            bn_mont_reduce_words(accumulator, product, mod_words, words, mont_n0);
        }
        operand = *recipe++;
        squarings = *recipe++;
        if (operand == 0 && squarings == 0) {
            break;
        }
        if (squarings != 0 || operand != 1) {
            bn_mul_normal(product, accumulator, words, powers[operand >> 1], words);
            bn_mont_reduce_words(accumulator, product, mod_words, words, mont_n0);
            if (progress != 0) {
                ret = progress->fn(progress, 0xff, ticks++);
                if (ret != 0) {
                    goto err;
                }
            }
        } else {
            bn_mul_normal(product, accumulator, words, reduced_base->d, words);
            bn_mont_reduce_words(result->d, product, mod_words, words, mont_n0);
            goto done;
        }
    } while (squarings != 0);
    for (i = words; i < words * 2; i++) {
        accumulator[i] = 0;
    }
    bn_mont_reduce_words(result->d, accumulator, mod_words, words, mont_n0);
done:
    ret = 0;
    result->top = words;
    bn_fix_top(result);
err:
    if (progress != 0) {
        /* The final call with -1 is repeated for as long as the callback returns nonzero. */
        ret = progress->fn(progress, 0xff, -1);
        if (ret != 0) {
            goto err;
        }
    }
    ctx->tos = tos;
    return ret;
}
/* localdecomp:end func_L39_004FF5A0 */

/* localdecomp:start func_L39_004FFAF0 */
typedef struct {
    /* 0x00 */ s32 v[5];
} S_004FFAF0_ent;
typedef struct {
    /* 0x00 */ s32 timer;
    /* 0x04 */ S_004FFAF0_ent e[1];
} S_004FFAF0;
extern s32 BN_sqr(void *, s32, void *);
extern s32 BN_mul(void *, s32, s32, void *);

/*
 * Computes a = (b * c) mod d, squaring when b and c are the same number. Parameters: a result, b,
 * c, d the modulus, e the temporaries (a slot is borrowed from them). Returns 1 on success, 0 on
 * failure.
 */
s32 bn_mod_mul(void *result, s32 x, s32 y, s32 m, S_004FFAF0 *ctx) {
    s32 r = 0;
    S_004FFAF0_ent *slot = &ctx->e[ctx->timer++];
    s32 ok;

    if (x == y) {
        ok = BN_sqr(slot, y, ctx);
    } else {
        ok = BN_mul(slot, x, y, ctx);
    }
    if (ok) {
        r = BN_mod(result, slot, m, ctx) != 0;
    }
    ctx->timer--;
    return r;
}
/* localdecomp:end func_L39_004FFAF0 */

/* localdecomp:start func_L39_004FFBB0 */
typedef struct {
    s32 use_word;
    s32 unk_04;
    s32 ri;
    Asn1TypeClearBigNum RR;
    Asn1TypeClearBigNum N;
    char _p[0x48 - 0x34];
    unsigned long n0;
} BnMontCtx;
extern void BN_init(Asn1TypeClearBigNum *);
extern void *BN_copy(Asn1TypeClearBigNum *, Asn1TypeClearBigNum *);
extern s32 BN_num_bits(Asn1TypeClearBigNum *);
extern s32 BN_set_word(Asn1TypeClearBigNum *, unsigned long);
extern s32 BN_set_bit(Asn1TypeClearBigNum *, s32);
extern unsigned long word_mod_inverse(unsigned long);
extern void *BN_lshift(Asn1TypeClearBigNum *, Asn1TypeClearBigNum *, s32);
extern s32 BN_sub_word(Asn1TypeClearBigNum *, unsigned long);
extern unsigned long bn_div_words(unsigned long, unsigned long, unsigned long);
extern void BN_free(Asn1TypeClearBigNum *);
extern s32 bn_zero_extend(Asn1TypeClearBigNum *, s32);

/*
 * Prepares a Montgomery context for a modulus: copies it, computes the word count ri, n0 = -1/N
 * mod 2^64 and RR = R^2 mod N (R = 2^(64 * ri)). Parameters: mont the context, mod the modulus,
 * ctx temporaries. Returns 1, or 0 for a zero modulus.
 */
s32 BN_MONT_CTX_set(BnMontCtx *mont, Asn1TypeClearBigNum *modulus, void *ctx) {
    Asn1TypeClearBigNum Ri;
    Asn1TypeClearBigNum *R;
    unsigned long d0;

    if (modulus->top == 0) {
        return 0;
    }
    BN_init(&Ri);
    BN_copy(&mont->N, modulus);
    R = &mont->RR;
    mont->use_word = 1;
    mont->ri = (BN_num_bits(modulus) + 63) / 64;
    BN_set_word(R, 0);
    BN_set_bit(R, 64);
    d0 = modulus->d[0];
    BN_set_word(&Ri, word_mod_inverse(d0));
    BN_lshift(&Ri, &Ri, 64);
    if (!(Ri.top == 0 || (Ri.top == 1 && Ri.d[0] == 0))) {
        BN_sub_word(&Ri, 1);
    } else {
        BN_set_word(&Ri, -1);
    }
    mont->n0 = bn_div_words(Ri.top > 1 ? Ri.d[1] : 0, Ri.top > 0 ? Ri.d[0] : 0, d0);
    BN_free(&Ri);
    BN_set_word(R, 0);
    BN_set_bit(R, mont->ri * 2 * 64);
    BN_mod(R, R, (s32)&mont->N, ctx);
    bn_zero_extend(R, mont->ri);
    return 1;
}
/* localdecomp:end func_L39_004FFBB0 */

/* localdecomp:start func_L39_004FFD58 */
extern void *CRYPTO_malloc(s32 n);
extern s32 crypto_random_bytes(void *rng, unsigned char *buf, s32 n);
extern void *BN_bin2bn(unsigned char *s, s32 len, void *ret);
extern void mp_memset(void *, s32, s32);
extern void CRYPTO_free(void *p);

/*
 * Fills a big number with random bits: draws bits/8 rounded up bytes from the random generator and
 * fixes the top (top: set the top one or two bits) and bottom (bottom: set the lowest bit) as
 * asked. Parameters: rnd result, rng the generator, bits the size, top and bottom the flags.
 * Returns 1 on success, 0 on failure.
 */
s32 bnrand(void *result, void *generator, s32 nbits, s32 top_mode, s32 odd) {
    unsigned char *buf;
    s32 ret = 0, bit, bytes, mask;

    bytes = (nbits + 7) / 8;
    bit = (nbits - 1) % 8;
    mask = 0xff << bit;

    buf = CRYPTO_malloc(bytes + 1);
    if (buf == 0) {
        goto err;
    }
    crypto_random_bytes(generator, buf, bytes + 1);
    if (top_mode) {
        if (bit == 0) {
            buf[0] = 1;
            if (bytes > 1) {
                buf[1] |= 0x80;
            }
        } else {
            buf[0] |= (3 << (bit - 1));
            buf[0] &= ~(mask << 1);
        }
    } else {
        buf[0] |= (1 << bit);
        buf[0] &= ~(mask << 1);
    }
    if (odd) {
        buf[bytes - 1] |= 1;
    }
    ret = BN_bin2bn(buf, bytes, result) != 0;
    mp_memset(buf, 0, bytes);
    CRYPTO_free(buf);
err:
    return ret;
}
/* localdecomp:end func_L39_004FFD58 */

/* localdecomp:start func_L39_004FFEE0 */
extern s32 BN_num_bits_word(unsigned long);

/*
 * Divides the two-word value (high, low) by divisor and returns the 64-bit quotient, built as two
 * 32-bit halves. Returns all ones when divisor is 0. Parameters: high and low the dividend words,
 * divisor.
 */
unsigned long bn_div_words(unsigned long high, unsigned long low, unsigned long divisor) {
    unsigned long divisor_high, divisor_low, digit, quotient = 0, product_high, product_low, mask, partial;
    s32 shift, halves_left = 2;

    if (divisor == 0)
        return -1;
    shift = BN_num_bits_word(divisor);
    if (shift != 64 && (1UL << shift) < high)
        return 0;
    shift = 64 - shift;
    if (high >= divisor)
        high -= divisor;
    if (shift) {
        divisor <<= shift;
        high = (high << shift) | (low >> (64 - shift));
        low <<= shift;
    }
    divisor_high = divisor >> 32;
    divisor_low = divisor & 0xFFFFFFFFUL;
    for (;;) {
        if ((high >> 32) == divisor_high)
            digit = 0xFFFFFFFFUL;
        else
            digit = high / divisor_high;
        for (;;) {
            product_high = digit * divisor_high;
            partial = high - product_high;
            if ((partial & 0xFFFFFFFF00000000UL) || divisor_low * digit <= ((partial << 32) + ((low >> 32) & 0xFFFFFFFFUL)))
                break;
            digit--;
        }
        product_low = digit * divisor_low;
        partial = product_low >> 32;
        product_low = product_low << 32;
        product_high += partial;
        if (low < product_low)
            product_high++;
        mask = 0xFFFFFFFFUL;
        low -= product_low;
        if (high < product_high) {
            high += divisor;
            digit--;
        }
        high -= product_high;
        if (--halves_left == 0)
            break;
        quotient = (digit & mask) << 32;
        high = (high << 32) | (low >> 32);
        low = (low & mask) << 32;
    }
    quotient |= digit;
    return quotient;
}
/* localdecomp:end func_L39_004FFEE0 */

LINKER_REMNANT("asm/levels", func_L39_005000C0);

