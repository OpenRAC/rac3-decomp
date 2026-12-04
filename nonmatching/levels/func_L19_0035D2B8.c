/* w13m (2026-12-03): 2 diff with the real func_L01_00446760 prototype (void *, void *, s32, void *, f32). Declaring it (.., s32, f32, void *) gives MATCH, but the maintainer rejected that swapped prototype. Left: the code emitted around that call. */
/* func_L19_0035D2B8 (PAL, level 19): MATCH (w13m, 2026-12-03), from the 69-diff draft. Fixes, in order of effect:
   callee prototypes from matched siblings (func_L01_00451A68: func_00382580(void *, f32, f32),
   func_0038CDF8(void *, void *, void *, f32) with the random t as the nested call argument, which keeps &b in a
   pseudo that loop.c hoists to $fp; func_L01_00391F98: func_003D4D00(void *, s32, void *, void *, f32)),
   `if (fx) fx[2] = ...` in each arm (cross-jumped back, as in the sibling) with D_L19_0021EED8 as u8 *[],
   a block-scoped `scale` per arm (local, so scale * 6 ties to its $f20), *list read at each use in the hit loop,
   its own count k, and p = m->x68 read before the `if (D_L19_001DD8E8 == 2)` (fills the bne slot, p in $s0). */
#include "common.h"

/* localdecomp:start func_L19_0035D2B8 */
typedef int Q_35D2B8 __attribute__((mode(TI)));
extern G_35D238 D_001A4BE0;
extern u8 *D_L19_0021EED8[];
extern u8 D_L19_001D66F0[8];
extern u8 *D_L19_001ECEC0[];
__asm__(".extern D_L19_001DD8E8, 4");
extern s32 D_L19_001DD8E8;
void func_L19_0035D7D0(u8 *obj);
void func_L19_0035D2B8(u8 *m, s32 *colors) {
    extern s32 func_003C2B88(void *, s32);
    extern void func_00382580(void *, f32, f32);
    extern f32 func_L01_00443A18(f32, f32);
    extern f32 func_003824E0(f32, f32);
    extern s32 func_00382498(s32, s32);
    extern u8 *func_L01_004713C8(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
    extern void func_0038CDF8(void *, void *, void *, f32);
    extern s32 func_003D4D00(void *, s32, void *, void *, f32);
    extern s32 func_00382348(void *);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_L01_00446760(void *, void *, s32, void *, f32);
    extern void func_L01_00446978(void *, void *);
    extern void func_003C4138(f32 *, f32, f32);
    extern void func_L01_00404A10(void *, void *);
    vu0_v4 a, b, c;
    u8 hit[48] __attribute__((aligned(16)));
    vu0_v4 *v;
    u8 *fx, *p, **list;
    s32 count, i, j, k, n, r;
    count = func_003C2B88(D_001A4BE0.x25C0, 0);
    if (count) {
        for (v = (vu0_v4 *)0x70000000, i = 0; i < count; i++, v += 2) {
            if (v[1].w == 0.0f) {
                f32 scale;

                a = *v;
                a.w = 1.0f;
                func_00382580(&b, 0.0f, v->w);
                vec_add_ab(&a, &a, &b);
                n = (s32)func_L01_00443A18(2.0f, 5.0f);
                scale = func_003824E0(0.7f, 1.0f) * v->w;
                r = func_00382498(10, 15);
                func_L01_004713C8(&a, D_L19_001D66F0, (r * 5 + 2) / 6, colors[0], n, 127, 127, scale * 210000.0f, 2100.0f, -0.0012f, 1);
                n = -(n * 2);
                r = func_00382498(10, 15);
                fx = func_L01_004713C8(&a, D_L19_001D66F0, (r * 5 + 2) / 6, colors[1], n, 48, 48, scale * 6.0f * 210000.0f, 4200.0f, -0.0012f, 0);
                if (fx)
                    fx[2] = D_L19_0021EED8[0xD4 / 4][0];
            } else {
                f32 scale;

                a = *v;
                b = v[1];
                a.w = 1.0f;
                b.w = 1.0f;
                func_0038CDF8(&c, &a, &b, func_003824E0(0.0f, 1.0f));
                c.x += func_003824E0(-v->w * 0.4f, v->w * 0.4f);
                c.y += func_003824E0(-v->w * 0.4f, v->w * 0.4f);
                c.z += func_003824E0(-v->w * 0.4f, v->w * 0.4f);
                n = (s32)func_L01_00443A18(2.0f, 5.0f);
                scale = func_003824E0(0.7f, 1.0f) * v->w;
                r = func_00382498(10, 15);
                func_L01_004713C8(&c, D_L19_001D66F0, (r * 5 + 2) / 6, colors[0], n, 127, 127, scale * 210000.0f, 2100.0f, -0.0012f, 1);
                n = -(n * 2);
                r = func_00382498(10, 15);
                fx = func_L01_004713C8(&c, D_L19_001D66F0, (r * 5 + 2) / 6, colors[1], n, 48, 48, scale * 6.0f * 210000.0f, 4200.0f, -0.0012f, 0);
                if (fx)
                    fx[2] = D_L19_0021EED8[0xD4 / 4][0];
            }
        }
    }
    p = *(u8 **)(m + 0x68);
    if (D_L19_001DD8E8 == 2) {
        k = func_003D4D00(m + 0x10, 0, m, 0, *(f32 *)(p + 0x2C) * 0.5f);
        if (k > 0)
            for (list = D_L19_001ECEC0, j = k; j; j--, list++) {
                if ((func_00382348(*list) || (*(u16 *)(*list + 0x34) & 0x4000)) && *list != (u8 *)D_001A4BE0.x25C0) {
                    vec_sub_ab(&a, *list + 0x10, (u8 *)&D_001A4BE0 + 0xE0);
                    func_0038CF68(&a, &a, 2.0f);
                    func_L01_00446760(hit, m, 0x410000, &a, 2.0f);
                    *(Q_35D2B8 *)hit = *(Q_35D2B8 *)&a;
                    *(s32 *)(hit + 0x20) = 1;
                    *(f32 *)(hit + 0xC) = 5627.9248f;
                    hit[0x18] = 10;
                    hit[0x19] = 3;
                    *(u16 *)(hit + 0x1A) = *(u16 *)(*list + 0xAA);
                    *(void **)(hit + 0x10) = m;
                    func_L01_00446978(*list, hit);
                }
            }
        func_003C4138((f32 *)(p + 0x2C), 16.0f, 0.32000002f);
    }
    func_L01_00404A10(func_L19_0035D7D0, m);
}
/* localdecomp:end func_L19_0035D2B8 */
