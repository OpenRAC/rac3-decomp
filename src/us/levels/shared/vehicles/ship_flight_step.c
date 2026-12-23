#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003C7D38 (src/levels/shared/L01_003C7560.c). */
#include "common.h"

extern s32 D_L01_001DFB40_003C7560;
extern s32 D_L01_001DEC34;
extern f32 D_L01_001DEC28_003C7560;
extern f32 D_L01_001DEC2C_003C7560;
extern f32 D_L01_001DEC24_003C7560;
extern f32 D_L01_001DEC44_003C7560;
extern f32 D_L01_001DEC48_003C7560;
extern f32 D_L01_001DEC40_003C7560;
extern s32 func_L01_003C7000(void *, void *);
extern f32 angle_approach(void *, f32, void *, s32, f32, f32, f32);
extern f32 func_003BEC60(f32 *, void *, f32, f32, f32, f32);
typedef struct { char p0[0xC8]; f32 timer; char p1[0x5F0]; s32 index; char p2[0x10]; s32 a[8]; s32 b[8]; s32 c[4]; s32 d[8]; } ShipDestinationVars;
extern void func_L01_003C6EF0_003C76A0(void *, ShipDestinationVars *);
extern s32 func_L01_003C6860_003C76A0(void *);
extern void func_L01_003C7810_003C76A0(void *, ShipDestinationVars *, s32, s32, s32);
extern void func_L01_004450F0_003C76A0(void *, s32, s32);
extern void func_L01_003C54E8_003C76A0(void *, ShipDestinationVars *);
extern void func_L01_003C57B0_003C76A0(void *, ShipDestinationVars *, s32);
extern void func_L01_003C6E78_003C76A0(void *, ShipDestinationVars *);
extern void func_L01_003C5290_003C76A0(void *, ShipDestinationVars *);
extern f32 D_L01_001DEC80_003C76A0;
#include "vu0.h"
typedef struct { s32 count; s32 pad[3]; vu0_v4 pts[1]; } ShipPath;
extern ShipPath *D_L01_0021F6C0_003C7810[];
extern u8 *D_L01_001E0100_003C7810;
extern f32 D_L01_001DEC70_003C7810;
extern f32 fe_func_0038CF00(void *, void *);
extern void func_00388830(void *, void *, f32);
extern f32 func_00388A28(f32, f32);
extern void func_L01_003C5728_003C7810(void *, void *, void *, void *);
extern void func_L01_00477ED0(int, int, float, float, float);
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    s32 count;
    u128_t e[1];
} L_003C7BC0;
extern void fe_func_0038CDF8(u8 *, u128_t *, u128_t *);
extern f32 fe_func_0038CEA8(void *);
extern f32 func_00388730(void *, void *);
extern f32 D_L01_001DECC8_003C64B8;
extern f32 D_L01_001DECCC_003C64B8;
extern f32 D_L01_001DECD0_003C64B8;


/* localdecomp:start func_L01_003C64B8 */
extern f32 D_L01_001DECB4_003C64B8;
extern f32 D_L01_001DECBC_003C64B8;
extern f32 D_L01_001DECC0_003C64B8;
extern f32 D_L01_001DECC4_003C64B8;
extern f32 D_L01_001DECC8_003C64B8;
extern f32 D_L01_001DECD0_003C64B8;
extern f32 D_L01_001DECD4_003C64B8;
extern f32 D_L01_001DECD8_003C64B8;
extern f32 D_L01_001DECDC_003C64B8;
extern f32 D_L01_001DECE0_003C64B8;
extern f32 D_L01_001DECE4_003C64B8;
extern f32 D_L01_001DECE8_003C64B8;
extern f32 D_L01_001DECEC_003C64B8;
extern f32 D_L01_001DECF0_003C64B8;
extern f32 D_L01_001DECF4_003C64B8;
extern f32 D_L01_001DECF8_003C64B8;
extern f32 D_L01_001DECFC_003C64B8;
extern f32 D_L01_001DED00_003C64B8;
extern s32 D_L01_001DED14_003C64B8;
__asm__(".extern D_L01_001DECB4_003C64B8, 4");
__asm__(".extern D_L01_001DECBC_003C64B8, 4");
__asm__(".extern D_L01_001DECC0_003C64B8, 4");
__asm__(".extern D_L01_001DECC4_003C64B8, 4");
__asm__(".extern D_L01_001DECC8_003C64B8, 4");
__asm__(".extern D_L01_001DECD0_003C64B8, 4");
__asm__(".extern D_L01_001DECD4_003C64B8, 4");
__asm__(".extern D_L01_001DECD8_003C64B8, 4");
__asm__(".extern D_L01_001DECDC_003C64B8, 4");
__asm__(".extern D_L01_001DECE0_003C64B8, 4");
__asm__(".extern D_L01_001DECE4_003C64B8, 4");
__asm__(".extern D_L01_001DECE8_003C64B8, 4");
__asm__(".extern D_L01_001DECEC_003C64B8, 4");
__asm__(".extern D_L01_001DECF0_003C64B8, 4");
__asm__(".extern D_L01_001DECF4_003C64B8, 4");
__asm__(".extern D_L01_001DECF8_003C64B8, 4");
__asm__(".extern D_L01_001DECFC_003C64B8, 4");
__asm__(".extern D_L01_001DED00_003C64B8, 4");
__asm__(".extern D_L01_001DED14_003C64B8, 4");
extern f32 ship_path_distance_left(void *, char *, float);
extern f32 ship_path_advance(u8 *, ShipPath *, s32 *, f32, f32);
extern void ship_path_point(u8 *, ShipPath *, s32, u8 *, f32);
extern void func_L01_003C6400_003C64B8(u8 *, void *, vu0_v4, f32 *, f32 *);
extern ShipPath *map_path_table_veldin_us[];
extern u8 *level_cuboids_l01_us;
extern f32 func_003887A0(void *);
extern f32 func_00389380(f32, f32);
extern f32 func_00389468(f32, f32);

s32 ship_flight_step(u8 *o, u8 *s) {
    vu0_v4 d;
    vu0_v4 pos;
    vu0_v4 tgt;
    vu0_v4 q;
    vu0_v4 d2;
    f32 unused;
    s32 idx;
    ShipPath *path;
    u8 *m;
    f32 k, t, t2, t3, v, frac, lim1, lim2, lim3, lim4, lim5, a, h;
    s32 r, clamped, off;
    u8 *e;

    e = s + *(s32 *)(s + 0x6BC) * 4;
    off = *(s32 *)(e + 0x6D0) * 128;
    pos = *(vu0_v4 *)(o + 0x10);
    path = map_path_table_veldin_us[*(s32 *)(s + 0xC0)];
    m = level_cuboids_l01_us + off;
    h = ship_path_distance_left(o, s, D_L01_001DECB4_003C64B8);
    t = *(f32 *)(s + 0xC4);
    if (t < 0.0f) {
        vec_sub_ab(&d, &path->pts[0], s + 0x140);
    } else {
        idx = (s32)t;
        if (idx == path->count - 1) {
            vec_sub_ab(&d, s + 0x150, &path->pts[idx]);
        } else {
            vec_sub_ab(&d, &path->pts[idx + 1], &path->pts[idx]);
        }
    }
    func_00388830(&d, &d, 1.0f);
    a = func_00388730(&d, o + 0xC0);
    if (a <= 0.0f) {
        t3 = D_L01_001DECC8_003C64B8;
        a = D_L01_001DECC0_003C64B8;
    } else {
        a = a * D_L01_001DECBC_003C64B8;
        if (1.0f < a) {
            a = 1.0f;
        }
        k = D_L01_001DECC0_003C64B8 + (D_L01_001DECB4_003C64B8 - D_L01_001DECC0_003C64B8) * a;
        t3 = D_L01_001DECC8_003C64B8 + (D_L01_001DECC4_003C64B8 - D_L01_001DECC8_003C64B8) * a;
        a = k;
    }
    unused = 0.0f;
    r = 0;
    func_003BEC60(&unused, s + 0xC8, h, t3 * 0.000277777785f, t3 * 0.000277777785f, a * 0.0166666675f);
    t2 = ship_path_advance(s, path, &idx, *(f32 *)(s + 0xC4), *(f32 *)(s + 0xC8));
    *(f32 *)(s + 0xC4) = t2;
    clamped = 0;
    if (!(idx < path->count - 1)) {
        idx = path->count - 1;
        clamped = 1;
    }
    frac = t2 - (f32)idx;
    if (clamped) {
        if (1.0f <= frac) {
            frac = 1.0f;
            r = 2;
            *(f32 *)(s + 0xC4) = t2 - *(f32 *)(s + 0xC8) / path->pts[idx].w;
        }
    }
    ship_path_point(s, path, idx, o + 0x10, frac);
    if (o[0x20] == 3 && !(idx < path->count - D_L01_001DED14_003C64B8)) {
        func_L01_003C6400_003C64B8(o, s, pos, &tgt.x, &tgt.y);
        tgt.x = -tgt.x;
        tgt.y = -tgt.y;
        tgt.x = func_00389380(tgt.x, *(f32 *)(m + 0x70));
        lim1 = D_L01_001DECE0_003C64B8 * 0.017453292f;
        if (lim1 < tgt.y) {
            tgt.y = lim1;
        } else if (tgt.y < -lim1) {
            tgt.y = -lim1;
        }
        tgt.y = func_00389380(tgt.y, *(f32 *)(m + 0x74));
        tgt.z = *(f32 *)(m + 0x78);
    } else if ((*(f32 *)(s + 0x14C) > 0.0f && idx == -1) || (*(f32 *)(s + 0x14C) < 0.0f && idx == 0)) {
        func_L01_003C6400_003C64B8(o, s, pos, &tgt.x, &tgt.y);
        tgt.x = func_00389380(tgt.x, *(f32 *)(m + 0x70));
        lim2 = D_L01_001DECE0_003C64B8 * 0.017453292f;
        if (lim2 < tgt.y) {
            tgt.y = lim2;
        } else if (tgt.y < -lim2) {
            tgt.y = -lim2;
        }
        tgt.y = func_00389380(tgt.y, *(f32 *)(m + 0x74));
        tgt.z = *(f32 *)(o + 0xF8);
    } else {
        v = *(f32 *)(s + 0xC8) * D_L01_001DECD0_003C64B8;
        if (D_L01_001DECD4_003C64B8 < v) {
            v = D_L01_001DECD4_003C64B8;
        } else if (v < D_L01_001DECD8_003C64B8) {
            v = D_L01_001DECD8_003C64B8;
        }
        t3 = ship_path_advance(s, path, &idx, *(f32 *)(s + 0xC4), v);
        idx = (s32)t3;
        ship_path_point(s, path, idx, (u8 *)&q, t3 - (f32)idx);
        vec_sub_ab(&d2, &q, o + 0x10);
        tgt.x = 0.0f;
        v = func_003887A0(&d2);
        tgt.y = -func_00388A28(v, d2.z);
        lim3 = D_L01_001DECE0_003C64B8 * 0.017453292f;
        if (lim3 < tgt.y) {
            tgt.y = lim3;
        } else if (tgt.y < -lim3) {
            tgt.y = -lim3;
        }
        tgt.z = func_00388A28(d2.x, d2.y);
    }
    lim4 = 0.017453292f;
    angle_approach(o + 0xF4, tgt.y, s + 0x134, 0, D_L01_001DECE4_003C64B8 * lim4 * 0.000277777785f,
                      D_L01_001DECE4_003C64B8 * lim4 * 0.000277777785f, D_L01_001DECE8_003C64B8 * lim4 * 0.0166666675f);
    angle_approach(o + 0xF8, tgt.z, s + 0x138, 0, D_L01_001DECEC_003C64B8 * lim4 * 0.000277777785f,
                      D_L01_001DECEC_003C64B8 * lim4 * 0.000277777785f, D_L01_001DECF0_003C64B8 * lim4 * 0.0166666675f);
    tgt.x = func_00389380(tgt.x, *(f32 *)(s + 0x138) * *(f32 *)(s + 0xC8) * D_L01_001DED00_003C64B8);
    lim5 = D_L01_001DECF4_003C64B8 * lim4;
    if (lim5 < tgt.x) {
        tgt.x = lim5;
    } else if (tgt.x < -lim5) {
        tgt.x = -lim5;
    }
    angle_approach(o + 0xF0, tgt.x, s + 0x130, 0, D_L01_001DECFC_003C64B8 * 0.017453292f * 0.000277777785f,
                      D_L01_001DECFC_003C64B8 * 0.017453292f * 0.000277777785f, D_L01_001DECF8_003C64B8 * 0.017453292f * 0.0166666675f);
    *(vu0_q *)&tgt = *(vu0_q *)(m + 0x70);
    if (r == 2) {
        if (D_L01_001DECDC_003C64B8 < fabs_asm(func_00389468(*(f32 *)(o + 0xF0), tgt.x))) {
            r = 1;
        } else if (D_L01_001DECDC_003C64B8 < fabs_asm(func_00389468(*(f32 *)(o + 0xF4), tgt.y))) {
            r = 1;
        } else if (D_L01_001DECDC_003C64B8 < fabs_asm(func_00389468(*(f32 *)(o + 0xF8), tgt.z))) {
            r = 1;
        }
    }
    return r;
}
/* localdecomp:end func_L01_003C64B8 */
