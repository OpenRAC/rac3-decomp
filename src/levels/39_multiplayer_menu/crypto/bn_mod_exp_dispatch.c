#include "common.h"

typedef struct {
    unsigned long *f0;
    s32 f4;
} BitSet_004FCA98;

/* declared by functions of L39_004FB668.c, which this file was cut from */
extern void *func_L39_004BEED8(s32);

/* localdecomp:start func_L39_004FCE30 */
typedef struct {
    unsigned long *d;
    s32 top;
} BN_004FCE30;
typedef struct X_004FCE30 X_004FCE30;
typedef struct {
    char _p0[0xC];
    s32 (*f0C)(X_004FCE30 *, BN_004FCE30 *, BN_004FCE30 *, BN_004FCE30 *, s32);
} XMeth_004FCE30;
struct X_004FCE30 {
    XMeth_004FCE30 *meth;
};

extern s32 func_L39_004FC6F8(BN_004FCE30 *, unsigned long);
extern BN_004FCE30 *func_L39_004FC5C0(BN_004FCE30 *, BN_004FCE30 *);
extern void func_L39_004FC288(BN_004FCE30 *, s32);

/* Front end of modular exponentiation that handles the trivial cases: a zero base gives 0, a
   zero exponent gives 1 and an exponent of 1 gives a copy of base (all return 0). Otherwise it
   zero-extends base and calls the method at +0xC of engine. exponent may be null, unused is not
   read and method_arg is passed on to the method. */
s32 func_L39_004FCE30(X_004FCE30 *engine, BN_004FCE30 *result, BN_004FCE30 *base, BN_004FCE30 *exponent, s32 unused, s32 method_arg) {
    if (base->top == 0 || (base->top == 1 && base->d[0] == 0)) {
        func_L39_004FC6F8(result, 0);
        return 0;
    }
    if (exponent != 0) {
        if (exponent->top == 0 || (exponent->top == 1 && exponent->d[0] == 0)) {
            func_L39_004FC6F8(result, 1);
            return 0;
        }
        if (exponent->top == 1 && exponent->d[0] == 1) {
            func_L39_004FC5C0(result, base);
            return 0;
        }
    }
    func_L39_004FC288(base, *(s32 *)engine->meth);
    return engine->meth->f0C(engine, result, base, exponent, method_arg);
}
/* localdecomp:end func_L39_004FCE30 */

/* localdecomp:start func_L39_004FCF40 */
extern void *func_L39_004BEED8(s32);
extern void func_L39_004FCF88(void *);
typedef struct S_004FCF40 { char _p[0x50]; s32 f50; } S_004FCF40;
/* : Allocates a 0x58-byte record, initialises it with func_L39_004FCF88 and marks it as heap allocated (flag at +0x50).
 * Returns the record, or 0 when out of memory. */
/* BN_MONT_CTX_new: Allocates a 0x58-byte record, initialises it with func_L39_004FCF88 and marks it as heap allocated (flag at +0x50).
 * Returns the record, or 0 when out of memory. */
S_004FCF40 *func_L39_004FCF40(void) {
    S_004FCF40 *rec = func_L39_004BEED8(0x58);
    if (rec == 0) {
        return 0;
    }
    func_L39_004FCF88(rec);
    rec->f50 = 1;
    return rec;
}
/* localdecomp:end func_L39_004FCF40 */

/* localdecomp:start func_L39_004FCF88 */
typedef struct { s32 f0; s32 f4; s32 f8; char _c[0x44]; s32 f50; } S_004FCF88;
extern void func_L39_004FC370(void *);
/* : Initialises a 0x58-byte record: clears the first and third word, makes three embedded big numbers (at +0xC, +0x20 and +0x34) empty with BN_init, and clears the heap flag at +0x50.
 * Parameter arg0 is the record. */
/* BN_MONT_CTX_init: Initialises a 0x58-byte record: clears the first and third word, makes three embedded big numbers (at +0xC, +0x20 and +0x34) empty with BN_init, and clears the heap flag at +0x50.
 * Parameter arg0 is the record. */
void func_L39_004FCF88(void *rec) {
    S_004FCF88 *r = rec;
    r->f0 = 0;
    r->f8 = 0;
    func_L39_004FC370((char *)r + 0xC);
    func_L39_004FC370((char *)r + 0x20);
    func_L39_004FC370((char *)r + 0x34);
    r->f50 = 0;
}
/* localdecomp:end func_L39_004FCF88 */

/* localdecomp:start func_L39_004FCFD0 */
typedef struct {
    unsigned long *d;
    s32 top;
    s32 dmax;
    s32 neg;
    s32 flags;
} BN_004FCFD0;
typedef struct {
    s32 tos;
    char _p4[0x14];
    BN_004FCFD0 bn[1];
} CTX_004FCFD0;

extern BN_004FCFD0 *func_L39_004FC4B8(BN_004FCFD0 *, s32);
extern void func_L39_004FD0F8(unsigned long *, unsigned long *, s32, unsigned long *, s32);
extern void func_L39_004FC318(void *p);

/* BN_mul: from OpenSSL 0.9.x. Multiplies big numbers: result = lhs * rhs. The product goes into
   a temporary from ctx when result is also an operand. The sign is the xor of the operand signs.
   Returns 1, or 0 when it cannot grow. */
s32 func_L39_004FCFD0(BN_004FCFD0 *result, BN_004FCFD0 *lhs, BN_004FCFD0 *rhs, CTX_004FCFD0 *ctx) {
    s32 top, lhs_len, rhs_len;
    BN_004FCFD0 *product;
    s32 neg;

    lhs_len = lhs->top;
    rhs_len = rhs->top;
    if (lhs_len == 0 || rhs_len == 0) {
        func_L39_004FC6F8((BN_004FCE30 *)result, 0);
        return 1;
    }
    top = lhs_len + rhs_len;
    neg = lhs->neg ^ rhs->neg;
    if (result == lhs || result == rhs) {
        product = &ctx->bn[ctx->tos];
    } else {
        product = result;
    }
    if (((top <= product->dmax) ? product : func_L39_004FC4B8(product, top)) == 0) {
        return 0;
    }
    product->top = top;
    func_L39_004FD0F8(product->d, lhs->d, lhs_len, rhs->d, rhs_len);
    result->neg = neg;
    func_L39_004FC318(product);
    if (result != product) {
        func_L39_004FC5C0((BN_004FCE30 *)result, (BN_004FCE30 *)product);
    }
    return 1;
}
/* localdecomp:end func_L39_004FCFD0 */

/* localdecomp:start func_L39_004FD0F8 */
extern unsigned long func_L39_004FDA88(unsigned long *, unsigned long *, s32, unsigned long);
extern unsigned long func_L39_004FD710(unsigned long *, unsigned long *, s32, unsigned long);

/* bn_mul_normal: from OpenSSL. Schoolbook multiplication of digit arrays: result[0 .. long_len +
   short_len) = long_words * short_words, adding one row per digit of the shorter operand. The
   operands are swapped on entry so that the first is the longer. */
void func_L39_004FD0F8(unsigned long *result, unsigned long *long_words, s32 long_len, unsigned long *short_words, s32 short_len) {
    unsigned long *row_top;

    if (long_len < short_len) {
        s32 itmp;
        unsigned long *ltmp;

        itmp = long_len;
        long_len = short_len;
        short_len = itmp;
        ltmp = long_words;
        long_words = short_words;
        short_words = ltmp;
    }
    row_top = &result[long_len];
    row_top[0] = func_L39_004FDA88(result, long_words, long_len, short_words[0]);
    for (;;) {
        if (--short_len <= 0) return;
        row_top[1] = func_L39_004FD710(&result[1], long_words, long_len, short_words[1]);
        if (--short_len <= 0) return;
        row_top[2] = func_L39_004FD710(&result[2], long_words, long_len, short_words[2]);
        if (--short_len <= 0) return;
        row_top[3] = func_L39_004FD710(&result[3], long_words, long_len, short_words[3]);
        if (--short_len <= 0) return;
        row_top[4] = func_L39_004FD710(&result[4], long_words, long_len, short_words[4]);
        row_top += 4;
        result += 4;
        short_words += 4;
    }
}
/* localdecomp:end func_L39_004FD0F8 */

/* localdecomp:start func_L39_004FD228 */
typedef struct {
    unsigned long *d;
    s32 top;
} BN_004FD228;

/* OpenSSL BN_mod_word */
/* BN_mod_word: Remainder of a big number divided by a word, computed in 32-bit halves from the top digit.
 * Parameters: a the big number, w the divisor. Returns a mod w. */
unsigned long func_L39_004FD228(BN_004FD228 *a, unsigned long w) {
    unsigned long ret = 0;
    s32 i;
    for (i = a->top - 1; i >= 0; i--) {
        ret = ((ret << 32) | ((a->d[i] >> 32) & 0xffffffffUL)) % w;
        ret = ((ret << 32) | (a->d[i] & 0xffffffffUL)) % w;
    }
    return ret;
}
/* localdecomp:end func_L39_004FD228 */

/* localdecomp:start func_L39_004FD2D0 */
/* OpenSSL BN_div_word */
typedef struct {
    unsigned long *d;
    s32 top;
} BN_004FD2D0;
extern unsigned long func_L39_004FFEE0(unsigned long, unsigned long, unsigned long);

/* BN_div_word: Divides a big number by a word in place, so num becomes the quotient, and returns
   the remainder. */
unsigned long func_L39_004FD2D0(BN_004FD2D0 *num, unsigned long divisor) {
    unsigned long remainder;
    unsigned long digit, quotient;
    s32 i;

    if (num->top == 0) return 0;
    i = num->top - 1;
    remainder = 0;
    for (; i >= 0; i--) {
        digit = num->d[i];
        quotient = func_L39_004FFEE0(remainder, digit, divisor);
        remainder = digit - quotient * divisor;
        num->d[i] = quotient;
    }
    if (num->top > 0) {
        if (num->d[num->top - 1] == 0) num->top--;
    }
    return remainder;
}
/* localdecomp:end func_L39_004FD2D0 */

/* localdecomp:start func_L39_004FD3B0 */
extern s32 func_L39_004FD500(BN_004FCFD0 *a, unsigned long w);

/* BN_add_word */
/* BN_add_word: Adds a word to a big number in place. A negative number is handled as a subtraction of the magnitude.
 * Parameters: a the big number, w the word. Returns 1, or 0 when it cannot grow. */
s32 func_L39_004FD3B0(BN_004FCFD0 *a, unsigned long w) {
    unsigned long l;
    s32 i;

    if (w == 0) {
        return 1;
    }
    if (a->neg) {
        if (a->top > 1) {
            a->neg = 0;
            i = func_L39_004FD500(a, w);
            a->neg = 1;
            return i;
        }
        l = a->d[0];
        if (w < l) {
            a->d[0] = l - w;
        } else if (l < w) {
            a->neg = 0;
            a->d[0] = w - l;
        } else {
            a->neg = 0;
            a->top = 0;
        }
        return 1;
    }
    if (((a->top + 1 <= a->dmax) ? a : func_L39_004FC4B8(a, a->top + 1)) == 0) {
        return 0;
    }
    a->d[a->top] = 0;
    i = 0;
    l = a->d[0] + w;
    a->d[0] = l;
    if (l < w) {
        do {
            i++;
            l = a->d[i] + 1;
            a->d[i] = l;
        } while (l == 0);
    }
    if (i >= a->top) {
        a->top++;
    }
    return 1;
}
/* localdecomp:end func_L39_004FD3B0 */

/* localdecomp:start func_L39_004FD500 */
extern s32 func_L39_004FD3B0(BN_004FCFD0 *a, unsigned long w);

/* BN_sub_word */
/* BN_sub_word: Subtracts a word from a big number in place. A negative number is handled as an addition of the magnitude, and the sign flips when the result goes below zero.
 * Parameters: a the big number, w the word. Returns 1, or 0 when it cannot grow. */
s32 func_L39_004FD500(BN_004FCFD0 *a, unsigned long w) {
    unsigned long l;
    s32 i;

    if (w == 0) {
        return 1;
    }
    if (a->neg) {
        a->neg = 0;
        i = func_L39_004FD3B0(a, w);
        a->neg = 1;
        return i;
    }
    if (a->top < 2) {
        if (a->top == 0) {
            if (((1 <= a->dmax) ? a : func_L39_004FC4B8(a, 1)) == 0) {
                return 0;
            }
            a->d[0] = w;
            a->neg = 1;
            a->top = 1;
            return 1;
        }
        l = a->d[0];
        if (l == w) {
            a->top = 0;
        } else if (w < l) {
            a->d[0] = l - w;
        } else {
            a->neg = 1;
            a->d[0] = w - l;
        }
        return 1;
    }
    i = 0;
    for (;;) {
        if (a->d[i] >= w) {
            a->d[i] -= w;
            break;
        } else {
            a->d[i] -= w;
            i++;
            w = 1;
        }
    }
    if ((a->d[i] == 0) && (i == (a->top - 1))) {
        a->top--;
    }
    return 1;
}
/* localdecomp:end func_L39_004FD500 */

/* localdecomp:start func_L39_004FD678 */
/* OpenSSL BN_mul_word */
/* BN_mul_word: Multiplies a big number by a word in place, appending the final carry as a new top digit.
 * Parameters: a the big number, w the word. Returns 1, or 0 when it cannot grow. */
s32 func_L39_004FD678(BN_004FCFD0 *a, unsigned long w) {
    unsigned long l;
    if (a->top) {
        l = func_L39_004FDA88(a->d, a->d, a->top, w);
        if (l) {
            if (a->dmax < a->top + 1) {
                if (func_L39_004FC4B8(a, a->top + 1) == 0) return 0;
            }
            a->d[a->top++] = l;
        }
    }
    return 1;
}
/* localdecomp:end func_L39_004FD678 */

/* localdecomp:start func_L39_004FD710 */
/* bn_mul_add_words: from OpenSSL (mul_add/mul64, 64-bit BN_ULONG). Computes result[i] +=
   words[i] * factor over num digits with carry, building each 64-bit product from 32-bit halves.
   Returns the final carry word. */
unsigned long func_L39_004FD710(unsigned long *result, unsigned long *words, s32 num, unsigned long factor) {
    unsigned long carry = 0;
    unsigned long factor_lo, factor_hi;
    if (num <= 0) return carry;
    factor_lo = factor & 0xffffffffUL;
    factor_hi = (factor >> 32) & 0xffffffffUL;
    for (;;) {
        {
            unsigned long lo, hi;
            unsigned long mid, mid2, lt, ht;
            hi = words[0]; lo = hi & 0xffffffffUL; hi = (hi >> 32) & 0xffffffffUL;
            lt = lo; ht = hi;
            mid = factor_hi * lt;
            lt = factor_lo * lt;
            mid2 = factor_lo * ht;
            ht = factor_hi * ht;
            mid = mid + mid2; if (mid < mid2) ht += 0x100000000UL;
            ht += (mid >> 32) & 0xffffffffUL;
            mid2 = (mid & 0xffffffffUL) << 32;
            lt = lt + mid2; if (lt < mid2) ht++;
            lo = lt; hi = ht;
            lo = lo + carry; if (lo < carry) hi++;
            carry = result[0]; lo = lo + carry; if (lo < carry) hi++;
            carry = hi;
            result[0] = lo;
        }
        if (--num == 0) break;
        {
            unsigned long lo, hi;
            unsigned long mid, mid2, lt, ht;
            hi = words[1]; lo = hi & 0xffffffffUL; hi = (hi >> 32) & 0xffffffffUL;
            lt = lo; ht = hi;
            mid = factor_hi * lt;
            lt = factor_lo * lt;
            mid2 = factor_lo * ht;
            ht = factor_hi * ht;
            mid = mid + mid2; if (mid < mid2) ht += 0x100000000UL;
            ht += (mid >> 32) & 0xffffffffUL;
            mid2 = (mid & 0xffffffffUL) << 32;
            lt = lt + mid2; if (lt < mid2) ht++;
            lo = lt; hi = ht;
            lo = lo + carry; if (lo < carry) hi++;
            carry = result[1]; lo = lo + carry; if (lo < carry) hi++;
            carry = hi;
            result[1] = lo;
        }
        if (--num == 0) break;
        {
            unsigned long lo, hi;
            unsigned long mid, mid2, lt, ht;
            hi = words[2]; lo = hi & 0xffffffffUL; hi = (hi >> 32) & 0xffffffffUL;
            lt = lo; ht = hi;
            mid = factor_hi * lt;
            lt = factor_lo * lt;
            mid2 = factor_lo * ht;
            ht = factor_hi * ht;
            mid = mid + mid2; if (mid < mid2) ht += 0x100000000UL;
            ht += (mid >> 32) & 0xffffffffUL;
            mid2 = (mid & 0xffffffffUL) << 32;
            lt = lt + mid2; if (lt < mid2) ht++;
            lo = lt; hi = ht;
            lo = lo + carry; if (lo < carry) hi++;
            carry = result[2]; lo = lo + carry; if (lo < carry) hi++;
            carry = hi;
            result[2] = lo;
        }
        if (--num == 0) break;
        {
            unsigned long lo, hi;
            unsigned long mid, mid2, lt, ht;
            hi = words[3]; lo = hi & 0xffffffffUL; hi = (hi >> 32) & 0xffffffffUL;
            lt = lo; ht = hi;
            mid = factor_hi * lt;
            lt = factor_lo * lt;
            mid2 = factor_lo * ht;
            ht = factor_hi * ht;
            mid = mid + mid2; if (mid < mid2) ht += 0x100000000UL;
            ht += (mid >> 32) & 0xffffffffUL;
            mid2 = (mid & 0xffffffffUL) << 32;
            lt = lt + mid2; if (lt < mid2) ht++;
            lo = lt; hi = ht;
            lo = lo + carry; if (lo < carry) hi++;
            carry = result[3]; lo = lo + carry; if (lo < carry) hi++;
            carry = hi;
            result[3] = lo;
        }
        if (--num == 0) break;
        words += 4; result += 4;
    }
    return carry;
}
/* localdecomp:end func_L39_004FD710 */

/* localdecomp:start func_L39_004FDA88 */
/* bn_mul_words: from OpenSSL (mul/mul64, 64-bit BN_ULONG). Computes result[i] = words[i] *
   factor + carry over num digits, building each 64-bit product from 32-bit halves. Returns the
   final carry word. */
unsigned long func_L39_004FDA88(unsigned long *result, unsigned long *words, s32 num, unsigned long factor) {
    unsigned long carry = 0;
    unsigned long factor_lo, factor_hi;
    if (num <= 0) return carry;
    factor_lo = factor & 0xffffffffUL;
    factor_hi = (factor >> 32) & 0xffffffffUL;
    for (;;) {
        {
            unsigned long lo, hi;
            unsigned long mid, mid2, lt, ht;
            hi = words[0]; lo = hi & 0xffffffffUL; hi = (hi >> 32) & 0xffffffffUL;
            lt = lo; ht = hi;
            mid = factor_hi * lt;
            lt = factor_lo * lt;
            mid2 = factor_lo * ht;
            ht = factor_hi * ht;
            mid = mid + mid2; if (mid < mid2) ht += 0x100000000UL;
            ht += (mid >> 32) & 0xffffffffUL;
            mid2 = (mid & 0xffffffffUL) << 32;
            lt = lt + mid2; if (lt < mid2) ht++;
            lo = lt; hi = ht;
            lo += carry; if (lo < carry) hi++;
            carry = hi;
            result[0] = lo;
        }
        if (--num == 0) break;
        {
            unsigned long lo, hi;
            unsigned long mid, mid2, lt, ht;
            hi = words[1]; lo = hi & 0xffffffffUL; hi = (hi >> 32) & 0xffffffffUL;
            lt = lo; ht = hi;
            mid = factor_hi * lt;
            lt = factor_lo * lt;
            mid2 = factor_lo * ht;
            ht = factor_hi * ht;
            mid = mid + mid2; if (mid < mid2) ht += 0x100000000UL;
            ht += (mid >> 32) & 0xffffffffUL;
            mid2 = (mid & 0xffffffffUL) << 32;
            lt = lt + mid2; if (lt < mid2) ht++;
            lo = lt; hi = ht;
            lo += carry; if (lo < carry) hi++;
            carry = hi;
            result[1] = lo;
        }
        if (--num == 0) break;
        {
            unsigned long lo, hi;
            unsigned long mid, mid2, lt, ht;
            hi = words[2]; lo = hi & 0xffffffffUL; hi = (hi >> 32) & 0xffffffffUL;
            lt = lo; ht = hi;
            mid = factor_hi * lt;
            lt = factor_lo * lt;
            mid2 = factor_lo * ht;
            ht = factor_hi * ht;
            mid = mid + mid2; if (mid < mid2) ht += 0x100000000UL;
            ht += (mid >> 32) & 0xffffffffUL;
            mid2 = (mid & 0xffffffffUL) << 32;
            lt = lt + mid2; if (lt < mid2) ht++;
            lo = lt; hi = ht;
            lo += carry; if (lo < carry) hi++;
            carry = hi;
            result[2] = lo;
        }
        if (--num == 0) break;
        {
            unsigned long lo, hi;
            unsigned long mid, mid2, lt, ht;
            hi = words[3]; lo = hi & 0xffffffffUL; hi = (hi >> 32) & 0xffffffffUL;
            lt = lo; ht = hi;
            mid = factor_hi * lt;
            lt = factor_lo * lt;
            mid2 = factor_lo * ht;
            ht = factor_hi * ht;
            mid = mid + mid2; if (mid < mid2) ht += 0x100000000UL;
            ht += (mid >> 32) & 0xffffffffUL;
            mid2 = (mid & 0xffffffffUL) << 32;
            lt = lt + mid2; if (lt < mid2) ht++;
            lo = lt; hi = ht;
            lo += carry; if (lo < carry) hi++;
            carry = hi;
            result[3] = lo;
        }
        if (--num == 0) break;
        words += 4; result += 4;
    }
    return carry;
}
/* localdecomp:end func_L39_004FDA88 */

/* localdecomp:start func_L39_004FDDF0 */
/* bn_sqr_words: from OpenSSL (sqr64 per block, block-local temporaries). Squares each of n
   digits: result[2i] and result[2i+1] receive the low and high words of words[i] squared, so
   result holds 2n words. */
void func_L39_004FDDF0(unsigned long *result, unsigned long *words, s32 n) {
    if (n <= 0) return;
    for (;;) {
        {
            unsigned long lo, hi, mid;
            hi = words[0]; lo = hi & 0xffffffffUL; hi = (hi >> 32) & 0xffffffffUL; mid = lo * hi; lo *= lo; hi *= hi;
            hi += (mid & 0xffffffff80000000UL) >> 31;
            mid = (mid & 0xffffffffUL) << 33;
            lo = lo + mid; if (lo < mid) hi++;
            result[0] = lo; result[1] = hi;
        }
        if (--n == 0) break;
        {
            unsigned long lo, hi, mid;
            hi = words[1]; lo = hi & 0xffffffffUL; hi = (hi >> 32) & 0xffffffffUL; mid = lo * hi; lo *= lo; hi *= hi;
            hi += (mid & 0xffffffff80000000UL) >> 31;
            mid = (mid & 0xffffffffUL) << 33;
            lo = lo + mid; if (lo < mid) hi++;
            result[2] = lo; result[3] = hi;
        }
        if (--n == 0) break;
        {
            unsigned long lo, hi, mid;
            hi = words[2]; lo = hi & 0xffffffffUL; hi = (hi >> 32) & 0xffffffffUL; mid = lo * hi; lo *= lo; hi *= hi;
            hi += (mid & 0xffffffff80000000UL) >> 31;
            mid = (mid & 0xffffffffUL) << 33;
            lo = lo + mid; if (lo < mid) hi++;
            result[4] = lo; result[5] = hi;
        }
        if (--n == 0) break;
        {
            unsigned long lo, hi, mid;
            hi = words[3]; lo = hi & 0xffffffffUL; hi = (hi >> 32) & 0xffffffffUL; mid = lo * hi; lo *= lo; hi *= hi;
            hi += (mid & 0xffffffff80000000UL) >> 31;
            mid = (mid & 0xffffffffUL) << 33;
            lo = lo + mid; if (lo < mid) hi++;
            result[6] = lo; result[7] = hi;
        }
        if (--n == 0) break;
        words += 4; result += 8;
    }
}
/* localdecomp:end func_L39_004FDDF0 */

/* localdecomp:start func_L39_004FE020 */
/* bn_add_words: from OpenSSL (0.9.6 C version, 64-bit BN_ULONG). Computes result[i] = lhs[i] +
   rhs[i] + carry over n digits. Returns the final carry. */
unsigned long func_L39_004FE020(unsigned long *result, unsigned long *lhs, unsigned long *rhs, s32 n) {
    unsigned long carry, sum, partial;

    if (n <= 0) return 0;
    carry = 0;
    for (;;) {
        partial = lhs[0]; partial = partial + carry; carry = (partial < carry); sum = partial + rhs[0]; carry += (sum < partial); result[0] = sum;
        if (--n <= 0) break;
        partial = lhs[1]; partial = partial + carry; carry = (partial < carry); sum = partial + rhs[1]; carry += (sum < partial); result[1] = sum;
        if (--n <= 0) break;
        partial = lhs[2]; partial = partial + carry; carry = (partial < carry); sum = partial + rhs[2]; carry += (sum < partial); result[2] = sum;
        if (--n <= 0) break;
        partial = lhs[3]; partial = partial + carry; carry = (partial < carry); sum = partial + rhs[3]; carry += (sum < partial); result[3] = sum;
        if (--n <= 0) break;
        lhs += 4;
        rhs += 4;
        result += 4;
    }
    return carry;
}
/* localdecomp:end func_L39_004FE020 */
