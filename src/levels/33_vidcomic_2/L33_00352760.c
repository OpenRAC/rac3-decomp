#include "common.h"
#include "vu0.h"

extern u8 *D_L33_001DFC00;
extern s32 func_L33_00352760(s32, s32, s32);
extern f32 func_L33_003527C0(void *);
extern void func_L33_00352908(void *);
s32 func_L33_003534E0(u8 *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern f32 func_003824E0(f32, f32);
extern f32 func_003C4088(f32, f32, f32);

/* localdecomp:start func_L33_00352760 */
extern s32 D_001DDD64;
extern s32 D_001DDD60;

s32 func_L33_00352760(s32 add, s32 amount, s32 force) {
    amount -= 0x175E;
    if (add) {
        if (D_001DDD60 < D_001DDD64 + amount && !force) {
            return 0;
        }
        D_001DDD64 += amount;
    } else {
        if (D_001DDD64 - amount < 0) {
            return 0;
        }
        D_001DDD64 -= amount;
    }
    return 1;
}
/* localdecomp:end func_L33_00352760 */

/* localdecomp:start func_L33_003527C0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003527C0;
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern f32 D_L33_001DDB18[3] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DDB18, 8");
extern f32 D_L33_001DDB00 __attribute__((section(".sdata")));
extern u8 D_L33_001E9600[];

f32 func_L33_003527C0(void *arg) {
    u8 *a0 = arg;
    u8 *s1 = *(u8 **)(a0 + 0x68);
    V_003527C0 p;
    V_003527C0 q;
    f32 w;
    f32 d;
    f32 x;
    f32 e;
    u8 *g;
    u8 *m;
    s16 t;

    p = *(V_003527C0 *)(a0 + 0x10);
    w = D_L33_001DDB18[0x1761 - *(s16 *)(a0 + 0xAA)];
    x = p.x;
    if (*(f32 *)(s1 + 0x80) < *(f32 *)(a0 + 0x10)) {
        d = -w;
        x += d;
    } else {
        x += w;
    }
    p.x = x;
    p.z += D_L33_001DDB00;
    q = p;
    q.x = *(f32 *)(s1 + 0x80);
    if (func_003D3CB0(&p, &q, 1, a0, 0)) {
        g = D_L33_001E9600;
        m = *(u8 **)(g + 0x18);
        if (m != 0) {
            if ((u32)(*(u16 *)(m + 0xAA) - 0x175F) < 3) {
                t = *(s16 *)(m + 0xAA);
                e = D_L33_001DDB18[0x1761 - t];
                if (*(f32 *)(g + 0x20) < *(f32 *)(a0 + 0x10)) {
                    return *(f32 *)(m + 0x10) + e + w;
                } else {
                    return *(f32 *)(m + 0x10) - e - w;
                }
            }
        }
    }
    return *(f32 *)(s1 + 0x80);
}
/* localdecomp:end func_L33_003527C0 */

/* localdecomp:start func_L33_00352908 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00352908;
extern s32 func_L33_003534E0(u8 *p);
extern void func_L30_0034CCD0(u8 *, f32 *, f32 *, f32 *, f32 *);
extern f32 func_003824E0(f32, f32);
extern f32 func_003C4088(f32, f32, f32);
extern f32 D_L33_001DDB3C;
__asm__(".extern D_L33_001DDB3C, 4");

void func_L33_00352908(void *arg) {
    u8 *a0 = arg;
    u8 *s1 = *(u8 **)(a0 + 0x68);
    f32 b[4];
    f32 v;
    f32 r;
    f32 x;
    f32 y;
    f32 t;

    *(V_00352908 *)(s1 + 0x80) = *(V_00352908 *)(a0 + 0x10);
    if (*(s32 *)(s1 + 0xA4) == -1) {
        v = *(f32 *)(s1 + 0x80);
        if (func_L33_003534E0(a0)) {
            r = v - D_L33_001DDB3C;
        } else {
            r = v + D_L33_001DDB3C;
        }
    } else {
        func_L30_0034CCD0(*(s32 *)(s1 + 0xA4) * 0x80 + D_L33_001DFC00, &b[0], &b[1], &b[2], &b[3]);
        if (func_L33_003534E0(a0)) {
            v = b[0];
            t = func_003824E0(0.2f, 0.4f);
            y = *(f32 *)(a0 + 0x10);
            x = v;
        } else {
            v = b[1];
            t = func_003824E0(0.6f, 0.8f);
            x = *(f32 *)(a0 + 0x10);
            y = v;
        }
        r = func_003C4088(x, y, t);
    }
    *(f32 *)(s1 + 0x80) = r;
}
/* localdecomp:end func_L33_00352908 */
