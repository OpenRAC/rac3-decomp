#include "common.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/gameplay/range_table_remove.h"

typedef struct {
    unsigned long *f0;
    s32 f4;
} BitSet_004FCA98;

/* localdecomp:start func_L39_004FE1C8 */
typedef struct { u8 b[16]; } V16_4FE1C8;
extern s32 modexp_range_count __attribute__((section(".data")));
extern V16_4FE1C8 modexp_range_table[];
/* range_table_remove: Removes entry idx from the table of 32 registered modulus-size ranges (`modexp_range_table`, 16 bytes per entry; count in `modexp_range_count`) by moving the later entries down.
 * Parameter idx the entry. Returns 0, or 1 when idx is past the end. */
s32 range_table_remove(s32 index) {
    s32 count = modexp_range_count;
    s32 i;
    if (index < count) {
        for (i = index; i + 1 < count; i++) {
            modexp_range_table[i] = (modexp_range_table + 1)[i];
        }
        modexp_range_count--;
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L39_004FE1C8 */

/* localdecomp:start func_L39_004FE250 */
/* range_table_insert: Inserts an entry (a, b, c, d) at position pos in the table of 32 registered ranges, moving later entries up.
 * Parameters: a the implementation, b the low bound, c the high bound, d the flags, pos the position. Returns 0, or 1 when the table is full (32 entries). */
s32 range_table_insert(s32 impl, s32 lo, s32 hi, s32 flags, s32 pos) {
    s32 i;

    if (modexp_range_count >= 32) {
        return 1;
    }
    i = modexp_range_count;
    while (pos < i) {
        modexp_range_table[i] = (modexp_range_table - 1)[i];
        i--;
    }
    ((s32 *)&modexp_range_table[i])[0] = impl;
    ((s32 *)&modexp_range_table[i])[1] = lo;
    ((s32 *)&modexp_range_table[i])[2] = hi;
    ((s32 *)&modexp_range_table[i])[3] = flags;
    modexp_range_count++;
    return 0;
}
/* localdecomp:end func_L39_004FE250 */

LINKER_REMNANT("asm/levels", func_L39_004FE320);

/* localdecomp:start func_L39_004FE328 */
typedef struct ModExpImpl {
    s32 f0;
    s32 f4;
    s32 (*f8)(struct ModExpImpl *);
} ModExpImpl;

typedef struct ModExpRange {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} ModExpRange;
extern ModExpRange modexp_range_table_004FE328[];

/* range_table_register: Registers an implementation for a range of operand sizes. It initialises the implementation through its method at +8, converts word counts to bit counts (lo * 64 - 63 .. hi * 64) unless flag 2 is set, fills a missing bound from the object, then inserts the range in order and trims the ranges it overlaps.
 * Parameters: a0 a function returning the implementation object, lo and hi the size bounds (-1 for open), flags (bit 0 reserved range, bit 1 sizes already in bits).
 * Returns 0, or the error from the initialiser or the insert. */
s32 range_table_register(s32 get_impl, s32 lo_bits, s32 hi_bits, s32 flags) {
    ModExpImpl *(*getobj)(void) = (ModExpImpl *(*)(void))get_impl;
    ModExpImpl *impl;
    s32 status;
    s32 i;
    s32 first_free = -1;
    s32 reserved;
    s32 entry_reserved;

    impl = getobj();
    status = impl->f8(impl);
    if (status != 0) {
        return status;
    }
    if (!(flags & 2)) {
        if (lo_bits != -1) {
            lo_bits = lo_bits * 64 - 63;
        }
        if (hi_bits != -1) {
            hi_bits = hi_bits * 64;
        }
    }
    if (lo_bits == -1 || hi_bits == -1) {
        if (lo_bits == -1) {
            if (impl->f0 != 0) {
                lo_bits = (impl->f0 - 1) * 64 + 1;
            } else {
                lo_bits = 0;
            }
        }
        if (hi_bits == -1) {
            if (impl->f0 != 0) {
                hi_bits = impl->f0 * 64;
            } else {
                hi_bits = 0x7FFFFFFF;
            }
        }
    }
    flags |= 2;
    reserved = flags & 1;
    first_free = -1;
    for (i = 0; i < modexp_range_count; i++) {
        entry_reserved = modexp_range_table_004FE328[i].fC & 1;
        if (!entry_reserved && first_free == -1) {
            first_free = i;
        }
        if ((reserved && entry_reserved) == reserved) {
            if (!(modexp_range_table_004FE328[i].f4 < lo_bits)) {
                break;
            }
        }
    }
    if (i == modexp_range_count) {
        if (reserved) {
            i = (first_free != -1) ? first_free : 0;
        }
        return range_table_insert(get_impl, lo_bits, hi_bits, flags, i);
    }
    status = range_table_insert(get_impl, lo_bits, hi_bits, flags, i);
    if (status != 0) {
        return status;
    }
    i++;
    first_free++;
    if (i == modexp_range_count) {
        return 0;
    }
    if (reserved) {
        while ((entry_reserved = modexp_range_table_004FE328[i].fC & 1) == reserved) {
            if (hi_bits < modexp_range_table_004FE328[i].f8) {
                if (!(hi_bits < modexp_range_table_004FE328[i].f4)) {
                    modexp_range_table_004FE328[i].f4 = hi_bits + 1;
                    break;
                }
            } else {
                range_table_remove(i);
                first_free--;
            }
            if (!(i < first_free)) {
                break;
            }
        }
    } else {
        for (;;) {
            if (!(hi_bits < modexp_range_table_004FE328[i].f8)) {
                range_table_remove(i);
                if (!(i < modexp_range_count)) {
                    goto done;
                }
                continue;
            }
            if (!(hi_bits < modexp_range_table_004FE328[i].f4)) {
                modexp_range_table_004FE328[i].f4 = hi_bits + 1;
            }
            break;
        }
    }
done:
    return 0;
}
/* localdecomp:end func_L39_004FE328 */

/* localdecomp:start func_L39_004FE608 */
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; } S_004FE608;
extern S_004FE608 modexp_range_table_004FE608[];
/* range_table_lookup: Finds the implementation registered for an operand size: the first entry whose range holds it (preferring a non-reserved one). The size is converted to bits unless flag 2 is set.
 * Parameters: a the size, flags. Returns the implementation, or 0. */
s32 range_table_lookup(s32 size, s32 flags) {
    s32 bits = (flags & 2) ? size : size << 6;
    s32 reserved_hit = -1;
    s32 i = 0;
    if (i < modexp_range_count) {
        do {
            if (modexp_range_table_004FE608[i].f8 >= bits) {
                if (bits < modexp_range_table_004FE608[i].f4) break;
                if (!(modexp_range_table_004FE608[i].fC & 1)) return modexp_range_table_004FE608[i].f0;
                reserved_hit = i;
            }
            i++;
        } while (i < modexp_range_count);
    }
    if (reserved_hit != -1) return modexp_range_table_004FE608[reserved_hit].f0;
    return 0;
}
/* localdecomp:end func_L39_004FE608 */

/* localdecomp:start func_L39_004FE6B0 */
typedef struct ModExpRegistration {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} ModExpRegistration;
extern s32 range_table_register(s32, s32, s32, s32);

/* range_table_register_all: Registers every entry of a zero-terminated array of (implementation, lo, hi, flags) records with range_table_register.
 * Parameter a0 is the array. Returns 0. */
s32 range_table_register_all(ModExpRegistration *entries)
{
    s32 i = 0;

    while (entries[i].f0 != 0) {
        range_table_register(entries[i].f0, entries[i].f4, entries[i].f8, entries[i].fC);
        i++;
    }
    return 0;
}
/* localdecomp:end func_L39_004FE6B0 */

/* localdecomp:start func_L39_004FE728 */
typedef struct BigNum {
    unsigned long *d;
    s32 top;
    s32 max;
    s32 neg;
    s32 flags;
} BigNum;

typedef struct CTX_004FE728 {
    s32 tos;
    BigNum bn[1];
} CTX_004FE728;

typedef struct MONT_004FE728 {
    s32 f0;
    s32 f4;
    s32 f8;
    BigNum rr;
} MONT_004FE728;

extern s32 BN_num_bits(BigNum *);
extern s32 BN_set_word(BigNum *, unsigned long);
extern MONT_004FE728 *func_L39_004FCF40(void);
extern s32 BN_MONT_CTX_set(MONT_004FE728 *, BigNum *, CTX_004FE728 *);
extern void BN_init(BigNum *);
extern s32 BN_ucmp(BigNum *, BigNum *);
extern s32 BN_mod(BigNum *, BigNum *, BigNum *, CTX_004FE728 *);
extern s32 BN_mod_mul_montgomery(BigNum *, BigNum *, BigNum *, MONT_004FE728 *, CTX_004FE728 *);
extern BigNum *bn_one_ptr(void);
extern s32 BN_is_bit_set(BigNum *, s32);
extern s32 BN_from_montgomery(BigNum *, BigNum *, MONT_004FE728 *, CTX_004FE728 *);
extern void BN_MONT_CTX_free(MONT_004FE728 *);
extern void BN_clear_free(BigNum *);

/* BN_mod_exp2_mont: computes (base1^exponent1 * base2^exponent2) mod modulus with Montgomery
   multiplication, scanning both exponents together with a 2-bit window (a 4 by 4 table of
   products). The modulus must be odd. Parameters: result, the two base and exponent pairs,
   modulus, ctx temporaries, mont_in an optional Montgomery context. Returns 1 on success, 0 on
   failure. */
s32 BN_mod_exp2_mont(BigNum *result, BigNum *base1, BigNum *exponent1, BigNum *base2, BigNum *exponent2,
                      BigNum *modulus, CTX_004FE728 *ctx, MONT_004FE728 *mont_in) {
    s32 i, j, k, bits, bits1, bits2, ret = 0, wstart, wend, window, xvalue, yvalue;
    s32 start = 1, ts = 0, x, y, size;
    BigNum *scratch, *reduced_base1, *reduced_base2, *accumulator;
    BigNum power_products[4][4];
    MONT_004FE728 *mont = 0;

    if (!(modulus->d[0] & 1)) {
        return 0;
    }
    scratch = &ctx->bn[ctx->tos++];
    accumulator = &ctx->bn[ctx->tos++];
    bits1 = BN_num_bits(exponent1);
    bits2 = BN_num_bits(exponent2);
    if (bits1 == 0 && bits2 == 0) {
        BN_set_word(accumulator, 1);
        return 1;
    }
    bits = (bits1 > bits2) ? bits1 : bits2;

    if (mont_in != 0) {
        mont = mont_in;
    } else {
        if ((mont = func_L39_004FCF40()) == 0) goto err;
        if (!BN_MONT_CTX_set(mont, modulus, ctx)) goto err;
    }

    BN_init(&power_products[0][0]);
    BN_init(&power_products[1][1]);
    BN_init(&power_products[0][1]);
    BN_init(&power_products[1][0]);
    ts = 1;
    if (BN_ucmp(base1, modulus) >= 0) {
        BN_mod(&power_products[1][0], base1, modulus, ctx);
        reduced_base1 = &power_products[1][0];
    } else {
        reduced_base1 = base1;
    }
    if (BN_ucmp(base2, modulus) >= 0) {
        BN_mod(&power_products[0][1], base2, modulus, ctx);
        reduced_base2 = &power_products[0][1];
    } else {
        reduced_base2 = base2;
    }
    if (!BN_mod_mul_montgomery(&power_products[1][0], reduced_base1, &mont->rr, mont, ctx)) goto err;
    if (!BN_mod_mul_montgomery(&power_products[0][1], reduced_base2, &mont->rr, mont, ctx)) goto err;
    if (!BN_mod_mul_montgomery(&power_products[1][1], &power_products[1][0], &power_products[0][1], mont, ctx)) goto err;

    size = 4;
    for (x = 0; x < size; x++) {
        if (x >= 2) {
            BN_init(&power_products[x][0]);
            BN_init(&power_products[x][1]);
            if (!BN_mod_mul_montgomery(&power_products[x][0], &power_products[1][0], &power_products[x - 1][0], mont, ctx)) goto err;
            if (!BN_mod_mul_montgomery(&power_products[x][1], &power_products[1][0], &power_products[x - 1][1], mont, ctx)) goto err;
        }
        for (y = 2; y < size; y++) {
            BN_init(&power_products[x][y]);
            if (!BN_mod_mul_montgomery(&power_products[x][y], &power_products[x][y - 1], &power_products[0][1], mont, ctx)) goto err;
        }
    }
    ts = size;

    start = 1;
    wstart = bits - 1;
    wend = 0;
    if (!BN_mod_mul_montgomery(accumulator, bn_one_ptr(), &mont->rr, mont, ctx)) goto err;

    for (;;) {
        xvalue = BN_is_bit_set(exponent1, wstart);
        yvalue = BN_is_bit_set(exponent2, wstart);
        if (!(xvalue || yvalue)) {
            if (!start) {
                if (!BN_mod_mul_montgomery(accumulator, accumulator, accumulator, mont, ctx)) goto err;
            }
            wstart--;
            if (wstart < 0) break;
            continue;
        }

        j = wstart;
        wend = 0;
        for (i = 1; i < 2; i++) {
            if (wstart - i < 0) break;
            xvalue += xvalue;
            xvalue |= BN_is_bit_set(exponent1, wstart - i);
            yvalue += yvalue;
            yvalue |= BN_is_bit_set(exponent2, wstart - i);
        }

        if (!start) {
            for (j = 0; j < i; j++) {
                if (!BN_mod_mul_montgomery(accumulator, accumulator, accumulator, mont, ctx)) goto err;
            }
        }

        if (xvalue || yvalue) {
            if (!BN_mod_mul_montgomery(accumulator, accumulator, &power_products[xvalue][yvalue], mont, ctx)) goto err;
        }

        wstart -= i;
        start = 0;
        if (wstart < 0) break;
    }
    BN_from_montgomery(result, accumulator, mont, ctx);
    ret = 1;
err:
    if (mont_in == 0 && mont != 0) BN_MONT_CTX_free(mont);
    ctx->tos -= 2;
    for (i = 0; i < ts; i++) {
        for (j = 0; j < ts; j++) {
            BN_clear_free(&power_products[i][j]);
        }
    }
    return ret;
}
/* localdecomp:end func_L39_004FE728 */

/* localdecomp:start func_L39_004FECA0 */
typedef struct { s32 tos; BigNum bn[13]; s32 flags; } BigNumCtx;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    BigNum RR;
    BigNum N;
    char _p[0x48 - 0x34];
    unsigned long n0;
} MontgomeryCtx;
extern BigNum *BN_copy(BigNum *, BigNum *);
extern s32 bn_exp_recipe_select(BigNum *, unsigned char **, s32, BigNumCtx *);
extern void bn_zero_extend(BigNum *, s32);
extern BigNum *bn_expand(BigNum *, s32);
extern void bn_mul_normal(unsigned long *, unsigned long *, s32, unsigned long *, s32);
extern void bn_mont_reduce_words(unsigned long *, unsigned long *, unsigned long *, s32, unsigned long);
extern void bn_sqr_normal(unsigned long *, unsigned long *, s32, unsigned long *);
extern void *mp_memcpy(void *, void *, s32);
extern void bn_fix_top(BigNum *);

/* bn_mod_exp_mont_recipe: computes base^exponent mod the modulus with Montgomery multiplication
   on raw word arrays, driven by a recipe string derived from the exponent: it is walked as pairs
   (operand, squarings), meaning multiply by the table entry the operand selects, then square
   that many times. The modulus must be odd; a zero base or exponent, or an exponent of one,
   short-circuits. Parameters: result, base, exponent, mod the modulus, ctx temporaries, mont_in
   an optional Montgomery context. Returns 1 on success, 0 on failure. */
s32 bn_mod_exp_mont_recipe(BigNum *result, BigNum *base, BigNum *exponent, BigNum *mod, BigNumCtx *ctx, MontgomeryCtx *mont_in) {
    s32 ret = 0;
    unsigned char *recipe = 0;
    s32 tos;
    s32 table_size;
    BigNum *table_bn, *base_squared_bn, *accumulator_bn, *product_bn;
    BigNum *reduced_base;
    MontgomeryCtx *mont;
    unsigned long *odd_powers[16];
    unsigned long *accumulator, *product, *base_squared, *mod_words, *rr_words;
    unsigned long mont_n0;
    s32 words, w, operand, squarings, i, j;

    if (!(mod->d[0] & 1)) {
        return 0;
    }
    tos = ctx->tos;
    if (base->top == 0 || (base->top == 1 && base->d[0] == 0)) {
        BN_set_word(result, 0);
        return 1;
    }
    if (exponent->top == 0 || (exponent->top == 1 && exponent->d[0] == 0)) {
        BN_set_word(result, 1);
        return 1;
    }
    if (exponent->top == 1 && exponent->d[0] == 1) {
        BN_copy(result, base);
        return 1;
    }

    if (mont_in != 0) {
        mont = mont_in;
    } else {
        mont = (MontgomeryCtx *)func_L39_004FCF40();
        if (mont == 0) {
            goto err;
        }
        if (!BN_MONT_CTX_set((MONT_004FE728 *)mont, mod, (CTX_004FE728 *)ctx)) {
            goto err;
        }
    }

    bn_exp_recipe_select(exponent, &recipe, 0, ctx);
    ctx->tos++;
    table_size = recipe[3];
    w = recipe[2];
    i = (w + 127) / w;
    recipe += 4;
    words = mont->N.top;
    if (base->top == words && base->d[words - 1] < mod->d[words - 1]) {
        reduced_base = base;
    } else if (base->top < words) {
        reduced_base = &ctx->bn[ctx->tos++];
        reduced_base->top = base->top;
        bn_zero_extend(reduced_base, words);
        for (j = 0; j < base->top; j++) {
            reduced_base->d[j] = base->d[j];
        }
    } else {
        reduced_base = &ctx->bn[ctx->tos++];
        if (!BN_mod(reduced_base, base, mod, (CTX_004FE728 *)ctx)) {
            goto err;
        }
        bn_zero_extend(reduced_base, words);
    }

    j = table_size * words + (exponent->top * i + 5) / 4;
    table_bn = &ctx->bn[ctx->tos++];
    base_squared_bn = &ctx->bn[ctx->tos++];
    accumulator_bn = &ctx->bn[ctx->tos++];
    product_bn = &ctx->bn[ctx->tos++];
    if (result->max < words) bn_expand(result, words);
    if (base_squared_bn->max < words * 4) bn_expand(base_squared_bn, words * 4);
    if (accumulator_bn->max < words * 2) bn_expand(accumulator_bn, words * 2);
    if (table_bn->max < j) bn_expand(table_bn, j);
    if (product_bn->max < words * 2) bn_expand(product_bn, words * 2);

    mont_n0 = mont->n0;
    mod_words = mont->N.d;
    rr_words = mont->RR.d;
    odd_powers[0] = table_bn->d;
    product = product_bn->d;
    base_squared = base_squared_bn->d;
    accumulator = accumulator_bn->d;
    bn_mul_normal(product, reduced_base->d, words, rr_words, words);
    bn_mont_reduce_words(odd_powers[0], product, mod_words, words, mont_n0);
    if (table_size >= 2) {
        bn_sqr_normal(product, odd_powers[0], words, base_squared);
        bn_mont_reduce_words(base_squared, product, mod_words, words, mont_n0);
        for (i = 1; i < table_size; i++) {
            odd_powers[i] = odd_powers[i - 1] + words;
            bn_mul_normal(product, odd_powers[i - 1], words, base_squared, words);
            bn_mont_reduce_words(odd_powers[i], product, mod_words, words, mont_n0);
        }
    }
    operand = *recipe++;
    squarings = *recipe++;
    mp_memcpy(accumulator, odd_powers[operand >> 1], words * 8);
    while (squarings != 0) {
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
            bn_mul_normal(product, accumulator, words, odd_powers[operand >> 1], words);
            bn_mont_reduce_words(accumulator, product, mod_words, words, mont_n0);
            if (ctx->flags & 0x4000) {
                goto err;
            }
        } else {
            bn_mul_normal(product, accumulator, words, reduced_base->d, words);
            bn_mont_reduce_words(result->d, product, mod_words, words, mont_n0);
            goto done;
        }
    }
    for (i = words; i < words * 2; i++) {
        accumulator[i] = 0;
    }
    bn_mont_reduce_words(result->d, accumulator, mod_words, words, mont_n0);
done:
    result->top = words;
    ret = 1;
    bn_fix_top(result);
err:
    if (mont_in == 0 && mont != 0) {
        BN_MONT_CTX_free((MONT_004FE728 *)mont);
    }
    ctx->tos = tos;
    return ret;
}
/* localdecomp:end func_L39_004FECA0 */

/* localdecomp:start func_L39_004FF3B0 */
extern u8 modexp_engine_method_table[];
/* modexp_engine_methods: Returns the address of the modular exponentiation engine method table (`modexp_engine_method_table`). */
void *modexp_engine_methods(void) {
    return modexp_engine_method_table;
}
/* localdecomp:end func_L39_004FF3B0 */

/* localdecomp:start func_L39_004FF3C0 */
typedef struct { void *f0; u8 pad[0xC]; void *f10; s32 f14; s32 f18; s32 f1c; } ModExpEngine;
extern void *CRYPTO_malloc(s32);
extern void mp_memset(void *, s32, s32);
extern void func_L39_004FCF88(void *);
/* modexp_engine_new: Creates a modular exponentiation engine record (0x78 bytes): the method table pointer, and a Montgomery record at +0x20 set up with BN_MONT_CTX_init, with no modulus and no recipe yet.
 * Parameters: a0 the method table, a1 receives the new engine. Returns 0, or 1 when out of memory. */
s32 modexp_engine_new(void *methods, s32 *out_engine) {
    ModExpEngine *engine = CRYPTO_malloc(0x78);
    if (engine == 0) {
        return 1;
    }
    mp_memset(engine, 0, 0x20);
    engine->f0 = methods;
    engine->f10 = engine + 1;
    func_L39_004FCF88(engine + 1);
    engine->f14 = 0;
    engine->f18 = 0;
    *out_engine = (s32)engine;
    return 0;
}
/* localdecomp:end func_L39_004FF3C0 */
