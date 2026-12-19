#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0011DFB8();
/* --- end of declarations from other files --- */

/* newlib mprec.c (Balloc .. ratio), one translation unit as in boot_elf's
 * src/boot_elf/core/11A3F8.c: multadd only gets retail's bnez with Balloc and
 * Bfree defined in the same unit. */

typedef struct _Bigint {
    struct _Bigint *next;
    s32 k;
    s32 maxwds;
    s32 sign;
    s32 wds;
    u32 x[1];
} Bigint;

typedef struct {
    u8 pad[0x48];
    Bigint *p5s;
    Bigint **freelist;
} Reent_11D6C8;

typedef union {
    f64 value;
    s64 bits;
    struct {
        u32 low;
        s32 high;
    } words;
} DoubleBits;

typedef union {
    f64 value;
    struct {
        u32 low;
        u32 high;
    } word;
} DblW_11E280;

typedef union {
    double d;
    u32 L[2];
} Dbl_11E418;

extern void *func_00119128(void *, u32, u32);
extern void *func_0011D380(void *, const void *, u32);
extern double func_001319E8(double, double);
extern const s32 D_001B34E8[];

/* localdecomp:start func_0011D6C8 */
Bigint *func_0011D6C8(Reent_11D6C8 *ptr, s32 k) {
    s32 x;
    Bigint *rv;
    if (ptr->freelist == 0) {
        ptr->freelist = (Bigint **)func_00119128(ptr, 4, 16);
        if (ptr->freelist == 0) {
            return 0;
        }
    }
    if ((rv = ptr->freelist[k]) != 0) {
        ptr->freelist[k] = rv->next;
    } else {
        x = 1 << k;
        rv = (Bigint *)func_00119128(ptr, 1, 0x18 + (x - 1) * 4);
        if (rv == 0) {
            return 0;
        }
        rv->k = k;
        rv->maxwds = x;
    }
    rv->sign = rv->wds = 0;
    return rv;
}
/* localdecomp:end func_0011D6C8 */

/* localdecomp:start func_0011D770 */
void func_0011D770(Reent_11D6C8 *p, Bigint *n) {
    if (n != 0) {
        Bigint **f = p->freelist;
        n->next = f[n->k];
        f[n->k] = n;
    }
}
/* localdecomp:end func_0011D770 */

/* localdecomp:start func_0011D7A0 */
Bigint *func_0011D7A0(Reent_11D6C8 *ptr, Bigint *b, s32 m, s32 a) {
    s32 i, wds;
    u32 *x, y;
    u32 xi, z;
    Bigint *b1;

    wds = b->wds;
    x = b->x;
    i = 0;
    do {
        xi = *x;
        y = (xi & 0xffff) * m + a;
        z = (xi >> 16) * m + (y >> 16);
        a = (s32)(z >> 16);
        *x++ = (z << 16) + (y & 0xffff);
    } while (++i < wds);
    if (a) {
        if (wds >= b->maxwds) {
            b1 = func_0011D6C8(ptr, b->k + 1);
            func_0011D380((char *)&b1->sign, (char *)&b->sign, b->wds * sizeof(s32) + 2 * sizeof(s32));
            func_0011D770(ptr, b);
            b = b1;
        }
        b->x[wds++] = a;
        b->wds = wds;
    }
    return b;
}
/* localdecomp:end func_0011D7A0 */

/* localdecomp:start func_0011D8A8 */
Bigint *func_0011D8A8(Reent_11D6C8 *ptr, const char *s, s32 nd0, s32 nd, u32 y9) {
    Bigint *b;
    s32 i, k;
    s32 x, y;

    x = (nd + 8) / 9;
    for (k = 0, y = 1; x > y; y <<= 1, k++)
        ;
    b = func_0011D6C8(ptr, k);
    b->x[0] = y9;
    b->wds = 1;
    i = 9;
    if (9 < nd0) {
        s += 9;
        do
            b = func_0011D7A0(ptr, b, 10, *s++ - '0');
        while (++i < nd0);
        s++;
    } else
        s += 10;
    for (; i < nd; i++)
        b = func_0011D7A0(ptr, b, 10, *s++ - '0');
    return b;
}
/* localdecomp:end func_0011D8A8 */
/* localdecomp:start func_0011D9D8 */
s32 func_0011D9D8(u32 x)
{
    s32 k = 0;

    if (!(x & 0xffff0000)) {
        k = 16;
        x <<= 16;
    }
    if (!(x & 0xff000000)) {
        k += 8;
        x <<= 8;
    }
    if (!(x & 0xf0000000)) {
        k += 4;
        x <<= 4;
    }
    if (!(x & 0xc0000000)) {
        k += 2;
        x <<= 2;
    }
    if (!(x & 0x80000000)) {
        k++;
        if (!(x & 0x40000000)) {
            return 32;
        }
    }
    return k;
}
/* localdecomp:end func_0011D9D8 */

/* localdecomp:start func_0011DA58 */
s32 func_0011DA58(u32 *y) {
    s32 k;
    u32 x = *y;
    if (x & 7) {
        if (x & 1) {
            return 0;
        }
        if (x & 2) {
            *y = x >> 1;
            return 1;
        }
        *y = x >> 2;
        return 2;
    }
    k = 0;
    if (!(x & 0xffff)) {
        k = 16;
        x >>= 16;
    }
    if (!(x & 0xff)) {
        k += 8;
        x >>= 8;
    }
    if (!(x & 0xf)) {
        k += 4;
        x >>= 4;
    }
    if (!(x & 0x3)) {
        k += 2;
        x >>= 2;
    }
    if (!(x & 1)) {
        k++;
        x >>= 1;
        if (!x & 1) {
            return 32;
        }
    }
    *y = x;
    return k;
}
/* localdecomp:end func_0011DA58 */

/* localdecomp:start func_0011DB18 */
Bigint *func_0011DB18(Reent_11D6C8 *reent, u32 value) {
    Bigint *data = func_0011D6C8(reent, 1);

    data->x[0] = value;
    data->wds = 1;
    return data;
}
/* localdecomp:end func_0011DB18 */

/* localdecomp:start func_0011DB50 */
Bigint *func_0011DB50(Reent_11D6C8 *ptr, Bigint *a, Bigint *b) {
    Bigint *c;
    s32 k, wa, wb, wc;
    u32 carry, y, z;
    u32 *x, *xa, *xae, *xb, *xbe, *xc, *xc0;
    u32 z2;

    if (a->wds < b->wds) {
        c = a;
        a = b;
        b = c;
    }
    k = a->k;
    wa = a->wds;
    wb = b->wds;
    wc = wa + wb;
    if (wc > a->maxwds)
        k++;
    c = func_0011D6C8(ptr, k);
    for (x = c->x, xa = x + wc; x < xa; x++)
        *x = 0;
    xa = a->x;
    xae = xa + wa;
    xb = b->x;
    xbe = xb + wb;
    xc0 = c->x;
    for (; xb < xbe; xb++, xc0++) {
        if ((y = *xb & 0xffff) != 0) {
            x = xa;
            xc = xc0;
            carry = 0;
            do {
                z = (*x & 0xffff) * y + (*xc & 0xffff) + carry;
                carry = z >> 16;
                z2 = (*x++ >> 16) * y + (*xc >> 16) + carry;
                carry = z2 >> 16;
                (((u16 *)xc)[1] = (u16)z2, ((u16 *)xc)[0] = (u16)z, xc++);
            } while (x < xae);
            *xc = carry;
        }
        if ((y = *xb >> 16) != 0) {
            x = xa;
            xc = xc0;
            carry = 0;
            z2 = *xc;
            do {
                z = (*x & 0xffff) * y + (*xc >> 16) + carry;
                carry = z >> 16;
                (((u16 *)xc)[1] = (u16)z, ((u16 *)xc)[0] = (u16)z2, xc++);
                z2 = (*x++ >> 16) * y + (*xc & 0xffff) + carry;
                carry = z2 >> 16;
            } while (x < xae);
            *xc = z2;
        }
    }
    for (xc0 = c->x, xc = xc0 + wc; wc > 0 && !*--xc; --wc)
        ;
    c->wds = wc;
    return c;
}
/* localdecomp:end func_0011DB50 */
/* localdecomp:start func_0011DD60 */
Bigint *func_0011DD60(Reent_11D6C8 *ptr, Bigint *b, s32 k) {
    Bigint *b1, *p5, *p51;
    s32 i;

    if ((i = k & 3) != 0)
        b = func_0011D7A0(ptr, b, D_001B34E8[i - 1], 0);

    if (k >>= 2) {
        if (!(p5 = ptr->p5s)) {
            p5 = ptr->p5s = func_0011DB18(ptr, 625);
            p5->next = 0;
        }
        for (;;) {
            if (k & 1) {
                b1 = func_0011DB50(ptr, b, p5);
                func_0011D770(ptr, b);
                b = b1;
            }
            if (!(k >>= 1))
                break;
            if (!(p51 = p5->next)) {
                p51 = p5->next = func_0011DB50(ptr, p5, p5);
                p51->next = 0;
            }
            p5 = p51;
        }
    }
    return b;
}
/* localdecomp:end func_0011DD60 */

/* localdecomp:start func_0011DE60 */
Bigint *func_0011DE60(Reent_11D6C8 *ctx, Bigint *b, s32 shift) {
    Bigint *result;
    s32 words, required, exponent, count;
    u32 *src, *end, *dst;
    u32 carry;

    words = shift >> 5;
    required = words + b->wds + 1;
    exponent = b->k;
    count = b->maxwds;
    if (count < required) {
        do {
            count <<= 1;
            ++exponent;
        } while (count < required);
    }
    result = func_0011D6C8(ctx, exponent);
    dst = result->x;
    if (words > 0) {
        count = words;
        do {
            *dst++ = 0;
        } while (--count != 0);
    }
    src = b->x;
    end = src + b->wds;
    shift &= 31;
    if (shift != 0) {
        exponent = 32 - shift;
        carry = 0;
        do {
            *dst++ = (*src << shift) | carry;
            carry = *src++ >> exponent;
        } while (src < end);
        if ((*dst = carry) != 0)
            ++required;
    } else {
        do {
            *dst++ = *src++;
        } while (src < end);
    }
    result->wds = required - 1;
    func_0011D770(ctx, b);
    return result;
}
/* localdecomp:end func_0011DE60 */

/* localdecomp:start func_0011DFB8 */
s32 func_0011DFB8(Bigint *a, Bigint *b)
{
    u32 *xa;
    u32 *xa0;
    u32 *xb;
    u32 *xb0;
    s32 i;
    s32 j;

    i = a->wds;
    j = b->wds;
    if ((i -= j) != 0) {
        return i;
    }
    xa0 = a->x;
    xa = xa0 + j;
    xb0 = b->x;
    xb = xb0 + j;
    for (;;) {
        if (*--xa != *--xb) {
            return *xa < *xb ? -1 : 1;
        }
        if (xa <= xa0) {
            break;
        }
    }
    return 0;
}
/* localdecomp:end func_0011DFB8 */

/* localdecomp:start func_0011E020 */
Bigint *func_0011E020(Reent_11D6C8 *ptr, Bigint *a, Bigint *b)
{
    s32 i;
    s32 wa;
    s32 wb;
    s32 borrow;
    s32 y;
    s32 z;
    u32 *xa;
    u32 *xae;
    u32 *xb;
    u32 *xbe;
    u32 *xc;
    Bigint *c;

    i = func_0011DFB8(a, b);
    if (!i) {
        c = (Bigint *)func_0011D6C8(ptr, 0);
        c->wds = 1;
        c->x[0] = 0;
        return c;
    }
    if (i < 0) {
        c = a;
        a = b;
        b = c;
        i = 1;
    } else {
        i = 0;
    }
    c = (Bigint *)func_0011D6C8(ptr, a->k);
    c->sign = i;
    wa = a->wds;
    xa = a->x;
    xae = xa + wa;
    wb = b->wds;
    xb = b->x;
    xbe = xb + wb;
    xc = c->x;
    borrow = 0;
    do {
        y = (*xa & 0xffff) - (*xb & 0xffff) + borrow;
        borrow = y >> 16;
        z = (*xa++ >> 16) - (*xb++ >> 16) + borrow;
        borrow = z >> 16;
        ((u16 *)xc)[1] = (u16)z;
        ((u16 *)xc)[0] = (u16)y;
        xc++;
    } while (xb < xbe);
    while (xa < xae) {
        y = (*xa & 0xffff) + borrow;
        borrow = y >> 16;
        z = (*xa++ >> 16) + borrow;
        borrow = z >> 16;
        ((u16 *)xc)[1] = (u16)z;
        ((u16 *)xc)[0] = (u16)y;
        xc++;
    }
    while (!*--xc) {
        wa--;
    }
    c->wds = wa;
    return c;
}
/* localdecomp:end func_0011E020 */

/* localdecomp:start func_0011E1B0 */
f64 func_0011E1B0(f64 value) {
    DoubleBits source;
    DoubleBits spacing;
    s32 shift;
    u32 bit;

    source.value = value;
    shift = source.words.high & 0x7FF00000;
    shift -= 0x03400000;
    if (shift > 0) {
        spacing.words.high = shift;
        spacing.words.low = 0;
    } else if ((shift = (-shift) >> 20) < 20) {
        spacing.words.high = 0x80000 >> shift;
        spacing.words.low = 0;
    } else {
        shift -= 20;
        spacing.words.high = 0;
        if (shift < 31)
            bit = 1U << (31 - shift);
        else
            bit = 1;
        spacing.words.low = bit;
    }
    return spacing.value;
}
/* localdecomp:end func_0011E1B0 */

/* localdecomp:start func_0011E280 */
f64 func_0011E280(Bigint *number, s32 *exponent) {
    DblW_11E280 result;
    u32 *p, *base;
    u32 top, middle, tail;
    s32 shift;

    base = number->x;
    p = base + number->wds;
    top = *--p;
    shift = func_0011D9D8(top);
    *exponent = 32 - shift;
    if (shift < 11) {
        result.word.high = 0x3FF00000U | (top >> (11 - shift));
        tail = p > base ? *--p : 0;
        result.word.low = (top << (21 + shift)) | (tail >> (11 - shift));
        goto done;
    }
    middle = p > base ? *--p : 0;
    if ((shift -= 11) != 0) {
        result.word.high = 0x3FF00000U | (top << shift) | (middle >> (32 - shift));
        top = p > base ? *--p : 0;
        result.word.low = (middle << shift) | (top >> (32 - shift));
    } else {
        result.word.high = 0x3FF00000U | top;
        result.word.low = middle;
    }
done:
    return result.value;
}
/* localdecomp:end func_0011E280 */

/* localdecomp:start func_0011E418 */
Bigint *func_0011E418(Reent_11D6C8 *ptr, double _d, s32 *e, s32 *bits) {
    Dbl_11E418 d;
    Bigint *b;
    s32 de, i, k;
    u32 *x, y, z;
    d.d = _d;
    b = (Bigint *)func_0011D6C8(ptr, 1);
    x = b->x;
    z = d.L[1] & 0xFFFFF;
    d.L[1] &= 0x7FFFFFFF;
    if ((de = (s32)(d.L[1] >> 20))) {
        z |= 0x100000;
    }
    if (d.L[0]) {
        y = d.L[0];
        if ((k = func_0011DA58(&y))) {
            x[0] = y | z << (32 - k);
            z >>= k;
        } else {
            x[0] = y;
        }
        i = b->wds = (x[1] = z) ? 2 : 1;
    } else {
        k = func_0011DA58(&z);
        x[0] = z;
        i = b->wds = 1;
        k += 32;
    }
    if (de) {
        *e = de - 1075 + k;
        *bits = 53 - k;
    } else {
        *e = de - 1075 + 1 + k;
        *bits = 32 * i - func_0011D9D8(x[i - 1]);
    }
    return b;
}
/* localdecomp:end func_0011E418 */
/* localdecomp:start func_0011E5A0 */
double func_0011E5A0(Bigint *a, Bigint *b) {
    Dbl_11E418 da, db;
    s32 k, ka, kb;

    da.d = func_0011E280(a, &ka);
    db.d = func_0011E280(b, &kb);
    k = ka - kb + 32 * (a->wds - b->wds);
    if (k > 0)
        da.L[1] += k * 0x100000;
    else {
        k = -k;
        db.L[1] += k * 0x100000;
    }
    return func_001319E8(da.d, db.d);
}
/* localdecomp:end func_0011E5A0 */
