#include "common.h"

/* declared by functions of L39_004DF158.c, which this file was cut from */
extern void *func_L39_004BEED8(s32);

/* localdecomp:start func_L39_004E3B68 */
typedef struct N_004E3B68 {
    s32 f[8];
} N_004E3B68;

typedef struct V_004E3B68 {
    s32 _p0[3];
    s32 (*fC)(s32, s32 *, s32, s32, s32, s32);
} V_004E3B68;

typedef struct K_004E3B68 {
    s32 f0;
    s32 f4[21];
    V_004E3B68 *f58;
} K_004E3B68;

typedef struct S_004E3B68 {
    s32 _p0[2];
    K_004E3B68 *f8;
} S_004E3B68;

extern void func_L39_004FC370(N_004E3B68 *);
extern void func_L39_004FC228(N_004E3B68 *);
extern s32 func_L39_004FC158(s32 *);
extern void func_L39_004FC780(s32, u32, N_004E3B68 *);
extern s32 func_L39_004E38F0(N_004E3B68 *, N_004E3B68 *, K_004E3B68 *);
extern s32 func_L39_004FC8C0(N_004E3B68 *, s32);

s32 func_L39_004E3B68(S_004E3B68 *arg0, s32 arg1, s32 arg2, u32 *arg3, u32 arg4, s32 arg5, u32 arg6, s32 arg7) {
    N_004E3B68 a;
    N_004E3B68 b;
    u32 len;
    K_004E3B68 *key;
    s32 ret;
    s32 r;

    ret = 1;
    if (arg1 != 2) {
        return 2;
    }
    func_L39_004FC370(&a);
    func_L39_004FC370(&b);
    key = arg0->f8;
    len = (func_L39_004FC158(key->f4) + 7) / 8;
    if (arg4 >= len) {
        if (len < arg6) {
            ret = 3;
        } else {
            func_L39_004FC780(arg5, arg6, &a);
            if (func_L39_004E38F0(&b, &a, key) == 0) {
                r = func_L39_004FC8C0(&b, arg2);
                if (key->f58->fC(arg2, (s32 *)&len, arg2, r, len, arg7) == 0) {
                    ret = 0;
                    *arg3 = len;
                }
            }
        }
    }
    func_L39_004FC228(&b);
    func_L39_004FC228(&a);
    return ret;
}
/* localdecomp:end func_L39_004E3B68 */

/* localdecomp:start func_L39_004E3CB8 */
typedef struct B_004E3CB8 {
    u8 _p0[0x10C];
    s32 f10C;
} B_004E3CB8;

typedef struct V_004E3CB8 {
    s32 _p0[2];
    s32 (*f8)(s32, u8 *, s32, s32, u32, s32);
} V_004E3CB8;

typedef struct K_004E3CB8 {
    s32 f0;
    s32 f4[17];
    s32 f48;
    s32 f4C;
    s32 _p50;
    s32 f54;
    V_004E3CB8 *f58;
} K_004E3CB8;

typedef struct S_004E3CB8 {
    s32 _p0[2];
    K_004E3CB8 *f8;
} S_004E3CB8;

extern B_004E3CB8 *func_L39_004FC3C8(void);
extern void func_L39_004FC448(B_004E3CB8 *);
extern s32 func_L39_004FCE30(s32, N_004E3B68 *, N_004E3B68 *, s32, s32, B_004E3CB8 *);

s32 func_L39_004E3CB8(S_004E3CB8 *ctx, s32 mode, u8 *to, s32 *outlen, u32 tlen, s32 from, u32 flen, s32 a7) {
    N_004E3B68 a;
    N_004E3B68 b;
    K_004E3CB8 *key;
    B_004E3CB8 *blind;
    s32 len;
    s32 n;
    s32 j;
    s32 i;
    s32 ret;

    ret = 1;
    blind = 0;
    if (mode != 3) {
        return 2;
    }
    func_L39_004FC370(&a);
    func_L39_004FC370(&b);
    key = ctx->f8;
    len = (func_L39_004FC158(key->f4) + 7) / 8;
    if (tlen >= len && len >= flen) {
        ret = key->f58->f8(key->f48, to, len, from, flen, a7);
        if (ret == 0 && ((void *(*)(s32, u32, N_004E3B68 *))func_L39_004FC780)((s32)to, len, &a) != 0) {
            blind = func_L39_004FC3C8();
            if (blind == 0) {
                ret = 1;
            } else {
                blind->f10C = key->f4C;
                ret = func_L39_004FCE30(key->f54, &b, &a, 0, 0, blind);
                if (ret == 0) {
                    n = (func_L39_004FC158(b.f) + 7) / 8;
                    j = len - n;
                    func_L39_004FC8C0(&b, (s32)(to + j));
                    if (len >= n) {
                        for (i = 0; i < len - n; i++) {
                            to[i] = 0;
                        }
                        *outlen = len;
                        ret = 0;
                    }
                }
            }
        }
    }
    if (blind != 0) {
        func_L39_004FC448(blind);
    }
    func_L39_004FC228(&b);
    func_L39_004FC228(&a);
    return ret;
}
/* localdecomp:end func_L39_004E3CB8 */

/* localdecomp:start func_L39_004E3EB8 */
extern void func_L39_004BEF28(void *);
extern s32 func_L39_004E3FC0(void *, s32, u8 *, u32 *, s32, void *, s32, s32);
extern s32 func_0011D2EC(void *, void *, s32);

s32 func_L39_004E3EB8(void *ctx, s32 unused, void *a2, s32 *out, s32 len, void *sig, u32 n, s32 a7) {
    u32 outlen;
    s32 ok;
    s32 ret;
    u8 *buf;

    ret = 1;
    ok = 0;
    buf = func_L39_004BEED8(len);
    if (buf != 0) {
        ret = func_L39_004E3FC0(ctx, 4, buf, &outlen, len, a2, len, a7);
        if (ret == 0 && outlen >= n) {
            ok = func_0011D2EC(sig, buf + (outlen - n), n) == 0;
        }
    }
    if (out != 0) {
        *out = ok;
    }
    if (buf != 0) {
        func_L39_004BEF28(buf);
    }
    return ret;
}
/* localdecomp:end func_L39_004E3EB8 */

/* localdecomp:start func_L39_004E3FC0 */
typedef struct V_004E3FC0 {
    s32 _p0;
    s32 (*f4)(u8 *, u32 *, u8 *, s32, s32, s32);
} V_004E3FC0;

typedef struct K_004E3FC0 {
    s32 f0;
    s32 f4[17];
    s32 f48;
    s32 f4C;
    s32 _p50;
    s32 f54;
    V_004E3FC0 *f58;
} K_004E3FC0;

typedef struct S_004E3FC0 {
    s32 _p0[2];
    K_004E3FC0 *f8;
} S_004E3FC0;

s32 func_L39_004E3FC0(void *ctx, s32 mode, u8 *to, u32 *outlen, s32 tlen, void *from, s32 flen, s32 a7) {
    N_004E3B68 a;
    N_004E3B68 b;
    K_004E3FC0 *key;
    B_004E3CB8 *blind;
    s32 len;
    s32 n;
    s32 ret;

    ret = 1;
    blind = 0;
    if (mode != 4 && mode != 9) {
        return 2;
    }
    func_L39_004FC370(&a);
    func_L39_004FC370(&b);
    key = ((S_004E3FC0 *)ctx)->f8;
    len = (func_L39_004FC158(key->f4) + 7) / 8;
    if ((u32)tlen < (u32)len) {
        ret = 1;
        goto done;
    }
    if ((u32)len < (u32)flen) {
        ret = 1;
        goto done;
    }
    blind = func_L39_004FC3C8();
    if (blind == 0) goto done;
    blind->f10C = key->f4C;
    if (((void *(*)(s32, u32, N_004E3B68 *))func_L39_004FC780)((s32)from, flen, &a) == 0) {
        goto done;
    }
    ret = func_L39_004FCE30(key->f54, &b, &a, 0, 0, blind);
    if (ret != 0) {
        goto done;
    }
    n = func_L39_004FC8C0(&b, (s32)to);
    if (len < n) {
        goto done;
    }
    ret = key->f58->f4(to, outlen, to, n, len, a7);
    if (ret != 0) {
        goto done;
    }
    ret = 0;
done:
    if (blind != 0) {
        func_L39_004FC448(blind);
    }
    func_L39_004FC228(&b);
    func_L39_004FC228(&a);
    return ret;
}
/* localdecomp:end func_L39_004E3FC0 */

/* localdecomp:start func_L39_004E4160 */
extern void func_0011D534(void *, s32, s32);

s32 func_L39_004E4160(void *ctx, u8 *to, s32 tlen, u8 *from, s32 flen) {
    s32 i;
    s32 j;
    u8 *p;

    if (tlen < flen + 11) {
        return 1;
    }
    p = to + tlen - flen;
    for (i = flen - 1; i >= 0; i--) {
        p[i] = from[i];
    }
    p = to;
    j = tlen - 3 - flen;
    *p++ = 0;
    *p++ = 1;
    func_0011D534(p, 0xFF, j);
    p[j] = 0;
    return 0;
}
/* localdecomp:end func_L39_004E4160 */

/* localdecomp:start func_L39_004E4218 */
s32 func_L39_004E4218(u8 *to, s32 *outlen, u8 *from, s32 flen, s32 num) {
    s32 i;
    u8 *p;
    u8 *end;

    if (flen >= num || flen < 10) {
        goto err;
    }
    p = from;
    end = from + flen;
    if (*p != 1) {
        goto err;
    }
    p++;
    for (i = 0; i < 8; i++) {
        if (*p++ != 0xFF) {
            goto err;
        }
    }
    while (p != end && *p == 0xFF) {
        p++;
    }
    if (p == end || *p++ != 0) {
        goto err;
    }
    *outlen = end - p;
    while (p != end) {
        *to++ = *p++;
    }
    return 0;
err:
    return 2;
}
/* localdecomp:end func_L39_004E4218 */

/* localdecomp:start func_L39_004E42D8 */
extern s32 func_L39_004E4FC8(void *, void *, s32);

s32 func_L39_004E42D8(void *rng, u8 *to, s32 tlen, u8 *from, s32 flen) {
    s32 i;
    s32 j;
    u8 *p;

    if (rng == 0) {
        return 2;
    }
    if (tlen < flen + 11) {
        return 1;
    }
    p = to + tlen - flen;
    for (i = flen - 1; i >= 0; i--) {
        p[i] = from[i];
    }
    p = to;
    j = tlen - 3 - flen;
    *p++ = 0;
    *p++ = 2;
    func_L39_004E4FC8(rng, p, j);
    for (i = 0; i < j; i++) {
        if (p[i] == 0) {
            func_L39_004E4FC8(rng, p + i, 1);
            i--;
        }
    }
    p[j] = 0;
    return 0;
}
/* localdecomp:end func_L39_004E42D8 */

/* localdecomp:start func_L39_004E43F0 */
s32 func_L39_004E43F0(u8 *to, s32 *outlen, u8 *from, s32 flen, s32 num) {
    s32 i;
    u8 *p;
    u8 *end;

    if (flen >= num || flen < 10) {
        goto err;
    }
    p = from;
    end = from + flen;
    if (*p != 2) {
        goto err;
    }
    for (i = 1; i < flen; i++) {
        if (p[i] == 0) {
            break;
        }
    }
    if (i < 9 || i == flen) {
        goto err;
    }
    p = &from[i + 1];
    *outlen = end - p;
    while (p != end) {
        *to++ = *p++;
    }
    return 0;
err:
    return 2;
}
/* localdecomp:end func_L39_004E43F0 */

/* localdecomp:start func_L39_004E44A8 */
extern char D_L39_004773B8[];

typedef struct N_004E44A8 {
    s32 f0;
    char *f4;
} N_004E44A8;

typedef struct E_004E44A8 {
    N_004E44A8 *f0;
} E_004E44A8;

typedef struct K_004E44A8 {
    s32 f0;
    s32 f4[15];
    s32 f40;
    s32 _p44[3];
    E_004E44A8 **f50;
    E_004E44A8 *f54;
} K_004E44A8;

typedef struct S_004E44A8 {
    s32 _p0[2];
    K_004E44A8 *f8;
} S_004E44A8;

s32 func_L39_004E44A8(S_004E44A8 *ctx, s32 cmd, s32 arg, void *out) {
    K_004E44A8 *key = ctx->f8;
    E_004E44A8 *e;
    char *name;

    if (cmd == 0x102) {
        if (arg == 0) {
            e = key->f54;
        } else {
            if (key->f40 < arg) {
                arg = key->f40;
            }
            if (key->f50 == 0) {
                e = 0;
            } else {
                e = key->f50[arg - 1];
            }
        }
        if (e == 0 || e->f0 == 0) {
            name = D_L39_004773B8;
        } else {
            name = e->f0->f4;
        }
        *(char **)out = name;
        return 0;
    }
    if (cmd == 0x103) {
        *(s32 *)out = (func_L39_004FC158(key->f4) + 7) / 8;
        return 0;
    }
    return 2;
}
/* localdecomp:end func_L39_004E44A8 */

/* localdecomp:start func_L39_004E4568 */
typedef struct R_004E4568 {
    s32 f[6];
} R_004E4568;
extern void func_0011D534(void *, s32, s32);

void func_L39_004E4568(R_004E4568 *p) {
    func_0011D534(p, 0, sizeof(R_004E4568));
}
/* localdecomp:end func_L39_004E4568 */

/* localdecomp:start func_L39_004E4578 */
extern void *func_L39_004BEED8(s32);
extern void func_L39_004BEF28(void *);
extern void func_11D380(void *, void *, s32);

typedef struct S_004E4578 {
    s32 f0;
    s32 f4;
    s32 f8;
    void *fC;
    s32 f10;
    s32 f14;
} S_004E4578;

s32 func_L39_004E4578(S_004E4578 *arg0, s32 arg1, s32 arg2, void *arg3, s32 arg4, s32 arg5) {
    void *p;

    if ((arg5 & 2) && arg3 != 0 && arg4 != 0) {
        p = func_L39_004BEED8(arg4);
        if (p == 0) {
            return 1;
        }
        func_11D380(p, arg3, arg4);
        if (arg0->fC != 0 && (arg0->f14 & 2)) {
            func_L39_004BEF28(arg0->fC);
        }
        arg0->fC = p;
        arg0->f14 |= 2;
    } else {
        if (arg0->fC != 0 && (arg0->f14 & 2)) {
            func_L39_004BEF28(arg0->fC);
        }
        arg0->fC = arg3;
        arg0->f14 &= ~2;
    }
    arg0->f0 = arg1;
    arg0->f4 = arg2;
    arg0->f10 = arg4;
    arg0->f8 = 0;
    return 0;
}
/* localdecomp:end func_L39_004E4578 */

/* localdecomp:start func_L39_004E4688 */
typedef struct S_004E4688 {
    u8 f0[4];
    int f4;
    u8 f8[4];
    void **fC;
} S_004E4688;
extern void *func_L39_004E47A8(void);
extern void func_L39_004E47F8(void *);
extern int func_L39_004E4970(void *, void *, int);

void *func_L39_004E4688(void *a1, S_004E4688 *a2, int a3)
{
    void *v5;
    int v6;
    int v8;
    void *v10;
    if (!a1) {
        v5 = func_L39_004E47A8();
        if (!v5)
            return 0;
    } else {
        v5 = a1;
    }
    v8 = 0;
    v6 = a2->f4;
    if (v6 > 0) {
        do {
            v10 = a2->fC[v8];
            if (v10) {
                if (func_L39_004E4970(v5, v10, a3))
                    goto fail;
                v6 = a2->f4;
            }
            v8++;
        } while (v8 < v6);
    }
    return v5;
fail:
    func_L39_004E47F8(v5);
    return 0;
}
/* localdecomp:end func_L39_004E4688 */

/* localdecomp:start func_L39_004E4748 */
void func_L39_004E4748(S_004E4578 *arg0) {
    if ((arg0->f14 & 2) && arg0->fC != 0) {
        func_L39_004BEF28(arg0->fC);
    }
    if (arg0->f14 & 1) {
        func_L39_004BEF28(arg0);
    }
}
/* localdecomp:end func_L39_004E4748 */

/* localdecomp:start func_L39_004E47A8 */
extern void *func_L39_004BEED8(s32);
extern void func_0011D534(void *, s32, s32);

/* from rac4-decomp's func_L00_005205A8 (by way of the nonmatching/levels draft) */
void *func_L39_004E47A8(void) {
    void *obj = func_L39_004BEED8(0x18);
    if (obj == 0) {
        return 0;
    }
    func_0011D534(obj, 0, 0x18);
    *(s32 *)((u8 *)obj + 0x14) = 1;
    return obj;
}
/* localdecomp:end func_L39_004E47A8 */

/* localdecomp:start func_L39_004E47F8 */
typedef struct S_004E47F8 {
    s32 f0;
    s32 f4;
    s32 f8;
    S_004E4578 **fC;
    void *f10;
    s32 f14;
} S_004E47F8;
extern void func_L39_004E4748(S_004E4578 *);

void func_L39_004E47F8(void *arg) {
    S_004E47F8 *a = arg;
    s32 i;

    for (i = 0; i < a->f4; i++) {
        func_L39_004E4748(a->fC[i]);
    }
    if (a->fC != 0) {
        func_L39_004BEF28(a->fC);
        a->fC = 0;
    }
    if (a->f10 != 0) {
        func_L39_004BEF28(a->f10);
    }
    if (a->f14 & 1) {
        func_L39_004BEF28(a);
    }
}
/* localdecomp:end func_L39_004E47F8 */
