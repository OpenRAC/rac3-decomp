/* NTSC-U counterpart of func_L10_003B4698 (src/levels/10_zeldrin_starport/L10_003B4350.c). */
#include "common.h"
extern void func_00385B60(s32);
extern void func_L01_004282C0(s32, s32);
extern f32 D_L10_001DECD0;

/* localdecomp:start func_L10_003B2688 */
typedef int Q_3B4698 __attribute__((mode(TI)));

typedef struct C_3B4698 {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[0x30];
    u16 h44;
} C_3B4698;

typedef struct M_3B4698 M_3B4698;
struct M_3B4698 {
    u8 pad0[0x10];
    Q_3B4698 pos;
    u8 state;
    u8 pad21[3];
    C_3B4698 *pclass;
    u8 pad28[8];
    u8 b30;
    u8 b31;
    u8 pad32[2];
    u16 h34;
    u8 pad36[0x2E];
    void (*update)(M_3B4698 *);
    u8 *pvar;
    u8 pad6C[0x29];
    u8 b95;
    u8 pad96[2];
    s32 w98;
    u8 pad9C[0xE];
    s16 oclass;
    u8 padAC[0x44];
    Q_3B4698 rot;
};

typedef struct V_3B4698 {
    s32 w00;
    s32 w04;
    s32 w08;
    s32 w0C;
    s32 w10;
    s16 h14;
    s16 h16;
    s32 w18;
    s32 w1C;
    s32 w20;
    s32 w24;
    s32 w28;
    s32 w2C;
    s32 a30[7];
    s32 w4C;
    s32 a50[5];
    s32 w64;
    s32 w68;
    s32 w6C;
    s32 w70;
    s32 w74;
    s32 w78;
    s32 w7C;
    s32 w80;
    s32 w84;
} V_3B4698;

typedef struct P_3B4698 {
    u8 pad0[0x30];
    Q_3B4698 pos;
    u8 pad40[0x30];
    Q_3B4698 rot;
} P_3B4698;

typedef struct S_3B4698 {
    u8 pad0[0x24];
    s32 w24;
    u8 pad28[0x20];
    s16 h48;
    u8 pad4A[4];
    s16 h4E;
    u8 pad50[0x1C];
    s32 w6C;
    u8 pad70[6];
    s16 h76;
    u8 pad78[0x1C];
    s32 w94;
    s16 h98;
    u8 pad9A[4];
    s16 h9E;
} S_3B4698;

typedef struct H_3B4698 {
    u8 pad0[0x35C];
    M_3B4698 *f35C;
    u8 pad360[0x2260];
    s32 w25C0;
} H_3B4698;

typedef struct G_3B4698 {
    u8 pad0[0x98];
    s32 w98;
    s32 w9C;
} G_3B4698;

extern u8 D_001BBC40[];
extern s32 D_001D545C;
extern u8 D_001426E0[];
extern s32 D_L10_001D6694;
extern s32 D_L10_001E5FB0[];
extern s32 D_L10_001F20C0[];
extern s32 D_L10_002CF870[];
extern s32 D_L10_001E15A0;
extern M_3B4698 *D_L10_001DF31C;
extern M_3B4698 *D_L10_001DF320;
extern P_3B4698 *D_L10_001DF400;
extern S_3B4698 D_001CCFD0;
extern H_3B4698 D_001A4BE0;
extern G_3B4698 D_00142BA0;
extern u8 D_001A4C60[];
extern u8 *D_001D52FC;
extern u32 D_001A8588[];
extern u32 D_001A8594[];
extern s32 D_L10_001E08E0[];
__asm__(".extern D_L10_001DE770, 4");
__asm__(".extern D_L10_001DE774, 4");
__asm__(".extern D_L10_001DE77C, 4");
extern s32 D_L10_001DE770;
extern s32 D_L10_001DE774;
extern s32 D_L10_001DE778;
extern s32 D_L10_001DE77C;
extern f32 D_L10_001DECD0;

extern void func_00399F90(void);
extern void func_L01_004F12C0(void *, void *, s32, s32);
extern void func_L01_004282C0(s32, s32);
extern void func_003BD360(void *);
extern s32 func_L10_004F3048(void);
extern void func_L01_0050DA68(void *, s32, f32);
extern void func_L01_004AD4A0(void);
extern s32 func_L01_004B6C68(void);
extern void func_L01_0049FDB0(void *, void *);
extern void func_L01_0044ECE0(s32, s32, s32);
extern void func_0039C8A8(s32, s32, s32);
extern s32 func_00388398(void *);
extern s32 func_0037E0F0(void *, s32, s32);
extern void func_0039DAE0(s32, s32);
extern void func_0039C710(void);
extern s32 func_L10_00435FE8(s32, s32);
extern void func_L01_0044F2E8(s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00452F40(void *, s32);
extern s32 func_L01_0044F3E0(s32, s32);
extern void func_00385B60(s32);
extern void func_L01_00438430(s32);
extern void func_L01_00417F60(s32, s32);
extern void func_L05_0044D7A0(void *, s32);
extern s32 func_L01_00448E90(void *);
extern void func_L05_00359430(void *, s32);
extern void func_L10_003B6E18(void *, s32);
extern void func_L06_0034EFD8(void *, s32);
extern void *func_003E16B8(void);
extern s32 func_L10_004F47D8(void *, s32);
extern s32 func_003883C8(void *);
extern void func_L01_00441FB8(void *, s32, s32);
extern s32 func_L01_004A72A8(s32, s32, void *, s32);
extern s32 func_L01_00452EC8(void *);
extern void func_0039CBA0(void);
extern s32 func_0013C170(void);
extern void func_L01_004EA040(void);
extern void func_L01_003B05E8(void *);
extern void func_L10_003B3B38(void *);
extern void func_L10_003B25F0(void);
extern void func_L10_003B2340(s32, s32);
extern void func_L10_003B3798(void);

void func_L10_003B2688(M_3B4698 *m) {
    V_3B4698 *v = (V_3B4698 *)m->pvar;
    M_3B4698 *q;
    s32 snd;
    s32 n;
    s32 t;
    void *hud;

    if (D_001BBC40[v->w1C + D_001D545C * 16] & 0x80) {
        D_001426E0[2] = 1;
        func_00399F90();
    }
    if (D_001BBC40[v->w20 + D_001D545C * 16] & 0x80) {
        D_001426E0[0x20] = 1;
        func_00399F90();
        D_001426E0[0x7A] = 1;
        func_00399F90();
    }
    switch (m->state) {
    case 0:
        if ((D_001BBC40[v->w1C + D_001D545C * 16] & 0x80) && !(D_001BBC40[v->w20 + D_001D545C * 16] & 0x80)) {
            func_L01_004F12C0(&D_L10_001DF400[v->w10].pos, &D_L10_001DF400[v->w10].rot, 0, 1);
            if (D_L10_001F20C0[0] != 1) {
                func_L01_004282C0(1, 0);
            }
        }
        m->b95 = 0;
        if (D_001BBC40[v->w20 + D_001D545C * 16] & 0x80) {
            for (q = D_L10_001DF31C; q < D_L10_001DF320; q++) {
                if (q->oclass == 0x1C47) {
                    func_003BD360(q);
                }
            }
        }
        m->b30 = 0xFF;
        m->state = 1;
        break;
    case 1:
        if (D_L10_001F20C0[0] == 1) {
            if (D_L10_001D6694 == 2) {
                D_L10_001DF31C[v->w28].h34 |= 2;
                if (D_L10_001E5FB0[0] == 2) {
                    M_3B4698 *a = &D_L10_001DF31C[v->w28];
                    u8 *av;
                    a->b31 = 1;
                    a->h34 &= ~1;
                    av = a->pvar;
                    *(Q_3B4698 *)((u8 *)a + 0x10) = *(Q_3B4698 *)(av + 0x70);
                    *(Q_3B4698 *)((u8 *)a + 0xF0) = *(Q_3B4698 *)(av + 0x80);
                    func_L01_004F12C0(&D_L10_001DF400[v->w10].pos, &D_L10_001DF400[v->w10].rot, 0x74, 1);
                } else {
                    D_L10_001DF31C[v->w28].h34 |= 1;
                    D_L10_001DF31C[v->w28].b31 = 0;
                    D_L10_001DF31C[v->w28].h34 &= ~2;
                }
            } else {
                if (D_001A4BE0.f35C == &D_L10_001DF31C[v->w28]) {
                    if (func_L10_004F3048() != 0x74 && !(D_001BBC40[v->w1C + D_001D545C * 16] & 0x80)) {
                        func_L01_0050DA68(&D_L10_001DF31C[v->w28].pos, 0, 1.5707964f);
                    }
                }
                D_L10_001DF31C[v->w28].h34 &= ~1;
                D_L10_001DF31C[v->w28].b31 = 1;
            }
            if (D_L10_001D6694 == 6) {
                if ((D_001BBC40[v->w1C + D_001D545C * 16] & 0x80) && !(D_001BBC40[v->w20 + D_001D545C * 16] & 0x80)) {
                    func_L01_004AD4A0();
                }
            }
        }
        if (func_L01_004B6C68() == 0 && D_L10_001D6694 != 6) {
            if (D_L10_001DECD0 <= 0.01f) {
                if (D_L10_001E15A0 == 1) {
                    func_L01_0049FDB0(&D_L10_001DF400[v->w04].pos, &D_L10_001DF400[v->w04].rot);
                    func_L01_0044ECE0(0x25A, 0x5A, 0);
                } else if (D_L10_001E15A0 == 2) {
                    func_L01_0049FDB0(&D_L10_001DF400[v->w84].pos, &D_L10_001DF400[v->w84].rot);
                    func_L01_0044ECE0(0x25A, 0x5A, 0);
                }
                D_L10_001E15A0 = 0;
            }
            if (D_L10_001F20C0[0] == 0) {
                if (D_001CCFD0.h48 != v->w74) {
                    D_001CCFD0.h4E = 5;
                    func_0039C8A8(v->w74, 1, 0x400);
                }
            } else if (D_L10_001F20C0[0] == 1) {
                if (D_001BBC40[v->w1C + D_001D545C * 16] & 0x80) {
                    if (D_001CCFD0.h48 != v->w7C) {
                        D_001CCFD0.h4E = 5;
                        func_0039C8A8(v->w7C, 0, 0x400);
                    }
                } else {
                    if (D_001CCFD0.h48 != v->w78) {
                        D_001CCFD0.h4E = 5;
                        func_0039C8A8(v->w78, 1, 0x400);
                    }
                }
            }
            func_00388398(&D_L10_001DE774);
            if (m->b95 == 0) {
                if (D_001CCFD0.w6C == 0 && D_001CCFD0.w24 == -1 && D_001CCFD0.w94 == 0) {
                    snd = -1;
                    if (!(D_001BBC40[v->w80 + D_001D545C * 16] & 0x80)) {
                        if (func_0037E0F0(D_001A4C60, v->w6C, 0)) {
                            snd = v->w64;
                            v->w6C = -1;
                        } else if (func_0037E0F0(D_001A4C60, v->w70, 0)) {
                            snd = v->w68;
                            v->w70 = -1;
                        }
                    }
                    if (snd == -1 && D_L10_001DE774 == 0 && D_L10_001F20C0[0] == 0) {
                        if (D_L10_001DE77C < 8) {
                            if (D_L10_001DE77C == 0) {
                                snd = v->w4C;
                            } else {
                                snd = v->a30[D_L10_001DE77C - 1];
                            }
                        } else {
                            snd = v->a50[D_L10_001DE77C - 8];
                        }
                        if (++D_L10_001DE77C >= 13) {
                            D_L10_001DE77C = 0;
                        }
                        D_L10_001DE774 = D_L10_001DE770;
                    }
                    if (snd != -1) {
                        func_0039DAE0((snd & 0x3FFF) + 2000, 0);
                        m->b95 = 1;
                    }
                }
            } else if (m->b95 == 1) {
                if (D_001CCFD0.h76 == 0 && D_001CCFD0.h9E == 3 && D_001CCFD0.h98 < 7000) {
                    func_0039C710();
                    m->b95 = 0;
                }
            }
            if (!(D_001BBC40[v->w1C + D_001D545C * 16] & 0x80)) {
                if (func_L10_00435FE8(D_001A4BE0.w25C0, v->w00)) {
                    if (D_00142BA0.w98 & 0x4000000) {
                        func_L01_0044F2E8(0, 4, 0x855, 1, 0, 0, 0);
                        if (*(s32 *)(D_001D52FC + 0x1A4) & 0x10) {
                            if (D_L10_002CF870[0] == 4) {
                                if (D_00142BA0.w9C >= 0) {
                                    func_L10_003B25F0();
                                    {
                                        M_3B4698 *o = &D_L10_001DF31C[v->w18];
                                        func_L01_00452F40(o, 1);
                                        o->b30 = 0xFF;
                                        o->h34 &= ~2;
                                        o->update(o);
                                    }
                                } else {
                                    func_L01_004F12C0(&D_L10_001DF400[v->w04].pos, &D_L10_001DF400[v->w04].rot, 0, 1);
                                    func_L01_0044F3E0(0, 4);
                                    if (D_L10_001F20C0[0] != 1) {
                                        func_00385B60(10);
                                        D_L10_001DECD0 = 1.0f;
                                        func_L01_004282C0(1, 0);
                                        D_L10_001E15A0 = 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (func_L10_00435FE8(D_001A4BE0.w25C0, v->w08)) {
                if (D_001BBC40[v->w1C + D_001D545C * 16] & 0x80) {
                    D_001426E0[0x20] = 1;
                    func_00399F90();
                    D_001426E0[0x7A] = 1;
                    func_00399F90();
                    func_L01_00438430(v->w20);
                    func_L10_003B25F0();
                    {
                        M_3B4698 *o = &D_L10_001DF31C[v->w2C];
                        func_L01_00452F40(o, 1);
                        o->b30 = 0xFF;
                        o->h34 &= ~2;
                        o->update(o);
                    }
                } else {
                    func_L01_0044F2E8(0, 4, 0x855, 1, 0, 0, 0);
                    if (*(s32 *)(D_001D52FC + 0x1A4) & 0x10) {
                        if (D_L10_002CF870[0] == 4) {
                            func_L01_004F12C0(&D_L10_001DF400[v->w0C].pos, &D_L10_001DF400[v->w0C].rot, 0, 1);
                            func_L01_0044F3E0(0, 4);
                            if (D_L10_001F20C0[0] != 0) {
                                func_00385B60(10);
                                D_L10_001DECD0 = 1.0f;
                                func_L01_004282C0(0, 0);
                                D_L10_001E15A0 = 2;
                            }
                        }
                    }
                }
            }
            if (!(D_001BBC40[v->w1C + D_001D545C * 16] & 0x80)) {
                break;
            }
            if (D_001BBC40[v->w20 + D_001D545C * 16] & 0x80) {
                break;
            }
            if (v->h16 == 0) {
                if (!(D_001A8588[0] & (1 << D_001D545C))) {
                    func_L01_00417F60(0xCF7, 0x9E);
                }
                v->h16 = (f32)v->h14 * 60.0f;
                func_L05_0044D7A0(&D_L10_001DF31C[v->w24], 0x1647);
                {
                    M_3B4698 *r = &D_L10_001DF31C[v->w28];
                    u8 *rv;
                    v->w24 = -1;
                    rv = r->pvar;
                    rv[0x9F] = 1;
                    *(Q_3B4698 *)((u8 *)r + 0x10) = D_L10_001DF400[*(s32 *)(rv + 0x90)].pos;
                    *(Q_3B4698 *)((u8 *)r + 0xF0) = D_L10_001DF400[*(s32 *)(rv + 0x90)].rot;
                    r->state = 5;
                    *(s32 *)(rv + 8) = 0;
                }
                for (q = D_L10_001DF31C; q < D_L10_001DF320; q++) {
                    if (q->oclass == 0x1625 && func_L01_00448E90(&q->pos)) {
                        u8 *pa = q->pvar;
                        if (*(s32 *)(pa + 0x3C8)) {
                            *(s32 *)(pa + 0x3C8) = 0;
                            q->h34 &= ~2;
                            q->h34 &= ~4;
                            if (*(s32 *)(pa + 0x3A4) == -1) {
                                q->h34 &= ~0x41;
                                q->h34 |= q->pclass->h44 & 0x1000;
                                q->w98 = q->pclass->w10;
                                (*(M_3B4698 **)(pa + 0x3EC))->h34 &= ~0x41;
                                (*(M_3B4698 **)(pa + 0x3EC))->h34 |= (*(M_3B4698 **)(pa + 0x3EC))->pclass->h44 & 0x1000;
                                (*(M_3B4698 **)(pa + 0x3EC))->w98 = (*(M_3B4698 **)(pa + 0x3EC))->pclass->w10;
                                (*(M_3B4698 **)(pa + 0x3EC))->h34 &= ~2;
                                (*(M_3B4698 **)(pa + 0x3EC))->h34 &= ~4;
                            }
                        } else if (m && m->state != 0xFE && m->state != 0xFD) {
                            func_L05_00359430(q, 1);
                            func_003BD360(q);
                        }
                    } else if (q->oclass == 0x1612 && func_L01_00448E90(&q->pos)) {
                        u8 *pb = q->pvar;
                        if (*(s32 *)(pb + 0x33C)) {
                            *(s32 *)(pb + 0x33C) = 0;
                            q->state = 1;
                            q->b95 = 0;
                            q->h34 &= ~0x41;
                            q->h34 |= q->pclass->h44 & 0x1000;
                            q->w98 = q->pclass->w10;
                            (*(M_3B4698 **)(pb + 0x2DC))->h34 &= ~0x41;
                            (*(M_3B4698 **)(pb + 0x2DC))->h34 |= (*(M_3B4698 **)(pb + 0x2DC))->pclass->h44 & 0x1000;
                            (*(M_3B4698 **)(pb + 0x2DC))->w98 = (*(M_3B4698 **)(pb + 0x2DC))->pclass->w10;
                        } else if (m && m->state != 0xFE && m->state != 0xFD) {
                            func_L10_003B6E18(q, 1);
                            func_003BD360(q);
                        }
                    } else if (q->oclass == 0x1619 && func_L01_00448E90(&q->pos)) {
                        u8 *pc = q->pvar;
                        if (*(s32 *)(pc + 0x958)) {
                            *(s32 *)(pc + 0x958) = 0;
                            q->state = 1;
                            q->b95 = 0;
                            q->h34 &= ~0x41;
                            q->h34 |= q->pclass->h44 & 0x1000;
                            q->w98 = q->pclass->w10;
                        } else if (m && m->state != 0xFE && m->state != 0xFD) {
                            func_L06_0034EFD8(q, 1);
                            func_003BD360(q);
                        }
                    } else if (q->oclass == 0xB && func_L01_00448E90(&q->pos)) {
                        if (*(void **)(q->pvar + 0xC)) {
                            func_003BD360(*(void **)(q->pvar + 0xC));
                        }
                        func_003BD360(q);
                    }
                }
            }
            D_L10_001DE778 = v->h16;
            if (D_L10_001E08E0[1] != 0) {
                hud = D_L10_001E08E0;
            } else {
                hud = func_003E16B8();
            }
            func_L10_004F47D8(hud, (s32)func_L10_003B3798);
            if (func_003883C8(&v->h16)) {
                func_L01_00441FB8(m, 2, -1);
                break;
            }
            t = v->h16;
            n = (t + 1) / 60;
            if (t / 60 != n) {
                switch (n) {
                case 10:
                    if (!(D_001A8594[0] & (1 << D_001D545C))) {
                        func_L01_00417F60(0xCF8, 0x9F);
                    }
                case 6:
                case 7:
                case 8:
                case 9:
                case 20:
                case 30:
                case 40:
                case 50:
                    func_L01_004A72A8(2, 0x110, m, 0x1C88);
                    break;
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    func_L01_004A72A8(7 - n, 0x110, m, 0x1C88);
                    break;
                }
            }
        } else if (D_L10_001D6694 == 2) {
            switch (D_L10_001E5FB0[0]) {
            case 5:
                func_L01_003B05E8(m);
                break;
            case 6:
                func_L10_003B3B38(m);
                break;
            }
        }
        break;
    case 2:
        if (func_L01_00452EC8(m)) {
            for (q = D_L10_001DF31C; q < D_L10_001DF320; q++) {
                if (q->oclass == 0x1C88) {
                    func_L01_00452F40(q, 1);
                }
            }
            func_0039CBA0();
            func_0013C170();
            func_L10_003B2340(15, 120);
            func_L01_004EA040();
        }
        break;
    }
}
/* localdecomp:end func_L10_003B2688 */
