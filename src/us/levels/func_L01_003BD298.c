/* NTSC-U counterpart of func_L01_003BEAE0 (src/levels/shared/L01_003BE598.c). */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad[0x68];
    u8 *w68;
} Moby_003BD218;
typedef int s128_3C1AB8 __attribute__((mode(TI)));
typedef struct {
    u8 pad[0x38];
    f32 f38;
    u8 pad3C[0x180 - 0x3C];
    s128_3C1AB8 v180;
    s128_3C1AB8 v190;
    s128_3C1AB8 v1A0;
    u8 pad1B0[0x1D0 - 0x1B0];
    s32 w1D0;
} P_3C1AB8;
typedef struct {
    u8 pad[0x10];
    s128_3C1AB8 pos;
    u8 pad20[0x68 - 0x20];
    P_3C1AB8 *p68;
} M_3C1AB8;
typedef int s128_3C1EE0 __attribute__((mode(TI)));
typedef struct { u8 pad[0x20]; u8 b20; } M_3C1EE0;
typedef struct {
    u8 pad0;
    u8 unk1;
    u8 pad2[106];
    f32 unk6C;
    u8 pad70[128];
} S_002C5640;

/* localdecomp:start func_L01_003BD298 */
typedef union { vu0_q q; f32 f[4]; } Q_3BEAE0;
typedef struct { u8 pad0[0x10]; s32 w10; } P24_3BEAE0;
struct V_3BEAE0;
typedef struct M_3BEAE0 {
    u8 pad0[0x10];
    Q_3BEAE0 pos;
    u8 state;
    u8 pad21[2];
    u8 b23;
    P24_3BEAE0 *p24;
    u8 pad28[0xC];
    u16 flags;
    u8 pad36[0xA];
    u8 pad40[2];
    u8 anim;
    u8 b43;
    u8 pad44[4];
    f32 speed;
    u8 pad4C[0x14];
    u8 b60;
    u8 pad61[7];
    struct V_3BEAE0 *vars;
    u8 pad6C[0xC];
    u32 w78;
    u8 pad7C[0x1C];
    s32 w98;
    u8 pad9C[0xE];
    s16 oclass;
    u8 padAC[0xC];
    s32 wB8;
    u8 padBC[4];
    vu0_q qC0;
    vu0_q qD0;
    vu0_q qE0;
    Q_3BEAE0 rot;
} M_3BEAE0;
typedef struct V_3BEAE0 {
    u8 pad0[0x30];
    f32 f30;
    f32 f34;
    f32 f38;
    f32 f3C;
    f32 f40;
    u8 pad44[0x18];
    s32 f5C;
    f32 f60;
    f32 f64;
    s32 f68;
    u8 pad6C[0xB4];
    vu0_q q120;
    u8 pad130[4];
    u8 f134[8];
    s32 f13C;
    M_3BEAE0 *f140;
    s32 f144;
    u8 pad148[4];
    f32 f14C;
    s32 f150;
    u8 pad154[8];
    s16 h15C;
    u8 pad15E[2];
    Q_3BEAE0 v160;
    Q_3BEAE0 v170;
    Q_3BEAE0 v180;
    Q_3BEAE0 v190;
    Q_3BEAE0 v1A0;
    u8 pad1B0[0x10];
    s32 f1C0;
    u8 pad1C4[4];
    f32 f1C8;
    f32 f1CC;
    M_3BEAE0 *f1D0;
    f32 f1D4;
    u8 pad1D8[0x128];
    M_3BEAE0 *f300;
    u8 f304[4];
    s32 f308;
    u8 pad30C[4];
    f32 f310;
    f32 f314;
    u8 pad318[8];
    Q_3BEAE0 v320;
    u8 f330[0xC];
    s32 f33C;
    s32 f340;
    s32 f344;
} V_3BEAE0;
typedef struct {
    u8 pad0[0x80];
    Q_3BEAE0 pos;
    u8 pad90[0x368 - 0x90];
    s16 h368;
    u8 pad36A[0x25C0 - 0x36A];
    M_3BEAE0 *moby;
} H_3BEAE0;
extern H_3BEAE0 D_001A4BE0_003BD298;
extern s32 D_L01_001E2280[2];
extern u8 D_001425C0[];
extern S_002C5640 D_L01_002C5640[];
extern vu0_q D_L01_001E2240[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E2A40_003BD298[];
extern vu0_v4 D_L01_001EAAA0;
extern u8 *D_L01_00221134_003BD298[];
extern s32 D_L01_001E22B0;
extern s32 D_L01_001DFBC0_003BD298;

extern s32 func_L01_003C0128(void *);
extern s32 func_L01_003BD258(void);
extern void func_L01_003C2068(u8 *);
extern void func_L01_003C2140(u8 *);
extern void func_L01_003C1620(M_3C1AB8 *, f32);
extern void func_L01_003C1AB8(M_3C1AB8 *);
extern s32 func_L01_003C1BA8_003BD298(u8 *);
extern void func_L01_003C1D38(M_3C1EE0 *);
extern u8 *func_L01_00395480(void *, s32, void *, void *, s32, s32);
extern s32 func_003CE740(void *, void *, s32, M_3C1AB8 *, s32);
extern s32 func_L01_003F9498(void *, s32, s32, f32);
extern s32 func_003D00C0(void);
extern s32 func_00388398(void *);
extern void func_003886E8(void *, void *, f32);
extern void func_00388758(void *, void *, void *);
extern f32 func_003887C8(void *, void *);
extern f32 func_00388800(void *, void *);
extern f32 func_L01_0040C018(void *, void *);
extern void func_00388830(void *, void *, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern f32 func_00388A28(f32, f32);
extern void func_00388E38(void *, void *);
extern f32 func_00389380(f32, f32);
extern s32 func_003894E8(void *, f32);
extern f32 func_L01_00436500(void *);
extern u8 *func_0037E0B8(void *);
extern s32 func_0037E1D8(s32);
extern s32 func_0037E208(s32, s32);
extern f32 func_0037E250(f32, f32);
extern f32 func_0037E2A8(void);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_L01_00441FB8(u8 *, s32, s32);
extern void func_003BE860(void *, void *, s32, f32, void *);
extern void func_L01_00445208_003BD298(void *, void *, void *, f32, f32, f32);
extern void func_003BEC60(void *, void *, f32, f32, f32, f32);
extern f32 func_L01_00445758(void *, f32, void *, f32, f32, f32, s32);
extern void func_003BF360(void *, void *);
extern void func_003BF6A8(s128_3C1EE0 *, f32);
extern s32 func_L01_0044AF40(void *, f32);
extern s32 func_L01_00452EC8(u8 *);
extern void func_L01_00457590(void *, void *, f32);
extern void func_L01_00457728(void *, void *);
extern void func_L01_00458A70(void *, f32, f32, f32, f32);
extern void func_L01_00459BC8(void *, void *);
extern s32 func_L01_00459F10(void *, void *);
extern u8 *func_L01_00467DA8(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern void func_L01_004C41E8(u8 *, u8 *);
extern void func_L01_004C6EC8(void *, void *);
extern void func_L01_004C74C0(void *, void *, s32);
extern s32 func_L01_004C7670(void);
extern s32 func_0013D3E0(void);

void func_L01_003BD298(M_3BEAE0 *m) {
    V_3BEAE0 *v = m->vars;
    Q_3BEAE0 pos0;
    Q_3BEAE0 t;
    Q_3BEAE0 t2;

    if (func_L01_003C0128(m)) {
        func_L01_003C2068((u8 *)m);
        return;
    }
    if (v->f13C == 0) {
        switch (m->state) {
        case 13:
            if (func_00388398(&v->f340) || v->f140 == 0) {
                if (m->b43 != 3) func_003BE4F0(m, 3, 0, 10);
                func_L01_00441FB8((u8 *)m, 12, -1);
            } else {
                func_L01_00458A70(m, 0.00120370381f, v->f310 * 0.0166666675f, 0.00349065871f, 0.209439531f);
                func_L01_004C74C0(&pos0, v->f140, 0);
                func_L01_00459F10(m, &pos0);
            }
            break;
        case 17: {
            s32 hit;
            func_L01_003C1D38((M_3C1EE0 *)m);
            hit = 0;
            m->speed = 1.0f;
            if (m->anim == 5) {
                if (func_L01_0044AF40(m, 59.0f)) {
                    hit = 1;
                    if (func_0037E1D8(2)) {
                        if (m->b43 != hit) func_003BE4F0(m, 1, 0, 4);
                    } else {
                        if (m->b43 != 4) func_003BE4F0(m, 4, 0, 4);
                    }
                }
            }
            if (m->anim == 4) {
                if (func_L01_0044AF40(m, 30.0f)) {
                    hit = 1;
                    if (func_0037E1D8(2)) {
                        if (m->b43 != hit) func_003BE4F0(m, 1, 0, 4);
                    } else {
                        if (m->b43 != 5) func_003BE4F0(m, 5, 0, 4);
                    }
                }
            }
            if (m->anim == 1) {
                if (func_L01_0044AF40(m, 35.0f)) {
                    hit = 1;
                    if (func_0037E1D8(2)) {
                        if (m->b43 != 5) func_003BE4F0(m, 5, 0, 4);
                    } else {
                        if (m->b43 != 4) func_003BE4F0(m, 4, 0, 4);
                    }
                }
            }
            if (hit) {
                if (1.5f < func_003887C8(&m->pos, &D_001A4BE0_003BD298.pos)) {
                    if (m->b43 != 3) func_003BE4F0(m, 3, 0, 10);
                    func_L01_00441FB8((u8 *)m, 12, -1);
                    m->speed = 3.0f;
                }
            }
            break;
        }
        case 12:
            m->flags |= 0x100;
            v->f34 = 0.25f;
            v->f68 |= 4;
            v->f64 = 0.5f;
            v->f30 = 0.25f;
            v->f60 = 2.09439516f;
            v->f38 = 0.75f;
            v->f3C = 1.0f;
            v->f5C = 0;
            v->f40 = 6.28318548f;
            func_L01_00458A70(m, 0.00120370381f, v->f310 * 0.0166666675f, 0.00349065871f, 0.209439531f);
            func_L01_00459F10(m, &D_001A4BE0_003BD298.pos);
            if (func_003887C8(&m->pos, &D_001A4BE0_003BD298.pos) < 1.75f) {
                if (v->f140 == 0) {
                    if (m->b43 != 5) func_003BE4F0(m, 5, 0, 10);
                    func_L01_00441FB8((u8 *)m, 17, -1);
                    m->speed = 0.5f;
                }
            }
            break;
        case 15:
            if (func_00388398(&v->f340) || v->f140 == 0) {
                if (m->b43 != 3) func_003BE4F0(m, 3, 0, 10);
                func_L01_00441FB8((u8 *)m, 14, -1);
            } else {
                func_L01_00458A70(m, 0.00361111108f, v->f310 * 0.0166666675f, 0.00349065871f, 0.209439531f);
                func_L01_004C74C0(&pos0, v->f140, 0);
                func_L01_00459BC8(m, &pos0);
                func_003BE860(&m->pos, &m->pos, 0, 0.5f, 0);
            }
            break;
        case 14: {
            vu0_q *pp;
            m->flags |= 0x100;
            pp = &m->pos.q;
            v->f68 |= 1;
            func_L01_00458A70(m, 0.00361111108f, v->f310 * 0.0166666675f, 0.00349065871f, 0.209439531f);
            func_L01_00459BC8(m, &D_001A4BE0_003BD298.pos);
            func_003BE860(pp, pp, 0, 0.5f, 0);
            if (func_003887C8(pp, &D_001A4BE0_003BD298.pos) < 1.0f) {
                if (m->b43 != 5) func_003BE4F0(m, 5, 0, 10);
                func_L01_00441FB8((u8 *)m, 0, -1);
                m->speed = 0.5f;
            }
            break;
        }
        case 3: {
            s32 mode;
            f32 ang;
            f32 *yp;
            Q_3BEAE0 *vp;
            if (D_001A4BE0_003BD298.h368 != 0) {
                func_L01_00441FB8((u8 *)m, 12, -1);
                break;
            }
            if (func_L01_003BD258()) {
                func_L01_00441FB8((u8 *)m, 14, -1);
                break;
            }
            if (func_L01_00452EC8((u8 *)m)) {
                M_3BEAE0 *p = D_001A4BE0_003BD298.moby;
                v->f1D0 = p;
                v->v190.q = p->pos.q;
                v->v180.q = p->pos.q;
                v->v1A0.q = p->pos.q;
                func_L01_003C1620((M_3C1AB8 *)m, 12.0f);
                v->v170.q = m->pos.q;
                func_L01_00458A70(m, 0.00361111108f, v->f310 * 0.0166666675f, 0.00349065871f, 0.209439531f);
            }
            mode = func_L01_003C1BA8_003BD298((u8 *)m);
            if (mode == 0) {
                func_L01_003C1AB8((M_3C1AB8 *)m);
                pos0.q = D_001A4BE0_003BD298.pos.q;
                if (func_00388800(&v->v1A0, &pos0) > 1.0f) {
                    v->v180.q = v->f1D0->pos.q;
                    v->v1A0.q = v->f1D0->pos.q;
                    func_L01_003C1620((M_3C1AB8 *)m, 12.0f);
                    v->v170.q = m->pos.q;
                    v->f1C0 = 0;
                }
                vp = &v->v180;
                if (func_00388800(&m->pos, vp) < 0.75f) {
                    v->v180.q = v->f1D0->pos.q;
                    v->v1A0.q = v->f1D0->pos.q;
                    func_L01_003C1620((M_3C1AB8 *)m, 12.0f);
                    v->v170.q = m->pos.q;
                    v->f1C0 = 0;
                }
                if (func_00388800(&m->pos, &v->v170) > 4.0f) {
                    v->v180.q = v->f1D0->pos.q;
                    v->v1A0.q = v->f1D0->pos.q;
                    func_L01_003C1620((M_3C1AB8 *)m, 12.0f);
                    v->v170.q = m->pos.q;
                    v->f1C0 = 0;
                }
                v->v190.q = v->f1D0->pos.q;
                yp = &m->rot.f[2];
                func_L01_00457590(m, vp, m->rot.f[2]);
                ang = func_00388A28(v->v180.f[0] - m->pos.f[0], v->v180.f[1] - m->pos.f[1]);
                func_L01_00445758(yp, ang, v->f134, 0.00872664619f, 0.00872664619f, 0.52359879f, 0);
            }
            if (func_00388800(&m->pos, &D_001A4BE0_003BD298.pos) < func_0037E250(1.0f, 4.0f)) {
                if (m->b43 != 5) func_003BE4F0(m, 5, 0, 10);
                func_L01_00441FB8((u8 *)m, 0, -1);
                m->speed = 0.5f;
            }
            if (mode == 1) {
                if (v->f1CC <= m->pos.f[2] || fabs_asm(m->pos.f[2] - v->f1CC) < 0.5f) {
                    func_L01_00441FB8((u8 *)m, 9, -1);
                } else {
                    func_L01_00441FB8((u8 *)m, 10, -1);
                }
                if (m->b43 != 8) func_003BE4F0(m, 8, 0, 8);
            } else if (mode == 2) {
                u8 x;
                if (v->h15C != -1) D_L01_001E2280[v->h15C] = 0;
                x = D_L01_002C5640[D_001425C0[87]].unk1;
                if (x != 0) if (x < 4) {
                    u8 *e = func_L01_00395480(m, v->f308, &m->pos, (u8 *)D_001A4BE0_003BD298.moby + 0xC0, 1, 0);
                    if (e) *(s32 *)(e + 0xB8) = m->wB8;
                }
                func_L01_003C2140((u8 *)m);
            }
            break;
        }
        case 9: {
            f32 d;
            u8 *s;
            vu0_q *pp;
            func_L01_003C1D38((M_3C1EE0 *)m);
            pp = &m->pos.q;
            pos0.q = m->pos.q;
            if (func_L01_00452EC8((u8 *)m)) {
                v->f1C8 = 0;
                v->f1D4 = m->pos.f[2];
                v->v160.f[2] = v->f1CC;
                v->f150 = 0;
            }
            if (v->f140) {
                s = func_0037E0B8(v->f140);
                if (func_00388800(pp, &v->f140->pos) < 2.0f && v->f140 && v->f140->state != 0xFE &&
                    v->f140->state != 0xFD && s && *(f32 *)s > 0.0f && !(v->f140->flags & 2) &&
                    v->f140->oclass != 0x1AE6) {
                    u8 x;
                    if (v->h15C != -1) D_L01_001E2280[v->h15C] = 0;
                    x = D_L01_002C5640[D_001425C0[87]].unk1;
                    if (x != 0) if (x < 4) {
                        u8 *e = func_L01_00395480(m, v->f308, pp, (u8 *)D_001A4BE0_003BD298.moby + 0xC0, 1, 0);
                        if (e) *(s32 *)(e + 0xB8) = m->wB8;
                    }
                    func_L01_003C2140((u8 *)m);
                    break;
                }
            }
            d = func_L01_00436500(m);
            if ((m->anim == 8 && 7.0f <= d) || (*(long *)&m->pad40 & 0xFFFF0000) == 0x07FF0000 ||
                m->anim == 6 || (m->anim == 7 && d <= 28.0f)) {
                if (m->pos.f[2] != v->f1CC) {
                    f32 k = 0.166666672f;
                    t.f[0] = func_00388960(m->rot.f[2]) * k;
                    t.f[1] = func_00388978(m->rot.f[2]) * k;
                    t.f[2] = 0;
                    vec_add_ab(&pos0, &pos0, &t);
                }
            }
            if (m->b43 == 6) {
                if (fabs_asm(v->f1CC - m->pos.f[2]) <= 1.35000002f) {
                    if (m->anim == 6) func_003BE4F0(m, 7, 0, 0);
                    else func_003BE4F0(m, 7, 0, 8);
                } else if (m->anim != 6) {
                    func_003BEC60(&pos0.f[2], &v->f1C8, v->f1CC, 0.00138888892f, 0.00277777785f, 0.0666666701f);
                } else {
                    func_003BEC60(&pos0.f[2], &v->f1C8, v->f1CC, 0.0111111114f, 0.027777778f, 0.633333385f);
                }
            }
            if ((*(long *)&m->pad40 & 0xFFFF0000) == 0x08080000) {
                if (7.0f <= func_L01_00436500(m) && m->anim == m->b43) {
                    func_003BEC60(&pos0.f[2], &v->f1C8, v->f1D4 + 1.35000002f, 0.0194444451f, 0.00555555569f, 0.5f);
                }
                if (m->b60 & 2) {
                    v->f1C8 = 0;
                    if (m->b43 != 6) func_003BE4F0(m, 6, 0, 15);
                }
            }
            if (m->anim == 7) {
                if (func_L01_00436500(m) <= 28.0f) {
                    func_003BEC60(&pos0.f[2], &v->f1C8, v->f1CC, 0.00833333377f, 0.027777778f, 0.125f);
                }
                if (m->b60 & 2) {
                    if (m->b43 != 3) func_003BE4F0(m, 3, 0, 10);
                    func_L01_00441FB8((u8 *)m, 3, -1);
                }
            }
            if (m->b43 == 7 && m->anim != m->b43 && m->anim != 6) {
                func_003BEC60(&pos0.f[2], &v->f1C8, v->f1CC, 0.00138888892f, 0.00833333377f, 0.0666666701f);
            }
            vec_sub_ab(&t, &pos0, &m->pos);
            func_L01_00457728(m, &t);
            break;
        }
        case 10: {
            f32 d;
            u8 *s;
            vu0_q *pp;
            func_L01_003C1D38((M_3C1EE0 *)m);
            pp = &m->pos.q;
            pos0.q = m->pos.q;
            if (func_L01_00452EC8((u8 *)m)) {
                v->f1C8 = 0;
                v->f1D4 = m->pos.f[2];
                v->v160.f[2] = v->f1CC;
                v->f150 = 0;
            }
            if (v->f140) {
                s = func_0037E0B8(v->f140);
                if (func_00388800(pp, &v->f140->pos) < 2.0f && v->f140 && v->f140->state != 0xFE &&
                    v->f140->state != 0xFD && s && *(f32 *)s > 0.0f && !(v->f140->flags & 2) &&
                    v->f140->oclass != 0x1AE6) {
                    u8 x;
                    if (v->h15C != -1) D_L01_001E2280[v->h15C] = 0;
                    x = D_L01_002C5640[D_001425C0[87]].unk1;
                    if (x != 0) if (x < 4) {
                        u8 *e = func_L01_00395480(m, v->f308, pp, (u8 *)D_001A4BE0_003BD298.moby + 0xC0, 1, 0);
                        if (e) *(s32 *)(e + 0xB8) = m->wB8;
                    }
                    func_L01_003C2140((u8 *)m);
                    break;
                }
            }
            d = func_L01_00436500(m);
            if ((m->anim == 8 && 7.0f <= d) || (*(long *)&m->pad40 & 0xFFFF0000) == 0x07FF0000 ||
                m->anim == 6 || (m->anim == 7 && d <= 28.0f)) {
                if (m->pos.f[2] != v->f1CC) {
                    f32 k = 0.216666684f;
                    t.f[0] = func_00388960(m->rot.f[2]) * k;
                    t.f[1] = func_00388978(m->rot.f[2]) * k;
                    t.f[2] = 0;
                    vec_add_ab(&pos0, &m->pos, &t);
                }
            }
            if (m->b43 == 6) {
                if (fabs_asm(v->f1CC - m->pos.f[2]) <= 1.0f && v->f1C8 <= 0.0f) {
                    if (m->anim == 6) func_003BE4F0(m, 7, 0, 0);
                    else func_003BE4F0(m, 7, 0, 8);
                } else {
                    u8 a = m->anim;
                    if (a != 6) func_003BEC60(&pos0.f[2], &v->f1C8, v->f1CC, 0.0111111114f, 0.027777778f, 0.633333385f);
                    if (a == 6) func_003BEC60(&pos0.f[2], &v->f1C8, v->f1CC, 0.0111111114f, 0.027777778f, 0.633333385f);
                }
            }
            if ((*(long *)&m->pad40 & 0xFFFF0000) == 0x08080000) {
                if (7.0f <= func_L01_00436500(m) && m->anim == m->b43) {
                    func_003BEC60(&pos0.f[2], &v->f1C8, v->f1CC + 4.0f, 0.0194444451f, 0.00555555569f, 1.0f);
                }
                if (m->b60 & 2) {
                    if (m->b43 != 6) func_003BE4F0(m, 6, 0, 15);
                }
            }
            if (m->anim == 7) {
                if (func_L01_00436500(m) <= 28.0f) {
                    func_003BEC60(&pos0.f[2], &v->f1C8, v->f1CC, 0.0111111114f, 0.027777778f, 0.633333385f);
                }
                if (m->b60 & 2) {
                    if (m->b43 != 3) func_003BE4F0(m, 3, 0, 10);
                    func_L01_00441FB8((u8 *)m, 3, -1);
                }
            }
            if (m->b43 == 7 && m->anim != m->b43 && m->anim != 6) {
                func_003BEC60(&pos0.f[2], &v->f1C8, v->f1CC, 0.0111111114f, 0.027777778f, 0.633333385f);
            }
            vec_sub_ab(&t, &pos0, &m->pos);
            func_L01_00457728(m, &t);
            break;
        }
        case 0: {
            s32 hit;
            f32 ang;
            f32 *yp;
            vu0_q *pp;
            if (func_L01_003BD218((Moby_003BD218 *)m)) {
                Q_3BEAE0 mtx[4];
                Q_3BEAE0 *rot;
                pos0.q = m->qE0;
                rot = &m->rot;
                func_00388830(&pos0, &pos0, -1.0f);
                vec_sub_ba(&t, D_L01_001E2A40_003BD298, &m->pos);
                func_00388830(&t, &t, 1.0f);
                func_00388758(&t, &t, &pos0);
                func_00388758(&t2, &t, &pos0);
                m->qC0 = t2.q;
                m->qD0 = t.q;
                m->qE0 = pos0.q;
                m->rot.q = m->pos.q;
                func_00388E38(mtx, &m->qC0);
                func_003BF360(mtx, rot);
            }
            func_L01_003C1D38((M_3C1EE0 *)m);
            if (v->f300 && v->f300->state != 0xFE && v->f300->state != 0xFD) {
                yp = &m->rot.f[2];
                ang = func_00388A28(v->f300->pos.f[0] - m->pos.f[0], v->f300->pos.f[1] - m->pos.f[1]);
                func_L01_00445758(yp, ang, v->f304, 0.00872664619f, 0.00872664619f, 0.52359879f, 0);
            }
            hit = 0;
            if (m->anim == 5) {
                if (func_L01_0044AF40(m, 59.0f)) {
                    hit = 1;
                    if (func_0037E1D8(2)) {
                        if (m->b43 != hit) func_003BE4F0(m, 1, 0, 4);
                    } else {
                        if (m->b43 != 4) func_003BE4F0(m, 4, 0, 4);
                    }
                }
            }
            if (m->anim == 4) {
                if (func_L01_0044AF40(m, 30.0f)) {
                    hit = 1;
                    if (func_0037E1D8(2)) {
                        if (m->b43 != hit) func_003BE4F0(m, 1, 0, 4);
                    } else {
                        if (m->b43 != 5) func_003BE4F0(m, 5, 0, 4);
                    }
                }
            }
            if (m->anim == 1) {
                if (func_L01_0044AF40(m, 35.0f)) {
                    hit = 1;
                    if (func_0037E1D8(2)) {
                        if (m->b43 != 5) func_003BE4F0(m, 5, 0, 4);
                    } else {
                        if (m->b43 != 4) func_003BE4F0(m, 4, 0, 4);
                    }
                }
            }
            if (hit) {
                if (!func_0037E1D8(3) &&
                    (v->f300 == 0 || v->f300->state == 0xFE || v->f300->state == 0xFD) &&
                    !func_L01_003BD218((Moby_003BD218 *)m) && !func_L01_003BD258()) {
                    if (m->b43 != 2) func_003BE4F0(m, 2, 0, 17);
                    func_L01_00441FB8((u8 *)m, 1, -1);
                }
                if (4.0f < func_00388800(&m->pos, &D_001A4BE0_003BD298.pos) &&
                    !func_L01_003BD218((Moby_003BD218 *)m) && !func_L01_003BD258()) {
                    if (m->b43 != 3) func_003BE4F0(m, 3, 0, 10);
                    func_L01_00441FB8((u8 *)m, 3, -1);
                    break;
                }
                if (func_L01_003BD218((Moby_003BD218 *)m) || func_L01_003BD258()) {
                    if (2.0f < func_00388800(&m->pos, &D_001A4BE0_003BD298.pos)) {
                        if (m->b43 != 3) func_003BE4F0(m, 3, 0, 10);
                        func_L01_00441FB8((u8 *)m, 3, -1);
                    }
                }
            }
            break;
        }
        case 1: {
            f32 ang;
            f32 *yp;
            if (func_L01_00452EC8((u8 *)m)) {
                f32 a;
                f32 b;
                v->f64 = 0.400000006f;
                func_L01_00458A70(m, 0.000277777785f, 0.00416666688f, 0.00174532935f, 0.0174532942f);
                a = func_0037E2A8();
                b = func_0037E250(2.0f, 6.0f);
                qzero(&v->v160);
                v->v160.f[0] = func_00388960(a) * b;
                v->v160.f[1] = func_00388978(a) * b;
                vec_add_ba(&v->v160, &v->v160, &D_001A4BE0_003BD298.pos);
                v->f68 |= 3;
            }
            func_L01_00457590(m, &v->v160, m->rot.f[2]);
            yp = &m->rot.f[2];
            ang = func_00388A28(v->v160.f[0] - m->pos.f[0], v->v160.f[1] - m->pos.f[1]);
            func_L01_00445758(yp, ang, v->f134, 0.00126051565f, 0.00126051565f, 0.0174532942f, 0);
            if (func_00388800(&m->pos, &v->v160) <= 0.5f) {
                f32 a;
                f32 b;
                a = func_0037E2A8();
                b = func_0037E250(2.0f, 6.0f);
                qzero(&v->v160);
                v->v160.f[0] = func_00388960(a) * b;
                v->v160.f[1] = func_00388978(a) * b;
                vec_add_ab(&v->v160, &v->v160, &D_001A4BE0_003BD298.pos);
            }
            if (5.5f < func_00388800(&m->pos, &D_001A4BE0_003BD298.pos)) {
                if (m->b43 != 3) func_003BE4F0(m, 3, 0, 10);
                func_L01_00441FB8((u8 *)m, 3, -1);
            }
            break;
        }
        case 5: {
            s32 mode;
            f32 ang;
            f32 *yp;
            Q_3BEAE0 *vp;
            vu0_q *pp;
            u8 *s;
            if (v->f300 && v->f300->state != 0xFE && v->f300->state != 0xFD) {
                yp = &m->rot.f[2];
                ang = func_00388A28(v->f300->pos.f[0] - m->pos.f[0], v->f300->pos.f[1] - m->pos.f[1]);
                func_L01_00445758(yp, ang, v->f304, 0.00872664619f, 0.00872664619f, 0.52359879f, 0);
            }
            if (func_L01_00452EC8((u8 *)m) && v->f140) {
                M_3BEAE0 *p;
                func_L01_00458A70(m, 0.00361111108f, v->f314 * 0.0166666675f, 0.00349065871f, 0.209439531f);
                p = v->f140;
                v->f1D0 = p;
                v->v190.q = p->pos.q;
                v->v180.q = p->pos.q;
                v->v1A0.q = p->pos.q;
                func_L01_003C1620((M_3C1AB8 *)m, 12.0f);
                v->v170.q = m->pos.q;
                m->w78 = 0x80202080;
            }
            mode = func_L01_003C1BA8_003BD298((u8 *)m);
            if (mode == 0) {
                func_L01_003C1AB8((M_3C1AB8 *)m);
                pos0.q = v->f1D0->pos.q;
                if (func_00388800(&v->v1A0, &pos0) > 1.0f ||
                    (v->f140 && D_L01_001DFBC0_003BD298 % 5 == 0 && v->f140->oclass == 0x1AB8)) {
                    v->v180.q = v->f1D0->pos.q;
                    v->v1A0.q = v->f1D0->pos.q;
                    func_L01_003C1620((M_3C1AB8 *)m, 12.0f);
                    v->v170.q = m->pos.q;
                    v->f1C0 = 0;
                }
                pp = &m->pos.q;
                vp = &v->v180;
                if (func_00388800(pp, vp) < 0.75f) {
                    v->v180.q = v->f1D0->pos.q;
                    v->v1A0.q = v->f1D0->pos.q;
                    func_L01_003C1620((M_3C1AB8 *)m, 12.0f);
                    v->v170.q = m->pos.q;
                    v->f1C0 = 0;
                }
                if (func_00388800(pp, &v->v170) > 4.0f) {
                    v->v180.q = v->f1D0->pos.q;
                    v->v1A0.q = v->f1D0->pos.q;
                    func_L01_003C1620((M_3C1AB8 *)m, 12.0f);
                    v->v170.q = m->pos.q;
                    v->f1C0 = 0;
                }
                yp = &m->rot.f[2];
                func_L01_00457590(m, vp, m->rot.f[2]);
                ang = func_00388A28(v->v180.f[0] - m->pos.f[0], v->v180.f[1] - m->pos.f[1]);
                func_L01_00445758(yp, ang, v->f134, 0.00872664619f, 0.00872664619f, 0.52359879f, 0);
            }
            v->v190.q = v->f1D0->pos.q;
            if (mode == 1) {
                if (v->f1CC <= m->pos.f[2] || fabs_asm(m->pos.f[2] - v->f1CC) < 0.5f) {
                    func_L01_00441FB8((u8 *)m, 9, -1);
                } else {
                    func_L01_00441FB8((u8 *)m, 10, -1);
                }
                if (m->b43 != 8) func_003BE4F0(m, 8, 0, 8);
            } else if (mode == 2) {
                if (m->b43 != 5) func_003BE4F0(m, 5, 0, 10);
                func_L01_00441FB8((u8 *)m, 0, -1);
                m->speed = 0.5f;
                yp = &m->rot.f[2];
                ang = func_00388A28(v->v190.f[0] - m->pos.f[0], v->v190.f[1] - m->pos.f[1]);
                func_L01_00445758(yp, ang, v->f134, 0.00872664619f, 0.00872664619f, 0.52359879f, 0);
            }
            if (v->f140) {
                s = func_0037E0B8(v->f140);
                if (v->f140 == 0 || v->f140->state == 0xFE || v->f140->state == 0xFD || (s && *(f32 *)s <= 0.0f)) {
                    func_L01_00441FB8((u8 *)m, 3, -1);
                    if (m->b43 != 3) func_003BE4F0(m, 3, 0, 10);
                }
                func_L01_00457590(m, &v->v190, m->rot.f[2]);
                if (func_00388398(&v->f344) ||
                    (func_00388800(&m->pos, &v->f140->pos) < 2.0f && v->f140 && v->f140->state != 0xFE &&
                     v->f140->state != 0xFD && !(v->f140->flags & 2) && v->f140->oclass != 0x1AE6)) {
                    u8 x;
                    if (v->h15C != -1) D_L01_001E2280[v->h15C] = 0;
                    x = D_L01_002C5640[D_001425C0[87]].unk1;
                    if (x != 0) if (x < 4) {
                        u8 *e = func_L01_00395480(m, v->f308, &m->pos, (u8 *)D_001A4BE0_003BD298.moby + 0xC0, 1, 0);
                        if (e) *(s32 *)(e + 0xB8) = m->wB8;
                    }
                    func_L01_003C2140((u8 *)m);
                }
            } else {
                func_L01_00441FB8((u8 *)m, 3, -1);
                if (m->b43 != 3) func_003BE4F0(m, 3, 0, 10);
            }
            break;
        }
        case 11:
            func_L01_003C1D38((M_3C1EE0 *)m);
            if (fabs_asm(v->v320.f[2] - m->pos.f[2]) > 0.200000003f) {
                func_L01_00445208_003BD298(&m->pos, &v->v320, v->f330, 0.000555555569f, 0.000555555569f, 0.0666666701f);
                v->f68 |= 4;
            } else {
                func_L01_00441FB8((u8 *)m, 5, -1);
                v->f344 = 420;
                func_003BE4F0(m, 3, 0, 0);
                v->f68 |= 1;
            }
            break;
        }
    } else if (v->f13C == 1) {
        switch (m->state) {
        case 16:
            if (func_00388398(&v->f33C) == 0) {
                u32 c;
                s32 r;
                s32 n;
                u8 *e;
                pos0.q = m->pos.q;
                t.q = 0;
                func_003BF6A8(&pos0.q, 0.300000012f);
                c = func_0013D3E0() & 0x2F;
                c |= ((func_0013D3E0() + 0x10) & 0x3F) << 8;
                c |= 0x7F0000;
                c |= 0xFF000000;
                r = func_0013D3E0() % 2;
                n = func_0037E208(20, 40);
                e = func_L01_00467DA8(&pos0, n, func_0037E250(0.349999994f, 0.600000024f), 0.00100000005f, c, 2, r, &t, -0.00124999997f, 0);
                if (e) {
                    e[3] = 0x48;
                    e[2] = D_L01_00221134_003BD298[0x61][func_0037E1D8(4)];
                }
                m->flags |= 0x200;
                m->b23 += 4;
                m->rot.f[2] = func_00389380(m->rot.f[2], func_0037E250(100.0f, 1440.0f) * 0.0174532924f * 0.0166666675f);
            } else {
                m->b23 = 0x80;
                m->flags &= ~0x200;
                func_L01_00441FB8((u8 *)m, 7, -1);
            }
            break;
        case 6: {
            f32 ang;
            f32 *yp;
            m->w98 = 0;
            yp = &m->rot.f[2];
            func_L01_00445208_003BD298(&m->pos, &D_L01_001E2240[v->h15C], &v->f14C, func_0037E250(2.0f, 3.0f) * 0.000277777785f,
                              func_0037E250(1.0f, 2.0f) * 0.000277777785f, func_0037E250(3.5f, 5.0f) * 0.0166666675f);
            ang = func_00388A28(D_001A4BE0_003BD298.pos.f[0] - m->pos.f[0], D_001A4BE0_003BD298.pos.f[1] - m->pos.f[1]);
            func_L01_00445758(yp, ang, v->f304, 0.00872664619f, 0.00872664619f, 0.52359879f, 0);
            if (func_00388800(&m->pos, &D_L01_001E2240[v->h15C]) < 0.100000001f || D_L01_001E22B0 <= 0) {
                func_L01_00441FB8((u8 *)m, 7, -1);
            }
            break;
        }
        case 7: {
            f32 d;
            f32 ang;
            f32 *yp;
            m->w98 = 0;
            if (func_L01_003BD258() || func_L01_003BD218((Moby_003BD218 *)m)) {
                m->flags |= 0x100;
                m->qC0 = D_001A4BE0_003BD298.moby->qC0;
                m->qD0 = D_001A4BE0_003BD298.moby->qD0;
                m->qE0 = D_001A4BE0_003BD298.moby->qE0;
            }
            d = func_L01_0040C018(&m->pos, &D_001A4BE0_003BD298.pos);
            if (100.0f < d) {
                func_L01_00445208_003BD298(&m->pos, &D_L01_001E2240[v->h15C], &v->f14C, 0.00111111114f, 0.00111111114f, 0.166666672f);
            } else if (40.0f < d && d < 100.0f) {
                f32 saved;
                pos0.q = m->pos.q;
                saved = v->f14C;
                func_L01_00445208_003BD298(&pos0, &D_L01_001E2240[v->h15C], &v->f14C, 0.00111111114f, 0.00111111114f, 0.166666672f);
                vec_sub_ba(&t, &pos0, &m->pos);
                func_00388830(&t, &t, 0.200000003f);
                vec_add_ab(&t2, &t, &m->pos);
                if (func_003CE740(&m->pos, &t2, 0, (M_3C1AB8 *)m, 0)) {
                    v->f14C = saved;
                } else {
                    m->pos.q = pos0.q;
                }
            } else {
                f32 saved;
                pos0.q = m->pos.q;
                saved = v->f14C;
                func_L01_00445208_003BD298(&pos0, &D_L01_001E2240[v->h15C], &v->f14C, func_0037E250(0.5f, 1.0f) * 0.000277777785f,
                                  func_0037E250(0.5f, 1.0f) * 0.000277777785f, func_0037E250(3.0f, 6.0f) * 0.0166666675f);
                vec_sub_ba(&t, &pos0, &m->pos);
                func_00388830(&t, &t, 0.200000003f);
                vec_add_ab(&t2, &t, &m->pos);
                if (func_003CE740(&m->pos, &t2, 0, (M_3C1AB8 *)m, 0)) {
                    v->f14C = saved;
                } else {
                    m->pos.q = pos0.q;
                }
            }
            if (!func_L01_003BD258() && !func_L01_003BD218((Moby_003BD218 *)m)) {
                if (v->f300 && v->f300->state != 0xFE && v->f300->state != 0xFD) {
                    yp = &m->rot.f[2];
                    ang = func_00388A28(v->f300->pos.f[0] - m->pos.f[0], v->f300->pos.f[1] - m->pos.f[1]);
                    func_L01_00445758(yp, ang, v->f304, 0.00872664619f, 0.00872664619f, 0.52359879f, 0);
                } else if (func_003887C8(&m->pos, &D_L01_001E2240[v->h15C]) < 0.100000001f) {
                    yp = &m->rot.f[2];
                    vec_add_ab(&pos0, &m->pos, &D_001A4BE0_003BD298.moby->qC0);
                    ang = func_00388A28(pos0.f[0] - m->pos.f[0], pos0.f[1] - m->pos.f[1]);
                    func_L01_00445758(yp, ang, v->f304, 0.00387850963f, 0.00387850963f, 0.232710585f, 0);
                } else {
                    yp = &m->rot.f[2];
                    ang = func_00388A28(((Q_3BEAE0 *)D_L01_001E2240)[v->h15C].f[0] - m->pos.f[0],
                                        ((Q_3BEAE0 *)D_L01_001E2240)[v->h15C].f[1] - m->pos.f[1]);
                    func_L01_00445758(yp, ang, v->f304, 0.00872664619f, 0.00872664619f, 0.52359879f, 0);
                }
            }
            if (D_L01_001E22B0 > 0) break;
            func_L01_004C41E8((u8 *)&m->pos, (u8 *)&pos0);
            func_00388830(&pos0, &pos0, -10.0f);
            vec_add_ab(&t2, &m->pos, &D_001A4BE0_003BD298.moby->qC0);
            func_00388830(&t2, &t2, 5.0f);
            vec_add_ba(&t2, &m->pos, &t2);
            vec_add_ab(&t, &pos0, &t2);
            D_001A4BE0_003BD298.moby->w98 = 0;
            if (func_003CE740(&m->pos, &t, 0, (M_3C1AB8 *)m, 0)) {
                v->q120 = *(vu0_q *)&D_L01_001EAAA0;
            } else {
                v->q120 = D_001A4BE0_003BD298.pos.q;
            }
            D_001A4BE0_003BD298.moby->w98 = D_001A4BE0_003BD298.moby->p24->w10;
            if (func_L01_003BD258() || func_L01_003BD218((Moby_003BD218 *)m)) {
                m->flags &= ~0x100;
            }
            func_L01_00441FB8((u8 *)m, 8, -1);
            D_L01_001E2280[v->h15C] = 0;
            break;
        }
        case 8: {
            f32 a;
            f32 b;
            m->w98 = m->p24->w10;
            if (func_L01_004C7670()) func_L01_004C6EC8(&v->q120, &v->q120);
            a = func_0037E250(1.0f, 2.0f) * 0.000277777785f;
            b = func_0037E250(1.0f, 2.0f) * 0.000277777785f;
            func_L01_00445208_003BD298(&m->pos, &v->q120, &v->f14C, a, b, func_0037E250(3.0f, 4.0f) * 0.0166666675f);
            if (func_003887C8(&m->pos, &v->q120) < 0.100000001f) {
                v->f13C = 0;
                v->f68 |= 1;
                if (D_001A4BE0_003BD298.h368) func_L01_00441FB8((u8 *)m, 12, -1);
                else func_L01_00441FB8((u8 *)m, 3, -1);
                if (m->b43 != 3) func_003BE4F0(m, 3, 0, 0);
            }
            break;
        }
        }
    }
    func_00388398(&v->f144);
    if (v->f144 < 30) {
        u32 c;
        s32 r;
        s32 n;
        u8 *e;
        pos0.q = m->pos.q;
        t.q = 0;
        func_003BF6A8(&pos0.q, 0.300000012f);
        c = func_0013D3E0() & 0x2F;
        c |= ((func_0013D3E0() + 0x10) & 0x3F) << 8;
        c |= 0x7F0000;
        c |= 0xFF000000;
        r = func_0013D3E0() % 2;
        n = func_0037E208(20, 40);
        e = func_L01_00467DA8(&pos0, n, func_0037E250(0.5f, 0.75f), 0.00100000005f, c, 2, r, &t, -0.00124999997f, 0);
        if (e) {
            e[3] = func_0037E1D8(4) ? 0x48 : 0x44;
            e[2] = D_L01_00221134_003BD298[0x61][func_0037E1D8(4)];
        }
        m->flags |= 0x200;
        m->b23 -= 4;
        m->rot.f[2] = func_00389380(m->rot.f[2], func_0037E250(100.0f, 1440.0f) * 0.0174532924f * 0.0166666675f);
        if (v->f144 <= 0) func_L01_003C2068((u8 *)m);
    }
    {
        f32 d = 0.0f;
        if (D_L01_001DFBC0_003BD298 % 60 == 0) {
            d = func_L01_0040C018(&m->pos, &D_001A4BE0_003BD298.pos);
            if (625.0f < d) {
                u8 x;
                if (v->h15C != -1) D_L01_001E2280[v->h15C] = 0;
                x = D_L01_002C5640[D_001425C0[87]].unk1;
                if (x != 0) if (x < 4) {
                    u8 *e = func_L01_00395480(m, v->f308, &m->pos, (u8 *)D_001A4BE0_003BD298.moby + 0xC0, 1, 0);
                    if (e) *(s32 *)(e + 0xB8) = m->wB8;
                }
                func_L01_003C2140((u8 *)m);
            }
            if (func_L01_003F9498(&m->pos, 0, (s32)m, 0.100000001f)) {
                if (func_L01_003BD260(func_003D00C0())) {
                    u8 x;
                    if (v->h15C != -1) D_L01_001E2280[v->h15C] = 0;
                    x = D_L01_002C5640[D_001425C0[87]].unk1;
                    if (x != 0) if (x < 4) {
                        u8 *e = func_L01_00395480(m, v->f308, &m->pos, (u8 *)D_001A4BE0_003BD298.moby + 0xC0, 1, 0);
                        if (e) *(s32 *)(e + 0xB8) = m->wB8;
                    }
                    func_L01_003C2140((u8 *)m);
                }
            }
        }
        if (v->f13C) return;
        if (400.0f < d || 4.0f < fabs_asm(D_001A4BE0_003BD298.pos.f[2] - m->pos.f[2])) {
            if (func_L01_003BD218((Moby_003BD218 *)m)) return;
            if (func_L01_003BD258()) return;
            pos0.q = m->pos.q;
            pos0.f[3] = 0.25f;
            if (func_003894E8(&pos0, 64.0f) > 0) return;
            func_L01_004C41E8((u8 *)D_L01_001E2A40_003BD298, (u8 *)&t);
            func_003886E8(&t, &t, -10.0f);
            vec_add_ba(&t2, D_L01_001E2A40_003BD298, &t);
            if (func_003CE740(D_L01_001E2A40_003BD298, &t2, 16, (M_3C1AB8 *)m, 0)) {
                if (func_L01_003BD260(func_003D00C0())) {
                    func_L01_003C2068((u8 *)m);
                } else {
                    Q_3BEAE0 t3;
                    Q_3BEAE0 t4;
                    t3.q = *(vu0_q *)&D_L01_001EAAA0;
                    func_003886E8(&t4, &D_L01_001E2A40_003BD298[2], -1.0f);
                    vec_add_ab(&m->pos, &t3, &t4);
                }
            }
            if (!func_L01_003BD218((Moby_003BD218 *)m) && !func_L01_003BD258()) {
                if (m->b43 != 2) func_003BE4F0(m, 2, 0, 17);
                func_L01_00441FB8((u8 *)m, 1, -1);
            } else {
                if (m->b43 != 3) func_003BE4F0(m, 3, 0, 10);
                func_L01_00441FB8((u8 *)m, 3, -1);
            }
        }
    }
}
/* localdecomp:end func_L01_003BD298 */
