#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct Big_120F70 {
    struct Big_120F70 *next;
    s32 k;
    s32 maxwds;
    s32 sign;
    s32 wds;
    u32 x[1];
} Big_120F70;
typedef struct {
    s32 _errno;
} Reent_120F70;
typedef union {
    double d;
    u32 L[2];
} Dbl_120F70;
extern double D_001B34F8[];
extern double D_001B35C0[];
extern double D_001B35E8[];
extern double D_001B3638;
extern Big_120F70 *func_0011D6C8();
extern void func_0011D770();
extern Big_120F70 *func_0011D8A8();
extern Big_120F70 *func_0011DB18();
extern Big_120F70 *func_0011DB50();
extern Big_120F70 *func_0011DD60();
extern Big_120F70 *func_0011DE60();
extern s32 func_0011DFB8();
extern Big_120F70 *func_0011E020();
extern double func_0011E1B0(double);
extern Big_120F70 *func_0011E418();
extern double func_0011E5A0();
extern void *func_0011D380(void *, const void *, u32);

/* localdecomp:start func_00120F70 */
double func_00120F70(Reent_120F70 *ptr, const char *s00, char **se)
{
    s32 bb2, bb5, bbe, bd2, bd5, bbbits, bs2, c, dsign, e1, esign, i, j,
        k, nd, nd0, nf, nz, nz0, sign;
    long e;
    const char *s, *s0, *s1;
    double aadj, aadj1, adj;
    long L;
    unsigned long z;
    u32 y;
    Dbl_120F70 rv, rv0;
    Big_120F70 *bb, *bb1, *bd, *bd0, *bs, *delta;

    sign = nz0 = nz = 0;
    rv.d = 0.;
    for (s = s00;; s++)
        switch (*s) {
        case '-':
            sign = 1;
        case '+':
            if (*++s)
                goto break2;
        case 0:
            s = s00;
            goto ret;
        case '\t':
        case '\n':
        case '\v':
        case '\f':
        case '\r':
        case ' ':
            continue;
        default:
            goto break2;
        }
break2:
    if (*s == '0') {
        nz0 = 1;
        while (*++s == '0')
            ;
        if (!*s)
            goto ret;
    }
    s0 = s;
    y = z = 0;
    for (nd = nf = 0; (c = *s) >= '0' && c <= '9'; nd++, s++)
        if (nd < 9)
            y = 10 * y + c - '0';
        else if (nd < 16)
            z = 10 * z + c - '0';
    nd0 = nd;
    if (c == '.') {
        c = *++s;
        if (!nd) {
            for (; c == '0'; c = *++s)
                nz++;
            if (c > '0' && c <= '9') {
                s0 = s;
                nf += nz;
                nz = 0;
                goto have_dig;
            }
            goto dig_done;
        }
        for (; c >= '0' && c <= '9'; c = *++s) {
        have_dig:
            nz++;
            if (c -= '0') {
                nf += nz;
                for (i = 1; i < nz; i++)
                    if (nd++ < 9)
                        y *= 10;
                    else if (nd <= 15 + 1)
                        z *= 10;
                if (nd++ < 9)
                    y = 10 * y + c;
                else if (nd <= 15 + 1)
                    z = 10 * z + c;
                nz = 0;
            }
        }
    }
dig_done:
    e = 0;
    if (c == 'e' || c == 'E') {
        if (!nd && !nz && !nz0) {
            s = s00;
            goto ret;
        }
        s00 = s;
        esign = 0;
        switch (c = *++s) {
        case '-':
            esign = 1;
        case '+':
            c = *++s;
        }
        if (c >= '0' && c <= '9') {
            while (c == '0')
                c = *++s;
            if (c > '0' && c <= '9') {
                e = c - '0';
                s1 = s;
                while ((c = *++s) >= '0' && c <= '9')
                    e = 10 * e + c - '0';
                if (s - s1 > 8)
                    e = 9999999L;
                if (esign)
                    e = -e;
            } else
                e = 0;
        } else
            s = s00;
    }
    if (!nd) {
        if (!nz && !nz0)
            s = s00;
        goto ret;
    }
    e1 = e -= nf;

    if (!nd0)
        nd0 = nd;
    k = nd < 15 + 1 ? nd : 15 + 1;
    rv.d = y;
    if (k > 9)
        rv.d = D_001B34F8[k - 9] * rv.d + z;
    bd0 = 0;
    /* newlib's nd <= DBL_DIG fast path is compiled out: it needs FLT_ROUNDS == 1, and this
     * toolchain's FLT_ROUNDS is 0 (which also adds the aadj1 += 0.5 below). */
    e1 += nd - k;

    if (e1 > 0) {
        if ((i = e1 & 15) != 0)
            rv.d *= D_001B34F8[i];
        if (e1 &= ~15) {
            if (e1 > 308) {
            ovfl:
                ptr->_errno = 34;
                rv.d = D_001B3638;
                if (bd0)
                    goto retfree;
                goto ret;
            }
            if (e1 >>= 4) {
                for (j = 0; e1 > 1; j++, e1 >>= 1)
                    if (e1 & 1)
                        rv.d *= D_001B35C0[j];
                rv.L[1] -= 53 * 0x100000;
                rv.d *= D_001B35C0[j];
                if ((z = rv.L[1] & 0x7ff00000) > 0x100000 * (1024 + 1023 - 53))
                    goto ovfl;
                if (z > 0x100000 * (1024 + 1023 - 1 - 53)) {
                    rv.L[1] = 0xfffff | 0x100000 * (1024 + 1023 - 1);
                    rv.L[0] = 0xffffffff;
                } else
                    rv.L[1] += 53 * 0x100000;
            }
        }
    } else if (e1 < 0) {
        e1 = -e1;
        if ((i = e1 & 15) != 0)
            rv.d /= D_001B34F8[i];
        if (e1 &= ~15) {
            e1 >>= 4;
            if (e1 >= 1 << 5)
                goto undfl;
            for (j = 0; e1 > 1; j++, e1 >>= 1)
                if (e1 & 1)
                    rv.d *= D_001B35E8[j];
            rv0.d = rv.d;
            rv.d *= D_001B35E8[j];
            if (!rv.d) {
                rv.d = 2. * rv0.d;
                rv.d *= D_001B35E8[j];
                if (!rv.d) {
                undfl:
                    rv.d = 0.;
                    ptr->_errno = 34;
                    if (bd0)
                        goto retfree;
                    goto ret;
                }
                rv.L[1] = 0;
                rv.L[0] = 1;
            }
        }
    }

    bd0 = func_0011D8A8(ptr, s0, nd0, nd, y);

    for (;;) {
        bd = func_0011D6C8(ptr, bd0->k);
        func_0011D380((char *)&bd->sign, (char *)&bd0->sign, bd0->wds * sizeof(s32) + 2 * sizeof(s32));
        bb = func_0011E418(ptr, rv.d, &bbe, &bbbits);
        bs = func_0011DB18(ptr, 1);

        if (e >= 0) {
            bb2 = bb5 = 0;
            bd2 = bd5 = e;
        } else {
            bb2 = bb5 = -e;
            bd2 = bd5 = 0;
        }
        if (bbe >= 0)
            bb2 += bbe;
        else
            bd2 -= bbe;
        bs2 = bb2;
        i = bbe + bbbits - 1;
        if (i < -1022)
            j = bbe + (53 + 1022);
        else
            j = 53 + 1 - bbbits;
        bb2 += j;
        bd2 += j;
        i = bb2 < bd2 ? bb2 : bd2;
        if (i > bs2)
            i = bs2;
        if (i > 0) {
            bb2 -= i;
            bd2 -= i;
            bs2 -= i;
        }
        if (bb5 > 0) {
            bs = func_0011DD60(ptr, bs, bb5);
            bb1 = func_0011DB50(ptr, bs, bb);
            func_0011D770(ptr, bb);
            bb = bb1;
        }
        if (bb2 > 0)
            bb = func_0011DE60(ptr, bb, bb2);
        if (bd5 > 0)
            bd = func_0011DD60(ptr, bd, bd5);
        if (bd2 > 0)
            bd = func_0011DE60(ptr, bd, bd2);
        if (bs2 > 0)
            bs = func_0011DE60(ptr, bs, bs2);
        delta = func_0011E020(ptr, bb, bd);
        dsign = delta->sign;
        delta->sign = 0;
        i = func_0011DFB8(delta, bs);
        if (i < 0) {
            if (dsign || rv.L[0] || rv.L[1] & 0xfffff)
                break;
            delta = func_0011DE60(ptr, delta, 1);
            if (func_0011DFB8(delta, bs) > 0)
                goto drop_down;
            break;
        }
        if (i == 0) {
            if (dsign) {
                if ((rv.L[1] & 0xfffff) == 0xfffff && rv.L[0] == 0xffffffff) {
                    rv.L[1] = (rv.L[1] & 0x7ff00000) + 0x100000;
                    rv.L[0] = 0;
                    break;
                }
            } else if (!(rv.L[1] & 0xfffff) && !rv.L[0]) {
            drop_down:
                L = (rv.L[1] & 0x7ff00000) - 0x100000;
                rv.L[1] = L | 0xfffff;
                rv.L[0] = 0xffffffff;
                break;
            }
            if (!(rv.L[0] & 1))
                break;
            if (dsign)
                rv.d += func_0011E1B0(rv.d);
            else {
                rv.d -= func_0011E1B0(rv.d);
                if (!rv.d)
                    goto undfl;
            }
            break;
        }
        if ((aadj = func_0011E5A0(delta, bs)) <= 2.) {
            if (dsign)
                aadj = aadj1 = 1.;
            else if (rv.L[0] || rv.L[1] & 0xfffff) {
                if (rv.L[0] == 1 && !rv.L[1])
                    goto undfl;
                aadj = 1.;
                aadj1 = -1.;
            } else {
                if (aadj < 2. / 2)
                    aadj = 1. / 2;
                else
                    aadj *= 0.5;
                aadj1 = -aadj;
            }
        } else {
            aadj *= 0.5;
            aadj1 = dsign ? aadj : -aadj;
            aadj1 += 0.5;
        }
        y = rv.L[1] & 0x7ff00000;

        if (y == 0x100000 * (1024 + 1023 - 1)) {
            rv0.d = rv.d;
            rv.L[1] -= 53 * 0x100000;
            adj = aadj1 * func_0011E1B0(rv.d);
            rv.d += adj;
            if ((rv.L[1] & 0x7ff00000) >= 0x100000 * (1024 + 1023 - 53)) {
                if (rv0.L[1] == (0xfffff | 0x100000 * (1024 + 1023 - 1)) && rv0.L[0] == 0xffffffff)
                    goto ovfl;
                rv.L[1] = 0xfffff | 0x100000 * (1024 + 1023 - 1);
                rv.L[0] = 0xffffffff;
                goto cont;
            } else
                rv.L[1] += 53 * 0x100000;
        } else {
            if (y <= (53 - 1) * 0x100000 && aadj >= 1.) {
                aadj1 = (double)(s32)(aadj + 0.5);
                if (!dsign)
                    aadj1 = -aadj1;
            }
            adj = aadj1 * func_0011E1B0(rv.d);
            rv.d += adj;
        }
        z = rv.L[1] & 0x7ff00000;
        if (y == z) {
            L = aadj;
            aadj -= L;
            if (dsign || rv.L[0] || rv.L[1] & 0xfffff) {
                if (aadj < .4999999 || aadj > .5000001)
                    break;
            } else if (aadj < .4999999 / 2)
                break;
        }
    cont:
        func_0011D770(ptr, bb);
        func_0011D770(ptr, bd);
        func_0011D770(ptr, bs);
        func_0011D770(ptr, delta);
    }
retfree:
    func_0011D770(ptr, bb);
    func_0011D770(ptr, bd);
    func_0011D770(ptr, bs);
    func_0011D770(ptr, bd0);
    func_0011D770(ptr, delta);
ret:
    if (se)
        *se = (char *)s;
    return sign ? -rv.d : rv.d;
}
/* localdecomp:end func_00120F70 */
