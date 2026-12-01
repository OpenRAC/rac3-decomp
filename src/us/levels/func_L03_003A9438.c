/* NTSC-U counterpart of func_L03_003AAD60 (src/levels/shared/L03_003AAD60.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L03_003A9438 */
typedef struct R_003AAD60 {
    f32 x0;
    s32 x4;
    s32 x8;
    f32 xC;
    s32 x10;
    u8 x14;
    u8 x15;
    u8 x16;
    u8 x17;
    u8 x18;
    u8 x19;
    u8 x1A;
    u8 pad1B;
    s32 x1C;
} R_003AAD60;


typedef struct M_003AAD60 {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 x20;
    u8 pad21[0x30 - 0x21];
    u8 x30;
    u8 x31;
    u8 pad32[0x34 - 0x32];
    u16 x34;
    u8 pad36[0x68 - 0x36];
    void *x68;
    u8 pad6C[0x78 - 0x6C];
    s32 x78;
    u8 pad7C[0x96 - 0x7C];
    u16 x96;
    u8 pad98[0xAA - 0x98];
    s16 xAA;
    u8 padAC[0xB2 - 0xAC];
    u16 xB2;
    u8 padB4[0xC0 - 0xB4];
    u8 xC0[0x30];
    u8 padF0[0xF8 - 0xF0];
    f32 xF8;
} M_003AAD60;

typedef struct W_003AAD60 {
    s32 x0;
    s32 x4;
    s32 x8;
} W_003AAD60;

typedef struct H_003AAD60 {
    u8 pad0[0x40];
    u8 x40[0x40];
    vu0_v4 pos;
    u8 pad90[0x98 - 0x90];
    u8 x98[0x100 - 0x98];
    vu0_v4 x100;
    u8 pad110[0x222 - 0x110];
    u16 x222;
    u8 pad224[0x238 - 0x224];
    s32 x238;
    u8 pad23C[0xC08 - 0x23C];
    s32 xC08;
    u8 padC0C[0x1228 - 0xC0C];
    s32 x1228;
    u8 pad122C[0x25C0 - 0x122C];
    u8 *x25C0;
    s32 x25C4;
    u8 pad25C8[0x25F8 - 0x25C8];
    s32 x25F8;
} H_003AAD60;

typedef struct G_003AAD60 {
    u8 pad0[0x14];
    u8 x14;
} G_003AAD60;

typedef struct T_003AAD60 {
    u8 pad0[0x10];
    s32 x10;
    u8 pad14[0xF0 - 0x14];
} T_003AAD60;

typedef struct C_003AAD60 {
    u8 pad0[0x3C];
    s16 x3C;
    u8 pad3E[0x48 - 0x3E];
    s16 x48;
    u8 pad4A[0x76 - 0x4A];
    u16 x76;
    u8 pad78[0x9E - 0x78];
    u16 x9E;
} C_003AAD60;

typedef struct K_003AAD60 {
    u8 pad0[0xE04];
    u16 xE04;
    u8 padE06[0x10608 - 0xE06];
    u16 x10608;
} K_003AAD60;

typedef struct E_003AAD60 {
    s32 x0;
    u8 pad4[0x24 - 0x4];
    s32 x24;
} E_003AAD60;

typedef struct V_003AAD60 {
    M_003AAD60 *x0;
    s32 x4;
    u8 pad8[0x14 - 0x8];
    f32 x14;
    s32 x18;
    M_003AAD60 *x1C;
    u8 pad20[4];
    s32 x24;
    s32 x28;
    s32 x2C;
    M_003AAD60 *x30;
    M_003AAD60 *x34;
    M_003AAD60 *x38;
    M_003AAD60 *x3C;
    M_003AAD60 *x40;
    s32 x44;
    s32 x48;
    s32 x4C;
    s32 x50;
    s32 x54;
    f32 x58;
    f32 x5C;
    u8 x60;
    u8 x61;
    u8 x62;
    u8 pad63;
    s32 x64;
    s32 x68;
    u8 pad6C[0x70 - 0x6C];
    u8 x70[0xD0 - 0x70];
    f32 xD0;
    u8 padD4[0x1F0 - 0xD4];
    R_003AAD60 rec[4];
    u8 pad270[0x830 - 0x270];
    s32 x830;
    s32 x834;
    s32 x838;
    u8 pad83C[4];
    s32 x840;
    s32 x844;
    s32 x848;
} V_003AAD60;

typedef struct { u8 pad[0x464]; u8 spent[1]; } S_003AAD60;
extern S_003AAD60 D_L03_00235A80;
extern u8 D_001BBE90[];
extern s32 D_001D545C;
extern u8 *D_001D52FC;
extern H_003AAD60 D_001A4BE0;
extern G_003AAD60 D_001425C0;
extern u8 D_00142CB4[];
extern u16 D_00143954[];
extern u8 D_001A30B0[];
extern C_003AAD60 D_001CCFD0;
extern K_003AAD60 D_001A7E18;
extern T_003AAD60 D_L03_002C4A00[];
extern E_003AAD60 D_L03_002E5330;
extern f32 D_L03_001E92A0[];
extern f32 D_L03_001E2964[];
extern u8 D_L03_001E2540[];
extern u8 D_L03_001DE670[];
extern u8 D_L03_001DE680[];
extern u8 D_L03_001DE690[];
extern u8 D_L03_001DE6A8[];
extern u8 D_L03_001DE6B8[];
extern u8 D_L03_001DE6C8[];
extern u8 D_L03_001DE6D8[];
extern u8 D_L03_001DE6E8[];
extern u8 D_L03_001DE6F8[];
extern u8 D_L03_001DE708[];
extern u8 D_L03_001DE718[];
extern u8 D_L03_001DE728[];
extern u8 D_L03_001DE738_003A9438[];
extern u8 D_L03_001DE748_003A9438[];
__asm__(".extern D_L03_001DE600, 4");
extern s32 D_L03_001DE600;
__asm__(".extern D_L03_001DE604, 4");
extern s32 D_L03_001DE604;
__asm__(".extern D_L03_001DE614, 4");
extern s32 D_L03_001DE614;
__asm__(".extern D_L03_001DE61C, 4");
extern f32 D_L03_001DE61C;
__asm__(".extern D_L03_001DE640, 4");
extern f32 D_L03_001DE640;
__asm__(".extern D_L03_001DE650, 8");
extern vu0_v4 D_L03_001DE650 __attribute__((section(".sdata")));
__asm__(".extern D_L03_001DE660, 8");
extern vu0_v4 D_L03_001DE660 __attribute__((section(".sdata")));
extern f32 D_L03_001DF350[1];
extern f32 D_L03_001DF3F0;
extern f32 D_L03_001DF3F4;
extern u8 D_L03_001DF3E4;
extern u8 D_L03_001DF3E5;
extern u8 D_L03_001DF3E6;
extern s32 D_L03_001DF540;

extern void func_L03_003ACFA8(void);
extern void func_L03_003AD1F8(void);
extern void func_L03_003AD320(void);

extern void func_0013C1A0(s32);
extern void func_0013C1D0(s32);
extern void func_0013D3D0(s32);
extern s32 func_0037E1D8(s32);
extern s32 func_0037E208(s32, s32);
extern void func_0037E568(s32, s32, s32, f32, f32, f32, f32);
extern f32 func_003887C8(void *, void *);
extern f32 func_00388800(void *, void *);
extern void func_00388830(void *, void *, f32);
extern void func_003888C8(void *, void *, void *);
extern f32 func_00388A28(f32, f32);
extern f32 func_00389380(f32, f32);
extern f32 func_00389468(f32, f32);
extern void func_00395C48(s32);
extern s32 func_00395E18(s32);
extern s32 func_0039BEC0_003A9438(s32, s32, void *, s32, s32);
extern void func_0039BF98(s32, s32);
extern void func_0039FB08(s32);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_003BD360(void *);
extern void func_003BDA38(void *, s32, void *);
extern f32 func_003BEBF8(f32 *, f32, f32);
extern void func_003BF640(void *, f32);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern void func_L01_003E94A0(s32, void *);
extern void func_L01_003E9510(s32, void *);
extern void func_L01_003E9588(s32, void *, void *, s32, s32, s32);
extern void func_L01_003E9730(s32, s32);
extern void func_L01_005122D8(void *);
extern void func_L01_00402498(void *, void *);
extern void func_L01_004026A0(void *, void *);
extern s32 func_L01_00417F60(s32, s32);
extern void func_L01_00418028(void);
extern void func_L01_00441FB8(u8 *, s32, s32);
extern void func_L01_00445558(void *, void *, f32, f32);
extern void func_L01_0044B5C8(void *, void *, s32, f32, f32);
extern s32 func_L01_0044F2E8(s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L01_00452EC8(void *);
extern void func_L01_00452F40(void *, s32);
extern void func_L01_0045BE58(s32, s32);
extern void func_L01_0045D318(void *);
extern s32 func_L01_004759A8(void);
extern void func_L01_00475A28(void);
extern s32 func_L01_00477B88(void);
extern s32 func_L01_00477BD0(void);
extern s32 func_L01_004780F8(void);
extern void func_L01_00478140(void);
extern void func_L03_004E9B18_003A9438(s32, s32);
extern void func_L01_00500F10(s32);
extern void func_L01_0050BB98(s32, s32, f32);
extern void func_L01_0050DA68(void *, s32, f32);
extern s32 func_L01_0050DAC0(void);
extern u8 *func_L03_00348048(void *);
extern void func_L03_003480D8(void *, void *, void *, s32, s32, s32);
extern u8 *func_L03_003AAF40(u8 *, f32);
extern u8 *func_L03_003AB070(u8 *, void *, s32);
extern u8 *func_L03_003AB1A8(u8 *, u8 *);
extern void func_L03_003AB240(u8 *);
extern s32 func_L03_003AB770(u8 *);
extern void func_L03_003ABC48(void);
extern void func_L03_003ABE08(s32);
extern void func_L03_003ABF90(void *, s32);
extern s32 func_L03_003ABFD8(u8 *, s32, s32, s32, s32);
extern void func_L03_003AC160(u8 *);
extern void func_L03_003AC248(u8 *);
extern void func_L03_003AC290(u8 *);
extern void func_L03_003AC2C8(void *);
extern void func_L03_003AC310(void);
extern void func_L03_003AC3A0(u8 *);
extern void func_L03_003AC468(u8 *);
extern void func_L03_003AC560(u8 *, s32, s32);
extern void func_L03_003AC620(u8 *);
extern void func_L03_003ACB48(s32);
extern void func_L03_003ACB88(s32);
extern void func_L03_003ACCB8(s32);
extern void func_L03_003ACED8(u8 *);
extern void func_L03_003ACF48(void *);
extern void func_L03_003AD068(u8 *);
extern void func_L03_003AD110(u8 *);
extern void func_L03_003AD260(u8 *);
extern s32 func_L03_0043BF68(s32, s32, f32);

void func_L03_003A9438(M_003AAD60 *a0) {
    V_003AAD60 *v = a0->x68;
    vu0_v4 b;
    vu0_v4 a;
    vu0_v4 c;
    vu0_v4 d;
    vu0_v4 e;
    R_003AAD60 *rec;
    s32 i;
    s32 k;

    switch (a0->x20) {
    case 0: {
        s32 id; s32 bits;
        v->x48 = 0;
        func_L03_003AC2C8(a0);
        id = a0->xB2;
        if (D_L03_00235A80.spent[(s16)id] != 0
            || (bits = D_001BBE90[((s16)id >> 1) + (D_001D545C << 10)],
                (id & 1) ? (bits >> 4) & 7 : bits & 7)) {
            func_L03_003AC160((u8 *)a0);
        }
        func_L03_003AD260((u8 *)a0);
        *(vu0_q *)&a = *(vu0_q *)&b = *(vu0_q *)&a0->pos;
        a.z += 1.0f;
        b.z -= 1.0f;
        if (func_003CE740(&a, &b, 2, a0, 0) != 0) {
            a0->pos.z = D_L03_001E92A0[2];
        }
        v->x2C = 0;
        v->x18 = -1;
        if (v->x24 == -1) {
            v->x24 = func_0037E1D8(1000);
        }
        v->x834 = 0;
        func_L01_00441FB8((u8 *)a0, 1, -1);
        break;
    }
    case 1: {
        s32 bits; T_003AAD60 *tab;
        if (func_00388800(&D_001A4BE0.pos, &a0->pos) <= 2.5f
            && func_00389468(a0->xF8, func_00388A28(D_001A4BE0.pos.x - a0->pos.x, D_001A4BE0.pos.y - a0->pos.y)) < 1.5707964f
            && D_00142CB4[0] != 0) {
            if (!(D_L03_00235A80.spent[(s16)a0->xB2] != 0
                  || (bits = D_001BBE90[((s16)a0->xB2 >> 1) + (D_001D545C << 10)],
                      (a0->xB2 & 1) ? (bits >> 4) & 7 : bits & 7))
                || ((D_L03_00235A80.spent[(s16)a0->xB2] != 0
                     || (bits = D_001BBE90[((s16)a0->xB2 >> 1) + (D_001D545C << 10)],
                         (a0->xB2 & 1) ? (bits >> 4) & 7 : bits & 7))
                    && (*(s32 *)(D_001D52FC + 0x1A0) & 8))
                || (D_001D545C == 0x18 && v->x68 == 1)) {
                func_L01_0044F2E8(0, 0xD, 0x87A, 1, 0, 0, 0);
                if (D_001D545C == 0x18 && v->x64 == 1) {
                    func_L01_004026A0(func_L03_003ACFA8, a0);
                }
                tab = D_L03_002C4A00;
                if (func_00395E18(tab[D_001425C0.x14].x10) == 0) {
                    func_00395C48(tab[D_001425C0.x14].x10);
                    func_L01_004780F8();
                    break;
                }
                if (*(s32 *)(D_001D52FC + 0x1A4) & 0x10) {
                    if (D_001D545C == 0x18 || (*(s32 *)(D_001D52FC + 0x1A0) & 8)) {
                        v->x838 = 0;
                    } else {
                        v->x838 = 1;
                    }
                    v->x4C = D_001A4BE0.x1228;
                    D_001A4BE0.x25F8 = 0x14;
                    func_L01_004780F8();
                    D_001A4BE0.x238 = 0x25;
                    func_L01_00441FB8((u8 *)a0, 0xD, -1);
                    break;
                }
                if (D_001D545C == 0x18) {
                    if (*(s32 *)(D_001D52FC + 0x1A0) & 1) {
                        if (*(s32 *)(D_001D52FC + 0x1A0) & 2) {
                            if (v->x64 == 1) {
                                func_L01_00441FB8((u8 *)a0, 0xA, -1);
                            }
                        }
                    }
                }
            }
        }
        break;
    }
    case 4: {
        s32 n;
        rec = &v->rec[v->x2C];
        if (func_L01_00452EC8(a0)) {
            rec->x8 = rec->x10;
            rec->xC = rec->x0;
        }
        if (*(s32 *)(D_001D52FC + 0x1A4) & 0x800) {
            func_L03_003AC3A0((u8 *)a0);
            break;
        }
        n = v->x24 + v->x2C + v->x54 * v->x24;
        if (rec->x4 != -1) {
            n += rec->x4;
        }
        func_0013D3D0(n);
        v->x0->x34 &= 0xFF7F;
        if (*(s32 *)(D_001D52FC + 0x1A4) & 0x10) {
            func_L01_00441FB8((u8 *)a0, 9, -1);
            break;
        }
        switch (rec->x17) {
        case 1:
            if (v->x54 % rec->x10 == 1) {
                s32 cnt = v->x54 / rec->x1C;
                if (rec->x18 < cnt) {
                    cnt = rec->x18;
                } else if (cnt < rec->x19) {
                    cnt = rec->x19;
                }
                func_L03_003ABFD8((u8 *)a0, func_0037E208(cnt - 1, cnt), rec->x14, rec->x15, rec->x16);
            }
            break;
        case 0:
        default:
            if (v->x54 % rec->x8 == 1) {
                func_L03_003ABFD8((u8 *)a0, func_0037E208(rec->x19, rec->x18), rec->x14, rec->x15, rec->x16);
            }
            if (v->x54 % rec->x1C == 1) {
                rec->x8 -= 20;
                if (rec->x8 < 60) {
                    rec->x8 = 60;
                }
            }
            break;
        }
        if (((W_003AAD60 *)v->x0->x68)->x8 == 4 || func_L03_003AB770((u8 *)a0)) {
            func_L03_003AB240((u8 *)a0);
        }
        func_L03_003ABF90(v->x1C, v->x2C);
        func_L03_003ABC48();
        func_L03_003AC560((u8 *)a0, 0x604040, 0x403030);
        v->x54++;
        func_L03_003AD068((u8 *)a0);
        if (v->x50 >= rec->x1A) {
            func_L01_00441FB8((u8 *)a0, 5, -1);
        }
        break;
    }
    case 16: {
        if (func_L01_00452EC8(a0)) {
            func_L03_003ACB48(0);
            v->x38 = (M_003AAD60 *)func_L03_003AAF40((u8 *)a0, D_L03_001DE614 * 2);
            v->x40 = (M_003AAD60 *)func_L03_003AB1A8((u8 *)a0, (u8 *)v->x38);
            v->x3C = (M_003AAD60 *)func_L03_003AB070((u8 *)a0, v->x38, v->x4);
            v->x44 = 0x55200000;
            v->x4 = 0x20;
            func_L03_003ABE08(0);
        }
        func_003BDA38(v->x38, 0x42, &a);
        *(vu0_q *)&b = *(vu0_q *)D_L03_001E2540;
        func_00388830(&c, v->x38->xC0, D_L03_001DE614);
        vec_add_ab(&b, &c, &b);
        if (func_003887C8(&a, &b) <= 0.5f) {
            func_003BD360(v->x0);
            func_003BD360(v->x30);
            func_003BD360(v->x1C);
            v->x0 = v->x38;
            v->x30 = v->x40;
            v->x1C = v->x3C;
            v->x38 = 0;
            v->x40 = 0;
            v->x3C = 0;
            v->x54 = 0;
            v->x50 = 0;
            func_L03_003ACED8((u8 *)a0);
            func_L03_003ACB48(1);
            func_L01_00441FB8((u8 *)a0, 4, -1);
            break;
        }
        vec_sub_ab(&d, &b, &a);
        func_00388830(&d, &d, D_L03_001DE61C * (1.0f / 60.0f));
        func_00388830(&e, &d, (D_L03_001DE61C + 2.0f) * (1.0f / 60.0f));
        vec_add_ab(&v->x0->pos, &v->x0->pos, &e);
        vec_add_ab(&v->x38->pos, &v->x38->pos, &d);
        vec_add_ab(&v->x30->pos, &v->x30->pos, &e);
        vec_add_ab(&v->x40->pos, &v->x40->pos, &d);
        vec_add_ab(&v->x1C->pos, &v->x1C->pos, &e);
        vec_add_ab(&v->x3C->pos, &v->x3C->pos, &d);
        func_L03_003ABF90(v->x1C, v->x2C - 1);
        func_L03_003ABF90(v->x3C, v->x2C);
        func_L03_003ABC48();
        break;
    }
    case 5: {
        s32 id;
        if (func_L01_00452EC8(a0)) {
            func_0039FE80(8, 0, a0);
            func_L01_00452F40(v->x30, 1);
            func_L03_003AC310();
            v->x2C++;
            func_L03_003ACF48(a0);
            if (v->x2C >= v->x28) {
                id = a0->xB2;
                if (id & 1) {
                    if (((D_001BBE90[((s16)id >> 1) + (D_001D545C << 10)] >> 4) & 7) != 7)
                        D_001BBE90[((s16)id >> 1) + (D_001D545C << 10)] += 0x10;
                } else {
                    if ((D_001BBE90[((s16)id >> 1) + (D_001D545C << 10)] & 7) != 7)
                        D_001BBE90[((s16)id >> 1) + (D_001D545C << 10)] += 1;
                }
                func_L03_003AC160((u8 *)a0);
                func_L01_00441FB8((u8 *)a0, 6, -1);
            } else {
                if (v->x838 == 1) {
                    v->x834 = 0;
                }
                func_L01_00441FB8((u8 *)a0, 0x10, -1);
            }
            return;
        }
        if (*(s32 *)(D_001D52FC + 0x1A4) & 0x10) {
            func_L01_00441FB8((u8 *)a0, 9, -1);
            break;
        }
        func_L03_003ABF90(v->x1C, v->x2C);
        func_L03_003ABC48();
        func_L03_003AC560((u8 *)a0, 0x406040, 0x304030);
        break;
    }
    case 6: {
        if (func_L01_00452EC8(a0)) {
            func_L03_003ACB48(0);
            func_L03_003ABE08(0);
        }
        func_003BDA38(v->x0, 0x40, &a);
        *(vu0_q *)&b = *(vu0_q *)D_L03_001E2540;
        if (func_003887C8(&a, &b) <= 0.5f) {
            func_L01_00441FB8((u8 *)a0, 9, -1);
        } else {
            vec_sub_ab(&c, &b, &a);
            func_00388830(&c, &c, (D_L03_001DE61C + D_L03_001DE61C) * (1.0f / 60.0f));
            vec_add_ab(&v->x0->pos, &v->x0->pos, &c);
            vec_add_ab(&v->x30->pos, &v->x30->pos, &c);
            vec_add_ab(&v->x1C->pos, &v->x1C->pos, &c);
            func_L03_003ABC48();
        }
        func_L03_003AC560((u8 *)a0, 0x406040, 0x304030);
        break;
    }
    case 19: {
        if (func_L01_00452EC8(a0)) {
            func_L03_003AD110((u8 *)a0);
        }
        func_003BDA38(v->x0, 0x41, &b);
        func_L01_00402498(func_L03_003AD1F8, a0);
        break;
    }
    case 7: {
        if (func_L01_00452EC8(a0)) {
            func_0039FE80(9, 0, a0);
            func_L03_003ACB88(1);
            if (v->x838 == 1) {
                v->x834 += 10;
                if (v->x834 > 50) {
                    v->x834 = 50;
                } else if (v->x834 < 0) {
                    v->x834 = 0;
                }
            }
            if (D_001D545C == 3) {
                if (D_L03_001DE604 >= 3) {
                    func_L01_00417F60(0x10A9, 0xE6);
                    D_L03_001DF350[0] = 0.5f;
                    func_L03_003ACCB8(1);
                    D_L03_001DE604 = 0;
                } else if (D_L03_001DE600 >= 3) {
                    func_L01_00417F60(0x10A8, 0xE5);
                    D_L03_001DF350[0] = 0.5f;
                    func_L03_003ACCB8(1);
                    D_L03_001DE600 = 0;
                }
            }
        }
        if (*(s32 *)(D_001D52FC + 0x1A4) & 0x10) {
            func_L01_00418028();
            func_L01_00441FB8((u8 *)a0, 9, -1);
            break;
        }
        if (*(s32 *)(D_001D52FC + 0x1A4) & 0x40) {
            W_003AAD60 *w;
            func_L01_00418028();
            func_L03_003ACCB8(0);
            D_L03_001DF350[0] = 0.0f;
            func_L03_003ABE08(0);
            func_L03_003AC248((u8 *)a0);
            w = v->x0->x68;
            w->x8 = func_0037E1D8(2);
            func_L01_0045D318(D_001D52FC);
            func_L03_003ACB88(0);
            func_L01_00441FB8((u8 *)a0, 8, -1);
            break;
        }
        func_L03_003ABF90(v->x1C, v->x2C);
        func_L03_003ABC48();
        func_L01_00402498(func_L03_003AD320, a0);
        func_L03_003AC560((u8 *)a0, 0x202060, 0x202040);
        break;
    }
    case 8: {
        if (func_L03_003AB770((u8 *)a0)) {
            func_003BEBF8(&v->x14, 1.0f, D_L03_001DE640 * (1.0f / 60.0f));
            D_L03_001DF350[0] = v->x14;
            if (1.0f <= v->x14) {
                func_L03_003AC290((u8 *)a0);
                func_L01_00441FB8((u8 *)a0, 3, -1);
            }
        }
        func_L03_003ABF90(v->x1C, v->x2C);
        func_L03_003ABC48();
        func_L03_003AC560((u8 *)a0, 0x604040, 0x403030);
        break;
    }
    case 9: {
        s32 t;
        func_L03_003AC2C8(a0);
        a0->x30 = 0x40;
        D_L03_001DF3F0 = v->x58;
        D_L03_001DF3F4 = v->x5C;
        D_L03_001DF3E4 = v->x60;
        D_L03_001DF3E5 = v->x61;
        D_L03_001DF3E6 = v->x62;
        v->x2C = 0;
        func_L03_003ACF48(a0);
        func_L03_003ABE08(1);
        func_L01_00500F10(0);
        func_003BDA38(a0, 0, &D_001A4BE0.pos);
        if (v->x18 >= 0x34) {
            v->x18 = -1;
        }
        t = v->x18;
        if (t != -1) {
            u8 *s = D_001A30B0 + t * 0x80;
            if (*(M_003AAD60 **)(s + 0xDC) == a0 && s[0xD0] != 0) {
                func_0039FB08(t);
            }
        }
        v->x18 = -1;
        func_003BD360(v->x0);
        func_003BD360(v->x1C);
        func_003BD360(v->x30);
        D_L03_001DE604 = 0;
        D_001A4BE0.x25F8 = v->x4C;
        D_L03_001DE600 = 0;
        func_L01_005122D8(a0);
        func_L01_0045BE58(v->x848, v->x844);
        func_0013C1D0(0x4D);
        func_L01_00441FB8((u8 *)a0, 0xB, -1);
        break;
    }
    case 11: {
        func_0039BF98(0, 0);
        func_L01_00477BD0();
        func_L01_00478140();
        func_L01_00475A28();
        func_L01_00441FB8((u8 *)a0, 1, -1);
        break;
    }
    case 13: {
        s32 r;
        D_001A4BE0.x238 = 0x25;
        if (func_L01_00452EC8(a0)) {
            func_003888C8(&b, &D_L03_001DE650, a0->xC0);
            vec_add_ab(&b, &b, &a0->pos);
            func_L01_0050DA68(&b, 0, func_00389380(a0->xF8, 3.1415927f));
        }
        r = func_L01_0050DAC0();
        if (r == 2 && D_001A4BE0.x25C0[0x42] == D_001A4BE0.x25C0[0x43]) {
            T_003AAD60 *tab = D_L03_002C4A00;

            if (func_00395E18(tab[D_001425C0.x14].x10) == 0) {
                func_00395C48(tab[D_001425C0.x14].x10);
            }
            D_001A4BE0.x25F8 = 0x14;
            func_L01_004780F8();
            func_L01_00441FB8((u8 *)a0, 0xE, -1);
            break;
        }
        if (a0->x96++ >= 0x12d) {
            func_L01_00500F10(0);
            D_001A4BE0.x25F8 = v->x4C;
            func_L01_00441FB8((u8 *)a0, 1, -1);
            break;
        }
        if (r == 0) {
            D_001A4BE0.x25F8 = v->x4C;
            func_L01_00441FB8((u8 *)a0, 1, -1);
        }
        break;
    }
    case 14: {
        D_001A4BE0.x238 = 0x25;
        if (func_L01_00452EC8(a0)) {
            func_L01_004759A8();
            func_L01_004780F8();
            func_L01_00477B88();
            func_L03_004E9B18_003A9438(0x74, 1);
            func_L01_0050BB98(0x4B, 0, 0.0f);
            vec_sub_ab(&b, D_L03_001E2540, &D_001A4BE0.pos);
            func_003888C8(&b, &b, D_001A4BE0.x40);
            func_L01_003E9588(0, D_L03_001E2540, D_L03_001E2540, 3, 120, 0);
            func_0039FE80(0xC, 0, a0);
            v->x14 = 0.0f;
        }
        func_003888C8(&b, &D_L03_001DE650, a0->xC0);
        vec_add_ab(&b, &b, &a0->pos);
        vec_sub_ab(&D_001A4BE0.x100, &b, &D_001A4BE0.pos);
        D_001A4BE0.x100.z = 0.0f;
        func_003BF640(&D_001A4BE0.x100, 0.012500001f);
        func_L01_00445558(D_001A4BE0.x98, 0, func_00389380(a0->xF8, 3.1415927f), 0.0174532942f);
        D_001A4BE0.x222 = 3;
        if (D_001A4BE0.xC08 & 2) {
            func_L01_0050BB98(0x4C, 0, 7.0f);
        }
        if (D_001A4BE0.x25C4 != 0x74) {
            func_L01_003E9730(0, 3);
            D_001A4BE0.x25F8 = v->x4C;
            func_L01_00441FB8((u8 *)a0, 1, -1);
        }
        func_003888C8(&a, &D_L03_001DE660, &D_001A4BE0);
        vec_add_ab(&a, &a, &D_001A4BE0.pos);
        qzero(&c);
        func_003BDA38(a0, 1, &d);
        c.z = func_00388A28(d.x - a.x, d.y - a.y);
        c.y = -func_00388A28(func_00388800(&a, &d), d.z - a.z);
        func_L01_003E94A0(0, &a);
        func_L01_003E9510(0, &c);
        if (a0->x96++ >= 0x3d) {
            func_L01_00441FB8((u8 *)a0, 0xF, -1);
        }
        break;
    }
    case 15: {
        D_001A4BE0.x238 = 0x25;
        func_003BDA38(a0, 0, &b);
        if (D_001A4BE0.xC08 & 2) {
            func_L01_0050BB98(0x4C, 0, 0.0f);
        }
        if (func_L01_00452EC8(a0)) {
            D_L03_001E2964[0] = 0.017453292f;
            func_0037E568(0, 0x28, 1, 0.017453292f, 0.005f, 0.2f, 0.0f);
        }
        D_001A4BE0.x222 = 3;
        if (a0->x96++ < 0x15) break;
        func_003BEBF8(&v->x14, 1.0f, 0.116666675f);
        D_L03_001DF350[0] = v->x14;
        if (a0->x96 < 0x29) break;
        D_L03_001E2964[0] = 1.1100293f;
        func_0037E568(0, 1, 0, 1.1100293f, 0.005f, 0.2f, 0.0f);
        func_L01_003E9730(0, 3);
        func_L01_00441FB8((u8 *)a0, 2, -1);
        break;
    }
    case 3: {
        if (func_L01_00452EC8(a0)) {
            v->x830 = 0;
            if (D_001CCFD0.x76 != 6 && D_001CCFD0.x76 != 7) {
                D_001CCFD0.x76 = 5;
            }
            if (D_001CCFD0.x9E != 6 && D_001CCFD0.x9E != 7) {
                D_001CCFD0.x9E = 5;
            }
            func_L01_00418028();
        }
        v->x0->x34 &= 0xFF7F;
        v->x1C->x34 &= 0xFF7F;
        func_L03_003AC560((u8 *)a0, 0x604040, 0x403030);
        func_L03_003ABF90(v->x1C, v->x2C);
        func_L03_003ABC48();
        func_003BEBF8(&v->x14, 0.0f, D_L03_001DE640 * (1.0f / 60.0f));
        D_L03_001DF350[0] = v->x14;
        if (v->x14 == 0.0f) {
            if (D_001D545C == 3 && D_001A7E18.xE04 == 0 && D_00143954[0] != 0) {
                if (func_L01_00417F60(0x15D6, 0x12B)) {
                    if (D_001A7E18.x10608 == 0) {
                        D_001A7E18.x10608 = 1;
                    }
                    func_L03_003ACCB8(1);
                    func_L01_00441FB8((u8 *)a0, 0x11, -1);
                } else if (++v->x830 >= 0x1f) {
                    func_L01_00441FB8((u8 *)a0, 4, -1);
                }
            } else {
                func_L01_00441FB8((u8 *)a0, 4, -1);
            }
        }
        break;
    }
    case 17: {
        if ((D_L03_002E5330.x0 == 0 && D_L03_002E5330.x24 == -1)
            || (*(unsigned long *)(D_001D52FC + 0x1A0) & 0xF000000000)) {
            func_L01_00418028();
            func_L01_0045D318(D_001D52FC);
            func_L03_003ACCB8(0);
            D_L03_001DF350[0] = 0.0f;
            func_L01_00441FB8((u8 *)a0, 4, -1);
        }
        break;
    }
    case 2: {
        if (func_0039BEC0_003A9438(7, 1, a0, 4, 0) == 0) {
            a0->x30 = 0xFF;
            a0->x34 &= 0xFF7F;
            v->x0 = (M_003AAD60 *)func_L03_003AAF40((u8 *)a0, D_L03_001DE614);
            v->x30 = (M_003AAD60 *)func_L03_003AB1A8((u8 *)a0, (u8 *)v->x0);
            v->x4 = 0x20;
            v->x1C = (M_003AAD60 *)func_L03_003AB070((u8 *)a0, v->x0, 0x20);
            v->x58 = D_L03_001DF3F0;
            v->x5C = D_L03_001DF3F4;
            D_L03_001DF3F0 = 100.0f;
            D_L03_001DF3F4 = 255.0f;
            v->x60 = D_L03_001DF3E4;
            v->x61 = D_L03_001DF3E5;
            v->x62 = D_L03_001DF3E6;
            D_L03_001DF3E4 = 0x3C;
            D_L03_001DF3E5 = 0x3F;
            D_L03_001DF3E6 = 0x41;
            func_L03_003AC620((u8 *)a0);
            v->x848 = D_001CCFD0.x3C == -1 ? D_001CCFD0.x48 : D_001CCFD0.x3C;
            func_L01_0045BE58(v->x840, v->x844);
            func_0013C1A0(0x4D);
            func_L01_00441FB8((u8 *)a0, 3, -1);
        } else {
            D_L03_001DF350[0] = 0.0f;
            func_L01_00441FB8((u8 *)a0, 1, -1);
        }
        break;
    }
    case 18: {
        if (*(s32 *)(D_001D52FC + 0x1A4) & 0x800) {
            func_L03_003AC468((u8 *)a0);
        }
        break;
    }
    case 10: {
        M_003AAD60 *m;
        if (func_L01_00452EC8(a0)) {
            v->x34 = (M_003AAD60 *)func_L03_00348048(a0);
            func_L03_003480D8(v->x34, &v->x24, D_L03_001DE670, 0, 1, 1000000);
            func_L03_003480D8(v->x34, &v->x28, D_L03_001DE680, 0, 1, 4);
            for (i = 0; i < 4; i++) {
                s32 *p = &v->rec[i].x10;
                func_L03_003480D8(v->x34, p, D_L03_001DE690, 4, *p, *p);
                func_L03_003480D8(v->x34, &v->rec[i].x0, D_L03_001DE6A8, 1, 1, 4);
                func_L03_003480D8(v->x34, &v->rec[i].x4, D_L03_001DE6B8, 0, -1, 1000000);
                func_L03_003480D8(v->x34, &v->rec[i].x10, D_L03_001DE6C8, 0, 1, 1000);
                func_L03_003480D8(v->x34, &v->rec[i].x14, D_L03_001DE6D8, 2, 0, 100);
                func_L03_003480D8(v->x34, &v->rec[i].x15, D_L03_001DE6E8, 2, 10, 100);
                func_L03_003480D8(v->x34, &v->rec[i].x16, D_L03_001DE6F8, 2, 0, 100);
                func_L03_003480D8(v->x34, &v->rec[i].x17, D_L03_001DE708, 2, 0, 1);
                func_L03_003480D8(v->x34, &v->rec[i].x18, D_L03_001DE718, 2, 1, 8);
                func_L03_003480D8(v->x34, &v->rec[i].x19, D_L03_001DE728, 2, 0, 7);
                func_L03_003480D8(v->x34, &v->rec[i].x1A, D_L03_001DE738_003A9438, 2, 0, 100);
                func_L03_003480D8(v->x34, &v->rec[i].x1C, D_L03_001DE748_003A9438, 0, 0, 1000);
            }
        }
        func_L01_0044F2E8(0, 1, 0, 1, 0, 0, 0);
        m = v->x34;
        if (m == 0 || m->xAA != 0x118A || m->x20 == 0xFE || m->x20 == 0xFD) {
            func_L01_00441FB8((u8 *)a0, 1, -1);
        }
        break;
    }
    }
    v->xD0 = (D_L03_001DF540 % 359) * 0.017453292f;
    func_L01_0044B5C8(a0, v->x70, 3, 0.03f, 0.3f);
    if (a0->x31 != 0) {
        s32 period = 120;
        k = D_L03_001DF540 % period;
        a0->x78 = func_L03_0043BF68(0x404040, 0x202020, k * 6.2831855f / period - 3.1415927f);
    }
    a0->x96++;
}
/* localdecomp:end func_L03_003A9438 */
