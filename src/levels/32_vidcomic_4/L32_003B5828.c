#include "common.h"

/* localdecomp:start func_L32_003B5828 */
typedef int u128_t __attribute__((mode(TI)));

extern void func_L32_003B6C88(void *);
extern void func_L32_003B6408(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L32_003B6DD0(void *);
extern void func_L32_003B70F8(void *);
extern void func_L32_003B7190(void *, void *);

void func_L32_003B5828(void *arg0) {
    u8 buf[16] __attribute__((aligned(16)));

    *(u128_t *)buf = *(u128_t *)((u8 *)arg0 + 0x10);
    switch (*(u8 *)((u8 *)arg0 + 0x20)) {
    case 1:
        func_L32_003B6C88(arg0);
        break;
    case 0:
        func_L32_003B6408(arg0);
        func_L01_004450F0(arg0, 5, -1);
        break;
    case 2:
    case 3:
    case 4:
        func_L32_003B6DD0(arg0);
        break;
    case 5:
        func_L32_003B70F8(arg0);
        break;
    }
    func_L32_003B7190(arg0, buf);
}
/* localdecomp:end func_L32_003B5828 */

/* localdecomp:start func_L32_003B58D0 */
#include "vu0.h"
extern f32 D_L32_001DEEC0;
__asm__(".extern D_L32_001DEEC0, 4");
extern f32 D_L32_001DEEC4;
__asm__(".extern D_L32_001DEEC4, 4");
extern s32 D_L32_001DEEC8[2];
__asm__(".extern D_L32_001DEEC8, 8");
extern f32 D_L32_001DEED4;
__asm__(".extern D_L32_001DEED4, 4");
extern f32 D_L32_001DEED8;
__asm__(".extern D_L32_001DEED8, 4");
extern f32 D_L32_001DEEDC;
__asm__(".extern D_L32_001DEEDC, 4");
extern s32 D_L32_001DEE90;
__asm__(".extern D_L32_001DEE90, 4");
extern s32 D_L32_001DEE94;
__asm__(".extern D_L32_001DEE94, 4");
extern s32 D_L32_001DEE98;
__asm__(".extern D_L32_001DEE98, 4");
extern f32 D_L32_001DEEB0;
__asm__(".extern D_L32_001DEEB0, 4");
extern f32 D_L32_001DEEB4;
__asm__(".extern D_L32_001DEEB4, 4");
extern f32 D_L32_001DEEAC;
__asm__(".extern D_L32_001DEEAC, 4");
extern u8 *D_0021FAEC[];
typedef struct { f32 v[4]; } __attribute__((aligned(16))) V4_003B58D0;

typedef struct { u8 b0, b1, b2, b3; s32 color; u8 alpha; u8 pad9; s16 age; f32 size; f32 x, y, z, w; } P_003B58D0;
void func_L32_003B58D0(P_003B58D0 *a0, u8 *a1) {
    extern f32 func_003824E0(f32, f32);
    extern f32 func_0038DB48(f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern s32 func_L32_003B6618(void *);
    extern void func_003C2F58(void *, s32, void *);
    extern f32 func_0038CEA8(f32 *);
    extern void func_0038CF68(f32 *, f32 *, f32);
    extern s32 func_L30_0034DBA0(s32, s32);
    extern s32 func_00382498(s32, s32);
    extern s32 func_0038DBD8(f32, s32, s32);
    extern f32 func_L03_0034B440(f32, f32, f32, s32, s32, s32);
    extern f32 func_L03_0034B148(s32, s32, f32);
    extern f32 func_003C4088(f32, f32, f32);
    f32 vec[4] __attribute__((aligned(16)));
    u8 *m;
    u8 *n;
    u8 *v;
    f32 f20;
    f32 f21;
    f32 f22;
    f32 ang;
    f32 len;
    f32 cur;
    f32 vol;
    s32 r;
    f32 f0;

    if (a1 != 0) {
        m = *(u8 **)a1;
        n = *(u8 **)(a1 + 4);
        v = *(u8 **)(m + 0x68);
        if (m != 0 && v != 0 && n != 0) {
            if (*(u16 *)(a1 + 0xA) & 1) {
                f22 = func_003824E0(0.0f, D_L32_001DEEC0);
                ang = func_0038DB48(func_003824E0(0.0f, 6.2831855f));
                vec[0] = func_0038D098(ang) * f22;
                vec[2] = func_0038D0B0(ang) * f22;
                vec[1] = 0.0f;
                r = func_L32_003B6618(m);
                if (r == -2) {
                    a0->age = 0;
                    return;
                }
                if (r == -1) {
                    func_003C2F58(m, 1, &a0->x);
                } else {
                    func_003C2F58(m, r % 8 + 2, &a0->x);
                }
                vec_add_ab(&a0->x, &a0->x, vec);
                a0->y = a0->y + D_L32_001DEEDC;
                f0 = func_003824E0(0.0f, 1.0f);
                if (D_L32_001DEEC4 < f0) {
                    f0 = func_003824E0(D_L32_001DEED8, D_L32_001DEED4);
                    *(f32 *)(a1 + 0x10) = f0 * *(f32 *)(v + 0x140);
                    *(f32 *)(a1 + 0x14) = f0 * *(f32 *)(v + 0x148);
                } else {
                    len = func_0038CEA8((f32 *)(v + 0x140));
                    func_0038CF68(vec, vec, len * func_003824E0(0.0f, 0.2f));
                    *(f32 *)(a1 + 0x10) = *(f32 *)(v + 0x140) + vec[0];
                    *(f32 *)(a1 + 0x14) = *(f32 *)(v + 0x148) + vec[2];
                }
                *(s32 *)(a1 + 0x18) = func_L30_0034DBA0(D_L32_001DEE94, D_L32_001DEE98);
                a0->size = func_003824E0(D_L32_001DEEB4, D_L32_001DEEB0);
                a0->b3 = n[0x10];
                r = D_L32_001DEEC8[func_00382498(0, 2)];
                a0->b2 = *(D_0021FAEC[0] + r);
                if (func_003824E0(0.0f, 1.0f) < 0.5f) {
                    a0->b3 = 0x48;
                    a0->size = a0->size * 1.5f;
                } else {
                    a0->b3 = 0x44;
                }
            }
            vol = func_L03_0034B440((f32)a0->age, (f32)*(s16 *)(a1 + 8), 1.0f, 1, 0, 0);
            a0->x = a0->x + *(f32 *)(a1 + 0x10);
            a0->z = a0->z + *(f32 *)(a1 + 0x14);
            a0->color = func_0038DBD8(vol, *(s32 *)(a1 + 0x18), D_L32_001DEE90);
            f21 = (f32)(*(u16 *)(a1 + 0xE) & 0xFF);
            f20 = f21 + D_L32_001DEEAC * (f32)*(s16 *)(a1 + 8) * (f32)(*(u16 *)(a1 + 0xE) >> 8) * 0.00390625f;
            f0 = func_L03_0034B148(a0->age, *(s16 *)(a1 + 8), 0.0f);
            a0->alpha = (s32)func_003C4088(f21, f20, f0) % 256;
            a0->size = a0->size * ((f32)a0->age / (f32)(a0->age + 1));
        }
    }
}
/* localdecomp:end func_L32_003B58D0 */
