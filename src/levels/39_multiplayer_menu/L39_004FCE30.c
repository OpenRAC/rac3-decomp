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

/* bn_mod_exp_dispatch: Modular exponentiation front end with the trivial cases handled: when the base a is zero the result is 0; when the exponent p is 0 the result is 1; when p is 1 the result is a copy of a (all return 0). Otherwise it zero-extends a and calls the method at +0xC of the engine.
 * Parameters: x the engine, r result, a base, p exponent, a4 unused, a5 passed on. */
s32 func_L39_004FCE30(X_004FCE30 *engine, BN_004FCE30 *r, BN_004FCE30 *a, BN_004FCE30 *p, s32 a4, s32 a5) {
    if (a->top == 0 || (a->top == 1 && a->d[0] == 0)) {
        func_L39_004FC6F8(r, 0);
        return 0;
    }
    if (p != 0) {
        if (p->top == 0 || (p->top == 1 && p->d[0] == 0)) {
            func_L39_004FC6F8(r, 1);
            return 0;
        }
        if (p->top == 1 && p->d[0] == 1) {
            func_L39_004FC5C0(r, a);
            return 0;
        }
    }
    func_L39_004FC288(a, *(s32 *)engine->meth);
    return engine->meth->f0C(engine, r, a, p, a5);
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

/* OpenSSL 0.9.x BN_mul */
/* BN_mul: Multiplies big numbers: r = a * b. The product goes into a temporary when r is also an operand. The sign is the xor of the operand signs.
 * Parameters: r result, a, b, ctx temporaries. Returns 1, or 0 when it cannot grow. */
s32 func_L39_004FCFD0(BN_004FCFD0 *r, BN_004FCFD0 *a, BN_004FCFD0 *b, CTX_004FCFD0 *ctx) {
    s32 top, a_top, b_top;
    BN_004FCFD0 *product;
    s32 neg;

    a_top = a->top;
    b_top = b->top;
    if (a_top == 0 || b_top == 0) {
        func_L39_004FC6F8((BN_004FCE30 *)r, 0);
        return 1;
    }
    top = a_top + b_top;
    neg = a->neg ^ b->neg;
    if (r == a || r == b) {
        product = &ctx->bn[ctx->tos];
    } else {
        product = r;
    }
    if (((top <= product->dmax) ? product : func_L39_004FC4B8(product, top)) == 0) {
        return 0;
    }
    product->top = top;
    func_L39_004FD0F8(product->d, a->d, a_top, b->d, b_top);
    r->neg = neg;
    func_L39_004FC318(product);
    if (r != product) {
        func_L39_004FC5C0((BN_004FCE30 *)r, (BN_004FCE30 *)product);
    }
    return 1;
}
/* localdecomp:end func_L39_004FCFD0 */

/* localdecomp:start func_L39_004FD0F8 */
extern unsigned long func_L39_004FDA88(unsigned long *, unsigned long *, s32, unsigned long);
extern unsigned long func_L39_004FD710(unsigned long *, unsigned long *, s32, unsigned long);

/* OpenSSL bn_mul_normal */
/* bn_mul_normal: Schoolbook multiplication of digit arrays: r[0..na+nb) = a[0..na) * b[0..nb), looping over the shorter operand and adding one row at a time.
 * Parameters: r result, a, na, b, nb (the operands are swapped so a is the longer). */
void func_L39_004FD0F8(unsigned long *r, unsigned long *a, s32 na, unsigned long *b, s32 nb) {
    unsigned long *rr;

    if (na < nb) {
        s32 itmp;
        unsigned long *ltmp;

        itmp = na;
        na = nb;
        nb = itmp;
        ltmp = a;
        a = b;
        b = ltmp;
    }
    rr = &r[na];
    rr[0] = func_L39_004FDA88(r, a, na, b[0]);
    for (;;) {
        if (--nb <= 0) return;
        rr[1] = func_L39_004FD710(&r[1], a, na, b[1]);
        if (--nb <= 0) return;
        rr[2] = func_L39_004FD710(&r[2], a, na, b[2]);
        if (--nb <= 0) return;
        rr[3] = func_L39_004FD710(&r[3], a, na, b[3]);
        if (--nb <= 0) return;
        rr[4] = func_L39_004FD710(&r[4], a, na, b[4]);
        rr += 4;
        r += 4;
        b += 4;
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

/* BN_div_word: Divides a big number by a word in place and returns the remainder.
 * Parameters: a the big number (becomes the quotient), w the divisor. */
unsigned long func_L39_004FD2D0(BN_004FD2D0 *a, unsigned long w) {
    unsigned long ret;
    unsigned long l, d;
    s32 i;

    if (a->top == 0) return 0;
    i = a->top - 1;
    ret = 0;
    for (; i >= 0; i--) {
        l = a->d[i];
        d = func_L39_004FFEE0(ret, l, w);
        ret = l - d * w;
        a->d[i] = d;
    }
    if (a->top > 0) {
        if (a->d[a->top - 1] == 0) a->top--;
    }
    return ret;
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
/* OpenSSL bn_mul_add_words (mul_add/mul64, 64-bit BN_ULONG) */
/* bn_mul_add_words: r[i] += a[i] * w over num digits with carry (each 64-bit product is built from 32-bit halves). Returns the final carry word.
 * Parameters: r, a, num, w. */
unsigned long func_L39_004FD710(unsigned long *r, unsigned long *a, s32 num, unsigned long w) {
    unsigned long carry = 0;
    unsigned long bl, bh;
    if (num <= 0) return carry;
    bl = w & 0xffffffffUL;
    bh = (w >> 32) & 0xffffffffUL;
    for (;;) {
        {
            unsigned long l, h;
            unsigned long m, m1, lt, ht;
            h = a[0]; l = h & 0xffffffffUL; h = (h >> 32) & 0xffffffffUL;
            lt = l; ht = h;
            m = bh * lt;
            lt = bl * lt;
            m1 = bl * ht;
            ht = bh * ht;
            m = m + m1; if (m < m1) ht += 0x100000000UL;
            ht += (m >> 32) & 0xffffffffUL;
            m1 = (m & 0xffffffffUL) << 32;
            lt = lt + m1; if (lt < m1) ht++;
            l = lt; h = ht;
            l = l + carry; if (l < carry) h++;
            carry = r[0]; l = l + carry; if (l < carry) h++;
            carry = h;
            r[0] = l;
        }
        if (--num == 0) break;
        {
            unsigned long l, h;
            unsigned long m, m1, lt, ht;
            h = a[1]; l = h & 0xffffffffUL; h = (h >> 32) & 0xffffffffUL;
            lt = l; ht = h;
            m = bh * lt;
            lt = bl * lt;
            m1 = bl * ht;
            ht = bh * ht;
            m = m + m1; if (m < m1) ht += 0x100000000UL;
            ht += (m >> 32) & 0xffffffffUL;
            m1 = (m & 0xffffffffUL) << 32;
            lt = lt + m1; if (lt < m1) ht++;
            l = lt; h = ht;
            l = l + carry; if (l < carry) h++;
            carry = r[1]; l = l + carry; if (l < carry) h++;
            carry = h;
            r[1] = l;
        }
        if (--num == 0) break;
        {
            unsigned long l, h;
            unsigned long m, m1, lt, ht;
            h = a[2]; l = h & 0xffffffffUL; h = (h >> 32) & 0xffffffffUL;
            lt = l; ht = h;
            m = bh * lt;
            lt = bl * lt;
            m1 = bl * ht;
            ht = bh * ht;
            m = m + m1; if (m < m1) ht += 0x100000000UL;
            ht += (m >> 32) & 0xffffffffUL;
            m1 = (m & 0xffffffffUL) << 32;
            lt = lt + m1; if (lt < m1) ht++;
            l = lt; h = ht;
            l = l + carry; if (l < carry) h++;
            carry = r[2]; l = l + carry; if (l < carry) h++;
            carry = h;
            r[2] = l;
        }
        if (--num == 0) break;
        {
            unsigned long l, h;
            unsigned long m, m1, lt, ht;
            h = a[3]; l = h & 0xffffffffUL; h = (h >> 32) & 0xffffffffUL;
            lt = l; ht = h;
            m = bh * lt;
            lt = bl * lt;
            m1 = bl * ht;
            ht = bh * ht;
            m = m + m1; if (m < m1) ht += 0x100000000UL;
            ht += (m >> 32) & 0xffffffffUL;
            m1 = (m & 0xffffffffUL) << 32;
            lt = lt + m1; if (lt < m1) ht++;
            l = lt; h = ht;
            l = l + carry; if (l < carry) h++;
            carry = r[3]; l = l + carry; if (l < carry) h++;
            carry = h;
            r[3] = l;
        }
        if (--num == 0) break;
        a += 4; r += 4;
    }
    return carry;
}
/* localdecomp:end func_L39_004FD710 */

/* localdecomp:start func_L39_004FDA88 */
/* OpenSSL bn_mul_words (mul/mul64, 64-bit BN_ULONG) */
/* bn_mul_words: r[i] = a[i] * w + carry over num digits. Returns the final carry word.
 * Parameters: r, a, num, w. */
unsigned long func_L39_004FDA88(unsigned long *r, unsigned long *a, s32 num, unsigned long w) {
    unsigned long carry = 0;
    unsigned long bl, bh;
    if (num <= 0) return carry;
    bl = w & 0xffffffffUL;
    bh = (w >> 32) & 0xffffffffUL;
    for (;;) {
        {
            unsigned long l, h;
            unsigned long m, m1, lt, ht;
            h = a[0]; l = h & 0xffffffffUL; h = (h >> 32) & 0xffffffffUL;
            lt = l; ht = h;
            m = bh * lt;
            lt = bl * lt;
            m1 = bl * ht;
            ht = bh * ht;
            m = m + m1; if (m < m1) ht += 0x100000000UL;
            ht += (m >> 32) & 0xffffffffUL;
            m1 = (m & 0xffffffffUL) << 32;
            lt = lt + m1; if (lt < m1) ht++;
            l = lt; h = ht;
            l += carry; if (l < carry) h++;
            carry = h;
            r[0] = l;
        }
        if (--num == 0) break;
        {
            unsigned long l, h;
            unsigned long m, m1, lt, ht;
            h = a[1]; l = h & 0xffffffffUL; h = (h >> 32) & 0xffffffffUL;
            lt = l; ht = h;
            m = bh * lt;
            lt = bl * lt;
            m1 = bl * ht;
            ht = bh * ht;
            m = m + m1; if (m < m1) ht += 0x100000000UL;
            ht += (m >> 32) & 0xffffffffUL;
            m1 = (m & 0xffffffffUL) << 32;
            lt = lt + m1; if (lt < m1) ht++;
            l = lt; h = ht;
            l += carry; if (l < carry) h++;
            carry = h;
            r[1] = l;
        }
        if (--num == 0) break;
        {
            unsigned long l, h;
            unsigned long m, m1, lt, ht;
            h = a[2]; l = h & 0xffffffffUL; h = (h >> 32) & 0xffffffffUL;
            lt = l; ht = h;
            m = bh * lt;
            lt = bl * lt;
            m1 = bl * ht;
            ht = bh * ht;
            m = m + m1; if (m < m1) ht += 0x100000000UL;
            ht += (m >> 32) & 0xffffffffUL;
            m1 = (m & 0xffffffffUL) << 32;
            lt = lt + m1; if (lt < m1) ht++;
            l = lt; h = ht;
            l += carry; if (l < carry) h++;
            carry = h;
            r[2] = l;
        }
        if (--num == 0) break;
        {
            unsigned long l, h;
            unsigned long m, m1, lt, ht;
            h = a[3]; l = h & 0xffffffffUL; h = (h >> 32) & 0xffffffffUL;
            lt = l; ht = h;
            m = bh * lt;
            lt = bl * lt;
            m1 = bl * ht;
            ht = bh * ht;
            m = m + m1; if (m < m1) ht += 0x100000000UL;
            ht += (m >> 32) & 0xffffffffUL;
            m1 = (m & 0xffffffffUL) << 32;
            lt = lt + m1; if (lt < m1) ht++;
            l = lt; h = ht;
            l += carry; if (l < carry) h++;
            carry = h;
            r[3] = l;
        }
        if (--num == 0) break;
        a += 4; r += 4;
    }
    return carry;
}
/* localdecomp:end func_L39_004FDA88 */

/* localdecomp:start func_L39_004FDDF0 */
/* OpenSSL bn_sqr_words (sqr64 per block, block-local temporaries) */
/* bn_sqr_words: Squares each digit: r[2i], r[2i+1] = a[i] * a[i] (low and high word) for n digits.
 * Parameters: r (2n words), a, n. */
void func_L39_004FDDF0(unsigned long *r, unsigned long *a, s32 n) {
    if (n <= 0) return;
    for (;;) {
        {
            unsigned long l, h, m;
            h = a[0]; l = h & 0xffffffffUL; h = (h >> 32) & 0xffffffffUL; m = l * h; l *= l; h *= h;
            h += (m & 0xffffffff80000000UL) >> 31;
            m = (m & 0xffffffffUL) << 33;
            l = l + m; if (l < m) h++;
            r[0] = l; r[1] = h;
        }
        if (--n == 0) break;
        {
            unsigned long l, h, m;
            h = a[1]; l = h & 0xffffffffUL; h = (h >> 32) & 0xffffffffUL; m = l * h; l *= l; h *= h;
            h += (m & 0xffffffff80000000UL) >> 31;
            m = (m & 0xffffffffUL) << 33;
            l = l + m; if (l < m) h++;
            r[2] = l; r[3] = h;
        }
        if (--n == 0) break;
        {
            unsigned long l, h, m;
            h = a[2]; l = h & 0xffffffffUL; h = (h >> 32) & 0xffffffffUL; m = l * h; l *= l; h *= h;
            h += (m & 0xffffffff80000000UL) >> 31;
            m = (m & 0xffffffffUL) << 33;
            l = l + m; if (l < m) h++;
            r[4] = l; r[5] = h;
        }
        if (--n == 0) break;
        {
            unsigned long l, h, m;
            h = a[3]; l = h & 0xffffffffUL; h = (h >> 32) & 0xffffffffUL; m = l * h; l *= l; h *= h;
            h += (m & 0xffffffff80000000UL) >> 31;
            m = (m & 0xffffffffUL) << 33;
            l = l + m; if (l < m) h++;
            r[6] = l; r[7] = h;
        }
        if (--n == 0) break;
        a += 4; r += 8;
    }
}
/* localdecomp:end func_L39_004FDDF0 */

/* localdecomp:start func_L39_004FE020 */
/* OpenSSL bn_add_words (0.9.6 C version, 64-bit BN_ULONG) */
/* bn_add_words: r[i] = a[i] + b[i] + carry over n digits. Returns the final carry.
 * Parameters: r, a, b, n. */
unsigned long func_L39_004FE020(unsigned long *r, unsigned long *a, unsigned long *b, s32 n) {
    unsigned long c, l, t;

    if (n <= 0) return 0;
    c = 0;
    for (;;) {
        t = a[0]; t = t + c; c = (t < c); l = t + b[0]; c += (l < t); r[0] = l;
        if (--n <= 0) break;
        t = a[1]; t = t + c; c = (t < c); l = t + b[1]; c += (l < t); r[1] = l;
        if (--n <= 0) break;
        t = a[2]; t = t + c; c = (t < c); l = t + b[2]; c += (l < t); r[2] = l;
        if (--n <= 0) break;
        t = a[3]; t = t + c; c = (t < c); l = t + b[3]; c += (l < t); r[3] = l;
        if (--n <= 0) break;
        a += 4;
        b += 4;
        r += 4;
    }
    return c;
}
/* localdecomp:end func_L39_004FE020 */
