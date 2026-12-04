#include "common.h"
#include "structs/tyhrranosis_path.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L09_003B8580 */
#include "vu0.h"


typedef struct Vec_T {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec_T;

typedef union PathEnt_T {
    s32 n;
    Vec_T v;
} PathEnt_T;

typedef struct I2_T {
    s32 a;
    s32 b;
} I2_T;

typedef union VI_T {
    Vec_T v;
    I2_T i;
} VI_T;

typedef struct Moby_T Moby_T;
typedef struct Pv_T Pv_T;

typedef struct Cls_T {
    u8 pad0[0x10];
    s32 i010;
    u8 pad14[0x44 - 0x14];
    u16 H044;
} Cls_T;

struct Moby_T {
    u8 pad0[8];
    f32 f008;
    u8 padC[4];
    Vec_T pos;
    u8 b020;
    u8 pad21[2];
    u8 b023;
    Cls_T *cls;
    u8 pad28[0x34 - 0x28];
    u16 H034;
    u8 pad36[0x42 - 0x36];
    u8 b042;
    u8 b043;
    u8 pad44[0x48 - 0x44];
    f32 f048;
    u8 pad4C[0x60 - 0x4C];
    u8 b060;
    u8 pad61[0x68 - 0x61];
    Pv_T *pv;
    u8 pad6C[0x94 - 0x6C];
    u8 b094;
    u8 b095;
    u8 pad96[2];
    s32 i098;
    u8 pad9C[0xBC - 0x9C];
    u8 bBC;
    u8 padBD;
    u8 bBE;
    u8 padBF;
    u8 padC0[0xD0 - 0xC0];
    Vec_T vD0;
    u8 padE0[0x10];
    Vec_T vF0;
};

struct Pv_T {
    u8 pad0[0x30 - 0x0];
    /* 0x030 */ f32 f030;
    u8 pad34[0xD0 - 0x34];
    u8 x0D0[1];
    u8 padD1[0x12C - 0xD1];
    /* 0x12C */ f32 f12C;
    u8 pad130[0x1B4 - 0x130];
    /* 0x1B4 */ f32 f1B4;
    u8 pad1B8[0x1C4 - 0x1B8];
    /* 0x1C4 */ f32 f1C4;
    /* 0x1C8 */ s32 i1C8;
    u8 pad1CC[0x254 - 0x1CC];
    /* 0x254 */ PathEnt_T * P254;
    /* 0x258 */ s16 h258;
    /* 0x25A */ s16 h25A;
    /* 0x25C */ f32 f25C;
    u8 pad260[0xBE8 - 0x260];
    /* 0xBE8 */ f32 fBE8;
    u8 padBEC[0xC30 - 0xBEC];
    /* 0xC30 */ f32 fC30;
    u8 padC34[0xC50 - 0xC34];
    u8 xC50[1];
    u8 padC51[0xC80 - 0xC51];
    u8 xC80[1];
    u8 padC81[0xC98 - 0xC81];
    /* 0xC98 */ s32 iC98;
    u8 xC9C[1];
    u8 padC9D[0xCC8 - 0xC9D];
    /* 0xCC8 */ f32 fCC8;
    /* 0xCCC */ f32 fCCC;
    /* 0xCD0 */ s32 iCD0;
    /* 0xCD4 */ s32 iCD4;
    u8 xCD8[1];
    u8 padCD9[0xCDC - 0xCD9];
    /* 0xCDC */ f32 fCDC;
    /* 0xCE0 */ s32 iCE0;
    /* 0xCE4 */ s32 iCE4;
    /* 0xCE8 */ s32 iCE8;
    /* 0xCEC */ s32 iCEC;
    /* 0xCF0 */ s32 iCF0;
    /* 0xCF4 */ s32 iCF4;
    /* 0xCF8 */ s32 iCF8;
    /* 0xCFC */ s32 iCFC;
    /* 0xD00 */ s32 iD00;
    /* 0xD04 */ s32 iD04;
    /* 0xD08 */ s32 iD08;
    /* 0xD0C */ s32 iD0C;
    /* 0xD10 */ s32 iD10;
    /* 0xD14 */ s32 iD14;
    /* 0xD18 */ s32 iD18;
    /* 0xD1C */ s32 iD1C;
    /* 0xD20 */ s32 iD20;
    u8 padD24[0xD28 - 0xD24];
    /* 0xD28 */ s32 iD28;
    /* 0xD2C */ s8 cD2C;
    /* 0xD2D */ u8 bD2D;
    /* 0xD2E */ u8 bD2E;
    /* 0xD2F */ s8 cD2F;
    /* 0xD30 */ s16 hD30;
    u8 padD32[0xD34 - 0xD32];
    /* 0xD34 */ s16 hD34;
    /* 0xD36 */ s16 hD36;
    /* 0xD38 */ s16 hD38;
    u8 padD3A[0xD3C - 0xD3A];
    /* 0xD3C */ f32 fD3C;
    /* 0xD40 */ u8 bD40;
    /* 0xD41 */ u8 bD41;
    /* 0xD42 */ u8 bD42;
    u8 padD43[0xD4C - 0xD43];
    /* 0xD4C */ f32 fD4C;
    /* 0xD50 */ s32 iD50;
    /* 0xD54 */ s32 iD54;
    u8 padD58[0xD5A - 0xD58];
    /* 0xD5A */ s16 hD5A;
    u8 padD5C[0xD60 - 0xD5C];
    /* 0xD60 */ Vec_T vD60;
};

typedef struct Hero_T {
    u8 pad0[0x80];
    f32 f080;
    f32 f084;
    u8 pad88[0x238 - 0x88];
    s32 i238;
    u8 pad23C[0x25C4 - 0x23C];
    s32 i25C4;
    u8 pad25C8[0x2850 - 0x25C8];
    s32 i2850;
} Hero_T;

typedef struct Rec80_T {
    u8 pad0[0x30];
    Vec_T v30;
    u8 pad40[0x30];
    Vec_T v70;
} Rec80_T;

typedef struct Ctl_T {
    u8 pad0[0x144];
    Moby_T *m144;
    s32 i148;
} Ctl_T;

typedef struct Snd_T {
    u8 pad0[0x1034];
    u32 i1034;
    u8 pad1038[0x1040 - 0x1038];
    u32 i1040;
    u8 pad1044[0x104C - 0x1044];
    u32 i104C;
    u8 pad1050[0x12480 - 0x1050];
    u16 H12480;
    u8 pad12482[0x1248C - 0x12482];
    u16 H1248C;
    u8 pad1248E[0x12498 - 0x1248E];
    u16 H12498;
} Snd_T;

typedef struct Ptr_T {
    u8 pad0[0xAA];
    s16 hAA;
} Ptr_T;

extern u8 D_001A4BE0[];
extern u8 D_001A4C60[];
extern Snd_T D_001A7E18;
extern s32 D_00142660[];
extern u8 D_001426E0[];
extern s32 D_00142C38[];
extern Ptr_T *D_001A73E8[];
extern s32 D_001A4E18[];
extern s32 D_001D545C;
extern u8 *D_L09_001E009C;
extern s32 D_L09_001E00D8;
extern Rec80_T *D_L09_001E0180;
extern u8 D_L09_001E2B80[];
__asm__(".extern D_L09_001E2B80, 16");
extern u16 *D_L09_0021CDA0[];
extern s32 *D_L09_0021E640[];
__asm__(".extern D_L09_0021E640, 16");
extern u8 D_L09_002BB230[];
extern u8 D_L09_002BB280[];
extern Vec_T D_L09_001D66B0 __attribute__((section(".sdata")));
extern s32 D_L09_001DE748[];
extern s32 D_L09_001DE750[];
extern Vec_T D_L09_001DE6A0 __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE6A0, 8");
extern Vec_T D_L09_001DE6B0 __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE6B0, 8");
extern Vec_T D_L09_001DE6D0 __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE6D0, 8");
extern f32 D_L09_001DE6E0;
__asm__(".extern D_L09_001DE6E0, 4");
extern f32 D_L09_001DE6E4;
__asm__(".extern D_L09_001DE6E4, 4");
extern f32 D_L09_001DE6E8;
__asm__(".extern D_L09_001DE6E8, 4");
extern f32 D_L09_001DE6EC;
__asm__(".extern D_L09_001DE6EC, 4");

extern s32 func_00382380(void *, s32, s32);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern f32 func_00382538(void);
extern s32 func_0038CB00(void *);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern void func_0039EF28(void);
extern void func_003A4F28(s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003C2880(void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_003C3FC0(void *, void *);
extern void func_003C4098(void *, void *, void *, f32);
extern void func_003C7C38(void *);
extern void func_L01_003EB438(s32, void *, void *, s32, s32, s32);
extern void func_L01_003EC9E0(s32);
extern s32 func_L01_003ECA10(s32);
extern void func_L01_0041A5B0(s32, s32);
extern f32 func_L01_004395E0(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00445170(void *, s32);
extern void func_L01_00445188(u8 *, u8);
extern f32 func_L01_00448890(void *, f32, void *, f32, f32, f32, s32);
extern s32 func_L01_0044E1B8(void *, f32);
extern s32 func_L01_00454370(void *, void *);
extern s32 func_L01_004561B8(void *);
extern s32 func_L01_004561E0(void *);
extern s32 func_L01_00456208(void *);
extern s32 func_L01_00456500(void *, s32);
extern s32 func_L01_0045A748(void *, void *);
extern void func_L01_0045A9F0(void *);
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern s32 func_L01_0045BE38(void *, void *);
extern void func_L01_0045C150(void *, void *, s32, s32);
extern void func_L01_004AA760(s32, void *);
extern void func_L01_004AA7E8(void *, s32);
extern void func_L01_004F50C8(void *, void *, s32, s32);
extern void func_L01_00511A40(void *, s32, f32);
extern void func_L01_00511AE8(void);
extern void func_L02_003A0200(void *);
extern void func_L02_003A02D8(u8 *a0, s32 a1);
extern void func_L02_003C5DC0(s32);
extern s32 func_L08_003D0D08(s32);
extern s32 func_L09_003BBF10(u8 *);
extern void func_L09_003BC288(u8 *);
extern void func_L09_003BC450(u8 *, s32, s32, s32, s32);
extern s32 func_L09_003BD860(void *);
extern void func_L09_003BDB90(void *, void *, s32, void *);
extern void func_L09_003BDED0(void *);
extern void func_L09_003BE168(void *);
extern void func_L09_003BE228(void *);
extern s32 func_L09_003BE330(void *, void *);
extern s32 func_L09_003BE450(void *);
extern void func_L09_003BE5D0(void *, s32, s32, s32, s32);
extern void func_L09_003BE910(void *, s32, s32);
extern s32 func_L09_003BEB30(void *, void *, s32, void *);
extern void func_L09_003BEC20(void *, void *, s32, void *, s32);
extern s32 func_L09_003BED10(void *);
extern s32 func_L09_003BF038(void *, void *, s32, void *, s32);
extern void func_L09_003BF0E0(void *, void *, s32, void *, void *, void *, s32);
extern void func_L09_003BF3E0(void *);
extern void func_L09_003BF5F0(void *);
extern void func_L09_003BF890(void *);
extern s32 func_L09_003BF9B8(void *);
extern void func_L09_003BFA48(void *);
extern void func_L09_003BFC90(void *, s32, f32, f32);
extern s32 func_L09_003CD998(void *, s32);
extern s32 func_L09_003CD9F0(void *);
extern void func_L09_003CDA30(void *);
extern void func_L09_00403E40(s32, s32);

void func_L09_003B8580(Moby_T *s) {
    VI_T a;
    VI_T b;
    VI_T c;
    VI_T d;
    VI_T e;
    VI_T f;
    VI_T g;
    Pv_T *v;
    Moby_T *bm;

    if (func_L09_003BBF10((u8 *)s)) {
        return;
    }
    v = s->pv;
    bm = &((Moby_T *)D_L09_001E009C)[v->iCD0];
    switch (s->b095) {
    case 0:
        if (func_L01_004561E0(s)) {
            {
                u16 *lp;
                Moby_T *m;

                lp = D_L09_0021CDA0[v->iD28];
                while ((v->iD28 & 0xFF) != 0xFF && D_L09_001E00D8 >= v->iD28 && lp != 0 &&
                       ((s16)lp[-1] >= 0 || lp == D_L09_0021CDA0[v->iD28])) {
                    m = &((Moby_T *)D_L09_001E009C)[*lp & 0x7FFF];
                    if (m == 0) {
                        break;
                    }
                    func_L02_003A02D8((u8 *)m, 0);
                    lp++;
                }
            }
            v->f12C = 1.5f;
            s->pos.z = 340.0f;
            func_L09_003CD998(&((Moby_T *)D_L09_001E009C)[v->iCF0], 1);
            func_L09_003CD998(&((Moby_T *)D_L09_001E009C)[v->iCE8], 1);
            s->H034 |= 0x41;
            {
                u16 *lp;
                Moby_T *m;

                lp = D_L09_0021CDA0[v->iD20];
                while ((v->iD20 & 0xFF) != 0xFF && D_L09_001E00D8 >= v->iD20 && lp != 0 &&
                       ((s16)lp[-1] >= 0 || lp == D_L09_0021CDA0[v->iD20])) {
                    m = &((Moby_T *)D_L09_001E009C)[*lp & 0x7FFF];
                    if (m == 0) {
                        break;
                    }
                    m->i098 = 0;
                    lp++;
                    m->H034 = (m->H034 | 0x41) & 0xEFFF;
                    func_L01_004AA7E8(m, 1);
                    m->H034 |= 2;
                }
            }
            ((Hero_T *)D_001A4BE0)->i2850 = D_00142660[2];
            func_L01_004450F0(s, 2, -1);
            func_L01_00445188((u8 *)s, 0);
        }
        break;
    case 1: {
        s32 t0 = 3;
        s32 t1 = 4;

        if (func_L01_004561E0(s)) {
            v->bD42 &= 0xFE;
            v->fD4C = 0.85f;
            func_L01_004450F0(s, 0xD, -1);
            func_L01_00445188((u8 *)s, 1);
        } else if (s->b020 == 0xD && (v->bD42 & 2)) {
            if (func_L09_003BEB30(s, v->xC80, 5, D_L09_002BB230)) {
                func_L01_004450F0(s, 0xE, -1);
                func_L01_00445188((u8 *)s, 1);
            }
        } else if (s->b020 == 0xC && (v->bD42 & 2)) {
            func_L09_003BEC20(s, v->xC80, 5, D_L09_002BB230, 1);
            func_L01_004450F0(s, 0x10, -1);
            func_L01_00445188((u8 *)s, 1);
        } else if (!func_L09_003BED10(s) && !func_L09_003BF038(s, v->xC80, 5, D_L09_002BB230, 6)) {
            func_L09_003BF0E0(s, v->xC80, 5, D_L09_002BB230, &t0, &t1, 1);
        }
        if (func_0038CB00(&v->hD30) ||
            (D_001A73E8[0] != 0 && (D_001A73E8[0]->hAA == 0x19DF || D_001A73E8[0]->hAA == 0x1B33)) ||
            func_L09_003BD860(s)) {
            v->bD42 |= 1;
        }
        if (func_L09_003BD860(s)) {
            func_L01_00445170(s, 2);
            v->fD4C = 0.65f;
        }
        break;
    }
    case 2: {
        s32 t0 = 3;
        s32 t1 = 4;

        if (func_L01_004561E0(s)) {
            v->bD42 &= 0xFE;
        } else if (s->b020 == 0xD && (v->bD42 & 2)) {
            if (func_L09_003BEB30(s, v->xC80, 5, D_L09_002BB230)) {
                func_L01_004450F0(s, 0xF, -1);
                func_L01_00445188((u8 *)s, 1);
            }
        } else if (s->b020 == 0xC && (v->bD42 & 2)) {
            func_L09_003BEC20(s, v->xC80, 5, D_L09_002BB230, 1);
            func_L01_004450F0(s, 0x10, -1);
            func_L01_00445188((u8 *)s, 1);
        } else if (!func_L09_003BED10(s) && !func_L09_003BF038(s, v->xC80, 5, D_L09_002BB230, 5)) {
            func_L09_003BF0E0(s, v->xC80, 5, D_L09_002BB230, &t0, &t1, 1);
        }
        if (s->bBC != 5 &&
            (func_0038CB00(&v->hD30) ||
             (D_001A73E8[0] != 0 && (D_001A73E8[0]->hAA == 0x19DF || D_001A73E8[0]->hAA == 0x1B33)) ||
             func_L09_003BD860(s))) {
            v->bD42 |= 1;
        }
        if (func_L09_003BD860(s)) {
            func_L01_00445170(s, 3);
            v->fD4C = 0.5f;
        }
        break;
    }
    case 3: {
        s32 t0 = 3;
        s32 t1 = 4;

        if (func_L01_004561E0(s)) {
            v->bD42 &= 0xFE;
        } else if (s->b020 == 0xD && (v->bD42 & 2)) {
            if (func_L09_003BEB30(s, v->xC80, 5, D_L09_002BB230)) {
                func_L01_004450F0(s, 0xF, -1);
                func_L01_00445188((u8 *)s, 1);
            }
        } else if (s->b020 == 0xC && (v->bD42 & 2)) {
            func_L09_003BEC20(s, v->xC80, 5, D_L09_002BB230, 1);
            func_L01_004450F0(s, 0x10, -1);
            func_L01_00445188((u8 *)s, 1);
        } else if (!func_L09_003BED10(s) && !func_L09_003BF038(s, v->xC80, 5, D_L09_002BB230, 4)) {
            func_L09_003BF0E0(s, v->xC80, 5, D_L09_002BB230, &t0, &t1, 1);
        }
        if (s->bBC != 5 &&
            (func_0038CB00(&v->hD30) ||
             (D_001A73E8[0] != 0 && (D_001A73E8[0]->hAA == 0x19DF || D_001A73E8[0]->hAA == 0x1B33)) ||
             func_L09_003BD860(s))) {
            v->bD42 |= 1;
        }
        if (func_L09_003BD860(s) && ((Hero_T *)D_001A4BE0)->i2850 > 0 && ((Hero_T *)D_001A4BE0)->i25C4 != 0x6A && ((Hero_T *)D_001A4BE0)->i25C4 != 0x7D) {
            func_L01_004450F0(s, 1, 4);
            func_L01_00445188((u8 *)s, 0);
        }
        break;
    }
    case 4:
        if (func_L01_004561E0(s)) {
            if (v->hD5A != -1) {
                func_003A4F28(v->hD5A);
                v->hD5A = -1;
            }
            func_L01_004450F0(s, 5, -1);
            func_L01_00445188((u8 *)s, 1);
        } else if (s->b020 == 5 && func_L01_003ECA10(v->iD00)) {
            v->bD42 &= 0xFE;
            func_L01_004450F0(s, 6, -1);
            func_L01_00445188((u8 *)s, 1);
        } else if (s->b020 == 6 && s->bBC == 0xB && func_L01_003ECA10(v->iD04)) {
            v->bD42 &= 0xFE;
            func_L01_004450F0(s, 7, -1);
            func_L01_00445188((u8 *)s, 1);
        } else if (s->b020 == 7 && func_L01_003ECA10(v->iD08)) {
            func_L01_00511AE8();
            v->bD42 &= 0xFE;
            func_L01_004450F0(s, 0x14, -1);
            func_L01_00445188((u8 *)s, 1);
        } else if (s->b020 == 0x14 && ((v->bD42 & 2) || func_00382380(D_001A4C60, v->iD14, 0))) {
            func_L01_004AA760(8, s);
            func_L01_004450F0(s, 8, -1);
            func_L01_00445188((u8 *)s, 1);
        } else if (s->b020 == 8 && func_L01_003ECA10(v->iD18)) {
            Rec80_T *r;

            {
                u16 *lp;
                Moby_T *m;

                lp = D_L09_0021CDA0[v->iD50];
                while ((v->iD50 & 0xFF) != 0xFF && D_L09_001E00D8 >= v->iD50 && lp != 0 &&
                       ((s16)lp[-1] >= 0 || lp == D_L09_0021CDA0[v->iD50])) {
                    m = &((Moby_T *)D_L09_001E009C)[*lp & 0x7FFF];
                    if (m == 0) {
                        break;
                    }
                    m->i098 = 0;
                    lp++;
                    m->H034 = (m->H034 | 0x41) & 0xEFFF;
                    func_L01_004AA7E8(m, 1);
                    m->i098 = 0;
                    m->H034 |= 2;
                }
            }
            r = (Rec80_T *)((u8 *)D_L09_001E0180 + (v->iD1C << 7));
            func_L01_00511AE8();
            func_L01_004F50C8(&r->v30, &r->v70, 0, 0);
            v->fC30 = 0.0f;
            func_003C3FC0(v->xC50, &D_L09_001D66B0);
            func_L01_004450F0(s, 1, 5);
            func_L01_00445188((u8 *)s, 0);
            v->fD4C = 0.35f;
        }
        break;
    case 5: {
        a.i = *(I2_T *)D_L09_001DE748;
        b.i = *(I2_T *)D_L09_001DE750;

        if (func_L01_004561E0(s)) {
            v->bD42 &= 0xFE;
            func_L01_004450F0(s, 0xD, -1);
            func_L01_00445188((u8 *)s, 1);
        } else if (s->b020 == 0xD && (v->bD42 & 2)) {
            if (func_L09_003BEB30(s, v->xC9C, 10, D_L09_002BB280)) {
                func_L01_004450F0(s, 0xF, -1);
                func_L01_00445188((u8 *)s, 1);
            }
        } else if (s->b020 == 0xC && (v->bD42 & 2)) {
            func_L09_003BEC20(s, v->xC9C, 10, D_L09_002BB280, 1);
            func_L01_004450F0(s, 0x10, -1);
            func_L01_00445188((u8 *)s, 1);
        } else if (!func_L09_003BED10(s) && !func_L09_003BF038(s, v->xC9C, 10, D_L09_002BB280, 3)) {
            func_L09_003BF0E0(s, v->xC9C, 10, D_L09_002BB280, &a.i, &b.i, 2);
        }
        if (s->bBC != 6 &&
            (func_0038CB00(&v->hD30) ||
             (D_001A73E8[0] != 0 &&
              (D_001A73E8[0]->hAA == 0x19DF || D_001A73E8[0]->hAA == 0x1B33 || D_001A73E8[0]->hAA == 0x1C0C)) ||
             func_L09_003BD860(s))) {
            v->bD42 |= 1;
        }
        if (func_L09_003BD860(s)) {
            func_L01_00445170(s, 6);
            v->fD4C = 0.15f;
        }
        break;
    }
    case 6: {
        a.i = *(I2_T *)D_L09_001DE748;
        c.i = *(I2_T *)D_L09_001DE750;

        if (func_L01_004561E0(s)) {
            v->bD42 &= 0xFE;
        } else if (s->b020 == 0xD && (v->bD42 & 2)) {
            if (func_L09_003BEB30(s, v->xC9C, 10, D_L09_002BB280)) {
                func_L01_004450F0(s, 0xF, -1);
                func_L01_00445188((u8 *)s, 1);
            }
        } else if (s->b020 == 0xC && (v->bD42 & 2)) {
            func_L09_003BEC20(s, v->xC9C, 10, D_L09_002BB280, 1);
            func_L01_004450F0(s, 0x10, -1);
            func_L01_00445188((u8 *)s, 1);
        } else if (!func_L09_003BED10(s) && !func_L09_003BF038(s, v->xC9C, 10, D_L09_002BB280, 2)) {
            func_L09_003BF0E0(s, v->xC9C, 10, D_L09_002BB280, &a.i, &c.i, 2);
        }
        if (s->bBC != 6 &&
            (func_0038CB00(&v->hD30) ||
             (D_001A73E8[0] != 0 &&
              (D_001A73E8[0]->hAA == 0x19DF || D_001A73E8[0]->hAA == 0x1B33 || D_001A73E8[0]->hAA == 0x1C0C)) ||
             func_L09_003BD860(s))) {
            v->bD42 |= 1;
        }
        if (func_L09_003BD860(s)) {
            func_L01_00445170(s, 7);
            v->fD4C = 0.0f;
        }
        break;
    }
    case 7: {
        a.i = *(I2_T *)D_L09_001DE748;
        d.i = *(I2_T *)D_L09_001DE750;

        if (func_L01_004561E0(s)) {
            v->bD42 &= 0xFE;
        } else if (s->b020 == 0xD && (v->bD42 & 2)) {
            func_L09_003BC450((u8 *)s, (s32)v->xC9C, 10, (s32)D_L09_002BB280, 0);
            v->hD38 = func_00382498(5, 10) * 50.0f;
            v->hD30 = func_00382498(15, 25) * 50.0f;
            v->hD34 = 0;
            v->bD40 = 0;
            if (((Ctl_T *)D_L09_001E2B80)->m144 == bm) {
                ((Ctl_T *)D_L09_001E2B80)->m144 = 0;
            }
            if (((Ctl_T *)D_L09_001E2B80)->m144 == 0) {
                ((Ctl_T *)D_L09_001E2B80)->m144 = s;
                ((Ctl_T *)D_L09_001E2B80)->i148 = 0;
            }
            func_L01_004450F0(s, 0xE, -1);
            func_L01_00445188((u8 *)s, 1);
        } else if (s->b020 == 0xC && (v->bD42 & 2)) {
            func_L09_003BEC20(s, v->xC9C, 10, D_L09_002BB280, 1);
            func_L01_004450F0(s, 0x10, -1);
            func_L01_00445188((u8 *)s, 1);
        } else if (!func_L09_003BF038(s, v->xC9C, 10, D_L09_002BB280, 1)) {
            func_L09_003BF0E0(s, v->xC9C, 10, D_L09_002BB280, &a.i, &d.i, 2);
        }
        if (s->bBC != 6 &&
            (func_0038CB00(&v->hD30) ||
             (D_001A73E8[0] != 0 &&
              (D_001A73E8[0]->hAA == 0x19DF || D_001A73E8[0]->hAA == 0x1B33 || D_001A73E8[0]->hAA == 0x1C0C)) ||
             func_L09_003BD860(s))) {
            v->bD42 |= 1;
        }
        break;
    }
    case 9:
        if (func_L01_004561E0(s)) {
            if (v->bD40 == 0) {
                func_003C3A10(s, 4, 0, 4);
            } else {
                func_003C3A10(s, 5, 0, 4);
            }
            func_003C3A10(bm, 0, 0, 4);
        }
        s->bBC = 0;
        s->b020 = 1;
        if (D_00142C38[0] & 0x01000000) {
            func_L09_003CDA30(&((Moby_T *)D_L09_001E009C)[v->iCE0]);
            func_L09_003CDA30(&((Moby_T *)D_L09_001E009C)[v->iCE4]);
            func_L09_003CD9F0(&((Moby_T *)D_L09_001E009C)[v->iCE0]);
            {
                u16 *lp;
                Moby_T *m;

                lp = D_L09_0021CDA0[v->iD28];
                while ((v->iD28 & 0xFF) != 0xFF && D_L09_001E00D8 >= v->iD28 && lp != 0 &&
                       ((s16)lp[-1] >= 0 || lp == D_L09_0021CDA0[v->iD28])) {
                    m = &((Moby_T *)D_L09_001E009C)[*lp & 0x7FFF];
                    if (m == 0) {
                        break;
                    }
                    lp++;
                    func_L02_003A0200(m);
                    m->i098 = 0;
                    m->H034 = (m->H034 | 0x41) & 0xEFFF;
                    func_L01_004AA7E8(m, 1);
                }
            }
            func_003C2880(s);
            return;
        }
        break;
    }

    v->bD42 &= 0xF9;
    switch (s->b020) {
    case 2:
        if (v->iCD4 != -1 && func_L01_00456500(D_001A4C60, v->iCD4)) {
            s32 i;

            if (D_001426E0[0x3C] & 1) {
                func_L01_003EC9E0(v->iCF4);
                func_L01_004450F0(s, 3, -1);
            } else {
                func_L02_003C5DC0(v->iCF8);
                func_L01_003EC9E0(v->iCF8);
                func_L01_004450F0(s, 4, -1);
            }
            for (i = 0; i < 7; i++) {
                if ((u32)i < 8 && ((D_001426E0[0x3C] >> i) & 1)) {
                    D_001426E0[0x3C] &= ~(1 << i);
                    func_0039EF28();
                    if ((u32)(i + 1) < 8) {
                        D_001426E0[0x3C] |= 1 << (i + 1);
                    }
                    func_0039EF28();
                    break;
                }
            }
        }
        break;
    case 3:
        if (((s->bBE ^ 1) & 1) && func_L08_003D0D08(v->iCF4)) {
            Rec80_T *r = (Rec80_T *)((u8 *)D_L09_001E0180 + (v->iCFC << 7));

            func_L01_004F50C8(&r->v30, &r->v70, 0x74, 0);
            func_003A52A0(8, 4, s);
            func_L01_004561B8(s);
        } else if (func_L01_003ECA10(v->iCF4)) {
            func_L09_003CD9F0(&((Moby_T *)D_L09_001E009C)[v->iCF0]);
            func_L09_003CD9F0(&((Moby_T *)D_L09_001E009C)[v->iCE8]);
            s->H034 &= 0xFFBE;
            func_L01_004AA760(8, s);
            if (((Ctl_T *)D_L09_001E2B80)->m144 == 0) {
                ((Ctl_T *)D_L09_001E2B80)->m144 = s;
                ((Ctl_T *)D_L09_001E2B80)->i148 = 0;
            }
            func_L01_004450F0(s, 1, 1);
            func_L01_00445188((u8 *)s, 0);
        }
        break;
    case 4:
        if (func_L08_003D0D08(v->iCF8)) {
            Rec80_T *r;

            func_L09_003CD9F0(&((Moby_T *)D_L09_001E009C)[v->iCF0]);
            func_L09_003CD9F0(&((Moby_T *)D_L09_001E009C)[v->iCE8]);
            s->H034 &= 0xFFBE;
            if (((Ctl_T *)D_L09_001E2B80)->m144 == 0) {
                ((Ctl_T *)D_L09_001E2B80)->m144 = s;
                ((Ctl_T *)D_L09_001E2B80)->i148 = 0;
            }
            r = (Rec80_T *)((u8 *)D_L09_001E0180 + (v->iCFC << 7));
            func_L01_004F50C8(&r->v30, &r->v70, 0x74, 0);
            func_L01_004450F0(s, 1, 1);
            func_L01_00445188((u8 *)s, 0);
        }
        break;
    case 5:
        if (func_L01_004561B8(s)) {
            v->bD42 &= 0xFE;
            func_L02_003C5DC0(v->iD00);
            func_L01_003EC9E0(v->iD00);
            v->hD36 = 0x32;
            v->fD4C = 0.5f;
        } else if (func_0038CB00(&v->hD36)) {
            func_L09_003CD998(&((Moby_T *)D_L09_001E009C)[v->iCE8], 0);
            func_L09_003CD998(&((Moby_T *)D_L09_001E009C)[v->iCEC], 0);
        } else if (((v->bD42 ^ 1) & 1) && func_L08_003D0D08(v->iD00)) {
            Rec80_T *r;

            func_L01_004AA7E8(s, 1);
            r = (Rec80_T *)((u8 *)D_L09_001E0180 + (v->iD0C << 7));
            func_L01_004F50C8(&r->v30, &r->v70, 0x74, 0);
            r = (Rec80_T *)((u8 *)D_L09_001E0180 + (v->iD10 << 7));
            s->pos = r->v30;
            s->vF0 = r->v70;
            func_003C3A10(s, 8, 0, 0);
            v->bD41 = 0;
            v->fC30 = 0.0f;
            v->bD40 = 1;
            func_003C3FC0(v->xC50, &D_L09_001D66B0);
            {
                u16 *lp;
                Moby_T *m;

                lp = D_L09_0021CDA0[v->iD20];
                while ((v->iD20 & 0xFF) != 0xFF && D_L09_001E00D8 >= v->iD20 && lp != 0 &&
                       ((s16)lp[-1] >= 0 || lp == D_L09_0021CDA0[v->iD20])) {
                    m = &((Moby_T *)D_L09_001E009C)[*lp & 0x7FFF];
                    lp++;
                    if (m == 0) {
                        break;
                    }
                    m->H034 &= 0xFFBE;
                    m->H034 |= m->cls->H044 & 0x1000;
                    m->i098 = m->cls->i010;
                    m->H034 &= 0xFFFD;
                }
            }
            v->bD42 |= 1;
        }
        break;
    case 6:
        if (func_L01_004561B8(s)) {
            func_003C3A10(s, 8, 0, 0);
        } else if (s->bBC == 1) {
            v->fBE8 = 1.5707964f;
            if (func_0038CB00(&v->hD36)) {
                v->hD36 = 0x96;
                func_L01_00445188((u8 *)s, 0xB);
            }
        }
        break;
    case 7:
        if (func_L01_004561B8(s)) {
            bm->vF0.z = 0.0f;
            func_L01_00511A40(&D_L09_001DE6D0, 0, -3.1400917f);
            v->fC30 = 0.0f;
            func_003C3FC0(v->xC50, &D_L09_001D66B0);
            v->hD34 = 0x166;
            v->hD36 = 0x11;
            v->hD30 = 0x34;
            v->bD42 |= 1;
        }
        func_L09_003BE5D0(s, 0, 0, 0, 1);
        D_001A4E18[0] = 3;
        break;
    case 8:
        if (func_L01_004561B8(s)) {
            v->bD42 &= 0xFE;
            func_L02_003C5DC0(v->iD18);
            func_L01_003EC9E0(v->iD18);
        } else if (((v->bD42 ^ 1) & 1) && func_L08_003D0D08(v->iD18)) {
            Rec80_T *r;
            PathEnt_T *pa;

            bm->vF0.z = 0.0f;
            func_L09_003CD9F0(&((Moby_T *)D_L09_001E009C)[v->iCEC]);
            r = (Rec80_T *)((u8 *)D_L09_001E0180 + (v->iD14 << 7));
            func_L01_004F50C8(&r->v30, &r->v70, 0, 0);
            r = (Rec80_T *)((u8 *)D_L09_001E0180 + (v->iD1C << 7));
            func_L01_00511A40(&r->v30, 0, r->v70.z);
            pa = (PathEnt_T *)D_L09_0021E640[v->iC98];
            s->pos = pa[pa[0].n].v;
            s->vF0.z = 4.712389f;
            v->hD34 = 0x25;
            s->H034 &= 0xFFBE;
            v->cD2C = 1;
            v->fCDC = 0.0f;
            {
                u16 *lp;
                Moby_T *m;

                lp = D_L09_0021CDA0[v->iD20];
                while ((v->iD20 & 0xFF) != 0xFF && D_L09_001E00D8 >= v->iD20 && lp != 0 &&
                       ((s16)lp[-1] >= 0 || lp == D_L09_0021CDA0[v->iD20])) {
                    m = &((Moby_T *)D_L09_001E009C)[*lp & 0x7FFF];
                    if (m == 0) {
                        break;
                    }
                    m->i098 = 0;
                    lp++;
                    m->H034 = (m->H034 | 0x41) & 0xEFFF;
                    func_L01_004AA7E8(m, 1);
                    m->H034 |= 2;
                }
            }
            v->P254 = 0;
            func_003C3A10(s, 8, 0, 0);
            v->fC30 = 0.0f;
            func_003C3FC0(v->xC50, &D_L09_001D66B0);
            v->bD42 |= 1;
        } else if ((v->bD42 & 1) && s->bBC == 1) {

            v->fBE8 = 0.43633232f;
            a.v = D_L09_001D66B0;
            a.v.y = -0.017453292f;
            a.v.x = v->fCDC;
            {
                f32 t = func_0038DB00(s->vF0.z, 1.701696f);

                func_L01_00448890(&a.v, func_0038DB00(func_0038D160(((Hero_T *)D_001A4BE0)->f080 - bm->pos.x, ((Hero_T *)D_001A4BE0)->f084 - bm->pos.y), t),
                              v->xCD8, 0.0050265486f, 0.0050265486f, 0.50265485f, 0);
            }
            v->fCDC = a.v.x;
            func_003C3FC0(v->xC50, &a.v);
            ((Hero_T *)D_001A4BE0)->i238 = 3;
            if (func_0038CB00(&v->hD34)) {
                func_L01_00445188((u8 *)s, 0xC);
            }
        }
        break;
    case 9:
        if (func_L01_004561B8(s) || (s->b060 & 2)) {
            func_003C3A10(s, 0, 0, 8);
            s->f048 = 1.0f;
            if (s->b060 & 2) {
                v->bD42 |= 2;
            }
        }
        break;
    case 10:
        if (func_L01_004561B8(s) || (s->b060 & 2)) {
            func_003C3A10(s, 8, 0, 8);
            s->f048 = 0.5f;
            if (s->b060 & 2) {
                v->bD42 |= 2;
            }
        }
        break;
    case 11:
        if (func_L01_004561B8(s)) {
            func_003C3A10(s, 1, 0, 8);
            s->f048 = 1.0f;
        }
        func_L01_0045A9F0(s);
        if (func_L01_0044E1B8(s, 12.833333f)) {
            func_003A52A0(1, 4, s);
        }
        if (s->b060 & 2) {
            func_L01_004AA760(1, s);
            v->bD42 |= 2;
        }
    case 12:
        if (func_L01_004561B8(s)) {
            func_003C3A10(s, 1, 0, 8);
            s->f048 = 1.0f;
        }
        if (s->b043 == 1) {
            func_L01_0045A9F0(s);
            if (func_L01_0044E1B8(s, 12.833333f)) {
                func_003A52A0(1, 4, s);
            }
            if (s->b060 & 2) {
                v->i1C8 &= ~0x404;
                func_L01_004AA760(1, s);
                func_003C3A10(s, 0xA, 0, 8);
                s->f048 = 1.0f;
            }
        } else if (s->b043 == 0xA) {
            f32 t = func_L01_004395E0(s);

            if (t >= 14.0f && t <= 22.0f) {
                s->pos.z += 0.6f;
            }
            if (s->b060 & 2) {
                func_003C3A10(s, 8, 0, 0);
                s->pos.z = 340.0f;
                v->bD42 |= 2;
            }
        }
        break;
    case 13:
        if (func_L01_004561B8(s)) {
            v->i1C8 &= ~0x404;
            s->pos.z = 340.0f;
            func_003C3A10(s, 6, 0, 8);
            s->f048 = 1.0f;
        }
        if (s->b043 == 6) {
            f32 t = func_L01_004395E0(s);

            if (t >= 9.0f && t <= 17.0f) {
                s->pos.z -= 0.6f;
            }
            func_L09_003BFA48(s);
            func_L09_003BE228(s);
            if (s->b060 & 2) {
                func_003C3A10(s, 1, 0, 8);
                s->f048 = 1.0f;
            }
        } else if (s->b043 == 1) {
            func_L01_0045A9F0(s);
            if (func_L01_0044E1B8(s, 12.833333f)) {
                func_003A52A0(1, 4, s);
            }
            if (s->b060 & 2) {
                func_L01_004AA760(1, s);
                v->bD42 |= 2;
            }
        }
        break;
    case 14:
        if (func_L01_004561B8(s)) {
            v->i1C8 &= ~0x404;
            func_L01_0045BD78(s, 0.007f, 0.11000001f, 0.0050265486f, 0.041887905f);
            v->f1B4 = 1.0f;
            func_003C3A10(s, 2, 0, 8);
            s->f048 = 1.0f;
        }
        func_L09_003BE168(s);
        func_L09_003BFC90(s, 0, D_L09_001DE6E4, D_L09_001DE6E0);
        v->f1C4 = 4.0f;
        if (func_L01_0045BE38(s, v->P254)) {
            v->bD42 |= 2;
        }
        v->f1C4 = 1.0f;
        break;
    case 15:
        if (func_L01_004561B8(s)) {
            v->i1C8 &= ~0x404;
            func_L01_0045BD78(s, 0.014400001f, 0.24000001f, 0.010053097f, 0.08377581f);
            v->f1B4 = 1.0f;
            func_003C3A10(s, 3, 0, 8);
            s->f048 = 1.0f;
        }
        func_L09_003BE168(s);
        func_L09_003BFC90(s, 1, D_L09_001DE6EC, D_L09_001DE6E8);
        v->f1C4 = 4.0f;
        if (func_L01_0045BE38(s, v->P254)) {
            v->bD42 |= 2;
        }
        v->f1C4 = 1.0f;
        break;
    case 16:
        if (func_L01_004561B8(s)) {
            v->i1C8 |= 0x404;
            func_L01_0045BD78(s, 0.0216f, 0.36f, 0.0050265486f, 0.041887905f);
            v->f1B4 = 1.0f;
            func_003C3A10(s, 7, 0, 8);
            s->f048 = 1.0f;
        }
        v->f1C4 = 4.0f;
        if (func_L01_0045BE38(s, v->P254)) {
            v->bD42 |= 2;
        }
        v->f1C4 = 1.0f;
        break;
    case 17:
        if (func_L01_004561B8(s)) {
            v->i1C8 |= 0x404;
            func_L01_0045BD78(s, 0.0216f, 0.36f, 0.0050265486f, 0.041887905f);
            v->f1B4 = 1.0f;
            func_003C3A10(s, 7, 0, 8);
            s->f048 = 1.0f;
        }
        if (v->P254 != 0) {
            v->f1C4 = 4.0f;
            if (func_L01_0045BE38(s, v->P254)) {
                v->bD42 |= 2;
            }
            v->f1C4 = 1.0f;
        } else if (v->bD41 != 2) {

            a.v.x = v->fCC8;
            a.v.y = v->fCCC;
            a.v.z = 340.0f;
            a.v.w = 0.0f;
            if (func_L01_0045A748(s, &a.v)) {
                v->bD42 |= 2;
            }
        }
        break;
    case 18: {

        if (func_L01_004561B8(s)) {
            v->i1C8 |= 0x404;
            func_L01_0045BD78(s, 0.0216f, 0.36f, 0.0050265486f, 0.041887905f);
            v->f1B4 = 1.0f;
            func_003C3A10(s, 7, 0, 8);
            s->f048 = 1.0f;
            v->fCC8 = s->pos.x;
            v->fCCC = s->pos.y;
        }
        a.v.x = v->fCC8;
        a.v.y = v->fCCC;
        a.v.z = 340.0f;
        a.v.w = 0.0f;
        if (func_0038CF38(&s->pos, &a.v) < v->f1C4) {
            f32 ang = func_00382538();
            f32 r = func_003824E0(5.0f, 10.0f);

            a.v.x = func_0038D098(ang) * r;
            a.v.y = func_0038D0B0(ang) * r;
            vec_add_ab(&a.v, &a.v, &D_L09_001DE6B0);
            if (!func_L01_00456500(&a.v, v->iD54)) {
                a.v = D_L09_001DE6B0;
            }
            v->fCC8 = a.v.x;
            v->fCCC = a.v.y;
        }
        func_L01_0045A748(s, &a.v);
        break;
    }
    case 19:
        if (func_L01_004561B8(s)) {
            v->i1C8 |= 0x404;
            func_L01_0045BD78(s, 0.0216f, 0.36f, 0.0050265486f, 0.041887905f);
            v->f1B4 = 1.0f;
            func_003C3A10(s, 7, 0, 8);
            s->f048 = 1.0f;
            func_L01_0045C150(s, v->P254, v->h258, v->h258);
            func_L01_0045BE38(s, v->P254);
            v->hD36 = 8;
            v->fD3C = 0.125f;
        }
        if (v->f25C > v->f1C4) {
            func_L01_0045BE38(s, v->P254);
        } else if (!func_0038CB00(&v->hD36)) {
            f32 t = (f32)v->hD36 * v->fD3C;

            a.v = v->P254[v->h25A + 1].v;
            b.v = s->pos;
            func_003C4098(&s->pos, &a.v, &b.v, t);
        } else {
            v->bD42 |= 2;
        }
        break;
    case 20:
        if (func_L01_004561B8(s)) {
            PathEnt_T *pa;

            s->b023 = 0x80;
            pa = (PathEnt_T *)D_L09_0021E640[v->iC98];
            func_L01_0045C150(s, pa, pa[0].n - 1, 0);
            func_L01_003EB438(0, &s->pos, &s->vF0, 1, 0, 0);
            func_L09_00403E40(0, 1);
            s->H034 |= 0x41;
            v->cD2C = 0;
            v->i1C8 |= 0x404;
            func_L01_0045BD78(s, 0.007f, 0.11000001f, 0.0050265486f, 0.041887905f);
            v->hD34 = 0x64;
            v->bD2D = 0;
            v->hD30 = 0;
            D_001A7E18.H1248C = 0;
            D_001A7E18.H12498 = 0;
            D_001A7E18.H12480 = 0;
            func_003A52A0(1, 4, s);
            v->hD5A = -1;
            v->vD60 = s->vF0;
        }
        ((Hero_T *)D_001A4BE0)->i238 = 3;
        func_L09_003BF5F0(s);
        func_L09_003BF890(s);
        if (s->bBC != 0xA) {
            func_L01_00445188((u8 *)s, 0xA);
        }
        if (func_0038CB00(&v->hD34) && v->hD5A == -1) {
            func_L01_004AA760(1, s);
            v->hD5A = func_003A52A0(8, 4, s);
        }
        if (((Hero_T *)D_001A4BE0)->f080 > 265.0f && func_0038CB00(&v->hD30)) {
            if (D_001A7E18.H1248C == 0) {
                if (!(D_001A7E18.i1040 & (1 << D_001D545C))) {
                    func_L01_0041A5B0(0x1861, 0x15A);
                }
            } else if (D_001A7E18.H12498 == 0) {
                if (!(D_001A7E18.i104C & (1 << D_001D545C))) {
                    func_L01_0041A5B0(0x1862, 0x15B);
                }
            } else if (D_001A7E18.H12480 == 0 && !(D_001A7E18.i1034 & (1 << D_001D545C))) {
                func_L01_0041A5B0(0x1860, 0x159);
            }
            v->hD30 = 0x96;
        }
        if (func_L01_0045BE38(s, v->P254)) {
            v->bD42 |= 2;
        }
        break;
    case 21: {
        s32 n;
        f32 t;

        if (func_L01_004561B8(s)) {
            v->i1C8 &= ~0x404;
            func_L01_0045BD78(s, 0.008400001f, 0.14000002f, 0.0050265486f, 0.041887905f);
            v->f1B4 = 1.0f;
            func_003C3A10(s, 9, 0, 8);
            s->f048 = 0.75f;
        }
        n = 0;
        t = func_L01_004395E0(s);
        v->f1C4 = 4.0f;
        if (t > 0.0f && t < 31.0f) {
            n = func_L01_0045BE38(s, v->P254);
            func_L09_003BE168(s);
        } else if (t > 31.0f && t < 40.0f) {
            func_L01_0045A9F0(s);
            func_L09_003BDED0(s);
            func_L09_003BE168(s);
        } else if (t > 40.0f && t < 54.0f) {
            n = func_L01_0045BE38(s, v->P254);
            func_L09_003BE168(s);
        } else if (t > 54.0f && t < 71.0f) {
            func_L01_0045A9F0(s);
            func_L09_003BDED0(s);
            func_L09_003BE168(s);
        } else if (t > 71.0f) {
            n = func_L01_0045BE38(s, v->P254);
            func_L09_003BE168(s);
        }
        if (n) {
            u8 *x = s->b095 < 4 ? v->xC80 : v->xC9C;
            u8 *tb = s->b095 < 4 ? D_L09_002BB230 : D_L09_002BB280;

            func_L09_003BDB90(s, x, s->b095 < 4 ? 5 : 10, tb);
        }
        v->f1C4 = 1.0f;
        if (s->b060 & 2) {
            v->bD42 |= 2;
        }
        break;
    }
    case 22: {
        s32 n;

        if (func_L01_004561B8(s)) {
            v->f12C = 1.5f;
        }
        n = func_L01_00454370(s, v->x0D0);
        if (((n & 1) || v->f030 <= 0.0f) && ((Hero_T *)D_001A4BE0)->i2850 > 0 && ((Hero_T *)D_001A4BE0)->i25C4 != 0x6A && ((Hero_T *)D_001A4BE0)->i25C4 != 0x7D) {
            func_L09_003BC288((u8 *)s);
        } else if (n & 2) {
            v->f12C = 0.05f;
            func_L01_004450F0(s, s->b094, -1);
        }
        break;
    }
    case 23: {
        s32 n;

        if (func_L01_004561B8(s)) {
            v->f12C = 1.5f;
        }
        n = func_L01_00454370(s, v->x0D0);
        if ((n & 1) || v->f030 <= 0.0f) {
            func_L09_003BC288((u8 *)s);
        } else if (n & 2) {
            v->f12C = 0.05f;
            func_L01_004450F0(s, s->b094, -1);
        }
        break;
    }
    }

    switch (s->bBC) {
    case 1:
        if (func_L01_00456208(s) || (bm->b060 & 2)) {
            func_003C3A10(bm, 0, 0, 4);
        }
        break;
    case 2:
        if (func_L01_00456208(s) || (bm->b060 & 2)) {
            func_003C3A10(bm, 0, 0, 4);
        }
        if (func_L09_003BE450(s)) {
            v->bD42 |= 4;
            func_L01_00445188((u8 *)s, 1);
        }
        break;
    case 3:
    case 4: {
        Vec_T *p;

        if (func_L01_00456208(s)) {
            v->hD36 = 2;
            v->bD2E = 0;
            if (v->bD41 == 0) {
                v->fCDC = 0.0f;
            }
            vec_sub_ab(&a.v, &bm->pos, D_001A4C60);
            v->cD2F = func_0038CE68(&bm->vD0, &a.v) > 0.0f ? -1 : 1;
            func_003C3A10(bm, 0, 0, 8);
        }
        p = 0;
        if (v->bD41 == 2) {
            a.v = D_L09_001D66B0;
            a.v.y = -0.017453292f;
            a.v.x = v->fCDC;
            {
                f32 t = func_0038DB00(s->vF0.z, 1.5707964f);

                func_L01_00448890(&a.v, func_0038DB00(func_0038D160(((Hero_T *)D_001A4BE0)->f080 - bm->pos.x, ((Hero_T *)D_001A4BE0)->f084 - bm->pos.y), t),
                              v->xCD8, 0.0050265486f, 0.0050265486f, 0.50265485f, 0);
            }
            p = &a.v;
            v->fCDC = a.v.x;
        }
        if (func_L09_003BE330(s, p)) {
            func_L09_003BF3E0(s);
            func_L09_003BE910(s, s->bBC == 4, 0);
            v->bD42 |= 4;
        }
        break;
    }
    case 5:
    case 6: {
        Vec_T *p;
        s32 i;
        f32 ang;
        f32 r0;
        f32 r1;
        f32 best;

        if (func_L01_00456208(s)) {
            v->hD36 = 2;
            v->bD2E = 0;
            if (v->bD41 == 0) {
                v->fCDC = 0.0f;
            }
            func_003C3A10(bm, 0, 0, 8);
        }
        p = 0;
        if (v->bD41 == 2) {
            a.v = D_L09_001D66B0;
            b.v = s->b095 < 4 ? D_L09_001DE6A0 : D_L09_001DE6B0;
            vec_sub_ab(&e.v, &bm->pos, &b.v);
            f.v.x = v->fCC8;
            f.v.y = v->fCCC;
            f.v.z = 340.0f;
            f.v.w = 0.0f;
            vec_sub_ab(&f.v, &f.v, &b.v);
            best = 0.0f;
            for (i = 0; i < 4; i++) {
                ang = (f32)i * 90.0f * 0.017453292f;
                g.v.x = func_0038D098(ang);
                g.v.y = func_0038D0B0(ang);
                g.v.z = 0.0f;
                r0 = func_0038CE68(&g.v, &e.v);
                r1 = func_0038CE68(&g.v, &f.v);
                if (r0 > 0.0f && r1 > 0.0f) {
                    best = ang;
                    break;
                }
                if (r0 < 0.0f && r1 < 0.0f) {
                    best = func_0038DAB8((f32)i * 90.0f * 0.017453292f, 3.1415927f);
                    break;
                }
            }
            a.v.y = -0.017453292f;
            a.v.x = v->fCDC;
            func_L01_00448890(&a.v, func_0038DB00(s->vF0.z, best), v->xCD8, 0.0050265486f, 0.0050265486f,
                              0.50265485f, 0);
            p = &a.v;
            v->fCDC = a.v.x;
        }
        if (func_L09_003BE330(s, p)) {
            func_L09_003BE910(s, s->bBC == 6, 0);
            v->bD42 |= 4;
        }
        break;
    }
    case 7: {

        if (func_L01_00456208(s)) {
            v->hD36 = 0x25;
            v->bD2D = 0;
            if (v->bD41 == 0) {
                v->fCDC = 0.0f;
            }
            func_003C3A10(bm, 0, 0, 8);
        }
        a.v = D_L09_001D66B0;
        a.v.y = -0.017453292f;
        a.v.x = v->fCDC;
        func_L01_00448890(&a.v,
                          func_0038DB00(func_0038D160(((Hero_T *)D_001A4BE0)->f080 - bm->pos.x, ((Hero_T *)D_001A4BE0)->f084 - bm->pos.y), s->vF0.z),
                          v->xCD8, 0.0050265486f, 0.0050265486f, 0.50265485f, 0);
        v->fCDC = a.v.x;
        if (func_L09_003BE330(s, &a.v)) {
            func_003C3FC0(v->xC50, &a.v);
            func_L09_003BE5D0(s, 0, 0, 0, 0);
            v->bD42 |= 4;
        }
        break;
    }
    case 8: {
        Vec_T *p;

        if (func_L01_00456208(s)) {
            v->hD36 = 0x25;
            v->bD2E = 0;
            if (v->bD41 == 0) {
                v->fCDC = 0.0f;
            }
            vec_sub_ab(&a.v, &bm->pos, D_001A4C60);
            v->cD2F = func_0038CE68(&bm->vD0, &a.v) > 0.0f ? -1 : 1;
            func_003C3A10(bm, 0, 0, 8);
        }
        p = 0;
        if (v->bD41 == 2) {
            a.v = D_L09_001D66B0;
            a.v.y = -0.017453292f;
            a.v.x = v->fCDC;
            {
                f32 t = func_0038DB00(s->vF0.z, 1.5707964f);

                func_L01_00448890(&a.v, func_0038DB00(func_0038D160(((Hero_T *)D_001A4BE0)->f080 - bm->pos.x, ((Hero_T *)D_001A4BE0)->f084 - bm->pos.y), t),
                              v->xCD8, 0.0050265486f, 0.0050265486f, 0.50265485f, 0);
            }
            p = &a.v;
            v->fCDC = a.v.x;
        }
        if (func_L09_003BE330(s, p)) {
            func_L09_003BF3E0(s);
            func_L09_003BE5D0(s, 0, 0, 0, 1);
            v->bD42 |= 4;
        }
        break;
    }
    case 9: {
        Vec_T *p;
        s32 i;
        f32 ang;
        f32 r0;
        f32 r1;
        f32 best;

        if (func_L01_00456208(s)) {
            v->hD36 = 0x25;
            if (v->bD41 == 0) {
                v->fCDC = 0.0f;
            }
            func_003C3A10(bm, 0, 0, 8);
        }
        p = 0;
        if (v->bD41 == 2) {
            a.v = D_L09_001D66B0;
            b.v = s->b095 < 4 ? D_L09_001DE6A0 : D_L09_001DE6B0;
            vec_sub_ab(&c.v, &bm->pos, &b.v);
            d.v.x = v->fCC8;
            d.v.y = v->fCCC;
            d.v.z = 340.0f;
            d.v.w = 0.0f;
            vec_sub_ab(&d.v, &d.v, &b.v);
            best = 0.0f;
            for (i = 0; i < 4; i++) {
                ang = (f32)i * 90.0f * 0.017453292f;
                e.v.x = func_0038D098(ang);
                e.v.y = func_0038D0B0(ang);
                e.v.z = 0.0f;
                r0 = func_0038CE68(&e.v, &c.v);
                r1 = func_0038CE68(&e.v, &d.v);
                if (r0 > 0.0f && r1 > 0.0f) {
                    best = ang;
                    break;
                }
                if (r0 < 0.0f && r1 < 0.0f) {
                    best = func_0038DAB8((f32)i * 90.0f * 0.017453292f, 3.1415927f);
                    break;
                }
            }
            a.v.y = -0.017453292f;
            a.v.x = v->fCDC;
            func_L01_00448890(&a.v, func_0038DB00(s->vF0.z, best), v->xCD8, 0.0050265486f, 0.0050265486f,
                              0.50265485f, 0);
            p = &a.v;
            v->fCDC = a.v.x;
        }
        if (func_L09_003BE330(s, p)) {
            func_L09_003BE5D0(s, 0, 0, 0, 0);
            v->bD42 |= 4;
        }
        break;
    }
    case 10:
        if (func_L01_00456208(s)) {
            v->bD2D = 0;
            v->hD36 = 0x25;
            func_003C3A10(bm, 4, 0, 0);
        }
        if (v->bD2D >= 2) {
            s32 n = func_L09_003BF9B8(s);

            if (func_00382468(5) || n) {
                func_L09_003BE5D0(s, 0, (n ^ 1) & 0xFF, n, 0);
                break;
            }
        }
        func_L09_003BE5D0(s, 0, 0, 0, 1);
        break;
    case 11:
        if (func_L01_00456208(s)) {
            func_003C3A10(bm, 0, 0, 8);
        }
        v->fBE8 = 1.5707964f;
        if (func_L01_0044E1B8(bm, 2.0f)) {
            func_L09_003BE5D0(s, 1, 0, 0, 0);
        } else if (func_L01_0044E1B8(bm, 10.0f)) {
            func_003C3A10(bm, (bm->b042 ^ 3) ? 3 : 4, 0, 8);
        }
        break;
    case 12:
        if (func_L01_00456208(s)) {
            v->bD2E = 0;
            v->cD2F = -1;
            func_003C3A10(bm, 3, 0, 8);
        }
        if (v->bD2E == 0) {
            v->fBE8 = 0.43633232f;
            func_L09_003BF3E0(s);
            if (func_L01_0044E1B8(bm, 2.0f)) {
                func_L09_003BE5D0(s, 0, 0, 0, 1);
            } else if (func_L01_0044E1B8(bm, 10.0f)) {
                func_003C3A10(bm, (bm->b042 ^ 3) ? 3 : 4, 0, 8);
            }
        } else {

            a.v = D_L09_001D66B0;
            a.v.y = 0.0f;
            a.v.x = v->fCDC;
            func_L01_00448890(&a.v, a.v.y, v->xCD8, 0.0050265486f, 0.0050265486f, 0.50265485f, 0);
            v->fCDC = a.v.x;
            func_003C3FC0(v->xC50, &a.v);
        }
        break;
    case 14:
        break;
    }

    if (v->f030 <= 0.0f && ((Hero_T *)D_001A4BE0)->i2850 > 0 && ((Hero_T *)D_001A4BE0)->i25C4 != 0x6A && ((Hero_T *)D_001A4BE0)->i25C4 != 0x7D) {
        func_L09_003BC288((u8 *)s);
    }
    func_003C7C38(s);
    if (v->bD41 == 1) {
        s->f008 += v->fC30 * 0.5f;
    }
}
/* localdecomp:end func_L09_003B8580 */

/* localdecomp:start func_L09_003BBB58 */
extern u8 *D_L09_001E009C;
__asm__(".extern D_L09_001E009C, 16");
extern u8 D_001426E0[];
extern void func_0039EF28(void);
extern void func_0038CB78(void *, s32, s32);
extern void func_L01_0043A430(void *, s32, void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00445188(u8 *, u8);

s32 func_L09_003BBB58(u8 *a0) {
    u8 *p;
    u8 *e;
    u8 *g;
    s32 i;
    if (a0[0x20] != 0) {
        return 0;
    }
    p = *(u8 **)(a0 + 0x68);
    *(s16 *)(p + 0x108) = 0;
    *(s32 *)(a0 + 0x98) = *(s32 *)(*(u8 **)(a0 + 0x24) + 0x10);
    *(u16 *)(a0 + 0x34) |= 0x2004;
    a0[0x30] = *(s16 *)(a0 + 0x32) = 200;
    *(f32 *)(p + 0x100) = 0.5f;
    *(f32 *)(p + 0x104) = 0.5f;
    *(f32 *)(p + 0x10C) = 0.15f;
    p[0x118] = 0xFF;
    p[0xE1] = 0xFF;
    p[0xE2] = 4;
    p[0xE0] = 0x16;
    p[0xE6] = 4;
    p[0x14B] = 0xFF;
    p[0x142] = 6;
    p[0x143] = 0x10;
    p[0x147] = 1;
    *(f32 *)(p + 0x12C) = 0.05f;
    *(f32 *)(p + 0x194) = 1.5f;
    *(s32 *)(p + 0xEC) = 0;
    *(s32 *)(p + 0xF0) = 0;
    *(s32 *)(p + 0xF4) = 0;
    *(s32 *)(p + 0xF8) = 0;
    *(s32 *)(p + 0xFC) = 0;
    p[0x148] = 0;
    p[0x149] = 0;
    p[0x14A] = 0;
    *(f32 *)(p + 0x190) = 1.0f;
    *(f32 *)(p + 0x198) = 1.0f;
    *(f32 *)(p + 0x19C) = 1.0f;
    *(f32 *)(p + 0x1A0) = 1.30899692f;
    *(f32 *)(p + 0x1C0) = 1.04719758f;
    *(f32 *)(p + 0x1BC) = 0.00392f;
    *(f32 *)(p + 0x1C4) = 1.0f;
    *(s32 *)(p + 0x1C8) |= 2;
    *(f32 *)(p + 0x40) = 2.5f;
    p[0x39] = 1;
    p[0x3E] = 3;
    p[0x3F] = 0;
    p[0x64] = 0;
    if (*(s16 *)(p + 0x34) == 0 || *(f32 *)(p + 0x30) <= *(f32 *)(p + 0xEC)) {
        *(s16 *)(p + 0x34) = 500;
        *(f32 *)(p + 0x30) = 500.0f;
    }
    g = D_001426E0;
    if (g[0x3C] == 0) {
        g[0x3C] |= 1;
        func_0039EF28();
    }
    for (i = 0; i < 8; i++) {
        if ((u32)i < 8 && ((D_001426E0[0x3C] >> i) & 1)) {
            *(f32 *)(p + 0x30) = *(f32 *)(p + 0x30) * ((f32)(p + i)[0xD44] * 0.01f);
            *(s16 *)(p + 0x34) = *(f32 *)(p + 0x30);
            break;
        }
    }
    if (p[0x44] == 0) {
        p[0x44] = 3;
    }
    if (p[0x45] == 0) {
        p[0x45] = 2;
    }
    if (p[0x46] == 0) {
        p[0x46] = 5;
    }
    p[0x58] = 0x28;
    p[0x5A] = 0x60;
    func_0038CB78(p + 0x280, 0, 0x480);
    func_0038CB78(p + 0xB80, 0, 0x80);
    func_0038CB78(p + 0xC00, 0, 0x40);
    func_L01_0043A430(a0, 0x33, p + 0xC00);
    func_0038CB78(p + 0xC40, 0, 0x40);
    func_L01_0043A430(a0, 0x32, p + 0xC40);
    e = D_L09_001E009C + (*(s32 *)(p + 0xCD0) << 8);
    if (e != 0) {
        func_003C3A10(e, 0, 0, 0);
        p[0xD2C] = 1;
    }
    p[0xD40] = 1;
    *(s16 *)(p + 0xD32) = 6000;
    p[0xD41] = 0;
    p[0xD43] = *(f32 *)(p + 0x30) / 250.0f - 1.0f;
    func_003C3A10(a0, 8, 0, 0);
    func_L01_004450F0(a0, 1, 0);
    func_L01_00445188(a0, 0);
    return 1;
}
/* localdecomp:end func_L09_003BBB58 */

/* localdecomp:start func_L09_003BBF10 */
extern u8 *D_L09_001E009C;
__asm__(".extern D_L09_001E009C, 16");
extern u8 D_L09_001E2B80[];
__asm__(".extern D_L09_001E2B80, 16");
extern u16 *D_L09_0021CDA0[];
extern s32 D_L09_001E00D8_sda;
extern s32 func_L09_003BBB58(u8 *);
extern void func_L01_003E8BD0(s32, s32, f32, f32);
extern void func_L01_003E8D48(s32, f32);
extern void func_L02_003FB148(s32, s32, f32);
extern s32 func_L01_00447490(void *, s32, s32);
extern s32 func_00382468(s32);
extern s32 func_003A52A0(s32, s32, void *);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void func_L09_003BF2F8(u8 *);
extern s32 func_0038CB00(void *);
extern void func_L02_003A02D8(u8 *a0, s32 a1);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
extern void func_L01_0044E850(void *, void *, s32, f32, f32);

s32 func_L09_003BBF10(u8 *a0) {
    u8 *p;
    u8 *e;
    u16 *q;
    u8 *t;
    u8 saved;
    if (func_L09_003BBB58(a0) != 0) {
        return 1;
    }
    p = *(u8 **)(a0 + 0x68);
    e = D_L09_001E009C + (*(s32 *)(p + 0xCD0) << 8);
    {
        u8 *g = D_L09_001E2B80;
        if (*(s32 *)(g + 0x144) != 0) {
            func_L01_003E8BD0(0, 0, 7.7f, 0.003f);
            func_L01_003E8D48(0, 0.0755727515f);
        }
    }
    if ((a0[0x34] ^ 1) & 1) {
        func_L02_003FB148(9, 0, *(f32 *)(p + 0x30) / (f32)*(s16 *)(p + 0x34));
        if ((a0[0x34] ^ 1) & 1) {
            u8 *m;
            saved = a0[0x94];
            m = (u8 *)func_L01_00447490(a0, -1, 0);
            if (m != 0) {
                f32 v = *(f32 *)(p + 0x30);
                f32 d = v - *(f32 *)(m + 0x2C);
                f32 lim = (f32)*(s16 *)(p + 0x34) * *(f32 *)(p + 0xD4C);
                if (d < lim) {
                    *(f32 *)(m + 0x2C) = v - lim + 1.0f;
                }
                if (func_00382468(5) == 0) {
                    func_003A52A0(7, 0, a0);
                }
            }
            func_L01_00452FB0(a0, p + 0xD0, 0, 0, 0);
            if ((u8)(a0[0x94] - 0x16) < 2) {
                a0[0x94] = saved;
            }
        }
    }
    if (e != 0) {
        if (p[0xD2C] != 0) {
            func_L09_003BF2F8(a0);
        }
        *(long *)(e + 0x38) = *(long *)(a0 + 0x38);
    }
    if (*(f32 *)(p + 0x30) > 0.0f) {
        if (func_0038CB00(p + 0xD32) != 0 || *(f32 *)(p + 0x30) / 250.0f < (f32)p[0xD43]) {
            for (q = D_L09_0021CDA0[*(s32 *)(p + 0xD28)];
                 (*(s32 *)(p + 0xD28) & 0xFF) != 0xFF && *(s32 *)(p + 0xD28) <= D_L09_001E00D8_sda && q != 0 &&
                 ((s16)q[-1] >= 0 || q == D_L09_0021CDA0[*(s32 *)(p + 0xD28)]);
                 q++) {
                t = D_L09_001E009C + ((*q & 0x7FFF) << 8);
                if (t == 0) {
                    break;
                }
                func_L02_003A02D8(t, 0);
            }
            *(s16 *)(p + 0xD32) = 6000;
            if (*(f32 *)(p + 0x30) / 250.0f < (f32)p[0xD43]) {
                p[0xD43]--;
            }
        }
    }
    if (a0[0x31] != 0) {
        if (func_L01_0040E548(D_L09_001E2B80, a0 + 0x10) < 4096.0f) {
            func_L01_004472C0(a0);
            a0[0x6F] = 0x3C;
        }
    }
    func_L01_0044E850(a0, p + 0xB80, 1, 0.0432000011f, 0.432000041f);
    return 0;
}
/* localdecomp:end func_L09_003BBF10 */

/* localdecomp:start func_L09_003BC288 */
extern u8 *D_L09_001E009C;
__asm__(".extern D_L09_001E009C, 16");
extern u8 D_001A4BE0[];
extern unsigned char D_0014271D[];
__asm__(".extern D_0014271D, 16");
extern void func_003C2880(void *);
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0039EF28(void);
extern void func_L01_00419248(s32);
extern void func_L01_00456230(void *, s32);
extern void func_L01_0043B510(s32);
extern void func_L01_004443E8(void *, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00445188(u8 *, u8);

void func_L09_003BC288(u8 *a0) {
    u8 *p = *(u8 **)(a0 + 0x68);
    u8 *e = D_L09_001E009C + (*(s32 *)(p + 0xCD0) << 8);
    u8 *h;
    if (a0[0x7F] != 0) {
        return;
    }
    h = D_001A4BE0;
    if (*(s32 *)(h + 0x2850) > 0
        && *(s32 *)(h + 0x25C4) != 0x6A && *(s32 *)(h + 0x25C4) != 0x7D) {
        *(s16 *)(h + 0x1DC) = 0x96;
        func_003C2880(e);
        func_L01_003303B8(e + 0x10, 0, 5, 5, 5, 5, 10, 1, 1.3f, 0.0f, 0.0f, 2.0f,
            0, 1, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
            0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        D_0014271D[0] = 1;
        func_0039EF28();
        func_L01_00419248(0x67);
        func_L01_00456230(D_L09_001E009C + (*(s32 *)(p + 0xD24) << 8), 1);
        func_L01_0043B510(*(s32 *)(p + 0xD5C));
        func_L01_004443E8(a0, 0, 3);
        func_L01_004450F0(a0, 1, 9);
        func_L01_00445188(a0, 0);
    }
}
/* localdecomp:end func_L09_003BC288 */

/* localdecomp:start func_L09_003BC450 */
extern PathSearchEntry D_L09_002A29E0[];
extern s32 *D_L09_0021E640[];
__asm__(".extern D_L09_0021E640, 16");
extern u8 D_001A4C60[];
extern f32 func_0038CF38(void *, void *);
extern s32 func_00382468(s32);
extern void func_L09_003BC7F0(u8 *, PathSearchEntry *, PathSearchEntry *, s32 *, s32, s32 *, s32 *, vu0_v4 *);
extern s32 func_L09_003BCE10(void *, void *, void *, s32 *, void *, s32 *);
extern void func_L09_003BD3E8(PathSearchEntry *, PathSearchEntry *, PathSearchEntry *, s32 *);
extern void func_L09_003BD560(u8 *, s32 *, s32, s32 *, s32);

void func_L09_003BC450(u8 *a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    PathSearchEntry open[10];
    PathSearchEntry closed[10];
    vu0_v4 vec;
    PathSearchEntry goal;
    s32 counter;
    s32 i;
    s32 j;
    s32 k;
    s32 best;
    f32 bestD;
    f32 d;
    f32 maxD;
    s32 *p;
    s32 *q;

    counter = 0;
    for (k = 0; k < 10; k++) {
        closed[k].id.index = -1;
        open[k].id.index = -1;
        closed[k].node = -1;
        D_L09_002A29E0[k].id.index = -1;
        D_L09_002A29E0[k].node = -1;
        open[k].node = -1;
        closed[k].entry = -1;
        D_L09_002A29E0[k].entry = -1;
        open[k].entry = -1;
        closed[k].exit = -1;
        D_L09_002A29E0[k].exit = -1;
        open[k].exit = -1;
        closed[k].parent.index = -1;
        D_L09_002A29E0[k].parent.index = -1;
        open[k].parent.index = -1;
        open[k].h = 0;
        open[k].g = 0;
        open[k].f = 0;
        closed[k].h = 0;
        closed[k].g = 0;
        closed[k].f = 0;
        D_L09_002A29E0[k].f = D_L09_002A29E0[k].g = D_L09_002A29E0[k].h = 0;
    }
    if (a4 == 0) {
        vec = *(vu0_v4 *)D_001A4C60;
    } else if (a4 == 1) {
        maxD = 0.0f;
        for (i = 0; i < a2; i++) {
            p = D_L09_0021E640[((s32 *)a1)[i]];
            best = -1;
            bestD = 0.0f;
            for (j = 0; j < *p; j++) {
                d = func_0038CF38(D_001A4C60, (u8 *)p + 0x10 + j * 16);
                if (bestD < d) {
                    bestD = d;
                    best = j;
                }
            }
            if (maxD < bestD) {
                maxD = bestD;
                vec = *(vu0_v4 *)((u8 *)p + 0x10 + best * 16);
            }
        }
    } else if (a4 == 2) {
        q = D_L09_0021E640[((s32 *)a1)[a2]];
        vec = *(vu0_v4 *)((u8 *)q + 0x10 + func_00382468(*q) * 16);
    }
    func_L09_003BC7F0(a0, &goal, open, (s32 *)a1, a2, (s32 *)a3, &counter, &vec);
    while (func_L09_003BCE10(&goal, open, closed, (s32 *)a1, (void *)a3, &counter) == 0) {
    }
    func_L09_003BD3E8(&goal, open, closed, (s32 *)a3);
    func_L09_003BD560(a0, (s32 *)a1, a2, (s32 *)a3, a4);
}
/* localdecomp:end func_L09_003BC450 */

/* localdecomp:start func_L09_003BC790 */
extern void func_L09_003BC450(u8 *, s32, s32, s32, s32);
extern s32 func_00382498(s32, s32);

void func_L09_003BC790(u8 *a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    u8 *p = *(u8 **)(a0 + 0x68);
    func_L09_003BC450(a0, a1, a2, a3, 0);
    *(s16 *)(p + 0xD38) = (f32)func_00382498(5, 10) * 50.0f;
}
/* localdecomp:end func_L09_003BC790 */

/* localdecomp:start func_L09_003BC7F0 */
typedef struct {
    s8 start_neighbors[4];
    u8 start_flags[4];
    s8 end_neighbors[4];
    u8 end_flags[4];
} PathExits;

/* Seed the route search from nearby path endpoints, or from both directions of the current path. */
void func_L09_003BC7F0(u8 *m, PathSearchEntry *goal, PathSearchEntry *out,
                       s32 *indices, s32 count, s32 *nodes, s32 *counter, vu0_v4 *target)
{
    extern s32 func_L06_004591F8(void *, void *, u8);
    extern s32 func_L09_003BD360(s32, s32, s8 *, s32 *);
    vu0_v4 temp;
    u8 *pv = *(u8 **)(m + 0x68);
    s32 *path, *testpath, *edgepath;
    s32 i, n, node, step;
    s32 near_node;
    s32 *near_path;
    f32 best, distance, dot;
    s8 *neighbors;
    u8 *flags;

    best = 99999997952.0f;
    for (i = 0; i < count; i++) {
        near_path = D_L09_0021E640[indices[i]];
        *(vu0_q *)&temp = *(vu0_q *)(m + 0x10);
        near_node = func_L06_004591F8(&temp, near_path, 0);
        distance = func_0038CF38(m + 0x10, (u8 *)near_path + 0x10 + near_node * 16);
        if (distance < best) {
            goal->node = near_node;
            best = distance;
            goal->id.index = i;
        }
    }
    best = 99999997952.0f;
    for (i = 0; i < count; i++) {
        near_path = D_L09_0021E640[indices[i]];
        *(vu0_q *)&temp = *(vu0_q *)target;
        near_node = func_L06_004591F8(&temp, near_path, 0);
        distance = func_0038CF38(target, (u8 *)near_path + 0x10 + near_node * 16);
        if (distance < best) {
            goal->exit = near_node;
            best = distance;
            goal->entry = i;
        }
    }

    testpath = D_L09_0021E640[indices[goal->id.index]];
    if ((goal->node == 0 || goal->node == testpath[0] - 1) &&
        *(s16 *)(pv + 0x258) == goal->node && *(f32 *)(pv + 0x25C) <= *(f32 *)(pv + 0x1C4)) {
        if (goal->node == 0) {
            neighbors = ((PathExits *)nodes)[goal->id.index].start_neighbors;
            flags = ((PathExits *)nodes)[goal->id.index].start_flags;
        } else {
            neighbors = ((PathExits *)nodes)[goal->id.index].end_neighbors;
            flags = ((PathExits *)nodes)[goal->id.index].end_flags;
        }
        n = 0;
        for (i = 0; i < 4; i++) {
            if (neighbors[i] == -1) {
                continue;
            }
            edgepath = D_L09_0021E640[neighbors[i]];
            out[n].id.index = (*counter)++;
            out[n].node = neighbors[i];
            out[n].entry = flags[i] ? 0 : *edgepath - 1;
            out[n].exit = (out[n].node == goal->entry) ? goal->exit : (flags[i] ? *edgepath - 1 : 0);
            out[n].parent = (PathSearchId){ .index = -1 };
            out[n].g = (out[n].node == goal->entry) ? (flags[i] ? goal->exit : *edgepath - goal->exit - 1) : *edgepath;
            out[n].h = func_L09_003BD360(out[n].node, out[n].exit, (s8 *)goal, indices);
            out[n].f = out[n].g + out[n].h;
            n++;
        }
        return;
    }

    path = D_L09_0021E640[indices[goal->id.index]];
    vec_sub_ab(&temp, m + 0x10, (u8 *)path + 0x10 + goal->node * 16);
    temp.z = 0.0f;
    best = func_0038CE68(m + 0xC0, &temp);
    step = -1;
    if (goal->node < path[0] - 1) {
        step = 1;
    }
    *(vu0_q *)&temp = *(vu0_q *)&D_L09_001D66B0;
    vec_sub_ab(&temp, m + 0x10, (u8 *)path + 0x10 + (goal->node + step) * 16);
    dot = func_0038CE68(m + 0xC0, &temp);
    {
        PathSearchEntry *second = &out[1];
        out[0].node = second->node = goal->id.index;
        out[0].parent = second->parent = (PathSearchId){ .index = -1 };
    }
    out[0].id.index = (*counter)++;
    out[1].id.index = (*counter)++;
    if (step > 0) {
        out[0].exit = *(u8 *)path - 1;
    } else {
        out[0].exit = 0;
    }
    if (step <= 0) {
        out[1].exit = *(u8 *)path - 1;
    } else {
        out[1].exit = 0;
    }
    if (best < 0.0f) {
        out[0].entry = goal->node;
        if (dot < 0.0f) {
            out[1].entry = goal->node + step;
        } else {
            out[1].entry = goal->node;
        }
    } else {
        out[0].entry = goal->node + step;
        if (dot < 0.0f) {
            out[1].entry = goal->node + step;
        } else {
            out[1].entry = goal->node;
        }
    }
    if (goal->id.index == goal->entry) {
        if (step > 0 ? (out[0].entry <= goal->exit && goal->exit <= out[0].exit)
                     : (out[0].entry >= goal->exit && goal->exit >= out[0].exit))
            out[0].exit = goal->exit;
        else if (step < 0 ? (out[1].entry <= goal->exit && goal->exit <= out[1].exit)
                          : (out[1].entry >= goal->exit && goal->exit >= out[1].exit))
            out[1].exit = goal->exit;
    }
    out[0].g = abs_asm(out[0].exit - out[0].entry);
    {
        s32 cost = func_L09_003BD360(out[0].node, out[0].exit, (s8 *)goal, indices);
        out[0].f = out[0].g + cost;
        out[1].g = abs_asm(out[1].exit - out[1].entry);
        out[0].h = cost;
    }
    node = func_L09_003BD360(out[1].node, out[1].exit, (s8 *)goal, indices);
    node++;
    out[1].h = node;
    out[1].f = out[1].g + node;
}
/* localdecomp:end func_L09_003BC7F0 */

/* localdecomp:start func_L09_003BCE10 */
typedef struct {
    s8 n0[4];
    u8 fl0[4];
    s8 n1[4];
    u8 fl1[4];
} N_003BCE10;

extern s32 *D_L09_0021E640[];
__asm__(".extern D_L09_0021E640, 16");
extern s32 func_L09_003BD360(s32, s32, s8 *, s32 *);

s32 func_L09_003BCE10(void *goal, void *openv, void *closedv, s32 *a3, void *nodes, s32 *counter) {
    s8 *a0 = goal;
    PathSearchEntry *open = openv;
    PathSearchEntry *closed = closedv;
    N_003BCE10 *a4 = nodes;
    PathSearchEntry cur;
    s8 *list;
    u8 *flags;
    s32 *cnt;
    s32 i;
    s32 j;
    s32 n;
    s32 k;
    u8 best;
    s32 idx;
    s32 none;
    s32 fail;
    s32 found;
    s32 inOpen;
    s32 slot;

    fail = 1;
    best = 100;
    idx = -1;
    none = 1;
    for (i = 0; i < 10; i++) {
        if (open[i].node != -1 && open[i].f < best) {
            cur = open[i];
            best = cur.f;
            idx = i;
            none = 0;
        }
    }
    if (none) {
        return -1;
    }
    for (n = 0; n < 10; n++) {
        if (open[n].node == a0[2] && open[n].exit == a0[3]) {
            return 1;
        }
    }
    for (j = 0; j < 10; j++) {
        if (closed[j].node == -1) {
            fail = 0;
            closed[j] = cur;
            open[idx].id.index = -1;
            open[idx].node = -1;
            open[idx].entry = -1;
            open[idx].exit = -1;
            open[idx].h = 0;
            open[idx].parent.index = -1;
            open[idx].g = 0;
            open[idx].f = 0;
            break;
        }
    }
    if (fail) {
        return -1;
    }
    if (cur.exit == 0) {
        list = a4[cur.node].n0;
        flags = a4[cur.node].fl0;
    } else {
        list = a4[cur.node].n1;
        flags = a4[cur.node].fl1;
    }
    for (k = 0; k < 4; k++) {
        if (list[k] == -1) {
            continue;
        }
        cnt = D_L09_0021E640[a3[list[k]]];
        found = 0;
        for (j = 0; j < 10; j++) {
            if (list[k] == closed[j].node
                && closed[j].exit == (list[k] == a0[2] ? a0[3] : (flags[k] ? *cnt - 1 : 0))) {
                found = 1;
                break;
            }
        }
        if (found) {
            continue;
        }
        inOpen = 0;
        slot = -1;
        for (n = 0; n < 10; n++) {
            if (list[k] == open[n].node
                && open[n].exit == (list[k] == a0[2] ? a0[3] : (flags[k] ? *cnt - 1 : 0))) {
                slot = n;
                inOpen = 1;
                break;
            }
            if (open[n].node == -1 && slot == -1) {
                slot = n;
            }
        }
        if (!inOpen) {
            open[slot].id.index = (*counter)++;
            open[slot].node = list[k];
            open[slot].entry = flags[k] ? 0 : *cnt - 1;
            open[slot].exit = (open[slot].node == a0[2]) ? a0[3] : (flags[k] ? *cnt - 1 : 0);
            open[slot].parent.encoded = cur.id.encoded;
            open[slot].g = (open[slot].node == a0[2]) ? cur.g + (flags[k] ? a0[3] : *cnt - a0[3] - 1) : cur.g + *cnt;
            open[slot].h = func_L09_003BD360(open[slot].node, open[slot].exit, a0, a3);
            open[slot].f = open[slot].g + open[slot].h;
        } else if (((open[slot].node == a0[2]) ? cur.g + (flags[k] ? a0[3] : *cnt - a0[3] - 1) : cur.g + *cnt) < open[slot].g) {
            open[slot].entry = flags[k] ? 0 : *cnt - 1;
            open[slot].parent.encoded = cur.id.encoded;
            open[slot].g = (open[slot].node == a0[2]) ? cur.g + (flags[k] ? a0[3] : *cnt - a0[3] - 1) : cur.g + *cnt;
            open[slot].h = func_L09_003BD360(open[slot].node, open[slot].exit, a0, a3);
            open[slot].f = open[slot].g + open[slot].h;
        }
    }
    for (i = 0; i < 10; i++) {
        if (open[i].node == a0[2] && open[i].exit == a0[3]) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L09_003BCE10 */
