#include "common.h"

/* localdecomp:start func_L39_0050B2B8 */
typedef struct {
    unsigned long *d;
    s32 top;
    s32 dmax;
    s32 neg;
    s32 flags;
} BN_0050B2B8;
typedef struct {
    s32 tos;
    BN_0050B2B8 bn[1];
} Ctx_0050B2B8;
typedef struct {
    s32 use_word;
    s32 ri_bits;
    s32 ri;
    BN_0050B2B8 RR;
    BN_0050B2B8 N;
    BN_0050B2B8 Ni;
    unsigned long n0;
} Mont_0050B2B8;

struct BN_0050B748;
extern struct BN_0050B748 *func_L39_004FC4B8(struct BN_0050B748 *, s32);
extern void func_L39_0050BA58(unsigned long *, unsigned long *, s32, unsigned long *);
extern void func_L39_004FD0F8(unsigned long *, unsigned long *, s32, unsigned long *, s32);
extern void func_L39_0050BEE0(unsigned long *, unsigned long *, unsigned long *, s32, unsigned long);
extern void func_L39_004FC318(void *);

/* OpenSSL BN_mod_mul_montgomery (word version) */
/* BN_mod_mul_montgomery: Montgomery multiplication: r = a * b * R^-1 mod N (a squaring when a and b are the same), followed by the Montgomery reduction.
 * Parameters: r the result, a, b, mont the Montgomery context, ctx the temporaries. Returns 1 on success, 0 on failure. */
s32 func_L39_0050B2B8(BN_0050B2B8 *r, BN_0050B2B8 *a, BN_0050B2B8 *b, Mont_0050B2B8 *mont, Ctx_0050B2B8 *ctx) {
    BN_0050B2B8 *tmp, *tmp2;
    s32 retn;
    s32 i, num, max;

    retn = 0;
    num = mont->ri;
    tmp = &ctx->bn[ctx->tos++];
    tmp2 = &ctx->bn[ctx->tos++];

    max = num * 2;
    if (((max <= tmp->dmax) ? tmp : (BN_0050B2B8 *)func_L39_004FC4B8((struct BN_0050B748 *)tmp, max)) == 0) goto err;
    if (((num * 2 <= r->dmax) ? r : (BN_0050B2B8 *)func_L39_004FC4B8((struct BN_0050B748 *)r, num * 2)) == 0) goto err;

    if (a == b) {
        if (((num * 2 <= tmp2->dmax) ? tmp2 : (BN_0050B2B8 *)func_L39_004FC4B8((struct BN_0050B748 *)tmp2, num * 2)) == 0) goto err;
        func_L39_0050BA58(tmp->d, a->d, a->top, tmp2->d);
    } else {
        func_L39_004FD0F8(tmp->d, a->d, a->top, b->d, b->top);
    }
    for (i = a->top + b->top; i < num * 2; i++) tmp->d[i] = 0;
    tmp->top = max;
    tmp->neg = 0;
    retn = 1;
    func_L39_0050BEE0(r->d, tmp->d, mont->N.d, num, mont->n0);
    r->neg = 0;
    r->top = num;
    func_L39_004FC318(r);
err:
    ctx->tos -= 2;
    return retn;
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

extern void *func_L39_004FC5C0(void *, void *);
extern unsigned long func_001306F8(unsigned long, unsigned long);
extern unsigned long func_L39_004FD710(unsigned long *, unsigned long *, s32, unsigned long);
extern void func_L39_004FC318(void *);
extern s32 func_L39_0050B748(struct BN_0050B748 *, struct BN_0050B748 *, s32);
extern s32 func_L39_004FC960(BN_0050B4C0 *, BN_0050B4C0 *);
extern s32 func_L39_004FBBE8(BN_0050B4C0 *, BN_0050B4C0 *, BN_0050B4C0 *);

/* OpenSSL BN_from_montgomery */
/* BN_from_montgomery: Montgomery reduction: converts a big number out of Montgomery form (r = a * R^-1 mod N), word by word, with a final conditional subtraction of N.
 * Parameters: ret the result, a the input, mont the Montgomery context. Returns 1 on success, 0 on failure. */
s32 func_L39_0050B4C0(BN_0050B4C0 *ret, BN_0050B4C0 *a, Mont_0050B4C0 *mont, Ctx_0050B4C0 *ctx) {
    BN_0050B4C0 *n, *r;
    unsigned long *ap, *np, *rp, *nrp, n0, v, c;
    s32 al, nl, max, i;
    s32 retn;

    retn = 0;
    r = &ctx->bn[ctx->tos];
    if (!func_L39_004FC5C0(r, a)) goto err1;
    n = &mont->N;
    al = mont->ri;
    nl = n->top;
    if ((al == 0) || (nl == 0)) {
        r->top = 0;
        return 1;
    }
    max = nl + al + 1;
    if (((max <= r->dmax) ? r : (BN_0050B4C0 *)func_L39_004FC4B8((struct BN_0050B748 *)r, max)) == 0) goto err1;
    if (((max <= ret->dmax) ? ret : (BN_0050B4C0 *)func_L39_004FC4B8((struct BN_0050B748 *)ret, max)) == 0) goto err1;

    r->neg = a->neg ^ n->neg;
    np = n->d;
    rp = r->d;
    nrp = &r->d[nl];
    for (i = r->top; i < max; i++) r->d[i] = 0;
    r->top = max;

    c = 0;
    n0 = mont->n0;
    for (i = 0; i < nl; i++) {
        v = func_L39_004FD710(rp, np, nl, func_001306F8(rp[0], n0));
        rp++;
        v += c;
        c = v < c;
        *nrp += v;
        c += *nrp < v;
        nrp++;
    }
    *nrp = c;
    func_L39_004FC318(r);
    func_L39_0050B748((struct BN_0050B748 *)ret, (struct BN_0050B748 *)r, mont->ri * 64);
    if (func_L39_004FC960(ret, &mont->N) >= 0) func_L39_004FBBE8(ret, ret, &mont->N);
    retn = 1;
err1:
    return retn;
}
/* localdecomp:end func_L39_0050B4C0 */

/* localdecomp:start func_L39_0050B6F0 */
typedef struct {
    s32 use_word;
    s32 ri_bits;
    s32 ri;
    BN_0050B2B8 RR;
    BN_0050B2B8 N;
    BN_0050B2B8 Ni;
    unsigned long n0;
    s32 flags;
} Mont_0050B6F0;

extern void func_L39_004FC228(void *);
extern void func_L39_004BEF28(void *);

/* OpenSSL BN_MONT_CTX_free */
/* BN_MONT_CTX_free: Frees a Montgomery context: its three big numbers, and the structure when it was heap allocated. A null pointer is ignored.
 * Parameter mont is the context. */
void func_L39_0050B6F0(Mont_0050B6F0 *mont) {
    func_L39_004FC228(&mont->RR);
    func_L39_004FC228(&mont->N);
    func_L39_004FC228(&mont->Ni);
    if (mont->flags & 1) func_L39_004BEF28(mont);
}
/* localdecomp:end func_L39_0050B6F0 */

/* localdecomp:start func_L39_0050B748 */
typedef struct BN_0050B748 {
    unsigned long *d;
    s32 top;
    s32 dmax;
    s32 neg;
} BN_0050B748;
extern s32 func_L39_004FC6F8(BN_0050B748 *, unsigned long);
extern BN_0050B748 *func_L39_004FC4B8(BN_0050B748 *, s32);
extern void func_L39_004FC318(void *);

/* BN_rshift (OpenSSL 0.9.x bn_shift.c) */
/* BN_rshift: Shifts a big number right: r = a >> n. Whole words are dropped first, the rest by shifting each word and carrying the low bits down.
 * Parameters: r the result, a the source, n the shift in bits. Returns 1, or 0 on failure. */
s32 func_L39_0050B748(BN_0050B748 *r, BN_0050B748 *a, s32 n) {
    s32 i, j, nw, lb, rb;
    unsigned long *t, *f;
    unsigned long l, tmp;

    nw = n / 64;
    rb = n % 64;
    lb = 64 - rb;
    if (nw > a->top) {
        func_L39_004FC6F8(r, 0);
        return 1;
    }
    if (r != a) {
        if (((a->top - nw + 2 <= r->dmax) ? r : func_L39_004FC4B8(r, a->top - nw + 2)) == 0) {
            return 0;
        }
        r->neg = a->neg;
    }
    f = &a->d[nw];
    t = r->d;
    j = a->top - nw;
    r->top = j;
    if (rb == 0) {
        for (i = j + 1; i > 0; i--) {
            *(t++) = *(f++);
        }
    } else {
        l = *(f++);
        for (i = 1; i < j; i++) {
            tmp = l >> rb;
            l = *(f++);
            *(t++) = tmp | (l << lb);
        }
        *(t++) = l >> rb;
        *t = 0;
    }
    func_L39_004FC318(r);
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

extern void func_L39_0050BA58(unsigned long *, unsigned long *, s32, unsigned long *);
extern void *func_L39_004FC5C0(void *, void *);

/* OpenSSL BN_sqr */
/* BN_sqr: Squares a big number: r = a * a, using bn_sqr_normal on a buffer in the context.
 * Parameters: r the result, a the number, ctx the temporaries. Returns 1 on success, 0 on failure. */
s32 func_L39_0050B8C8(BN_0050B8C8 *r, BN_0050B8C8 *a, Ctx_0050B8C8 *ctx) {
    s32 max, al;
    BN_0050B8C8 *tmp, *rr;
    unsigned long t4[8];
    unsigned long t8[16];

    tmp = &ctx->bn[ctx->tos];
    rr = (a != r) ? r : &ctx->bn[ctx->tos + 1];

    al = a->top;
    if (al <= 0) {
        r->top = 0;
        return 1;
    }
    max = al + al;
    if (((max <= rr->dmax) ? rr : (BN_0050B8C8 *)func_L39_004FC4B8((void *)rr, max)) == 0) return 0;
    rr->top = max;
    rr->neg = 0;

    if (al == 4) {
        func_L39_0050BA58(rr->d, a->d, 4, t4);
    } else if (al == 8) {
        func_L39_0050BA58(rr->d, a->d, 8, t8);
    } else {
        if (((max <= tmp->dmax) ? tmp : (BN_0050B8C8 *)func_L39_004FC4B8((void *)tmp, max)) == 0) return 0;
        func_L39_0050BA58(rr->d, a->d, al, tmp->d);
    }

    if ((max > 0) && (rr->d[max - 1] == 0)) rr->top--;
    if (rr != r) func_L39_004FC5C0(r, rr);
    return 1;
}
/* localdecomp:end func_L39_0050B8C8 */

/* localdecomp:start func_L39_0050BA58 */
extern unsigned long func_L39_004FDA88(unsigned long *, unsigned long *, s32, unsigned long);
extern unsigned long func_L39_004FD710(unsigned long *, unsigned long *, s32, unsigned long);
extern unsigned long func_L39_004FE020(unsigned long *rp, unsigned long *ap, unsigned long *bp, s32 n);
extern void func_L39_004FDDF0(unsigned long *, unsigned long *, s32);

/* OpenSSL bn_sqr_normal */
/* bn_sqr_normal: Squares an array of digits: r[0..2n) = a[0..n)^2, by summing the cross products once, doubling and adding the squares of the digits.
 * Parameters: r the result, a the digits, n their count, tmp scratch space. */
void func_L39_0050BA58(unsigned long *r, unsigned long *a, s32 n, unsigned long *tmp) {
    s32 i, j, max;
    unsigned long *ap, *rp;
    unsigned long w;

    max = n * 2;
    ap = a;
    rp = r;
    rp[0] = rp[max - 1] = 0;
    rp++;
    j = n;

    if (--j > 0) {
        w = *ap++;
        rp[j] = func_L39_004FDA88(rp, ap, j, w);
        rp += 2;
    }

    for (i = n - 2; i > 0; i--) {
        j--;
        w = *ap++;
        rp[j] = func_L39_004FD710(rp, ap, j, w);
        rp += 2;
    }

    func_L39_004FE020(r, r, r, max);
    func_L39_004FDDF0(tmp, a, n);
    func_L39_004FE020(r, r, tmp, max);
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
extern s32 func_L39_0050BD10();
extern u8 D_L39_00479810[];
extern u8 D_L39_00479820[];
extern u8 D_L39_00479830[];

/* bn_exp_recipe_select: Chooses a window size for an exponent from its length (and uses a fixed recipe table for the common exponents 3, 17 and 0x10001), then builds the recipe with bn_exp_recipe_build. Returns the recipe length, or 0.
 * Parameters: a the exponent, out receives the recipe pointer, arg2 the limit, ctx the temporaries. */
s32 func_L39_0050BB88(BN_0050BB88 *exp, u8 **out_recipe, s32 limit, CTX_0050BB88 *ctx) {
    BN_0050BB88 *tmp;
    u8 *p;
    s32 top;
    s32 b, c;
    s32 i;
    s32 len;
    s32 n;

    tmp = &ctx->bn[ctx->tos];
    p = 0;
    top = exp->top;
    i = top * 64;
    if (top == 0) {
        return 0;
    }
    if (top == 1) {
        if (exp->d[0] == 0x10001) {
            p = D_L39_00479830;
        } else if (exp->d[0] == 17) {
            p = D_L39_00479820;
        } else if (exp->d[0] == 3) {
            p = D_L39_00479810;
        }
        b = 1;
        c = 1;
        i = 64;
    } else if (i >= 256) {
        b = 5;
        c = 16;
        i = 13;
    } else if (i >= 128) {
        b = 4;
        c = 8;
        i = 16;
    } else {
        b = 3;
        c = 4;
        i = 22;
    }
    n = (top * i + 5) / 4;
    if (p == 0) {
        if (tmp->dmax < n) {
            func_L39_004FC4B8((BN_0050B748 *)tmp, n);
        }
        p = (u8 *)tmp->d;
        len = func_L39_0050BD10(p + 4, exp, b) + 2;
        p[2] = b;
        p[3] = c;
        p[0] = len >> 8;
        p[1] = len;
    } else {
        len = 8;
    }
    *out_recipe = p;
    return len + 2;
}
/* localdecomp:end func_L39_0050BB88 */

/* localdecomp:start func_L39_0050BD10 */
typedef struct {
    unsigned long *d;
    s32 top;
} BN_0050BD10;

extern u8 *D_L39_0046F320[];

/* bn_exp_recipe_build: Turns an exponent into a recipe of (table value, squaring count) byte pairs for the windowed exponentiation, scanning the exponent from the low end with a window of w bits (at most 6). Returns the recipe length.
 * Parameters: out the recipe buffer, a the exponent, w the window size. */
s32 func_L39_0050BD10(u8 *recipe, BN_0050BD10 *exp, s32 window_bits) {
    u8 *tab;
    s32 mask;
    u8 *p;
    unsigned long *d;
    s32 top;
    unsigned long cur, next, window;
    s32 last;
    u32 carry, bits;
    s32 v, c;
    s32 ret;
    s32 n;

    if (window_bits > 6) window_bits = 6;
    tab = D_L39_0046F320[window_bits];
    mask = (1 << window_bits) - 1;
    bits = 0;
    next = 0;
    n = ((exp->top * 64 + window_bits - 1) / window_bits) * 2 + 2;
    p = &recipe[n];
    *p = 0;
    p--;
    *p = 0;
    p--;
    d = exp->d;
    top = exp->top;
    window = *d++;
    cur = window;
    last = top < 2;
    if (!last) next = *d++;
    carry = 0;
    for (;;) {
        for (;;) {
            v = (s32)window & mask;
            if ((c = tab[v]) == 0) break;
            carry += c;
            if (carry >= 256) {
                *p-- = carry;
                carry -= 256;
                *p-- = 0;
            }
            bits += c;
            if (bits >= 64) {
                if (last) break;
                top--;
                last = top < 2;
                cur = next;
                next = last ? 0 : *d++;
                bits -= 64;
            }
            if (bits == 0) window = cur; else window = (cur >> bits) | (next << (64 - bits));
        }
        if (v == 0) break;
        *p-- = carry;
        carry = window_bits;
        *p-- = v;
        bits += carry;
        if (bits >= 64) {
            if (last) break;
            top--;
            last = top < 2;
            cur = next;
            next = last ? 0 : *d++;
            bits -= 64;
        }
        if (bits == 0) window = cur; else window = (cur >> bits) | (next << (64 - bits));
    }
    p++;
    ret = 2;
    while (*p) {
        recipe[0] = p[0];
        ret += 2;
        recipe[1] = p[1];
        p += 2;
        recipe += 2;
    }
    recipe[0] = 0;
    recipe[1] = 0;
    return ret;
}
/* localdecomp:end func_L39_0050BD10 */

/* localdecomp:start func_L39_0050BEE0 */
extern unsigned long func_L39_004FE100(unsigned long *, unsigned long *, unsigned long *, s32);

/* OpenSSL bn_mont reduction (word version) */
/* bn_mont_reduce_words: Montgomery reduction on a double length word array: for each word it adds the multiple of N that clears it (bn_mul_add_words with the factor n0 * word), then keeps the upper half and subtracts N once when it is not below N. The result goes to r.
 * Parameters: r the result, a the input (2 * num words), np the modulus, num its word count, n0 the Montgomery constant. */
void func_L39_0050BEE0(unsigned long *r, unsigned long *t, unsigned long *np, s32 num, unsigned long n0) {
    unsigned long *ap, *nrp;
    unsigned long v, c;
    s32 i;

    ap = t;
    nrp = &t[num];
    c = 0;
    for (i = 0; i < num; i++) {
        v = func_L39_004FD710(ap, np, num, func_001306F8(ap[0], n0));
        ap++;
        v += c;
        c = v < c;
        *nrp += v;
        c += *nrp < v;
        nrp++;
    }
    i = num - 1;
    if (c == 0) {
        if (ap[i] == np[i] && i > 0) {
            do {
                i--;
            } while (i > 0 && ap[i] == np[i]);
        }
        c = ap[i] >= np[i];
    }
    if (c) {
        func_L39_004FE100(r, ap, np, num);
    } else {
        for (i = 0; i < num; i++) r[i] = ap[i];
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

extern void *func_L39_004BEED8(s32);

/* RSA_new: Allocates an RSA key (0x30 bytes) with every part empty, its flags at +8 and +0x28 set to 1 and the reference count set to 1.
 * Returns the key (the allocation is not checked). */
S_0050C0B8 *func_L39_0050C0B8(void) {
    S_0050C0B8 *rsa = func_L39_004BEED8(sizeof(S_0050C0B8));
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
} RSA_0050C110;

extern s32 func_L39_004BECF0(void *, s32, s32, char *, s32);
extern void func_L39_004FC1A0(void *);
extern void func_L39_004BEF28(void *);
extern char D_L39_004798A8[];

/* OpenSSL RSA_free */
/* RSA_free: Drops a reference to an RSA key and, at zero, frees its parts n, e, d, p, q, dmp1 and dmq1 (cleared first), the Montgomery context and the key. A null pointer is ignored.
 * Parameter r is the key. */
void func_L39_0050C110(RSA_0050C110 *r) {
    if (r == 0) return;
    if (func_L39_004BECF0(&r->references, -1, 8, D_L39_004798A8, 0x45) > 0) return;
    if (r->n != 0) func_L39_004FC1A0(r->n);
    if (r->e != 0) func_L39_004FC1A0(r->e);
    if (r->d != 0) func_L39_004FC1A0(r->d);
    if (r->p != 0) func_L39_004FC1A0(r->p);
    if (r->q != 0) func_L39_004FC1A0(r->q);
    if (r->dmp1 != 0) func_L39_004FC1A0(r->dmp1);
    if (r->dmq1 != 0) func_L39_004FC1A0(r->dmq1);
    if (r->mont != 0) func_L39_0050B6F0((Mont_0050B6F0 *)r->mont);
    func_L39_004BEF28(r);
}
/* localdecomp:end func_L39_0050C110 */

