#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00293FD8 */
extern s32 func_00293F80_00293FD8(s32);
extern f32 func_00280348(void *, void *);
extern s32 func_00293B30(f32 *, void *, f32, f32, f32);
extern u8 D_001FE020[];
typedef int u128_39FBD8 __attribute__((mode(TI)));
typedef struct
{
  u8 p0[0xC4];
  u8 *c4;
  u8 pC8[0x18];
  u128_39FBD8 qE0;
  u128_39FBD8 qF0;
} E_39FBD8;
extern s32 D_00241D64_00293FD8;
extern u8 D_002426F4;
extern u8 D_00244DC0[];
extern s32 func_0027BCA0(s32);
#include "vu0.h"
__asm__(".extern D_002426F4, 1");
__asm__(".extern D_002410E8, 16");
extern s32 D_002410E8;
extern s32 func_00293C58_00293FD8(void *, void *, void *, void *);
s32 func_00293FD8(u8 *s, u32 flags, u8 *src, u8 *pos, s32 vol) {
    s32 r;
    s32 off;
    s32 v = 0;
    s32 empty = s[0x18] == 0;
    s32 a, b, c;
    if ((!(flags & 4) ? empty ^ 1 : empty) != 0) return -1;
    r = func_00293F80_00293FD8((s32)src);
    if (r >= 0) {
        {
            u8 *e;
            off = r * 128;
            e = (u8 *)(off + (s32)D_001FE020);
            *(s32 *)(e + 0x114) = 0;
            *(u8 **)(e + 0xC4) = s;
            *(s16 *)(e + 0xC8) = *(s16 *)(s + 0x1A);
            *(s16 *)(e + 0xCA) = -1;
            *(f32 *)(e + 0x110) = -1.0f;
            *(s16 *)(e + 0xCC) = vol;
            *(s32 *)(e + 0xDC) = 0;
            *(s32 *)(e + 0x100) = 0;
            qzero(off + (D_001FE020 + 0xF0));
            if (pos != 0 || src != 0) {
                if (src != 0) {
                    ((u128_39FBD8 (*)[8])D_001FE020)[r][14] = *(u128_39FBD8 *)(src + 0x10);
                    *(f32 *)(e + 0xE8) += 1.0f;
                } else {
                    ((u128_39FBD8 (*)[8])D_001FE020)[r][14] = *(u128_39FBD8 *)pos;
                }
            } else {
                flags |= 0x11;
                qzero(r * 128 + (D_001FE020 + 0xE0));
            }
        }
        if (!(flags & 0x10)) {
            if (D_00241D64_00293FD8 != 0) {
                s32 i;
                for (i = 0; i < D_00241D64_00293FD8 + 1; i++) {
                    f32 *o;
                    f32 f = func_00280348(r * 128 + (D_001FE020 + 0xE0), D_00244DC0 + i * 0x460);
                    o = (f32 *)((E_39FBD8 *)(D_001FE020 + r * 128))->c4;
                    v += func_00293B30(o, (void *)1, f, o[0], o[1]);
                }
                {
                    s32 lim = 0x400 - D_002410E8;
                    if (v >= lim) v = lim;
                }
            } else {
                v = func_00293C58_00293FD8(r * 128 + (D_001FE020 + 0xC0), r * 128 + (D_001FE020 + 0xE0), 0, 0);
            }
        } else {
            v = vol;
        }
        if (v < 0x20) return -1;
        {
            u8 *e = (u8 *)(r * 128 + (s32)D_001FE020);
            *(u32 *)(e + 0x118) = flags;
            e[0xD0] = 7;
            *(s16 *)(e + 0xCE) = 0;
        }
        a = *(s32 *)(s + 0x14);
        b = *(s32 *)(s + 0x10);
        if (a != b) c = func_0027BCA0(a - b) + *(s32 *)(s + 0x10);
        else c = a;
        {
            u8 *e = (u8 *)(r * 128 + (s32)D_001FE020);
            u8 t = D_002426F4;
            *(s32 *)(e + 0xD4) = c;
            *(u32 *)(e + 0xC0) = 0xFFFFFFFF;
            D_002426F4 = t + 1;
            *(s32 *)(e + 0xD8) = 0;
            e[0xD3] = t;
        }
    } else {
        r = -1;
    }
    return r;
}
/* localdecomp:end func_00293FD8 */

/* localdecomp:start func_00294280 */
typedef struct { u8 pad[0xD]; u8 bD; u8 pad2[0x1A]; s32 f28; } O_39FE80;
typedef struct { u8 pad[0x24]; O_39FE80 *o; } P_39FE80;
extern u8 D_001FE020[];
extern s32 func_00293FD8();
s32 func_00294280(s32 a, s32 b, P_39FE80 *p) {
    O_39FE80 *o;
    s32 r;
    u8 *e;
    if (p == 0) return -1;
    o = p->o;
    if (o == 0) return -1;
    if (o->f28 == 0) return -1;
    if (a >= o->bD) return -1;
    r = func_00293FD8((u8 *)(o->f28 + a * 32), b, (u8 *)p, 0, 0x400);
    if (r >= 0) {
        e = D_001FE020 + r * 128;
        *(s32 *)(e + 0xDC) = (s32)p;
        *(s16 *)(e + 0xCA) = a;
        *(s32 *)(e + 0x108) = -1;
    }
    return r;
}
/* localdecomp:end func_00294280 */
