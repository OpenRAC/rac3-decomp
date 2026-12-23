#include "common.h"

/* NTSC-U counterpart of func_L23_003099D0 (src/levels/23_holostar_studios_clank/L23_003099D0.c), rescaled
 * for 60 Hz: rates x5/6 (1/25.33 -> 1/30, 0.015 -> 0.0125, 1.0 -> 0.833333, 0.12 -> 0.1, 0.3 -> 0.25,
 * 0.02 -> 1/60), second-order rates x25/36 (0.0008 -> 0.000555556, 0.0024 -> 0.00166667), frame counts
 * x6/5 (17 -> 20, 42 -> 50, 43 -> 51, 4 -> 5, 8..17 -> 10..20) and no (n * 5 + 2) / 6 lifetime; the glow
 * fade keeps 40% a frame instead of 28%. */
#include "vu0.h"
#include "structs/hero.h"

/* localdecomp:start func_L23_00309748 */
/* vec_add_ab/vec_add_ba that also return the sum in its VU0 register, as in the PAL file (see its note). */
static __inline__ vu0_q vec_add_ab_q(void *d, void *a, void *b) {
    vu0_q qa, qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(qr));
    return qr;
}
static __inline__ vu0_q vec_add_ba_q(void *d, void *a, void *b) {
    vu0_q qa, qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(qr));
    return qr;
}
typedef int u128_t __attribute__((mode(TI)));
extern s32 D_L23_001DC634;
extern s32 D_L23_001DC638;
extern void fe_func_003C2880(s32);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_99D0;
typedef struct {
    V4_99D0 vel;
    s32 x10;
    s32 x14;
    u8 pad18[0x2C - 0x18];
    s16 x2C;
    s16 x2E;
    u8 pad30[0x40 - 0x30];
    s16 x40;
} Vars_99D0;
typedef struct {
    f32 x0;
    f32 x4;
    u8 pad8[8];
    V4_99D0 pos;
} Fx_99D0;
extern struct Hero D_001A4BE0;
extern s32 D_L23_001DC630;
extern f32 D_L23_001DC62C;
extern u8 D_L23_001D6160;
typedef struct { u8 on; u8 pad1[3]; s32 color; long x8; } S6170_99D0;
extern S6170_99D0 D_L23_001D6170 __attribute__((section(".sdata")));
extern s32 D_L23_001DECC0;
extern Fx_99D0 D_L23_001EFE80[];
extern u8 D_L23_001EC880[];
extern u8 *D_L23_0021EDD8[];
extern struct { u8 pad[0x140]; f32 x140; f32 x144; } D_L23_001E1900;
__asm__(".extern D_L23_001DC630, 4");
__asm__(".extern D_L23_001DC62C, 4");
__asm__(".extern D_L23_001DC634, 4");
__asm__(".extern D_L23_001DC638, 4");
__asm__(".extern D_L23_001D6160, 16");
__asm__(".extern D_L23_001D6170, 16");
__asm__(".extern D_L23_001DECC0, 16");
extern f32 fe_func_003824E0(f32, f32);
extern s32 fe_func_00382498(s32, s32);
extern void fe_func_0038CF68(void *, void *, f32);
extern void func_L23_00446600(s32, void *, void *);
extern f32 fe_func_0038D160(f32, f32);
extern f32 func_L01_00440918(f32, f32);
extern f32 fe_func_0038DAB8(f32, f32);
extern f32 fe_func_0038D098(f32);
extern f32 fe_func_0038D0B0(f32);
extern u8 *func_L01_0046DCB8(u128_t *, f32 *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 func_L01_00421DE0(void *, s32, f32, f32);
extern void func_L01_00421FE0(s32);
extern void fe_func_003A4F28(s32);
extern s32 fe_func_003D4D00(void *, s32, void *, s32, f32);
extern void func_L01_004445E0(void *, void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 func_L01_0032FE90(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L23_00445700(void *, int, int, int, float);
extern void fe_func_00382580(void *, f32, f32);
extern void fe_func_0038CE20(void *, void *, f32);
extern void fe_func_003C4C18(void *, f32);
extern s32 fe_func_00382468(s32);
extern u8 *func_L01_00462190(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
extern void func_L23_00441C78(void *, s32, s32, s32, s32, f32, f32);

void func_L23_00309748(u8 *self) {
    Vars_99D0 *v = *(Vars_99D0 **)(self + 0x68);
    s32 *slot = (*(u8 **)(self + 0xB8) == (u8 *)D_001A4BE0.hero_moby) ? &D_L23_001DC634 : &D_L23_001DC638;
    V4_99D0 v90;
    union {
        f32 lane[4];
        u128_t bits;
        vu0_q q;
    } vA0 __attribute__((aligned(16)));
    f32 vB0[4] __attribute__((aligned(16)));
    f32 sc, ang;
    s32 i, j, k;

    switch (self[0x20]) {
    case 0:
        if (v->x2E != 0) {
            if (D_001A4BE0.body_kind != 2 && v->x40 != 0) {
                goto off;
            }
            if (v->x10 == 0 && slot == &D_L23_001DC638) {
                D_L23_001D6170.on = 1;
                D_L23_001D6170.color = 0xFFFF00;
            }
            {
            s32 n = v->x10 + 1;
            sc = n * 0.033333335f;
            v->x10 = n;
            }
            if (1.0f < sc) {
                sc = 1.0f;
            }
            sc = sc * (sc * (v->x40 ? 15.0f : 10.0f));
            for (i = 0; i < (s32)sc; i++) {
                s32 lo, g, r;
                vA0.bits = 0;
                vA0.lane[0] = fe_func_003824E0(-1.0f, 1.0f);
                vA0.lane[1] = fe_func_003824E0(-1.0f, 1.0f);
                vA0.lane[2] = fe_func_003824E0(-1.0f, 1.0f);
                *(u128_t *)&v90 = vA0.bits;
                if (v->x40) {
                    lo = 0x4F;
                    g = 0xAF;
                    r = 0xFF;
                } else {
                    lo = 0x6F;
                    g = 0x1F;
                    r = 0xF;
                }
                g = fe_func_00382498(lo, g);
                r = fe_func_00382498(lo, r);
                if (r >= 0x100) {
                    r = 0xFF;
                }
                if (g >= 0x100) {
                    g = 0xFF;
                }
                fe_func_0038CF68(&v90, &v90, fe_func_003824E0(15.0f, 30.0f));
                vA0.q = vec_add_ab_q(&v90, &v90, (V4_99D0 *)(self + 0x10));
                { u32 c = 0x7F000000 | (g << 8); func_L23_00446600((r << 16) | c | lo, &v90, self); }
            }
            *(u128_t *)&v90 = *(u128_t *)(self + 0x10);
            for (j = 3; j >= 0; j--) {
                s32 g;
                Fx_99D0 *e;
                ang = fe_func_0038D160(D_001A4BE0.pos.x - D_L23_001E1900.x140, D_001A4BE0.pos.y - D_L23_001E1900.x144);
                func_L01_00440918(1.0f, 2.0f);
                vA0.lane[0] = v90.x + fe_func_003824E0(-0.45f, 0.45f);
                vA0.lane[1] = v90.y + fe_func_003824E0(-0.45f, 0.45f);
                vA0.lane[2] = v90.z + fe_func_003824E0(-0.45f, 0.45f);
                ang = fe_func_0038DAB8(ang, func_L01_00440918(0.0f, -6.2831855f));
                vB0[0] = fe_func_0038D098(ang) * 0.012500001f;
                vB0[1] = fe_func_0038D0B0(ang) * 0.012500001f;
                vB0[2] = 0.0f;
                g = fe_func_00382498(10, 30);
                e = (Fx_99D0 *)func_L01_0046DCB8(&vA0.bits, vB0, g, 0x804020, fe_func_00382498(-2, -4), 0x7F, 0, 168000.0f, 105000.0f, 0.00055555557f, 0);
                if (e) {
                    ((u8 *)e)[2] = *D_L23_0021EDD8[23];
                }
            }
            if (v->x10 < 50) {
                s32 n, r;
                n = D_L23_001D6170.color;
                r = (u32)n >> 24;
                if (D_L23_001D6170.x8 == 0 && r == 0xFF) {
                    r = 0x25;
                }
                if (r++ >= 0x24) {
                    r = 0x25;
                }
                D_L23_001D6170.x8 = 0x1F00000042L;
                D_L23_001D6170.color = (n & 0xFFFF00) | (r << 24);
            } else {
                D_L23_001D6170.color = D_L23_001D6170.color | 0xFF000000;
            }
            if (v->x2C != -1) {
                s32 n, r, g;
                f32 f20, f21, f22;
                Fx_99D0 *e;
                D_L23_001EFE80[v->x2C].pos.x = ((V4_99D0 *)(self + 0x10))->x;
                D_L23_001EFE80[v->x2C].pos.y = ((V4_99D0 *)(self + 0x10))->y;
                D_L23_001EFE80[v->x2C].pos.z = ((V4_99D0 *)(self + 0x10))->z;
                n = v->x10;
                if (!(n < 51)) {
                    n = 50;
                }
                if (!(-1 < n)) {
                    n = 0;
                }
                D_L23_001EFE80[v->x2C].pos.w = n * 7.0f / 50.0f;
                f21 = v->x10 / 30.0f;
                if (1.0f < f21) {
                    f21 = 1.0f;
                }
                {
                V4_99D0 *pp = &D_L23_001EFE80[v->x2C].pos;
                r = fe_func_00382498(15, 47) & 0xFF;
                g = fe_func_00382498(47, 63) & 0xFF;
                func_L23_00441C78(pp, r, g, fe_func_00382498(63, 127) & 0xFF, 20, f21 * 4.0f * 210000.0f, 0.0f);
                }
                D_L23_001EFE80[v->x2C].x0 = fe_func_003824E0(D_L23_001EFE80[v->x2C].x0 * 0.8f,
                                                         D_L23_001EFE80[v->x2C].pos.w * 2 / 7.0f);
                f22 = D_L23_001EFE80[v->x2C].x4 * 0.8f;
                f20 = D_L23_001EFE80[v->x2C].x0;
                D_L23_001EFE80[v->x2C].x4 = fe_func_003824E0(f20 < f22 ? f20 : f22, f20);
            } else if ((D_L23_001DECC0 & 3) == 0) {
                v->x2C = func_L01_00421DE0((V4_99D0 *)(self + 0x10), 0, 0.0f, 0.0f);
            }
            goto clear;
        }
    off:
        D_L23_001D6160 = 0;
        D_L23_001D6170.on = 0;
        v->x10 = 0;
        v->vel.x = fe_func_0038D098(D_001A4BE0.rot.z) * 0.8333334f;
        /* SN weights the store through self at the deeper loop level and keeps
           it in the original saved register. RAC2's trigger handler uses the same
           one-pass group to weight missing above fail in
           src/levels/00_aranos_tutorial/L00_003D54A8-f7-g8.c. */
        do {
            v->vel.y = fe_func_0038D0B0(D_001A4BE0.rot.z) * 0.8333334f;
            v->vel.z = 0;
            self[0x20] = 1;
            v->x14 = 0;
        } while (0);
        goto clear;
    case 1:
    {
        f32 f21, f22, sz;
        s32 n;
        Fx_99D0 *e;
        f21 = v->x14 * 0.8333334f * 0.5f + 1.3f;
        v->x14 = v->x14 + 1;
        f22 = f21 + 3.5f;
        f21 = f21 * 0.5f;
        if (v->x2C != -1) {
            D_L23_001EFE80[v->x2C].pos.w *= 0.4f;
            if (D_L23_001EFE80[v->x2C].pos.w < 0.0001f) {
                func_L01_00421FE0(v->x2C);
                v->x2C = -1;
            }
        }
        if (v->x14 < 51 && D_001A4BE0.body_kind == 2) {
            vA0.q = vec_add_ba_q(((V4_99D0 *)(self + 0x10)), ((V4_99D0 *)(self + 0x10)), &v->vel);
            if (!(((V4_99D0 *)(self + 0x10))->x < 2.0f) && !(1021.0f < ((V4_99D0 *)(self + 0x10))->x) && !(((V4_99D0 *)(self + 0x10))->y < 2.0f) && !(1021.0f < ((V4_99D0 *)(self + 0x10))->y) &&
                !(((V4_99D0 *)(self + 0x10))->z < 2.0f) && !(1021.0f < ((V4_99D0 *)(self + 0x10))->z)) {
                goto ok;
            }
        }
        if (*(u8 **)(self + 0xB8) == (u8 *)D_001A4BE0.hero_moby && D_L23_001DC630 != -1) {
            fe_func_003A4F28(D_L23_001DC630);
            D_L23_001DC630 = -1;
        }
        fe_func_003C2880(*slot);
        *slot = 0;
        goto end;
    ok:
                if (v->x40) {
                    s32 hit, cr, cg, cb;
                    hit = fe_func_003D4D00(((V4_99D0 *)(self + 0x10)), 0x10, D_001A4BE0.hero_moby, 0, f21);
                    vA0.bits = *(u128_t *)(self + 0x10);
                    func_L01_004445E0(self, &vA0, D_L23_001EC880, hit, 0, 0x10B0000, 2, 1, -1, D_L23_001DC62C, 1.0f, 1.0f);
                    if (hit != 0 && (D_L23_001DECC0 & 1)) {
                        func_L01_0032FE90(self + 0x10, 0, 2, 2, 2, 5, 5, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                                          0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                    }
                    n = 50 - v->x14;
                    if (!(n < 6)) {
                        n = 5;
                    }
                    sz = f22 * 0.3f * 210000.0f;
                    cr = fe_func_00382498(63, 127);
                    cg = fe_func_00382498(47, 63);
                    cb = fe_func_00382498(15, 47);
                    func_L23_00445700(self, 0x4F000000 | (cr << 16) | (cg << 8) | cb, n, -1, sz);
                    fe_func_00382580(&v90, f22 * 0.016666668f, f22 * 2 * 0.016666668f);
                    for (k = 0; k < 8; k++) {
                        s32 c;
                        fe_func_0038CE20(&vA0, v, -0.10000001f);
                        fe_func_003C4C18(&vA0, 0.25f);
                        vA0.lane[2] += 0.10000001f;
                        c = fe_func_00382468(2) ? 0x7FFF7F40 : 0x7FFFDF80;
                        e = (Fx_99D0 *)func_L01_00462190(((V4_99D0 *)(self + 0x10)), &vA0, c, 0xFF0000, fe_func_00382498(10, 20), 0, -1, -1, 0, 315000.0f);
                        if (e) {
                            *(f32 *)((u8 *)e + 0x2C) = 0.0016666667f;
                            ((u8 *)e)[2] = *D_L23_0021EDD8[53];
                        }
                    }
                    goto clear;
                }
                {
                s32 hit;
                hit = fe_func_003D4D00(((V4_99D0 *)(self + 0x10)), 0x10, *(void **)(self + 0xB8), 0, f21);
                vA0.bits = *(u128_t *)(self + 0x10);
                func_L01_004445E0(self, &vA0, D_L23_001EC880, hit, 0, 0x10B0007, 2, 1, -1, D_L23_001DC62C, 1.0f, 1.0f);
                if (hit != 0 && (D_L23_001DECC0 & 1)) {
                    func_L01_0032FE90(self + 0x10, 0, 2, 2, 2, 5, 5, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                                      0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                }
                fe_func_00382580(&v90, f22 * 0.016666668f, f22 * 2 * 0.016666668f);
                }
                goto clear;
    }
    default:
        goto clear;
    }
clear:
    v->x2E = 0;
end:;
}
/* localdecomp:end func_L23_00309748 */
