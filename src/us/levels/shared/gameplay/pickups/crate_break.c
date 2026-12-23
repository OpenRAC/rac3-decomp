/* NTSC-U counterpart of func_L01_0033C520 (src/levels/shared/L01_0033C520.c). */
#include "common.h"

/* localdecomp:start func_L01_0033BE30 */
#include "vu0.h"
typedef struct Obj_33C520 Obj_33C520;
typedef struct Aux_33C520 Aux_33C520;
struct Aux_33C520 {
    u8 pad0[0xD0];
    Obj_33C520 *wd0;
    Obj_33C520 *wd4;
    u8 padd8[4];
    s32 wdc;
    u8 pade0[0x1A];
    u8 bfa;
    u8 padfb[0x25];
    void *w120;
};
struct Obj_33C520 {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 b20;
    u8 pad21[0x13];
    u16 h34;
    u8 pad36[0x32];
    Aux_33C520 *aux;
    u8 pad6C[0x2C];
    s32 w98;
    u8 pad9C[0xE];
    s16 haa;
    u8 padAC[0x10];
    u8 bbc;
    u8 padBD[0x23];
    vu0_v4 fwd;
};
typedef struct {
    u8 pad0[0x234];
    s32 w234;
} Hero_33C520;
typedef struct {
    u8 pad0[0x40];
    s16 h40;
    u8 pad42[0x36];
    s32 w78;
} Cam_33C520;
typedef struct {
    u8 pad0[0x20];
    f32 f20;
    u8 pad24[4];
    s32 w28;
    s32 w2C;
    u8 pad30[0x10];
    f32 f40;
    u8 pad44[4];
    s32 w48;
} Shake_33C520;
extern Hero_33C520 D_001A4BE0;
extern vu0_v4 D_L01_001E2A40_0033BE30;
extern Shake_33C520 D_L01_001E2AC0_0033BE30;
extern Cam_33C520 D_00142660;
extern Obj_33C520 *D_001A71A0[];
extern u16 D_001A8A6C[];
extern s32 D_L01_001DB02C_0033BE30;
extern s32 D_L01_001DFBC0_0033BE30;
extern s32 D_L01_001DFFC0;
extern s32 D_L01_001E1914;
extern s32 D_L01_001E1918;
extern s32 D_L01_001DCFEC;
__asm__(".extern D_L01_001DCFEC, 4");
extern s32 D_L01_001DCFF0;
__asm__(".extern D_L01_001DCFF0, 4");
extern void func_L01_0033BDC8(void *);
extern void func_L01_004A72A8(s32, s32, Obj_33C520 *, s32);
extern s32 func_0039FE80(s32, s32, Obj_33C520 *);
extern s32 func_003BF5E0(void *);
extern u8 *func_L01_00461E08(void *, s32, s32, f32, f32, f32, f32, f32);
extern f32 func_L01_00445110(s32 *, s32, s32);
extern void func_L01_004495F8(Obj_33C520 *, void *, void *, void *);
extern void func_L01_0044ED60(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void func_00388830(void *, void *, f32);
extern void *func_L01_0032FE90(void *pos, s32 notify, s32 w20, s32 w24, s32 w28, s32 w2C, s16 h32, s16 h30,
                        f32 scale, f32 last, f32 f6C, f32 f68,
                        s16 h18, s16 h1C, s16 h1A, s16 h1E, s16 h16, s16 h3C, s32 w64, s32 owner,
                        s32 u0, s32 u1, s32 u2, s32 u3, s32 u4, s32 u5,
                        s32 w58, s32 w5C, s32 w60, s16 h36);
extern u8 *func_L01_00348FF0(s32, void *, void *, f32, s32);
extern void func_L01_00422C60(s32);
extern void func_L01_0044ECE0(s32, s32, s32);
extern void func_L01_00417F60(s32, s32);

void func_L01_0033BE30(Obj_33C520 *m, s32 a1, Obj_33C520 *a2) {
    vu0_v4 pos;
    vu0_v4 dir;
    vu0_v4 spot;
    vu0_v4 aim;
    Aux_33C520 *p;
    Obj_33C520 *q;
    vu0_v4 *pp;
    s32 d;
    s32 k;
    s32 n;
    s32 i;

    p = m->aux;
    func_L01_0033BDC8(m);
    if (abs_asm(D_L01_001DFBC0_0033BE30 - D_L01_001E1914) >= 2) {
        switch (m->haa) {
        case 0x1FA:
            func_L01_004A72A8(0, 0, m, 0x1F4);
            break;
        case 0x1FF:
            func_L01_004A72A8(1, 0, m, 0x1FF);
            break;
        default:
            func_0039FE80(0, 0, m);
            break;
        }
        D_L01_001E1914 = D_L01_001DFBC0_0033BE30;
    }
    if (abs_asm(D_L01_001DFBC0_0033BE30 - D_L01_001E1918) >= 2) {
        D_L01_001E1918 = D_L01_001DFBC0_0033BE30;
    }
    if (p->wd0 != 0) {
        p->wd0->aux->wd4 = p->wd4;
        p->wd0->aux->wdc |= 0x24;
    }
    if (p->wd4 != 0) {
        func_003BF5E0(p->wd4->aux->wd0);
        p->wd4->aux->wd0 = p->wd0;
        p->wd4->aux->wdc |= 0x24;
    }
    q = m;
    pp = &pos;
    do {
        Aux_33C520 *v = q->aux;
        v->wdc |= 0x20;
        q = v->wd0;
    } while (q != 0);
    *(vu0_q *)&pos = *(vu0_q *)&m->pos;
    pos.z += 0.3f;
    func_L01_00461E08(pp, 1, 0x40808080, 0.3f, 1.01f, 1.075f, 0.05f, 50000.0f);
    for (i = 0; i < 5; i++) {
        func_L01_00461E08(&pos, 1, 0x40808080, 0.3f, 1.01f, 1.07f, 0.05f, 50000.0f);
    }
    if (a2 != 0) {
        *(vu0_q *)&dir = *(vu0_q *)&a2->pos;
    } else {
        vec_sub_ab(&dir, &m->pos, &D_001A71A0[0]->pos);
    }
    d = abs_asm(D_L01_001DFBC0_0033BE30 - D_L01_001DCFEC);
    if (d >= 241) {
        D_L01_001DCFEC = D_L01_001DFBC0_0033BE30;
        D_L01_001DCFF0 = 0;
    } else if (D_L01_001DFBC0_0033BE30 != D_L01_001DCFEC) {
        func_L01_00445110(&D_L01_001DCFF0, 0, d >> 2);
        D_L01_001DCFEC = D_L01_001DFBC0_0033BE30;
    }
    if (D_L01_001DFFC0 >= 0xFB && D_L01_001DCFF0 < 5) {
        k = 4;
    } else if (D_L01_001DFFC0 >= 0xC9 && D_L01_001DCFF0 < 10) {
        k = 3;
    } else if (D_L01_001DFFC0 >= 0x97 && D_L01_001DCFF0 < 15) {
        k = 2;
    } else {
        k = 0;
        if (D_L01_001DFFC0 >= 0x65) {
            k = D_L01_001DCFF0 < 20;
        }
    }
    if (k != 0) {
        n = 0;
        D_L01_001DCFF0 = D_L01_001DCFF0 + k;
        switch (m->haa) {
        case 0x1F4:
        case 0x1FF:
            switch (k) {
            case 1:
                n = 1;
                break;
            case 2:
                n = 5;
                break;
            case 3:
            default:
                n = 0x25;
                break;
            }
            break;
        case 0x1F5:
        case 0x200:
            n = (1 << (k - 1)) - 1;
            if (n >= 0x10) {
                n = 15;
            }
            break;
        }
        if (n != 0) {
            qzero(&spot);
            if (p->w120 != 0 && D_L01_001DB02C_0033BE30 == 0) {
                func_L01_004495F8(m, p->w120, &m->pos, &spot);
            }
            func_L01_0044ED60(m, n, &spot, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        }
    }
    m->b20 = 3;
    m->bbc = 15;
    m->h34 |= 1;
    m->w98 = 0;
    if (a1 != 0) {
        p->bfa = 1;
        func_00388830(&spot, &m->fwd, 0.5f);
        vec_add_ab(&spot, &spot, &m->pos);
        func_L01_0032FE90(&spot, 0, 10, 10, 10, 10, 15, 0, 1.0f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 0, 0x1010000, 0,
                          0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    }
    if (m->haa != 0x1F8) {
        return;
    }
    vec_sub_ba(&aim, &D_L01_001E2A40_0033BE30, &spot);
    func_00388830(&aim, &aim, 1.0f);
    if (D_001A4BE0.w234 == 0) {
        D_00142660.w78 = D_00142660.h40;
        D_00142660.h40 = 4;
    }
    func_L01_00348FF0((s32)m, &m->pos, &aim, 5.0f, 1);
    D_L01_001E2AC0_0033BE30.f40 = 0.2f;
    D_L01_001E2AC0_0033BE30.w48 = 90;
    D_L01_001E2AC0_0033BE30.w28 = 60;
    D_001A4BE0.w234 = 1200;
    D_L01_001E2AC0_0033BE30.f20 = 0.3f;
    D_L01_001E2AC0_0033BE30.w2C = 0;
    func_L01_00422C60(1);
    func_L01_0044ECE0(0x121A, -1, 0);
    if (D_001A8A6C[0] == 0) {
        func_L01_00417F60(0x1405, 0x107);
    }
}
/* localdecomp:end func_L01_0033BE30 */
