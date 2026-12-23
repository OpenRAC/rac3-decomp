/* NTSC-U counterpart of func_00381250 (src/boot_elf/text/381250.c). */
#include "common.h"

/* localdecomp:start func_U_00381280 */
typedef struct { u8 p0[4]; s32 f4; u8 p8[4]; s32 fC; u8 p10[0x14]; s32 f24; s32 f28; s32 f2C; s32 f30; s32 f34; s32 f38; s32 f3C; s32 f40; } S_1A1ED0_00381250;
typedef struct { u8 p0[0x18]; u8 *f18; u8 p1C[0x5C]; s32 f78; } S_227580_00381250;
typedef struct { u8 p0[7]; u8 f7; u8 p8[0x1C]; s32 f24; u8 p28[0x14]; s16 f3C; u8 p3E[2]; u8 f40; u8 f41; u8 f42; u8 f43; s32 f44; u8 p48[6]; s16 f4E; u8 p50[0x1C]; s32 f6C; u8 p70[6]; s16 f76; u8 p78[0x44]; s32 fBC; u8 pC0[6]; s16 fC6; } S_1CCFD0_00381250;
typedef struct { u8 p0[0x18]; s32 f18; u8 p1C[0x14]; s32 f30; } S_16C580_00381250;
typedef struct { u8 p0[0x64C]; s32 f64C; u8 p650[0x38]; s32 f688; s32 f68C; } S_160C40_00381250;
typedef struct { s32 f0; u8 p4[0xB3]; u8 fB7; } S_143950_00381250;
typedef struct { u8 p0[0x15C]; s32 f15C; u8 p160[4]; s32 f164; } S_142430_00381250;
typedef struct { u8 p0[0x2C]; s32 f2C; } S_31CC80_00381250;
typedef struct { u8 p0[0x1A0]; s32 f1A0; s32 f1A4; } S_pad_00381250;
typedef struct { s32 a; s32 b; } E_00381250;

extern S_1A1ED0_00381250 D_001A1ED0_00381280;
extern S_227580_00381250 D_U_00227600;
extern S_1CCFD0_00381250 D_001CCFD0_00381280;
extern S_16C580_00381250 D_0016C580_00381250;
extern S_160C40_00381250 D_00160C40_00381280;
extern S_143950_00381250 D_00143950_00381280;
extern S_142430_00381250 D_00142430_00381280;
extern S_31CC80_00381250 D_U_0031CD00;
extern u8 D_U_001D5BDC;
extern s32 D_001D4BB4;
extern s32 D_001D4BB0;
extern s32 D_001D4B64;
extern s32 D_001D4B60;
extern s32 D_001D4B90;
extern s32 D_001D4BA0;
extern s32 D_001D4B4C;
extern s32 D_001A7430[];
extern s32 D_U_001D5B90;
extern s32 D_U_001D5B94;
extern s32 D_U_001D5B8C;
extern s32 D_U_001D9D88;
extern s32 D_U_001D9C48;
extern s32 D_U_001D5B9C;
extern s32 D_U_001D9DAC;
extern u8 D_U_0031CD50[];
extern void *D_U_001D9A20;
extern s32 D_U_001D5B74;
extern unsigned long D_001D4AC0;
extern s32 D_U_001D5750;
extern s32 D_U_001D574C;
extern s32 D_U_001D5738[2];
extern E_00381250 D_U_001D5758[1];
extern S_pad_00381250 *D_001D52FC_00381280;
extern s32 D_U_001D5680;
extern s32 D_U_001D5684;
extern s32 D_U_001D5688;
extern s32 D_U_001D568C;
extern s32 D_U_001D5690;
extern s32 D_U_001D5694;
extern s32 D_U_00227480[];
extern s32 D_001D4D40;
extern s32 D_00142BA4[];
extern s32 D_U_001D9D84;
extern f32 D_U_001D9D8C;
extern u8 D_001D5570[8];

/* Ps2EeAs reaches these through $gp only if it knows their size before the use. */
__asm__(".extern D_U_001D5750, 4");
__asm__(".extern D_U_001D574C, 4");
__asm__(".extern D_U_001D5738, 8");
__asm__(".extern D_U_001D5758, 8");
__asm__(".extern D_U_001D5680, 4");
__asm__(".extern D_U_001D5684, 4");
__asm__(".extern D_U_001D5688, 4");
__asm__(".extern D_U_001D568C, 4");
__asm__(".extern D_U_001D5690, 4");

extern void func_003A8630(void);
extern void func_003A1330(void);
extern void func_003A9050(void);
extern void func_U_003982E0(void);
extern void func_00387268(void);
extern void func_003A9108(void);
extern void func_003A9A40(void);
extern void func_0039A6E0(void);
extern s32 func_U_003A2858(s32, s32, s32);
extern void func_U_00392580(s32, long, long);
extern void func_U_003925D8(void);
extern void func_U_00392670(s32);
extern void func_U_00388320(void);
extern s32 func_0012C908_00381280(s32);
extern void func_U_003925B0(void);
extern s32 func_U_003A2A10(s32);
extern void func_U_003A0A20(u8 *, u32);
extern void func_U_003A14B0(s32 a, s32 idx);
extern void func_U_00399118(void);
extern void func_U_003A1008(void);
extern void func_U_00381228(void);
extern s32 func_U_003B3068(void);
extern void func_U_003A9440(void);
extern void func_U_003A93C0(void);
extern void func_U_003926F0(void);
extern void func_U_00392A68(s32);
extern void func_00381080(void);
extern void func_U_003A3E30(void);
extern void func_U_00381CC0(void);
extern s32 func_0013D3C8(void);
extern void func_0013D3C0(s32);
extern s32 func_U_00392E40();
extern s32 func_U_00392F98();
extern void func_U_0038E478(s32);
extern void func_U_003B3268(void);
extern void func_U_003B32A0();
extern long func_U_003A9AA0(s32 src, s32 dst, s32 w, s32 h);
extern void func_U_0038B148(s32, s32, s32, s32);
extern void func_U_003BB390(void);
extern s32 func_U_003E8780(s32, s32 *);
extern s32 func_U_003E7258();
extern s32 func_U_003E8708(s32);
extern void *func_U_003B51D8();
extern void func_U_003E7250(void *);
extern s32 func_U_003E8698(s32 arg0);
extern s32 func_U_003A4548(void);
extern void func_U_003A96B0(s32, unsigned long);
extern void func_U_003895C8(s32);
extern void func_U_003B3300(void);
extern void func_U_003B3370(s32);
extern void func_U_003B3338(void);
extern s32 func_U_003823F0(s32);
extern void func_U_0038EB10(f32, f32, f32, unsigned long, s32, s32, f32, s32, s32, unsigned long, f32, f32);
extern void func_U_003896F8(void);
extern void func_U_003A8D80(void);
extern void func_U_003A21F0();
extern void func_U_003B3B28(void);
extern void func_U_0039C6D8(void);
extern void func_U_0039B0A8(void);
extern void func_U_003A9560(s32);
extern void func_U_003884F0(void);
extern void func_U_003A7B40(void);

void func_U_00381280(void) {
    u8 *img;
    u8 *dst;
    u8 *lang;
    u8 *heap;
    s32 *p;
    s32 i;
    s32 state;
    s32 idx;
    s32 cnt;
    s32 mode;
    s32 handle;

    D_U_001D5BDC = 1;
    func_U_003982E0();

    img = D_U_00227600.f18 + 0x400000;
    func_U_003A2858((s32)img, D_00160C40_00381280.f688 + D_00160C40_00381280.f64C, D_00160C40_00381280.f68C);
    dst = img + 0x200000;
    func_U_00392580(0, 0, 0);
    func_U_003925D8();
    func_U_00392670(0);
    func_U_00388320();
    D_001A7430[0] = 1;
    D_001CCFD0_00381280.f7 = 0;
    D_U_001D5B90 = -2;
    D_U_001D5B94 = 0;
    D_U_001D5B8C = 0;
    D_U_001D9D88 = 0;
    D_U_001D9C48 = 0;
    func_0012C908_00381280(0);
    func_U_003925B0();
    D_U_001D9C48 = 0;
    func_0012C908_00381280(0);
    func_U_003925B0();
    func_U_003A2A10(1);
    func_U_003A0A20(img + *(s32 *)(img + 0x60), (u32)dst);
    func_U_003A14B0((s32)dst, 0);
    lang = img + *(s32 *)(img + 0x58);
    D_U_001D5B9C = 0x13;
    D_U_001D9DAC = (s32)D_U_0031CD50;
    dst += 0x32000;
    func_U_003A0A20(lang, (u32)dst);
    p = (s32 *)(img + 0x28);
    for (i = 5; i >= 0; i--) {
        *p -= 0x10;
        p += 2;
    }
    /* D_001D4B50, as the word after D_001D4B4C: a declared scalar goes into the jal's delay slot */
    (&D_001D4B4C)[1] = (s32)(img + 0x10);
    func_U_00399118();

    lang = 0;
    switch (D_00143950_00381280.fB7) {
    case 0:
    case 1:
        lang = img + *(s32 *)(img + 0x00);
        break;
    case 2:
        lang = img + *(s32 *)(img + 0x08);
        break;
    case 3:
        lang = img + *(s32 *)(img + 0x10);
        break;
    case 4:
        lang = img + *(s32 *)(img + 0x18);
        break;
    case 5:
        lang = img + *(s32 *)(img + 0x20);
        break;
    }
    func_U_003A0A20(lang, (u32)D_U_00227600.f18);

    heap = D_U_00227600.f18;
    D_U_0031CD00.f2C = *(u32 *)heap >> 4;
    D_U_001D9A20 = heap;
    for (i = 0; i < D_U_0031CD00.f2C; i++) {
        *(s32 *)(heap + i * 16) += (s32)heap;
    }
    func_U_003A1008();
    func_U_00381228();
    func_U_003B3068();

    while (D_U_001D5B74 == 0) {
        D_001D4AC0 += *(volatile u32 *)0x10000800;
        *(volatile u32 *)0x10000800 = 0;
        func_U_003A9440();
        func_U_003A93C0();
        func_U_003926F0();
        func_U_00392A68(1);
        func_U_003925D8();
        func_U_00392670(0);
        state = D_U_001D5B94;
        handle = 0;
        D_001D4BB0 = D_001A1ED0_00381280.fC;
        switch (state + 1) {
        case 0:
        case 1:
            func_U_003A3E30();
            if (D_U_001D5750 >= 0) {
                if (D_U_001D5750 > 0 && (D_001D52FC_00381280->f1A4 & 4)) {
                    D_U_001D5750--;
                } else {
                    idx = D_U_001D5750 + 1;
                    if (D_U_001D5758[idx].a > 0 && (D_001D52FC_00381280->f1A4 & 8)) {
                        D_U_001D5750 = idx;
                    }
                }
            } else {
                if ((D_001D52FC_00381280->f1A0 & 0x600) != 0x600) {
                    D_U_001D574C = 0;
                } else if (D_001D52FC_00381280->f1A4 != 0) {
                    if ((D_001D52FC_00381280->f1A4 & D_U_001D5738[D_U_001D574C]) == D_U_001D5738[D_U_001D574C]) {
                        D_U_001D574C++;
                        if (D_U_001D5738[D_U_001D574C] == -1) {
                            D_U_001D5750 = 0;
                        }
                    } else {
                        D_U_001D574C = 0;
                    }
                }
            }
            if (D_001D52FC_00381280->f1A0 != 0 || D_00142430_00381280.f15C >= 3 || D_00142430_00381280.f164 >= 0) {
                D_U_001D5688 = 0;
            }
            if (D_U_001D568C != 0) {
                func_U_00381CC0();
            } else {
                cnt = D_U_001D5680;
                if (cnt < 0) {
                    cnt = 0;
                }
                D_U_001D5680 = --cnt;
                if (cnt <= 0 && (D_001D52FC_00381280->f1A0 & 0xF) == 0xF) {
                    D_U_001D568C = 1;
                    D_U_001D5690 = 9;
                    D_U_001D5680 = 0;
                    D_U_001D5694 = 0;
                } else {
                    if (func_0013D3C8() == 7) {
                        func_0013D3C0(5);
                        D_001D4D40 = 1;
                        D_U_00227480[0] = 1;
                        func_U_00392E40(D_U_00227480, 0);
                        func_U_00392F98(D_U_00227480);
                        func_0013D3C0(9);
                        D_U_001D5688 = 0;
                    } else if (D_U_001D5688++ > 7200) {
                        if (func_0013D3C8() == 0) {
                            func_0013D3C0(5);
                        }
                    }
                    mode = func_0013D3C8();
                    func_U_0038E478(0);
                    func_U_003B3268();
                    func_U_003B32A0(0);
                    switch (mode) {
                    case 0:
                        func_U_003A9AA0((s32)(dst + 0x10), D_001A1ED0_00381280.f4, 0x200, 0x1A0);
                        func_U_0038B148(0, 0, 0, 0x60);
                        break;
                    case 1:
                        func_0013D3C0(2);
                        break;
                    case 3: {
                        unsigned long t = D_00142BA4[0];
                        if (!((t >> 6) & 1)) {
                            break;
                        }
                    }
                    case 2:
                        func_0013D3C0(4);
                        break;
                    case 4:
                        D_U_001D5B74 = 1;
                        D_U_001D9D84 = 1;
                        func_0013D3C0(0);
                        break;
                    case 5:
                        func_U_003BB390();
                        func_0013D3C0(6);
                        break;
                    case 6:
                        func_U_003A9AA0((s32)(dst + 0x10), D_001A1ED0_00381280.f4, 0x200, 0x1A0);
                        func_U_0038B148(0, 0, 0, 0x60);
                        func_U_003E8780(D_U_001D5684, &handle);
                        if (handle == 0 || func_U_003E7258(handle) == 0) {
                            func_0013D3C0(7);
                        }
                        break;
                    case 7:
                        break;
                    case 10:
                        func_U_003E8780(D_U_001D5684, &handle);
                        if (handle != 0 && func_U_003E7258(handle) != 0) {
                            func_U_003E8708(D_U_001D5684);
                        }
                        func_0013D3C0(8);
                        break;
                    case 8:
                        func_U_003E8780(D_U_001D5684, &handle);
                        if (handle == 0 || func_U_003E7258(handle) == 0) {
                            func_U_003E7250(func_U_003B51D8());
                            D_U_001D5684 = func_U_003E8698((s32)func_U_003B51D8());
                            func_0013D3C0(0);
                        }
                        D_U_001D5688 = 0;
                        break;
                    case 9:
                        D_U_001D5688 = 0;
                        func_0013D3C0(10);
                        break;
                    }
                }
            }
            func_U_003A4548();
            if (D_U_001D568C == 0 || D_U_001D5690 != 9) {
                func_U_00388320();
                func_U_003A96B0(0x47, 0x33001);
                func_U_003895C8(0);
                func_U_003B3300();
                func_U_003B3370(0);
                func_U_003B3338();
                if (D_U_001D5750 >= 0) {
                    f32 sz = 32.0f;
                    s32 tex = func_U_003823F0(D_U_001D5758[D_U_001D5750].b);
                    func_U_0038EB10(sz, sz, 1.0f, 0x80808080, tex, -1, 1.0f, 0, 0, 0x80000000, 0.0f, 0.0f);
                }
                func_U_003896F8();
            }
            break;
        case 2:
            func_U_003A8D80();
            break;
        case 4:
        case 5:
        case 19:
            func_U_003A3E30();
            func_U_003A2A10(0);
            func_U_003A21F0();
            func_U_003B3B28();
            break;
        }

        D_U_001D9D88++;
        func_U_003A4548();
        func_U_0039C6D8();
        func_U_0039B0A8();
        func_U_003A9560(1);
        D_U_001D9D8C = (f32)*(volatile u32 *)0x10000800 / (D_00143950_00381280.f0 != 0 ? 11520.0f : 9600.0f);
        func_U_003884F0();
        func_U_003A1008();
        if (D_U_001D5B94 != state) {
            D_U_001D9D88 = 0;
        }
        D_U_001D9C48++;
        func_0012C908_00381280(0);
    }

    if (D_U_001D5750 >= 0) {
        s32 n = D_U_001D5758[D_U_001D5750].a;
        if (D_001D5570[n] != 0) {
            D_U_001D9D84 = n;
        }
    }
    func_U_003A7B40();
}
/* localdecomp:end func_U_00381280 */
