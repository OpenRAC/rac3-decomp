/* NTSC-U counterpart of func_L01_0032A168 (src/levels/shared/L01_00329AD0.c). */
#include "common.h"
#include "vu0.h"
extern void func_L01_00441FB8(void *, s32, s32);
extern u8 *D_L01_001E009C;
extern u8 *D_L01_001E0180;
#include "vu0.h"
extern u8 *D_L01_001E009C;
#include "vu0.h"
extern u8 *D_L01_001E009C;

/* localdecomp:start func_L01_00329D10 */
extern s32 D_001D545C;
#include "vu0.h"

typedef struct {
    s32 w0;
    s32 w4;
    u8 b8;
    s8 c9;
    u8 ba;
    s8 cb;
    s8 cc;
    u8 bd;
    u8 pe;
    u8 bf;
    s32 w10;
    s32 w14;
    u8 p18[8];
    s32 w20[4];
    s32 w30;
    s32 w34;
    s8 c38;
    u8 b39;
    u8 b3a;
    u8 b3b;
} V_32A168;

typedef struct {
    u8 p0[0x20];
    u8 b20;
    u8 p21[0x47];
    V_32A168 *vars;
    u8 p6c[0x28];
    u8 b94;
    u8 p95[0x1B];
    u8 bb0;
    u8 pb1[0xB];
    u8 bbc;
} O_32A168;

typedef struct {
    u8 p0[0x80];
    f32 x80;
    f32 y84;
    f32 z88;
    u8 p8c[0xC];
    f32 f98;
    u8 p9c[0x25C4 - 0x9C];
    s32 w25C4;
    u8 p25C8[0x2850 - 0x25C8];
    s32 w2850;
} H_32A168;

typedef struct {
    u8 p0[0x26];
    s16 h26;
    u8 p28[0x48];
    vu0_q q70;
} G_32A168;

typedef struct {
    u8 p0[0x24];
    void (*f24)(s32, s32);
    u8 p28[0x1C];
    void (*f44)(s32);
} Vt_32A168;

typedef struct {
    u8 p0[0x30];
    u8 b30;
    u8 p31[3];
    u16 h34;
    u8 p36[0x2E];
    void (*f64)(u8 *);
} E_32A168;

extern u8 D_001D5530[8];
__asm__(".extern D_001D5530, 16");
extern u8 D_001BBC40[][16];
extern u8 *D_001D52FC;
extern s32 D_L01_001DFBC0_00329D10;
extern s32 D_L01_001DFC14;
extern s32 D_L01_001E1900_00329D10;
extern s32 D_L01_001DFCA8;
extern f32 D_L01_001DF9D0;
extern s32 D_L01_001E6E30[];
extern s32 D_L01_001D6694;
extern s32 D_L01_001D6690;
extern s32 D_L01_002D1630[];
extern u8 D_00142CAD[];
extern u8 D_0014275D[];
extern u8 D_0014275C[];
extern u8 D_00142CA0[];
extern u8 D_00142CBE[];
extern u8 D_00142D62[];
extern u8 D_001426E0[];
extern u8 D_001BBDA2;
extern u8 D_L01_001DFF02;
extern u32 D_00142BA0[];
extern u8 D_L01_001EA840[];
extern s32 D_L01_001F3FC0[];
extern s16 **D_L01_002AF3D0[];
extern H_32A168 D_001A4BE0;
extern G_32A168 D_0016C580;
extern u8 D_001A4C60[];

extern void func_L01_00452F40(void *, s32);
extern s32 func_L01_00452F60(void *);
extern void func_003BD360(void *);
extern s32 func_0037E0F0(void *, s32, s32);
extern s32 func_0038E2E8(void *, s32);
extern s32 func_0038E440(void *);
extern void func_L01_004B6C20(void);
extern s32 func_L01_004B6C68(void);
extern void func_L01_004F12C0(void *, void *, s32, s32);
extern void func_L01_00449A50(s32);
extern void func_00399F90(void);
extern void func_L01_0044C9C8(s32, s32);
extern void func_L01_00438430(s32);
extern void func_L01_0049FDB0(u8 *, u8 *);
extern void func_0038E5B8(s32, s32);
extern void func_0039BEC0_00329D10(s32, s32, s32, s32, s32);
extern void func_00399C90(s32, s32);
extern void func_L01_004282C0(s32, s32);
extern Vt_32A168 *func_L01_00438468(s32, s32);
extern void func_L01_00416B38(s32);
extern void func_L01_0044F2E8(s32, s32, s32, s32, s32, s32, s32);
extern void func_003886E8(void *, void *, f32);
extern f32 func_003BE7F0(void *, s32, s32, f32);
extern void func_L01_0050DA68(void *, s32, f32);

void func_L01_00329D10(O_32A168 *o) {
    V_32A168 *v;
    s32 i;
    s32 j;
    s32 id;
    s32 g;
    s32 ok;
    s32 f;
    s16 **tbl;
    s16 *p;
    u8 *hero;
    E_32A168 *e;
    vu0_v4 vec;
    Vt_32A168 *vt;
    s32 c;
    u32 x;

    v = o->vars;
    if (D_001D545C == 0x11 && o->b20 == 0 && v->w10 != 0 && (D_001BBC40[D_001D545C][o->bb0] & 0x80)) {
        for (i = 0; i < 4; i++) {
            if (v->w20[i] >= 0) {
                func_L01_00452F40(D_L01_001E009C + (v->w20[i] << 8), 1);
            }
        }
        func_003BD360(o);
        return;
    }
    if (D_L01_001DFBC0_00329D10 <= 0) {
        return;
    }
    switch (o->b20) {
    case 0:
        if (v->c9 != -1 && D_001D5530[v->c9] != 0) {
            func_003BD360(o);
            return;
        }
        if (o->bb0 != 0xFF && (D_001BBC40[D_001D545C][o->bb0] & 0x80)) {
            func_003BD360(o);
            return;
        }
        func_L01_00441FB8(o, 1, -1);
    case 1:
        if (v->ba == 0 && func_L01_00452F60(o) == 0 && o->bbc == 0) {
            return;
        }
        v->ba = 1;
        func_L01_00441FB8(o, 2, -1);
    case 2:
        if (v->w14 != 0) {
            if (D_00142CAD[0] == 0) {
                return;
            }
            if (D_0014275D[0] == 0) {
                return;
            }
            if (D_001D545C == 0xD) {
                if ((*(s32 *)(D_001D52FC + 0x1A4) & 0x10) == 0) {
                    return;
                }
                if (D_L01_002D1630[0] == 0xC) {
                    return;
                }
            }
        }
        if (D_001D545C == 4 && D_L01_001D6694 == 6) {
            return;
        }
        if (v->ba == 0) {
            func_L01_00441FB8(o, 1, -1);
            return;
        }
        if (D_001A4BE0.w25C4 == 0x1C) {
            return;
        }
        if (D_001A4BE0.w25C4 == 0x31) {
            return;
        }
        if (D_001A4BE0.w2850 <= 0) {
            return;
        }
        if (D_L01_001D6694 != 0) {
            return;
        }
        if (v->w0 != -1 && func_0037E0F0(&D_001A4BE0.x80, v->w0, 0) == 0) {
            return;
        }
        ok = 1;
        D_L01_001E1900_00329D10 = D_L01_001DFC14;
        id = -1;
        if (D_L01_002AF3D0[D_001D545C] != 0 && D_L01_002AF3D0[D_001D545C][v->b8] != 0) {
            for (j = 0; D_L01_002AF3D0[D_001D545C][v->b8][j] != -1; j++) {
                id = D_L01_002AF3D0[D_001D545C][v->b8][j];
                if (v->bd == 0 && (v->w34 == -1 || (D_001BBC40[D_001D545C][v->w34] & 0x80)) &&
                    (D_00142BA0[(u32)id >> 2] & (1 << (id & 0x1F)))) {
                    continue;
                }
                if (func_0038E2E8(D_L01_001EA840, id) == 0 && j == 0) {
                    return;
                }
                ok = 0;
            }
        }
        if (ok != 0) {
            v->bf = 0;
            func_L01_00441FB8(o, 4, -1);
            return;
        }
        v->bf = 1;
        func_0038E440(D_L01_001EA840);
        if (D_L01_001DFBC0_00329D10 < 5 || D_L01_001DF9D0 >= 0.83f) {
            D_L01_001DF9D0 = 1.5f;
            func_L01_004B6C20();
        }
        func_L01_00441FB8(o, 3, -1);
        break;
    case 3:
        if (D_001D545C == 3 && v->b8 == 0) {
            D_L01_001DFC14 = 0;
        }
        if (D_001D545C == 0xA && (u32)(D_L01_001E6E30[0] - 5) < 2) {
            D_L01_001DFC14 = 0;
        }
        if (D_L01_001D6694 != 2) {
            if (D_L01_001DFBC0_00329D10 < 300 && D_L01_001DF9D0 > 0.7f) {
                D_L01_001DF9D0 = 1.5f;
            }
            if (v->w14 != 0 && D_001D545C == 0xD && D_L01_001D6690 != 6 && D_L01_001D6694 != 6) {
                vec.x = 260.53f;
                vec.y = 268.38f;
                vec.z = 100.0f;
                D_L01_001DFCA8 = 1;
                D_0016C580.h26 = 1;
                D_0016C580.q70 = *(vu0_q *)&vec;
            }
        }
        if (func_L01_004B6C68() == 0) {
            if (v->w4 != -1) {
                func_L01_004F12C0(D_L01_001E0180 + (v->w4 << 7) + 0x30, D_L01_001E0180 + (v->w4 << 7) + 0x70, 0, 1);
            }
            func_L01_00441FB8(o, 4, -1);
        }
        if (D_001D545C != 0 || v->c9 == -1 || func_L01_004B6C68() != 0) {
            goto chk;
        }
        f = 0;
        if (v->c9 != -1) {
            func_L01_00449A50(v->c9);
            func_00399F90();
            if (v->c9 != 0x18) {
                func_L01_0044C9C8(v->c9, 0);
            }
            f = 1;
        }
        if (o->bb0 != 0xFF && (D_001BBC40[D_001D545C][o->bb0] & 0x80) == 0) {
            func_L01_00438430(o->bb0);
            f = 1;
        }
        if (v->cb != 0) {
            if (*(u32 *)((u8 *)v + 0xC) & 0xFFFF0000) {
                if (v->w4 != -1) {
                    func_L01_0049FDB0(D_L01_001E0180 + (v->w4 << 7) + 0x30, D_L01_001E0180 + (v->w4 << 7) + 0x70);
                } else {
                    func_L01_0049FDB0((u8 *)o + 0x10, (u8 *)o + 0xF0);
                }
            }
        }
        if (v->cc != -1) {
            if (v->b39 == 0) {
                func_0038E5B8(v->cc, 1);
            } else {
                D_L01_001D6694 = 3;
                D_L01_001D6690 = -2;
                func_0039BEC0_00329D10(6, 2, 1, v->cc, 0);
            }
        } else if (f != 0 || v->bf != 0) {
            func_00399C90(0, -1);
        }
    chk:
        if (o->b20 != 4) {
            break;
        }
    case 4:
        D_L01_001DFC14 = D_L01_001E1900_00329D10;
        g = 0;
        if (v->c9 != -1) {
            func_L01_00449A50(v->c9);
            func_00399F90();
            func_L01_0044C9C8(v->c9, 0);
            if (v->c38 != -1) {
                func_L01_00449A50(v->c38);
                func_00399F90();
                func_L01_0044C9C8(v->c38, 1);
            }
            g = 1;
        }
        if (o->bb0 != 0xFF && (D_001BBC40[D_001D545C][o->bb0] & 0x80) == 0) {
            func_L01_00438430(o->bb0);
            g = 1;
        }
        if (v->w10 != 0) {
            if (D_001D545C == 0x13) {
                D_001426E0[0x82] |= 1;
                func_00399F90();
            } else if (D_001D545C == 0x11) {
                if (D_00142CA0[0x22] == 0) {
                    D_00142CA0[0x22] = 1;
                    D_00142D62[0] = 1;
                    func_00399F90();
                    func_L01_0044F2E8(0, 0xF, 0x14EB, 0xB4, 0, 0, 0);
                }
            } else if (D_001D545C == 7) {
                if (D_00142CBE[0] == 0) {
                    func_L01_00416B38(0x1E);
                    func_L01_0044F2E8(0, 0xF, 0xAF0, 0xB4, 0, 0, 0);
                }
            } else {
                D_0014275C[0] = 1;
            }
            g = 1;
        }
        if (v->cb > 0 && (*(u32 *)((u8 *)v + 0xC) & 0xFFFF0000)) {
            if (v->w4 != -1) {
                func_L01_0049FDB0(D_L01_001E0180 + (v->w4 << 7) + 0x30, D_L01_001E0180 + (v->w4 << 7) + 0x70);
            } else {
                func_L01_0049FDB0(D_001A4C60, D_001A4C60 + 0x10);
            }
        }
        for (i = 0; i < 4; i++) {
            if (v->w20[i] >= 0) {
                func_L01_00452F40(D_L01_001E009C + (v->w20[i] << 8), 1);
            }
        }
        if (D_001D545C == 0x16) {
            if (v->w20[0] >= 0) {
                vt = func_L01_00438468(0x19E1, 0x6C);
                vt->f24(0, 0);
                vt->f44(1);
                D_001BBC40[0x16][2] = 0x80;
                D_L01_001DFF02 = 0x80;
                x = ((D_001D545C & 0x1F) << 11) | 0x64;
                D_001426E0[0x72] = x;
                D_001426E0[0x71] = x >> 8;
            }
        }
        if (v->cc != -1) {
            if (D_001D545C == 0xA && v->b8 == 0) {
                func_L01_004282C0(1, 0);
            } else if (v->cc == D_001D545C) {
                if (D_L01_001F3FC0[3] > 0) {
                    func_L01_004282C0(1 - D_L01_001F3FC0[0], 0);
                } else {
                    goto lab_a40;
                }
            } else {
            lab_a40:
                if (v->b39 == 0) {
                    func_0038E5B8(v->cc, 1);
                } else {
                    D_L01_001D6694 = 3;
                    D_L01_001D6690 = -2;
                    func_0039BEC0_00329D10(6, 2, 1, v->cc, 0);
                }
            }
        } else if (g != 0 || v->bf != 0) {
            if (v->cb != v->cc) {
                func_00399C90(0, -1);
            }
        }
        if (v->w30 != -1) {
            e = (E_32A168 *)(D_L01_001E009C + (v->w30 << 8));
            func_L01_00452F40(e, 1);
            e->h34 &= ~2;
            e->b30 = 0xFF;
            e->f64((u8 *)e);
        }
        if (v->b3a != 0) {
            func_003886E8(&vec, &D_001A4BE0, 3.0f);
            vec_add_ab(&vec, &vec, &D_001A4BE0.x80);
            vec.z += 0.5f;
            vec.z = func_003BE7F0(&vec, 0, 0, 0.5f);
            if (fabs_asm(D_001A4BE0.z88 - vec.z) > 0.3f) {
                return;
            }
            func_L01_0050DA68(&vec, 1, D_001A4BE0.f98);
        }
        if (v->b3b != 0 && o->b94 == 3) {
            func_0039BEC0_00329D10(5, 1, 6, 0, 0);
        }
        func_003BD360(o);
        break;
    }
}
/* localdecomp:end func_L01_00329D10 */
