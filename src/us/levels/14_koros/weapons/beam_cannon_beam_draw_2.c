/* NTSC-U counterpart of func_L14_00362D30 (src/levels/14_koros/L14_003622D0.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L14_00361C00 */
extern s32 D_L14_001DD878_00361C00;
extern f32 D_L14_001DD9C8;
extern void func_003886E8(f32 *, void *, f32);
extern s32 func_0037E208(s32, s32);
extern void func_003A3EF0(s32, unsigned long);

__asm__(".extern D_L14_001DD878_00361C00, 4");
__asm__(".extern D_L14_001DD9C8, 4");
__asm__(".extern D_L14_001DD958, 4");
__asm__(".extern D_L14_001DD978, 4");
__asm__(".extern D_L14_001DD998, 4");
__asm__(".extern D_L14_001DD9E8, 4");
__asm__(".extern D_L14_001DD9EC, 4");
__asm__(".extern D_L14_001DD9F0_00361C00, 4");
__asm__(".extern D_L14_001DD9F4, 4");
__asm__(".extern D_L14_001DD9F8, 4");
__asm__(".extern D_L14_001DD9FC, 4");
__asm__(".extern D_L14_001DD9B8, 4");
__asm__(".extern D_L14_001DD9BC, 4");
__asm__(".extern D_L14_001DDA00_00361C00, 4");
__asm__(".extern D_L14_001DDA04_00361C00, 4");
__asm__(".extern D_L14_001DDA08_00361C00, 4");
__asm__(".extern D_L14_001DDA0C, 4");
__asm__(".extern D_L14_001DDA10_00361C00, 4");
__asm__(".extern D_L14_001DDA14, 4");
__asm__(".extern D_L14_001DDA18_00361C00, 4");
__asm__(".extern D_L14_001DDA1C, 4");
__asm__(".extern D_L14_001DDA20, 4");
__asm__(".extern D_L14_001DDA24, 4");
__asm__(".extern D_L14_001DD9E0, 4");
__asm__(".extern D_L14_001DD9E4, 4");
__asm__(".extern D_L14_001DD9D0, 4");
__asm__(".extern D_L14_001DD9D4, 4");
__asm__(".extern D_L14_001DD9D8, 4");
__asm__(".extern D_L14_001DD9C4, 4");
__asm__(".extern D_L14_001DD9CC, 4");
extern f32 D_L14_001DD9E8;
extern f32 D_L14_001DD9EC;
extern f32 D_L14_001DD9F0_00361C00;
extern f32 D_L14_001DD9F4;
extern f32 D_L14_001DD9F8;
extern f32 D_L14_001DD9FC;
extern f32 D_L14_001DD9B8;
extern f32 D_L14_001DD9BC;
extern s32 D_L14_001DDA00_00361C00;
extern f32 D_L14_001DDA04_00361C00;
extern f32 D_L14_001DDA08_00361C00;
extern f32 D_L14_001DDA0C;
extern f32 D_L14_001DDA10_00361C00;
extern s32 D_L14_001DDA14;
extern s32 D_L14_001DDA18_00361C00;
extern s32 D_L14_001DDA1C;
extern s32 D_L14_001DDA20;
extern f32 D_L14_001DDA24;
extern s32 D_L14_001DD9E0;
extern s32 D_L14_001DD9E4;
extern f32 D_L14_001DD9D0;
extern f32 D_L14_001DD9D4;
extern f32 D_L14_001DD9D8;
extern f32 D_L14_001DD9C4;
extern f32 D_L14_001DD9CC;
extern f32 D_L14_001DD958;
extern f32 D_L14_001DD978;
extern f32 D_L14_001DD998;
extern vu0_v4 D_L14_001E20C0;

void func_L14_00361C00(u8 *self) {
    extern void func_L14_00360BF8(u8 *, u8 *, void *, void *);
    extern f32 func_003887C8(void *, void *);
    extern void func_00388758(void *, void *, void *);
    extern void func_00388830(void *, void *, f32);
    extern f32 func_0037E250(f32, f32);
    extern void func_L01_00462FD0(void *, void *, s32, s32, s32, s32, f32);
    extern unsigned long func_00384EC0(s32);
    extern void func_00388018(void);
    extern void func_L14_00361920(s32 u0, s32 u1, f32 *p6, f32 *p7, f32 *p8, f32 a, f32 b, f32 *p9);
    extern void func_L14_00361AC8(int a, int b, int v);
    extern void func_L14_00361AF8(s32 a0, s32 a1, f32 t, s32 a2, s32 a3, s32 a4, s32 a5);
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
    vu0_v4 v50;
    vu0_v4 v60;
    vu0_v4 v70;
    vu0_v4 v80;
    vu0_v4 v90;
    f32 u0, u1, u2, u3, u4, u5;
    u8 *o = *(u8 **)(self + 0x68);
    f32 t;
    f32 a;
    f32 b;
    f32 dist;
    f32 c;
    f32 step;
    f32 fa;
    f32 fb;
    f32 fc;
    f32 fd;
    s32 n;
    s32 i;

    if (self[0x20] != 5) {
        return;
    }
    t = 1.0f - (f32)*(s32 *)(o + 0x14) / (f32)D_L14_001DD878_00361C00;
    t = t * 0.75f;
    if (1.0f < t) {
        return;
    }
    c = 0.0f;
    func_L14_00360BF8(self, o, &v0, &v10);
    dist = func_003887C8(&v0, o + 0x230);
    vec_sub_ba(&v20, &D_L14_001E20C0, &v0);
    func_00388758(&v30, &v20, &v10);
    func_00388830(&v30, &v30, 1.0f);
    if (t < D_L14_001DD9E8) {
        t = t * (1.0f / D_L14_001DD9E8);
        a = D_L14_001DD9EC + (D_L14_001DD9F0_00361C00 - D_L14_001DD9EC) * t;
        b = a * D_L14_001DD9BC;
        a = a * D_L14_001DD9B8;
    } else {
        t = (t - D_L14_001DD9E8) / (1.0f - D_L14_001DD9E8);
        a = D_L14_001DD9F4 + (D_L14_001DD9F8 - D_L14_001DD9F4) * t;
        b = a * D_L14_001DD9BC;
        a = a * D_L14_001DD9B8;
        if (D_L14_001DD9FC < t) {
            t = (t - D_L14_001DD9FC) / (1.0f - D_L14_001DD9FC);
            vec_sub_ab(&v70, o + 0x230, &v0);
            if (D_L14_001DDA04_00361C00 < dist) {
                func_00388830(&v70, &v70, D_L14_001DDA04_00361C00);
                n = D_L14_001DDA00_00361C00;
            } else {
                n = (s32)((f32)D_L14_001DDA00_00361C00 * (dist / D_L14_001DDA04_00361C00));
            }
            func_003886E8((f32 *)&v70, &v70, 1.0f / (f32)(D_L14_001DDA00_00361C00 + 1));
            func_003886E8((f32 *)&v60, &v70, t);
            vec_add_ab(&v60, &v60, &v0);
            for (i = 0; i < n; i++) {
                func_003886E8((f32 *)&v80, &v10, func_0037E250(1.0f - D_L14_001DDA08_00361C00, D_L14_001DDA08_00361C00 + 1.0f));
                vec_add_ab(&v80, &v80, &v60);
                func_003886E8((f32 *)&v90, &v10, func_0037E250(D_L14_001DDA0C, D_L14_001DDA10_00361C00) * 0.016666668f);
                func_L01_00462FD0(&v80, &v90, D_L14_001DDA14, D_L14_001DDA18_00361C00,
                                  func_0037E208(D_L14_001DDA1C, D_L14_001DDA20), 1, D_L14_001DDA24 * 210000.0f);
                vec_add_ab(&v60, &v60, &v70);
            }
        }
    }
    func_L14_00361AC8((s32)self, (s32)o, D_L14_001DD9E0);
    fa = *(f32 *)(o + 0x38) + D_L14_001DD9D0;
    fb = *(f32 *)(o + 0x3C) + D_L14_001DD9D4;
    fc = *(f32 *)(o + 0x40) + D_L14_001DD9D0 * D_L14_001DD9D8;
    fd = *(f32 *)(o + 0x44) + D_L14_001DD9D4 * D_L14_001DD9D8;
    fa = fa - (f32)(s32)fa;
    fb = fb - (f32)(s32)fb;
    fc = fc - (f32)(s32)fc;
    fd = fd - (f32)(s32)fd;
    *(f32 *)(o + 0x38) = fa;
    u1 = fa;
    *(f32 *)(o + 0x3C) = fb;
    u0 = fb;
    *(f32 *)(o + 0x40) = fc;
    u3 = fc;
    u5 = fc;
    *(f32 *)(o + 0x44) = fd;
    u2 = fd;
    u4 = fd;
    func_003A3EF0(8, 0);
    func_003A3EF0(0x14, 0xFF9000000260UL);
    func_003A3EF0(0x47, 0x513F1);
    func_003A3EF0(6, func_00384EC0(*(s32 *)(o + 0x34) + 0x64));
    func_00388018();
    *(vu0_q *)&v40 = *(vu0_q *)&v0;
    func_003886E8((f32 *)&v50, &v10, D_L14_001DD9C4);
    vec_add_ab(&v50, &v50, &v0);
    t = D_L14_001DD9C4;
    func_L14_00361AC8((s32)self, (s32)o, D_L14_001DD9E0);
    func_L14_00361920((s32)self, (s32)o, (f32 *)&v30, (f32 *)&v40, (f32 *)&v50, b, a, &D_L14_001DD978);
    func_L14_00361AF8((s32)self, (s32)o, t, (s32)&u0, (s32)&u1, (s32)&D_L14_001DD958, (s32)&D_L14_001DD978);
    func_L14_00361AC8((s32)self, (s32)o, D_L14_001DD9E4);
    func_L14_00361920((s32)self, (s32)o, (f32 *)&v30, (f32 *)&v40, (f32 *)&v50, b, a, &D_L14_001DD998);
    func_L14_00361AF8((s32)self, (s32)o, t, (s32)&u2, (s32)&u3, (s32)&D_L14_001DD958, (s32)&D_L14_001DD998);
    func_L14_00361920((s32)self, (s32)o, (f32 *)&v30, (f32 *)&v40, (f32 *)&v50, -b, -a, &D_L14_001DD998);
    func_L14_00361AF8((s32)self, (s32)o, t, (s32)&u4, (s32)&u5, (s32)&D_L14_001DD958, (s32)&D_L14_001DD998);
    c = c + D_L14_001DD9C4;

    while (c < dist - 0.1f) {
        f32 next;
        step = dist - c;
        if (D_L14_001DD9C8 * D_L14_001DD9CC < step) {
            step = D_L14_001DD9C8 * D_L14_001DD9CC;
        }
        func_003886E8((f32 *)&v40, &v10, c);
        next = c + step;
        vec_add_ab(&v40, &v40, &v0);
        func_003886E8((f32 *)&v50, &v10, next);
        vec_add_ab(&v50, &v50, &v0);
        func_L14_00361AC8((s32)self, (s32)o, D_L14_001DD9E0);
        func_L14_00361920((s32)self, (s32)o, (f32 *)&v30, (f32 *)&v40, (f32 *)&v50, a, a, &D_L14_001DD978);
        func_L14_00361AF8((s32)self, (s32)o, step, (s32)&u0, (s32)&u1, (s32)&D_L14_001DD958, (s32)&D_L14_001DD978);
        func_L14_00361AC8((s32)self, (s32)o, D_L14_001DD9E4);
        func_L14_00361920((s32)self, (s32)o, (f32 *)&v30, (f32 *)&v40, (f32 *)&v50, a, a, &D_L14_001DD998);
        func_L14_00361AF8((s32)self, (s32)o, step, (s32)&u2, (s32)&u3, (s32)&D_L14_001DD958, (s32)&D_L14_001DD998);
        func_L14_00361920((s32)self, (s32)o, (f32 *)&v30, (f32 *)&v40, (f32 *)&v50, -a, -a, &D_L14_001DD998);
        func_L14_00361AF8((s32)self, (s32)o, step, (s32)&u4, (s32)&u5, (s32)&D_L14_001DD958, (s32)&D_L14_001DD998);
        c = next;
    }
    func_003A3EF0(0x47, 0x5360B);
}
/* localdecomp:end func_L14_00361C00 */
