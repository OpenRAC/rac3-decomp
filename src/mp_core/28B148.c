#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern s32 func_0028B268();
extern s32 func_0028B228();
/* --- end of declarations from other files --- */

/* localdecomp:start func_0028B148 */
s32 func_0028B148(s32 *p) {
    s32 n = 8;
    if (p[0] != 0) {
        do {
            n += 8;
            n += p[1];
            p += 4;
            n = (n + 3) & ~3;
        } while (p[0] != 0);
    }
    return n + 8;
}
/* localdecomp:end func_0028B148 */

/* localdecomp:start func_0028B180 */
extern s32 func_0028B148();
extern u8 D_00279FD8[];
u16 func_0028B180(u8 *p, u32 n) {
    u8 *end;
    s32 r;
    s32 k;
    if ((u32)func_0028B148((s32 *)D_00279FD8) < n) return 0;
    end = p + n;
    r = 0xEDB88320;
    for (; p < end; p++) {
        r ^= *p << 8;
        for (k = 7; k >= 0; k--) {
            if (r & 0x8000) r = (r << 1) ^ 0x1F45;
            else r = r << 1;
        }
    }
    return r;
}
/* localdecomp:end func_0028B180 */

/* localdecomp:start func_0028B228 */
s32 func_0028B180_0028B228(void *, s32);

s32 func_0028B228(s32 *arg0) {
    s32 ret = 0;
    s32 v = arg0[1];
    s32 key = arg0[0];

    if (v != 0) {
        ret = func_0028B180_0028B228(arg0 + 2, key) == v;
    }
    return ret;
}
/* localdecomp:end func_0028B228 */

/* localdecomp:start func_0028B268 */
extern void func_00280130(void *, s32, s32);
extern void func_00280180();
extern u16 func_0028B180(u8 *p, u32 n);
s32 func_0028B268(u8 *dst, s32 n, s32 *e) {
    s32 off = 0;
    u8 *p = dst + 8;
    s32 *q;
    s32 t, u, w;
    if (e[0] != 0) {
        q = e;
        do {
            off += 8;
            w = n * q[1];
            u = q[0];
            t = u + w;
            *(s32 *)p = q[2];
            *(s32 *)(p + 4) = q[1];
            p += 8;
            if (q[2] == 0x1770) {
                func_00280130(p, 0, q[1]);
            } else {
                func_00280180(p, t, q[1]);
            }
            p += q[1];
            off += q[1];
            q += 4;
            p = (u8 *)((s32)p + 3 & ~3);
            off = (off + 3) & ~3;
        } while (q[0] != 0);
    }
    off += 8;
    *(s32 *)(p + 4) = 0;
    *(s32 *)p = -1;
    *(s32 *)(dst + 4) = func_0028B180(dst + 8, off);
    *(s32 *)dst = off;
    return off + 8;
}
/* localdecomp:end func_0028B268 */
