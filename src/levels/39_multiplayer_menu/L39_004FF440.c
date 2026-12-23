#include "common.h"

typedef struct {
    unsigned long *f0;
    s32 f4;
} BitSet_004FCA98;

/* declared by functions of L39_004FB668.c, which this file was cut from */
extern void *func_L39_004BEED8(s32);

/* localdecomp:start func_L39_004FF440 */
typedef struct { char _p[0x10]; s32 f10; s32 f14; s32 f18; } S_004FF440;
extern void func_L39_0050B6F0(s32);
extern void func_L39_004BEF28(void *);
/* modexp_engine_free: Frees a modular exponentiation engine: its Montgomery record, the modulus copy and the recipe, then the engine itself. Returns 0.
 * Parameter p is the engine. */
s32 func_L39_004FF440(S_004FF440 *engine) {
    func_L39_0050B6F0(engine->f10);
    if (engine->f14 != 0) func_L39_004BEF28((void *)engine->f14);
    if (engine->f18 != 0) func_L39_004BEF28((void *)engine->f18);
    func_L39_004BEF28(engine);
    return 0;
}
/* localdecomp:end func_L39_004FF440 */

/* localdecomp:start func_L39_004FF4A0 */
typedef struct {
    s32 *f0;
    s32 pad4[3];
    u8 *f10;
    void *f14;
} S_004FF4A0;
/* aliases: L39_004FF440.c defines func_L39_004FFBB0 and declares func_L39_004FC288 later, with types not yet declared here */
extern s32 func_L39_004FFBB0_004FF4A0(u8 *, s32 *, void *);
extern s32 func_L39_004FC288_004FF4A0(u8 *, s32);
extern s32 func_L39_0050BB88(s32 *, s32 *, s32, void *);
extern void func_L39_004BEF28(void *);
extern void func_0011D380(void *, s32, s32);

/* modexp_engine_ctrl: Control call of the exponentiation engine. Command 1 sets the modulus (BN_MONT_CTX_set) and widens the modulus buffers to the engine word count. Command 3 loads the exponent recipe from a big number: it is converted to a byte string and kept in the engine (f14), replacing a previous one.
 * Parameters: arg0 the engine, arg1 the modulus or recipe source, cmd the command, arg3 the recipe size limit, ctx temporaries. Returns 0 on success, 1 on failure or for an unknown command. */
s32 func_L39_004FF4A0(S_004FF4A0 *engine, s32 *bn, s32 command, s32 limit, void *ctx) {
    s32 src;
    s32 size;
    u8 *mont;
    s32 status;
    void *recipe;

    if (command == 1) {
        mont = engine->f10;
        status = func_L39_004FFBB0_004FF4A0(mont, bn, ctx);
        size = *engine->f0;
        if (bn[1] < size) {
            func_L39_004FC288_004FF4A0(mont + 0xC, size);
            func_L39_004FC288_004FF4A0(mont + 0x20, size);
        }
        return status == 0;
    }
    if (command == 3) {
        size = func_L39_0050BB88(bn, &src, limit, ctx);
        if (size >= 2) {
            if (engine->f14 != 0) {
                func_L39_004BEF28(engine->f14);
            }
            recipe = func_L39_004BEED8(size);
            engine->f14 = recipe;
            if (recipe == 0) {
                return 1;
            }
            func_0011D380(recipe, src, size);
            return 0;
        }
    }
    return 1;
}
/* localdecomp:end func_L39_004FF4A0 */

/* localdecomp:start func_L39_004FF5A0 */
typedef unsigned long UL_004FF5A0;
typedef struct { UL_004FF5A0 *d; s32 top; s32 dmax; s32 neg; s32 flags; } BN_004FF5A0;
typedef struct {
    s32 use_word;
    s32 f4;
    s32 ri;
    BN_004FF5A0 RR;
    BN_004FF5A0 N;
    char _p[0x48 - 0x34];
    UL_004FF5A0 n0;
} Mont_004FF5A0;
typedef struct Cb_004FF5A0 { s32 (*fn)(struct Cb_004FF5A0 *, s32, s32); } Cb_004FF5A0;
typedef struct { s32 tos; BN_004FF5A0 bn[13]; s32 f108; Cb_004FF5A0 *cb; } Ctx_004FF5A0;
typedef struct { char _p[0x10]; Mont_004FF5A0 *mont; unsigned char *rec; } P_004FF5A0;

/* aliases: this file declares func_L39_004FC5C0 and func_L39_004FC288 later, with BN_004FFBB0 */
extern void *func_L39_004FC5C0_004FF5A0(BN_004FF5A0 *, BN_004FF5A0 *);
extern s32 func_L39_004FC288_004FF5A0(BN_004FF5A0 *, s32);
extern s32 func_L39_004FBED8(void *, void *, s32, void *);
extern void *func_L39_004FC4B8(BN_004FF5A0 *, s32);
extern void func_L39_004FD0F8(UL_004FF5A0 *, UL_004FF5A0 *, s32, UL_004FF5A0 *, s32);
extern void func_L39_0050BEE0(UL_004FF5A0 *, UL_004FF5A0 *, UL_004FF5A0 *, s32, UL_004FF5A0);
extern void func_L39_0050BA58(UL_004FF5A0 *, UL_004FF5A0 *, s32, UL_004FF5A0 *);
extern void func_L39_004FC318(BN_004FF5A0 *);

/* modexp_engine_exp: computes result = base^exp mod N for the engine using a recipe string:
   brings the base into the Montgomery domain, walks the recipe (multiply by a table entry, then
   a run of squarings), calls the context's progress callback after each table multiplication,
   and converts the result back. Works directly on word arrays sized by the modulus length.
   Parameters: engine, result, base, exp the exponent (or 0 to use the recipe stored in the
   engine), ctx temporaries with the callback. Returns 0, or the callback's nonzero value when it
   aborts; returns 1 when there is no recipe at all. A failed reduction or recipe conversion also
   returns 0. */
s32 func_L39_004FF5A0(P_004FF5A0 *engine, BN_004FF5A0 *result, BN_004FF5A0 *base, BN_004FF5A0 *exp, Ctx_004FF5A0 *ctx) {
    UL_004FF5A0 *powers[16];
    unsigned char *recipe;
    s32 tos;
    s32 table_size;
    BN_004FF5A0 *reduced_base;
    Mont_004FF5A0 *mont;
    Cb_004FF5A0 *progress;
    s32 ticks;
    BN_004FF5A0 *modulus;
    s32 words;
    s32 ret;
    BN_004FF5A0 *work;
    s32 i, operand, squarings;
    UL_004FF5A0 *product, *base_squared, *accumulator, *mod_words;
    UL_004FF5A0 mont_n0;

    ret = 0;
    mont = engine->mont;
    modulus = &mont->N;
    progress = ctx->cb;
    words = mont->N.top;
    tos = ctx->tos;
    ticks = 0;

    if (base->top == words && base->d[words - 1] < modulus->d[words - 1]) {
        reduced_base = base;
    } else if (base->top >= words) {
        reduced_base = &ctx->bn[ctx->tos++];
        if (!func_L39_004FBED8(reduced_base, base, (s32)modulus, ctx)) {
            goto err;
        }
    } else {
        reduced_base = &ctx->bn[ctx->tos++];
        func_L39_004FC5C0_004FF5A0(reduced_base, base);
    }
    func_L39_004FC288_004FF5A0(reduced_base, words);

    if (exp != 0) {
        if (func_L39_0050BB88((s32 *)exp, (s32 *)&recipe, 0, ctx) < 2) {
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
        func_L39_004FC4B8(result, words);
    }
    if (work->dmax < words * (table_size + 6)) {
        func_L39_004FC4B8(work, words * (table_size + 6));
    }
    product = work->d;
    base_squared = product + words * 2;
    accumulator = product + words * 4;
    powers[0] = product + words * 6;
    mod_words = mont->N.d;
    mont_n0 = mont->n0;

    func_L39_004FD0F8(product, reduced_base->d, words, mont->RR.d, words);
    func_L39_0050BEE0(powers[0], product, mod_words, words, mont_n0);
    if (table_size > 1) {
        func_L39_0050BA58(product, powers[0], words, base_squared);
        func_L39_0050BEE0(base_squared, product, mod_words, words, mont_n0);
        for (i = 1; i < table_size; i++) {
            powers[i] = powers[i - 1] + words;
            func_L39_004FD0F8(product, powers[i - 1], words, base_squared, words);
            func_L39_0050BEE0(powers[i], product, mod_words, words, mont_n0);
        }
    }

    operand = *recipe++;
    squarings = *recipe++;
    func_0011D380(accumulator, (s32)powers[operand >> 1], words * 8);
    if (squarings != 0) do {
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
            func_L39_004FD0F8(product, accumulator, words, powers[operand >> 1], words);
            func_L39_0050BEE0(accumulator, product, mod_words, words, mont_n0);
            if (progress != 0) {
                ret = progress->fn(progress, 0xff, ticks++);
                if (ret != 0) {
                    goto err;
                }
            }
        } else {
            func_L39_004FD0F8(product, accumulator, words, reduced_base->d, words);
            func_L39_0050BEE0(result->d, product, mod_words, words, mont_n0);
            goto done;
        }
    } while (squarings != 0);
    for (i = words; i < words * 2; i++) {
        accumulator[i] = 0;
    }
    func_L39_0050BEE0(result->d, accumulator, mod_words, words, mont_n0);
done:
    ret = 0;
    result->top = words;
    func_L39_004FC318(result);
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
typedef struct { s32 v[5]; } S_004FFAF0_ent;
typedef struct { s32 n; S_004FFAF0_ent e[1]; } S_004FFAF0;
extern s32 func_L39_0050B8C8(void *, s32, void *);
extern s32 func_L39_004FCFD0(void *, s32, s32, void *);
extern s32 func_L39_004FBED8(void *, void *, s32, void *);

/* bn_mod_mul: Computes a = (b * c) mod d, squaring when b and c are the same number.
 * Parameters: a result, b, c, d the modulus, e the temporaries (a slot is borrowed from them). Returns 1 on success, 0 on failure. */
s32 func_L39_004FFAF0(void *result, s32 x, s32 y, s32 m, S_004FFAF0 *ctx) {
    s32 r = 0;
    S_004FFAF0_ent *slot = &ctx->e[ctx->n++];
    s32 ok;

    if (x == y) {
        ok = func_L39_0050B8C8(slot, y, ctx);
    } else {
        ok = func_L39_004FCFD0(slot, x, y, ctx);
    }
    if (ok) {
        r = func_L39_004FBED8(result, slot, m, ctx) != 0;
    }
    ctx->n--;
    return r;
}
/* localdecomp:end func_L39_004FFAF0 */

/* localdecomp:start func_L39_004FFBB0 */
typedef struct { unsigned long *d; s32 top; s32 dmax; s32 neg; s32 flags; } BN_004FFBB0;
typedef struct {
    s32 use_word;
    s32 f4;
    s32 ri;
    BN_004FFBB0 RR;
    BN_004FFBB0 N;
    char _p[0x48 - 0x34];
    unsigned long n0;
} Mont_004FFBB0;
extern void func_L39_004FC370(BN_004FFBB0 *);
extern void *func_L39_004FC5C0(BN_004FFBB0 *, BN_004FFBB0 *);
extern s32 func_L39_004FC158(BN_004FFBB0 *);
extern s32 func_L39_004FC6F8(BN_004FFBB0 *, unsigned long);
extern s32 func_L39_0050B140(BN_004FFBB0 *, s32);
extern unsigned long func_L39_0050AF60(unsigned long);
extern void *func_L39_004FCB28(BN_004FFBB0 *, BN_004FFBB0 *, s32);
extern s32 func_L39_004FD500(BN_004FFBB0 *, unsigned long);
extern unsigned long func_L39_004FFEE0(unsigned long, unsigned long, unsigned long);
extern void func_L39_004FC228(BN_004FFBB0 *);
extern s32 func_L39_004FC288(BN_004FFBB0 *, s32);

/* BN_MONT_CTX_set */
/* BN_MONT_CTX_set: Prepares a Montgomery context for a modulus: copies it, computes the word count ri, n0 = -1/N mod 2^64 and RR = R^2 mod N (R = 2^(64 * ri)).
 * Parameters: mont the context, mod the modulus, ctx temporaries. Returns 1, or 0 for a zero modulus. */
s32 func_L39_004FFBB0(Mont_004FFBB0 *mont, BN_004FFBB0 *modulus, void *ctx) {
    BN_004FFBB0 Ri;
    BN_004FFBB0 *R;
    unsigned long d0;

    if (modulus->top == 0) {
        return 0;
    }
    func_L39_004FC370(&Ri);
    func_L39_004FC5C0(&mont->N, modulus);
    R = &mont->RR;
    mont->use_word = 1;
    mont->ri = (func_L39_004FC158(modulus) + 63) / 64;
    func_L39_004FC6F8(R, 0);
    func_L39_0050B140(R, 64);
    d0 = modulus->d[0];
    func_L39_004FC6F8(&Ri, func_L39_0050AF60(d0));
    func_L39_004FCB28(&Ri, &Ri, 64);
    if (!(Ri.top == 0 || (Ri.top == 1 && Ri.d[0] == 0))) {
        func_L39_004FD500(&Ri, 1);
    } else {
        func_L39_004FC6F8(&Ri, -1);
    }
    mont->n0 = func_L39_004FFEE0(Ri.top > 1 ? Ri.d[1] : 0, Ri.top > 0 ? Ri.d[0] : 0, d0);
    func_L39_004FC228(&Ri);
    func_L39_004FC6F8(R, 0);
    func_L39_0050B140(R, mont->ri * 2 * 64);
    func_L39_004FBED8(R, R, (s32)&mont->N, ctx);
    func_L39_004FC288(R, mont->ri);
    return 1;
}
/* localdecomp:end func_L39_004FFBB0 */

/* localdecomp:start func_L39_004FFD58 */
extern void *func_L39_004BEED8(s32 n);
extern s32 func_L39_004E4FC8(void *rng, unsigned char *buf, s32 n);
extern void *func_L39_004FC780(unsigned char *s, s32 len, void *ret);
extern void func_0011D534(void *, s32, s32);
extern void func_L39_004BEF28(void *p);

/* bnrand */
/* bnrand: Fills a big number with random bits: draws bits/8 rounded up bytes from the random generator and fixes the top (top: set the top one or two bits) and bottom (bottom: set the lowest bit) as asked.
 * Parameters: rnd result, rng the generator, bits the size, top and bottom the flags. Returns 1 on success, 0 on failure. */
s32 func_L39_004FFD58(void *result, void *generator, s32 nbits, s32 top_mode, s32 odd) {
    unsigned char *buf;
    s32 ret = 0, bit, bytes, mask;

    bytes = (nbits + 7) / 8;
    bit = (nbits - 1) % 8;
    mask = 0xff << bit;

    buf = func_L39_004BEED8(bytes + 1);
    if (buf == 0) {
        goto err;
    }
    func_L39_004E4FC8(generator, buf, bytes + 1);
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
    ret = func_L39_004FC780(buf, bytes, result) != 0;
    func_0011D534(buf, 0, bytes);
    func_L39_004BEF28(buf);
err:
    return ret;
}
/* localdecomp:end func_L39_004FFD58 */

/* localdecomp:start func_L39_004FFEE0 */
extern s32 func_L39_0050B060(unsigned long);

/* bn_div_words: divides the two-word value (high, low) by divisor and returns the 64-bit
   quotient, built as two 32-bit halves. Returns all ones when divisor is 0. Parameters: high and
   low the dividend words, divisor. */
unsigned long func_L39_004FFEE0(unsigned long high, unsigned long low, unsigned long divisor) {
    unsigned long divisor_high, divisor_low, digit, quotient = 0, product_high, product_low, mask, partial;
    s32 shift, halves_left = 2;

    if (divisor == 0)
        return -1;
    shift = func_L39_0050B060(divisor);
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

