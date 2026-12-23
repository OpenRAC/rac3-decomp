/* NTSC-U counterpart of func_L31_0034BF90 (src/levels/shared/L31_0034BB58.c). */
#include "common.h"
extern void func_L30_0034BC88(s32, u8 *, s32, s32, s32, s32, float, float);
#include "vu0.h"
extern void func_00388830(void *, void *, f32);


/* localdecomp:start func_L31_0034B368 */
#include "vu0.h"

typedef struct {
    f32 pos[4];
    u8 pad10[0x10];
    u8 state;
    u8 pad21[0x3];
    struct Cls_0034BF90 *cls;
    u8 pad28[0x4];
    f32 f2C;
    u8 pad30[0x13];
    u8 b43;
    u8 pad44[0x1C];
    u8 flags;
    u8 pad61[0x7];
    struct Vars_0034BF90 *vars;
    u8 pad6C[0x3C];
    u8 bA8;
    u8 padA9[0x17];
    u8 c0[0x30];
    u8 f0[0x10];
} Moby_0034BF90;

typedef struct Cls_0034BF90 {
    u8 pad0[0x24];
    f32 f24;
} Cls_0034BF90;

typedef struct {
    u8 pad0[0x20];
    Moby_0034BF90 *moby;
    u8 pad24[0x8];
    f32 f2C;
} Hit_0034BF90;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x89];
    s16 oClass;
} Other_0034BF90;

typedef struct Vars_0034BF90 {
    u8 pad0[0x30];
    f32 f30;
    s16 h34;
    u8 pad36[0xE];
    u8 b44;
    u8 pad45[0x2B];
    u8 w70[0x7];
    u8 b77;
    u8 pad78[0x60];
    s32 wD8;
    u8 padDC[0x34];
    u8 w110[0xC];
    s32 w11C;
    u8 pad120[0x20];
    u8 w140[0x10];
    Other_0034BF90 *w150;
    s32 w154;
} Vars_0034BF90;

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_0034BF90;

extern u8 D_001A4C60[];
extern s32 D_L31_001DD1F0_0034B368;
__asm__(".extern D_L31_001DD1F0_0034B368, 4");
extern f32 D_L31_001DD254_0034B368;
__asm__(".extern D_L31_001DD254_0034B368, 4");
extern s32 D_L31_001DD298_0034B368;
__asm__(".extern D_L31_001DD298_0034B368, 4");
extern f32 D_L31_001DD2DC;
__asm__(".extern D_L31_001DD2DC, 4");
extern V4_0034BF90 D_L31_001E1340 __attribute__((section(".sdata")));
extern f32 D_L31_001E1570;
extern f32 D_L31_001E1574;
extern f32 D_L31_001E1578;
extern f32 D_L31_001E157C;
extern f32 D_L31_001E1580;
extern f32 D_L31_001E1584;

extern Hit_0034BF90 *func_L01_00444358(void *, s32, s32);
extern void func_L01_004479A8(void *, void *);
extern s32 func_L01_004A72A8(s32, s32, s32, s32);
extern void func_003BF4F8(void *, void *);
extern void func_L01_004D1FB0(void *, void *);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_003BDA38(void *, s32, void *);
extern int func_L30_0034C9F8_0034B368(void *, float);
extern f32 func_003887C8(void *, void *);
extern s32 func_00388398(void *);
extern void func_00388830(void *, void *, f32);
extern void func_L31_00346DD8(void *, void *, void *, f32, f32, f32, f32, f32, f32, f32, s32);
extern void func_00388BD0(void *, void *);
extern void func_L31_0040FFB0(void *);
extern s32 func_L01_00441FB8(void *, s32, s32);

void func_L31_0034B368(Moby_0034BF90 *m) {
    Vars_0034BF90 *v = m->vars;
    Hit_0034BF90 *hit;
    V4_0034BF90 a;
    V4_0034BF90 b;
    V4_0034BF90 dir;
    V4_0034BF90 pos;
    s32 i;
    u8 st;

    hit = func_L01_00444358(m, 0x10000, 0);
    func_L01_004479A8(m, v->w70);
    if (hit != 0) {
        if (0.0f < hit->f2C && m->state != 0x42 && hit->moby != 0) {
            s16 c = ((Other_0034BF90 *)hit->moby)->oClass;
            if ((c == 0x1363 || c == 0x1EF9 || c == 0x15C6) && v->wD8 == 0) {
                v->f30 -= hit->f2C;
                if (!(v->f30 <= 0.0f)) {
                    func_L01_004A72A8(2, 0, hit->moby ? (s32)hit->moby : (s32)m, 0x165E);
                    v->b77 = 0xFF;
                    func_003BF4F8(m, v->w70);
                    v->wD8 = D_L31_001DD298_0034B368;
                    func_L01_004D1FB0(m, hit);
                    if (m->b43 != 1) {
                        func_003BE4F0(m, 1, 0, (D_L31_001DD1F0_0034B368));
                    }
                }
            }
        }
        m->bA8 = 0xFF;
    }
    func_003BDA38(m, 0, &a);
    if (func_L30_0034C9F8_0034B368(&a, 1.5f)) {
        v->w11C = 1;
    } else {
        if (v->w11C != 0) {
            u8 *hero = D_001A4C60;
            if (func_003887C8(&a, hero) < 30.0f) {
                func_L01_004A72A8(6, 0, *(s32 *)(hero + 0x2540), 0x165E);
            }
        }
        v->w11C = 0;
    }
    func_003BDA38(m, 0x1E, &b);
    st = m->state;
    if (st != 0x42 && st != 4 && st != 0xFE && st != 0xFD && v->f30 <= 0.0f) {
        if (func_L30_0034C9F8_0034B368(&a, 1.5f) && func_L30_0034C9F8_0034B368(&b, 1.5f)) {
            func_L01_00441FB8(m, 4, -1);
        }
    }
    func_00388398(&v->wD8);
    func_00388398(v->w110);
    st = m->state;
    if (st != 0x42 && st != 4 && st != 1 && st != 5 && st != 6 && st != 0xFD && st != 0xFE && v->wD8 == 0) {
        for (i = 0; i < 0x1F; i++) {
            func_003BDA38(m, i, &pos);
            vec_sub_ba(&dir, D_001A4C60, &pos);
            func_00388830(&dir, &dir, 1.0f);
            func_L30_0034BC88((s32)m, (u8 *)&dir, 1, -1, (s32)&pos, 0, (f32)v->b44,
                              D_L31_001DD254_0034B368 * m->f2C / m->cls->f24);
        }
    }
    if (v->w150 != 0) {
        if ((u8)(v->w150->state + 3) < 2) {
            v->w150 = 0;
        } else {
            func_L31_00346DD8(v->w150, (u8 *)v->w150 + 0x10, v->w140, -0.0095f, 0.5f, 0.07f, 0.05f, 0.05f, 0.08f, 0.0f, 0);
        }
    }
    if (m->flags & 2) {
        st = m->state;
        if (st == 4 || st == 0x42) {
            if (m->b43 != 1) {
                func_003BE4F0(m, 1, 0, (D_L31_001DD1F0_0034B368));
            }
        } else if (m->b43 != 0) {
            func_003BE4F0(m, 0, 0, (D_L31_001DD1F0_0034B368));
        }
    }
    if (v->w154 == 0 && (st = m->state) != 0x42 && st != 4 && st != 0 && st != 5 && st != 6) {
        s32 third = v->h34 / 3;
        D_L31_001E1574 = third;
        D_L31_001E157C = third;
        D_L31_001E1584 = (f32)v->h34 - D_L31_001E1574 - D_L31_001E157C;
        D_L31_001E1570 = v->f30 - D_L31_001E1574 - D_L31_001E1584;
        if (D_L31_001E1570 < 0.0f) {
            D_L31_001E1570 = 0.0f;
        }
        D_L31_001E1578 = v->f30 - D_L31_001E1584;
        if (D_L31_001E1578 > D_L31_001E157C) {
            D_L31_001E1578 = D_L31_001E157C;
        } else if (D_L31_001E1578 < 0.0f) {
            D_L31_001E1578 = 0.0f;
        }
        D_L31_001E1580 = v->f30;
        if (D_L31_001E1580 > D_L31_001E1584) {
            D_L31_001E1580 = D_L31_001E1584;
        } else if (D_L31_001E1580 < 0.0f) {
            D_L31_001E1580 = 0.0f;
        }
    } else if (v->w154 == 0) {
        D_L31_001E1574 = 0.0f;
    }
    m->pos[0] = D_L31_001E1340.x * 1024.0f;
    m->pos[1] = D_L31_001E1340.y * 1024.0f;
    m->pos[2] = D_L31_001E1340.z * 1024.0f;
    m->pos[3] = D_L31_001DD2DC * 1024.0f;
    func_00388BD0(m->c0, m->f0);
    func_L31_0040FFB0(m);
}
/* localdecomp:end func_L31_0034B368 */
