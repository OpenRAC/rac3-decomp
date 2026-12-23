#include "common.h"

typedef struct {
    unsigned long *f0;
    s32 f4;
} BitSet_004FCA98;

/* localdecomp:start func_L39_004FE1C8 */
typedef struct { u8 b[16]; } V16_4FE1C8;
extern s32 D_L39_0046EA54 __attribute__((section(".data")));
extern V16_4FE1C8 D_L39_00453B48[];
/* range_table_remove: Removes entry idx from the table of 32 registered modulus-size ranges (D_L39_00453B48, 16 bytes per entry; count in D_L39_0046EA54) by moving the later entries down.
 * Parameter idx the entry. Returns 0, or 1 when idx is past the end. */
s32 func_L39_004FE1C8(s32 index) {
    s32 count = D_L39_0046EA54;
    s32 i;
    if (index < count) {
        for (i = index; i + 1 < count; i++) {
            D_L39_00453B48[i] = (D_L39_00453B48 + 1)[i];
        }
        D_L39_0046EA54--;
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L39_004FE1C8 */

/* localdecomp:start func_L39_004FE250 */
/* range_table_insert: Inserts an entry (a, b, c, d) at position pos in the table of 32 registered ranges, moving later entries up.
 * Parameters: a the implementation, b the low bound, c the high bound, d the flags, pos the position. Returns 0, or 1 when the table is full (32 entries). */
s32 func_L39_004FE250(s32 impl, s32 lo, s32 hi, s32 flags, s32 pos) {
    s32 i;

    if (D_L39_0046EA54 >= 32) {
        return 1;
    }
    i = D_L39_0046EA54;
    while (pos < i) {
        D_L39_00453B48[i] = (D_L39_00453B48 - 1)[i];
        i--;
    }
    ((s32 *)&D_L39_00453B48[i])[0] = impl;
    ((s32 *)&D_L39_00453B48[i])[1] = lo;
    ((s32 *)&D_L39_00453B48[i])[2] = hi;
    ((s32 *)&D_L39_00453B48[i])[3] = flags;
    D_L39_0046EA54++;
    return 0;
}
/* localdecomp:end func_L39_004FE250 */

LINKER_REMNANT("asm/levels", func_L39_004FE320);

/* localdecomp:start func_L39_004FE328 */
typedef struct S_004FE328 {
    s32 f0;
    s32 f4;
    s32 (*f8)(struct S_004FE328 *);
} S_004FE328;

typedef struct E_004FE328 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} E_004FE328;
extern E_004FE328 D_L39_00453B48_004FE328[];

/* range_table_register: Registers an implementation for a range of operand sizes. It initialises the implementation through its method at +8, converts word counts to bit counts (lo * 64 - 63 .. hi * 64) unless flag 2 is set, fills a missing bound from the object, then inserts the range in order and trims the ranges it overlaps.
 * Parameters: a0 a function returning the implementation object, lo and hi the size bounds (-1 for open), flags (bit 0 reserved range, bit 1 sizes already in bits).
 * Returns 0, or the error from the initialiser or the insert. */
s32 func_L39_004FE328(s32 get_impl, s32 lo_bits, s32 hi_bits, s32 flags) {
    S_004FE328 *(*getobj)(void) = (S_004FE328 *(*)(void))get_impl;
    S_004FE328 *impl;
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
    for (i = 0; i < D_L39_0046EA54; i++) {
        entry_reserved = D_L39_00453B48_004FE328[i].fC & 1;
        if (!entry_reserved && first_free == -1) {
            first_free = i;
        }
        if ((reserved && entry_reserved) == reserved) {
            if (!(D_L39_00453B48_004FE328[i].f4 < lo_bits)) {
                break;
            }
        }
    }
    if (i == D_L39_0046EA54) {
        if (reserved) {
            i = (first_free != -1) ? first_free : 0;
        }
        return func_L39_004FE250(get_impl, lo_bits, hi_bits, flags, i);
    }
    status = func_L39_004FE250(get_impl, lo_bits, hi_bits, flags, i);
    if (status != 0) {
        return status;
    }
    i++;
    first_free++;
    if (i == D_L39_0046EA54) {
        return 0;
    }
    if (reserved) {
        while ((entry_reserved = D_L39_00453B48_004FE328[i].fC & 1) == reserved) {
            if (hi_bits < D_L39_00453B48_004FE328[i].f8) {
                if (!(hi_bits < D_L39_00453B48_004FE328[i].f4)) {
                    D_L39_00453B48_004FE328[i].f4 = hi_bits + 1;
                    break;
                }
            } else {
                func_L39_004FE1C8(i);
                first_free--;
            }
            if (!(i < first_free)) {
                break;
            }
        }
    } else {
        for (;;) {
            if (!(hi_bits < D_L39_00453B48_004FE328[i].f8)) {
                func_L39_004FE1C8(i);
                if (!(i < D_L39_0046EA54)) {
                    goto done;
                }
                continue;
            }
            if (!(hi_bits < D_L39_00453B48_004FE328[i].f4)) {
                D_L39_00453B48_004FE328[i].f4 = hi_bits + 1;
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
extern S_004FE608 D_L39_00453B48_004FE608[];
/* range_table_lookup: Finds the implementation registered for an operand size: the first entry whose range holds it (preferring a non-reserved one). The size is converted to bits unless flag 2 is set.
 * Parameters: a the size, flags. Returns the implementation, or 0. */
s32 func_L39_004FE608(s32 size, s32 flags) {
    s32 bits = (flags & 2) ? size : size << 6;
    s32 reserved_hit = -1;
    s32 i = 0;
    if (i < D_L39_0046EA54) {
        do {
            if (D_L39_00453B48_004FE608[i].f8 >= bits) {
                if (bits < D_L39_00453B48_004FE608[i].f4) break;
                if (!(D_L39_00453B48_004FE608[i].fC & 1)) return D_L39_00453B48_004FE608[i].f0;
                reserved_hit = i;
            }
            i++;
        } while (i < D_L39_0046EA54);
    }
    if (reserved_hit != -1) return D_L39_00453B48_004FE608[reserved_hit].f0;
    return 0;
}
/* localdecomp:end func_L39_004FE608 */

/* localdecomp:start func_L39_004FE6B0 */
typedef struct S_004FE6B0 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} S_004FE6B0;
extern s32 func_L39_004FE328(s32, s32, s32, s32);

/* range_table_register_all: Registers every entry of a zero-terminated array of (implementation, lo, hi, flags) records with range_table_register.
 * Parameter a0 is the array. Returns 0. */
s32 func_L39_004FE6B0(S_004FE6B0 *entries)
{
    s32 i = 0;

    while (entries[i].f0 != 0) {
        func_L39_004FE328(entries[i].f0, entries[i].f4, entries[i].f8, entries[i].fC);
        i++;
    }
    return 0;
}
/* localdecomp:end func_L39_004FE6B0 */

/* localdecomp:start func_L39_004FE728 */
typedef struct BN_004FE728 {
    unsigned long *d;
    s32 top;
    s32 max;
    s32 neg;
    s32 flags;
} BN_004FE728;

typedef struct CTX_004FE728 {
    s32 tos;
    BN_004FE728 bn[1];
} CTX_004FE728;

typedef struct MONT_004FE728 {
    s32 f0;
    s32 f4;
    s32 f8;
    BN_004FE728 rr;
} MONT_004FE728;

extern s32 func_L39_004FC158(BN_004FE728 *);
extern s32 func_L39_004FC6F8(BN_004FE728 *, unsigned long);
extern MONT_004FE728 *func_L39_004FCF40(void);
extern s32 func_L39_004FFBB0(MONT_004FE728 *, BN_004FE728 *, CTX_004FE728 *);
extern void func_L39_004FC370(BN_004FE728 *);
extern s32 func_L39_004FC960(BN_004FE728 *, BN_004FE728 *);
extern s32 func_L39_004FBED8(BN_004FE728 *, BN_004FE728 *, BN_004FE728 *, CTX_004FE728 *);
extern s32 func_L39_0050B2B8(BN_004FE728 *, BN_004FE728 *, BN_004FE728 *, MONT_004FE728 *, CTX_004FE728 *);
extern BN_004FE728 *func_L39_0050B050(void);
extern s32 func_L39_0050B258(BN_004FE728 *, s32);
extern s32 func_L39_0050B4C0(BN_004FE728 *, BN_004FE728 *, MONT_004FE728 *, CTX_004FE728 *);
extern void func_L39_0050B6F0(MONT_004FE728 *);
extern void func_L39_004FC1A0(BN_004FE728 *);

/* BN_mod_exp2_mont: computes (base1^exponent1 * base2^exponent2) mod modulus with Montgomery
   multiplication, scanning both exponents together with a 2-bit window (a 4 by 4 table of
   products). The modulus must be odd. Parameters: result, the two base and exponent pairs,
   modulus, ctx temporaries, mont_in an optional Montgomery context. Returns 1 on success, 0 on
   failure. */
s32 func_L39_004FE728(BN_004FE728 *result, BN_004FE728 *base1, BN_004FE728 *exponent1, BN_004FE728 *base2, BN_004FE728 *exponent2,
                      BN_004FE728 *modulus, CTX_004FE728 *ctx, MONT_004FE728 *mont_in) {
    s32 i, j, k, bits, bits1, bits2, ret = 0, wstart, wend, window, xvalue, yvalue;
    s32 start = 1, ts = 0, x, y, size;
    BN_004FE728 *scratch, *reduced_base1, *reduced_base2, *accumulator;
    BN_004FE728 power_products[4][4];
    MONT_004FE728 *mont = 0;

    if (!(modulus->d[0] & 1)) {
        return 0;
    }
    scratch = &ctx->bn[ctx->tos++];
    accumulator = &ctx->bn[ctx->tos++];
    bits1 = func_L39_004FC158(exponent1);
    bits2 = func_L39_004FC158(exponent2);
    if (bits1 == 0 && bits2 == 0) {
        func_L39_004FC6F8(accumulator, 1);
        return 1;
    }
    bits = (bits1 > bits2) ? bits1 : bits2;

    if (mont_in != 0) {
        mont = mont_in;
    } else {
        if ((mont = func_L39_004FCF40()) == 0) goto err;
        if (!func_L39_004FFBB0(mont, modulus, ctx)) goto err;
    }

    func_L39_004FC370(&power_products[0][0]);
    func_L39_004FC370(&power_products[1][1]);
    func_L39_004FC370(&power_products[0][1]);
    func_L39_004FC370(&power_products[1][0]);
    ts = 1;
    if (func_L39_004FC960(base1, modulus) >= 0) {
        func_L39_004FBED8(&power_products[1][0], base1, modulus, ctx);
        reduced_base1 = &power_products[1][0];
    } else {
        reduced_base1 = base1;
    }
    if (func_L39_004FC960(base2, modulus) >= 0) {
        func_L39_004FBED8(&power_products[0][1], base2, modulus, ctx);
        reduced_base2 = &power_products[0][1];
    } else {
        reduced_base2 = base2;
    }
    if (!func_L39_0050B2B8(&power_products[1][0], reduced_base1, &mont->rr, mont, ctx)) goto err;
    if (!func_L39_0050B2B8(&power_products[0][1], reduced_base2, &mont->rr, mont, ctx)) goto err;
    if (!func_L39_0050B2B8(&power_products[1][1], &power_products[1][0], &power_products[0][1], mont, ctx)) goto err;

    size = 4;
    for (x = 0; x < size; x++) {
        if (x >= 2) {
            func_L39_004FC370(&power_products[x][0]);
            func_L39_004FC370(&power_products[x][1]);
            if (!func_L39_0050B2B8(&power_products[x][0], &power_products[1][0], &power_products[x - 1][0], mont, ctx)) goto err;
            if (!func_L39_0050B2B8(&power_products[x][1], &power_products[1][0], &power_products[x - 1][1], mont, ctx)) goto err;
        }
        for (y = 2; y < size; y++) {
            func_L39_004FC370(&power_products[x][y]);
            if (!func_L39_0050B2B8(&power_products[x][y], &power_products[x][y - 1], &power_products[0][1], mont, ctx)) goto err;
        }
    }
    ts = size;

    start = 1;
    wstart = bits - 1;
    wend = 0;
    if (!func_L39_0050B2B8(accumulator, func_L39_0050B050(), &mont->rr, mont, ctx)) goto err;

    for (;;) {
        xvalue = func_L39_0050B258(exponent1, wstart);
        yvalue = func_L39_0050B258(exponent2, wstart);
        if (!(xvalue || yvalue)) {
            if (!start) {
                if (!func_L39_0050B2B8(accumulator, accumulator, accumulator, mont, ctx)) goto err;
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
            xvalue |= func_L39_0050B258(exponent1, wstart - i);
            yvalue += yvalue;
            yvalue |= func_L39_0050B258(exponent2, wstart - i);
        }

        if (!start) {
            for (j = 0; j < i; j++) {
                if (!func_L39_0050B2B8(accumulator, accumulator, accumulator, mont, ctx)) goto err;
            }
        }

        if (xvalue || yvalue) {
            if (!func_L39_0050B2B8(accumulator, accumulator, &power_products[xvalue][yvalue], mont, ctx)) goto err;
        }

        wstart -= i;
        start = 0;
        if (wstart < 0) break;
    }
    func_L39_0050B4C0(result, accumulator, mont, ctx);
    ret = 1;
err:
    if (mont_in == 0 && mont != 0) func_L39_0050B6F0(mont);
    ctx->tos -= 2;
    for (i = 0; i < ts; i++) {
        for (j = 0; j < ts; j++) {
            func_L39_004FC1A0(&power_products[i][j]);
        }
    }
    return ret;
}
/* localdecomp:end func_L39_004FE728 */

/* localdecomp:start func_L39_004FECA0 */
typedef struct { s32 tos; BN_004FE728 bn[13]; s32 flags; } CTX_004FECA0;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    BN_004FE728 RR;
    BN_004FE728 N;
    char _p[0x48 - 0x34];
    unsigned long n0;
} Mont_004FECA0;
extern BN_004FE728 *func_L39_004FC5C0(BN_004FE728 *, BN_004FE728 *);
extern s32 func_L39_0050BB88(BN_004FE728 *, unsigned char **, s32, CTX_004FECA0 *);
extern void func_L39_004FC288(BN_004FE728 *, s32);
extern BN_004FE728 *func_L39_004FC4B8(BN_004FE728 *, s32);
extern void func_L39_004FD0F8(unsigned long *, unsigned long *, s32, unsigned long *, s32);
extern void func_L39_0050BEE0(unsigned long *, unsigned long *, unsigned long *, s32, unsigned long);
extern void func_L39_0050BA58(unsigned long *, unsigned long *, s32, unsigned long *);
extern void *func_11D380(void *, void *, s32);
extern void func_L39_004FC318(BN_004FE728 *);

/* bn_mod_exp_mont_recipe: computes base^exponent mod the modulus with Montgomery multiplication
   on raw word arrays, driven by a recipe string derived from the exponent: it is walked as pairs
   (operand, squarings), meaning multiply by the table entry the operand selects, then square
   that many times. The modulus must be odd; a zero base or exponent, or an exponent of one,
   short-circuits. Parameters: result, base, exponent, mod the modulus, ctx temporaries, mont_in
   an optional Montgomery context. Returns 1 on success, 0 on failure. */
s32 func_L39_004FECA0(BN_004FE728 *result, BN_004FE728 *base, BN_004FE728 *exponent, BN_004FE728 *mod, CTX_004FECA0 *ctx, Mont_004FECA0 *mont_in) {
    s32 ret = 0;
    unsigned char *recipe = 0;
    s32 tos;
    s32 table_size;
    BN_004FE728 *table_bn, *base_squared_bn, *accumulator_bn, *product_bn;
    BN_004FE728 *reduced_base;
    Mont_004FECA0 *mont;
    unsigned long *odd_powers[16];
    unsigned long *accumulator, *product, *base_squared, *mod_words, *rr_words;
    unsigned long mont_n0;
    s32 words, w, operand, squarings, i, j;

    if (!(mod->d[0] & 1)) {
        return 0;
    }
    tos = ctx->tos;
    if (base->top == 0 || (base->top == 1 && base->d[0] == 0)) {
        func_L39_004FC6F8(result, 0);
        return 1;
    }
    if (exponent->top == 0 || (exponent->top == 1 && exponent->d[0] == 0)) {
        func_L39_004FC6F8(result, 1);
        return 1;
    }
    if (exponent->top == 1 && exponent->d[0] == 1) {
        func_L39_004FC5C0(result, base);
        return 1;
    }

    if (mont_in != 0) {
        mont = mont_in;
    } else {
        mont = (Mont_004FECA0 *)func_L39_004FCF40();
        if (mont == 0) {
            goto err;
        }
        if (!func_L39_004FFBB0((MONT_004FE728 *)mont, mod, (CTX_004FE728 *)ctx)) {
            goto err;
        }
    }

    func_L39_0050BB88(exponent, &recipe, 0, ctx);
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
        func_L39_004FC288(reduced_base, words);
        for (j = 0; j < base->top; j++) {
            reduced_base->d[j] = base->d[j];
        }
    } else {
        reduced_base = &ctx->bn[ctx->tos++];
        if (!func_L39_004FBED8(reduced_base, base, mod, (CTX_004FE728 *)ctx)) {
            goto err;
        }
        func_L39_004FC288(reduced_base, words);
    }

    j = table_size * words + (exponent->top * i + 5) / 4;
    table_bn = &ctx->bn[ctx->tos++];
    base_squared_bn = &ctx->bn[ctx->tos++];
    accumulator_bn = &ctx->bn[ctx->tos++];
    product_bn = &ctx->bn[ctx->tos++];
    if (result->max < words) func_L39_004FC4B8(result, words);
    if (base_squared_bn->max < words * 4) func_L39_004FC4B8(base_squared_bn, words * 4);
    if (accumulator_bn->max < words * 2) func_L39_004FC4B8(accumulator_bn, words * 2);
    if (table_bn->max < j) func_L39_004FC4B8(table_bn, j);
    if (product_bn->max < words * 2) func_L39_004FC4B8(product_bn, words * 2);

    mont_n0 = mont->n0;
    mod_words = mont->N.d;
    rr_words = mont->RR.d;
    odd_powers[0] = table_bn->d;
    product = product_bn->d;
    base_squared = base_squared_bn->d;
    accumulator = accumulator_bn->d;
    func_L39_004FD0F8(product, reduced_base->d, words, rr_words, words);
    func_L39_0050BEE0(odd_powers[0], product, mod_words, words, mont_n0);
    if (table_size >= 2) {
        func_L39_0050BA58(product, odd_powers[0], words, base_squared);
        func_L39_0050BEE0(base_squared, product, mod_words, words, mont_n0);
        for (i = 1; i < table_size; i++) {
            odd_powers[i] = odd_powers[i - 1] + words;
            func_L39_004FD0F8(product, odd_powers[i - 1], words, base_squared, words);
            func_L39_0050BEE0(odd_powers[i], product, mod_words, words, mont_n0);
        }
    }
    operand = *recipe++;
    squarings = *recipe++;
    func_11D380(accumulator, odd_powers[operand >> 1], words * 8);
    while (squarings != 0) {
        for (i = 0; i < squarings; i++) {
            func_L39_0050BA58(product, accumulator, words, base_squared);
            func_L39_0050BEE0(accumulator, product, mod_words, words, mont_n0);
        }
        operand = *recipe++;
        squarings = *recipe++;
        if (operand == 0 && squarings == 0) {
            break;
        }
        if (squarings != 0 || operand != 1) {
            func_L39_004FD0F8(product, accumulator, words, odd_powers[operand >> 1], words);
            func_L39_0050BEE0(accumulator, product, mod_words, words, mont_n0);
            if (ctx->flags & 0x4000) {
                goto err;
            }
        } else {
            func_L39_004FD0F8(product, accumulator, words, reduced_base->d, words);
            func_L39_0050BEE0(result->d, product, mod_words, words, mont_n0);
            goto done;
        }
    }
    for (i = words; i < words * 2; i++) {
        accumulator[i] = 0;
    }
    func_L39_0050BEE0(result->d, accumulator, mod_words, words, mont_n0);
done:
    result->top = words;
    ret = 1;
    func_L39_004FC318(result);
err:
    if (mont_in == 0 && mont != 0) {
        func_L39_0050B6F0((MONT_004FE728 *)mont);
    }
    ctx->tos = tos;
    return ret;
}
/* localdecomp:end func_L39_004FECA0 */

/* localdecomp:start func_L39_004FF3B0 */
extern u8 D_L39_00478F20[];
/* modexp_engine_methods: Returns the address of the modular exponentiation engine method table (D_L39_00478F20). */
void *func_L39_004FF3B0(void) {
    return D_L39_00478F20;
}
/* localdecomp:end func_L39_004FF3B0 */

/* localdecomp:start func_L39_004FF3C0 */
typedef struct { void *f0; u8 pad[0xC]; void *f10; s32 f14; s32 f18; s32 f1c; } S_004FF3C0;
extern void *func_L39_004BEED8(s32);
extern void func_11D534(void *, s32, s32);
extern void func_L39_004FCF88(void *);
/* modexp_engine_new: Creates a modular exponentiation engine record (0x78 bytes): the method table pointer, and a Montgomery record at +0x20 set up with BN_MONT_CTX_init, with no modulus and no recipe yet.
 * Parameters: a0 the method table, a1 receives the new engine. Returns 0, or 1 when out of memory. */
s32 func_L39_004FF3C0(void *methods, s32 *out_engine) {
    S_004FF3C0 *engine = func_L39_004BEED8(0x78);
    if (engine == 0) {
        return 1;
    }
    func_11D534(engine, 0, 0x20);
    engine->f0 = methods;
    engine->f10 = engine + 1;
    func_L39_004FCF88(engine + 1);
    engine->f14 = 0;
    engine->f18 = 0;
    *out_engine = (s32)engine;
    return 0;
}
/* localdecomp:end func_L39_004FF3C0 */
