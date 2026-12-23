#include "common.h"

/* declared by functions of L39_00677D08.c, which this file was cut from */
void func_L39_0060AE30(s32, s32);
extern void func_L39_00677F28(void);

/* localdecomp:start func_L39_00677F28 */
extern void func_L39_00594BA0(s32, s32, s32, s32, s32, f32);
extern s32 D_L39_00246618;
__asm__(".extern D_L39_00246618, 4");
extern s32 D_L39_0024661C;
__asm__(".extern D_L39_0024661C, 4");
extern f32 D_L39_00246620;
__asm__(".extern D_L39_00246620, 4");
extern s32 D_L39_00246600[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_00246600, 4");
extern s32 D_L39_00240300;
extern s32 D_L39_00240304;
extern u8 D_001A58C7[];

/* Draws the caption in the menu language at the middle of the screen, pulsing its alpha between
   32 and 128. */
void func_L39_00677F28(void) {
    s32 color = (D_L39_00246618 << 24) | 0x66CCFF;
    s32 center_x = D_L39_00240300 >> 1;
    D_L39_00246618 += D_L39_0024661C * 2;
    if (D_L39_00246618 < 32) { D_L39_0024661C = 1; } else if (D_L39_00246618 > 128) { D_L39_0024661C = -1; }
    func_L39_00594BA0(center_x, (s32)(D_L39_00246620 * (f32)D_L39_00240304), color, D_L39_00246600[D_001A58C7[0]], -1, 1.2f);
}
/* localdecomp:end func_L39_00677F28 */

/* localdecomp:start func_L39_00677FD8 */
typedef struct {
    u8 pad0[0xC];
    s32 f0C;
    s32 f10;
    s32 f14;
    u8 pad18[8];
    f32 f20;
    f32 f24;
    s32 f28;
    u8 pad2C[4];
    f32 f30;
    f32 f34;
    f32 f38;
    u8 pad3C[4];
    char s40[0x20];
    char s60[0x20];
    char s80[0x20];
    char sA0[0x20];
    char sC0[0x20];
    char sE0[0x20];
    char s100[0x20];
    char s120[0x20];
    char s140[0x20];
    char s160[0x20];
    char s180[0x20];
    char s1A0[0x20];
    char s1C0[0x20];
    char s1E0[0x20];
    char s200[0x20];
    char s220[0x20];
    char s240[0x21];
    char s261[0x20];
    char s281[0x20];
    char s2A1[0x20];
    char s2C1[0x20];
    char s2E1[0x20];
    char s301[0x20];
    char s321[0x20];
    char s341[0x20];
    char s361[0x20];
    char s381[0x20];
    char s3A1[0x20];
    char s3C1[0x20];
    char s3E1[0x20];
    char s401[0x20];
    char s421[0x20];
    u8 pad441[0x160];
    char s5A1[0x20];
    u8 pad5C1[0xE3];
    s32 f6A4;
    s32 f6A8;
    u8 f6AC;
    u8 f6AD;
    u8 f6AE;
    u8 f6AF;
    u8 f6B0;
    u8 f6B1;
    u8 f6B2;
    u8 f6B3;
} G_00677FD8;

typedef struct {
    u8 pad0[0x17C];
    s16 f17C;
    u8 pad17E[2];
    s32 f180;
    u8 pad184[4];
    s8 f188;
    u8 pad189[6];
    s8 f18F;
    u8 pad190[4];
    s8 f194;
    u8 pad195[1];
    s8 f196;
    s8 f197;
    s8 f198;
    u8 pad199[1];
    s8 f19A;
    s8 f19B;
    s8 f19C;
    u8 pad19D[2];
    u8 f19F;
} P_00677FD8;

typedef struct {
    u8 pad0[0x170];
    s32 f170;
    u8 pad174[0x604 - 0x174];
    s32 f604;
} R_00677FD8;

extern G_00677FD8 D_L39_00352CE0;
extern P_00677FD8 *D_001D5F30_sda;
extern R_00677FD8 D_001A5CD0;
extern s32 D_L39_0024062C[2];
extern char D_L39_00246628[];
extern char D_L39_00246630[];
extern char D_L39_00246638[];
extern char D_L39_00246640[];
extern s32 func_00381FF0(s32);
extern s32 func_001206F4(char *, s32);
extern s32 func_00120048(char *, char *, ...);
extern void func_L39_006787B0(void);
extern s32 func_L39_00679DA0(void);
extern s32 func_L39_0067A748();

/* Builds the match loading screen from the match settings: the map and rule texts in the
   player's language, which rows to hide, a tip and the enabled weapons. Returns 1. */
s32 func_L39_00677FD8(void) {
    G_00677FD8 *screen;
    func_L39_0060AE30(0, 0);
    screen = &D_L39_00352CE0;
    screen->f24 = 0.0f;
    screen->f10 = 0xC;
    screen->f20 = -4.0f;
    screen->f38 = screen->f24;
    screen->f34 = screen->f24;
    screen->f30 = screen->f24;
    screen->f28 = 0;
    screen->f14 = 0;
    screen->f6A8 = 0;
    screen->f0C = D_001D5F30_sda->f17C % 10;
    func_001206F4(screen->s40, func_00381FF0(0xBB1));
    func_001206F4(screen->s60, func_00381FF0(0xBB2));
    func_001206F4(screen->s80, func_00381FF0(0xDA));
    func_001206F4(screen->sA0, func_00381FF0(0xBB4));
    func_001206F4(screen->sC0, func_00381FF0(0xD8));
    func_001206F4(screen->sE0, func_00381FF0(0xD4));
    func_001206F4(screen->s100, func_00381FF0(0x18C4));
    func_001206F4(screen->s120, func_00381FF0(0x18C5));
    func_001206F4(screen->s140, func_00381FF0(0x18C6));
    func_001206F4(screen->s160, func_00381FF0(0x18C7));
    func_001206F4(screen->s2C1, func_00381FF0(0x116D));
    func_001206F4(screen->s2E1, func_00381FF0(0xFE9));
    func_001206F4(screen->s301, func_00381FF0(0xFEA));
    if (D_001D5F30_sda->f180 == 1) {
        func_001206F4(screen->s321, func_00381FF0(0x1656));
    } else {
        func_001206F4(screen->s321, func_00381FF0(0xF52));
    }
    func_001206F4(D_L39_00352CE0.s341, func_00381FF0(0x10E7));
    func_001206F4(D_L39_00352CE0.s361, func_00381FF0(0x1642));
    func_001206F4(D_L39_00352CE0.s381, func_00381FF0(0x1673));
    func_001206F4(D_L39_00352CE0.s3A1, func_00381FF0(0xF37));
    func_001206F4(D_L39_00352CE0.s3C1, func_00381FF0(0x17F0));
    func_001206F4(D_L39_00352CE0.s3E1, func_00381FF0(0x17F1));
    func_001206F4(D_L39_00352CE0.s401, func_00381FF0(0x1931));
    func_001206F4(D_L39_00352CE0.s421, func_00381FF0(0x17F2));
    switch (D_001D5F30_sda->f180) {
    case 0:
        if (D_001D5F30_sda->f196 == 0) {
            func_00120048(D_L39_00352CE0.s180, D_L39_00246628, func_00381FF0(0x1024), func_00381FF0(0x1658));
        } else {
            func_00120048(D_L39_00352CE0.s180, D_L39_00246628, func_00381FF0(0x1024), func_00381FF0(0x18B6));
        }
        break;
    case 1:
        if (D_001D5F30_sda->f196 == 0) {
            func_00120048(D_L39_00352CE0.s180, D_L39_00246628, func_00381FF0(0x10E2), func_00381FF0(0x1658));
        } else {
            func_00120048(D_L39_00352CE0.s180, D_L39_00246628, func_00381FF0(0x10E2), func_00381FF0(0x1659));
        }
        if (D_001D5F30_sda->f198 == 0) {
            func_00120048(D_L39_00352CE0.s1C0, D_L39_00246638, func_00381FF0(0x1657));
        } else {
            func_00120048(D_L39_00352CE0.s1C0, D_L39_00246630, D_001D5F30_sda->f198);
        }
        break;
    case 2:
        func_001206F4(D_L39_00352CE0.s180, func_00381FF0(0x1026));
        if (D_001D5F30_sda->f197 != 0) {
            func_00120048(D_L39_00352CE0.s1C0, D_L39_00246630, D_001D5F30_sda->f197);
        } else {
            func_001206F4(D_L39_00352CE0.s1C0, func_00381FF0(0x1328));
        }
        break;
    }
    if (D_001D5F30_sda->f19F != 0) {
        func_00120048(D_L39_00352CE0.s1E0, D_L39_00246640, func_00381FF0(0x1642), func_00381FF0(0xF3E));
    } else {
        func_00120048(D_L39_00352CE0.s1E0, D_L39_00246640, func_00381FF0(0x1642), func_00381FF0(0xF3F));
    }
    if (D_001D5F30_sda->f188 != 0) {
        func_00120048(D_L39_00352CE0.s200, func_00381FF0(0x1673));
    } else {
        func_00120048(D_L39_00352CE0.s200, func_00381FF0(0x1674));
    }
    if (D_001D5F30_sda->f18F != 0) {
        func_00120048(D_L39_00352CE0.s220, func_00381FF0(0x192E));
    } else {
        func_00120048(D_L39_00352CE0.s220, func_00381FF0(0x192D));
    }
    if (D_001D5F30_sda->f194 != 0) {
        func_00120048(D_L39_00352CE0.s240, func_00381FF0(0x1933));
    } else {
        func_00120048(D_L39_00352CE0.s240, func_00381FF0(0x1934));
    }
    if (D_001D5F30_sda->f19B != 0) {
        func_00120048(D_L39_00352CE0.s261, func_00381FF0(0x17F1));
    }
    if (D_001D5F30_sda->f19A != 0) {
        func_00120048(D_L39_00352CE0.s281, func_00381FF0(0x1931));
    }
    if (D_001D5F30_sda->f19C != 0) {
        func_00120048(D_L39_00352CE0.s2A1, func_00381FF0(0x192F));
    }
    D_L39_00352CE0.f6A8 = 0;
    if (D_001A5CD0.f170 == 0) {
        D_L39_00352CE0.f6A8 = (D_001A5CD0.f604 & 7) * 5;
    } else {
        D_L39_00352CE0.f6A8 = D_L39_0024062C[1];
    }
    if (D_L39_00352CE0.f6A8 != 0) {
        func_00120048(D_L39_00352CE0.s1A0, func_00381FF0(0x116B), D_L39_00352CE0.f6A8);
    } else {
        func_00120048(D_L39_00352CE0.s1A0, func_00381FF0(0xF3F));
    }
    func_L39_006787B0();
    D_L39_00352CE0.f6A4 = func_L39_00679DA0();
    func_001206F4(D_L39_00352CE0.s5A1, func_00381FF0(D_L39_00352CE0.f6A4));
    D_L39_00352CE0.f6AC = func_L39_0067A748(3);
    D_L39_00352CE0.f6AD = func_L39_0067A748(1);
    D_L39_00352CE0.f6AE = func_L39_0067A748(2);
    D_L39_00352CE0.f6AF = func_L39_0067A748(4);
    D_L39_00352CE0.f6B0 = func_L39_0067A748(5);
    D_L39_00352CE0.f6B1 = func_L39_0067A748(6);
    D_L39_00352CE0.f6B2 = func_L39_0067A748(9);
    D_L39_00352CE0.f6B3 = func_L39_0067A748(7);
    return 1;
}
/* localdecomp:end func_L39_00677FD8 */

/* localdecomp:start func_L39_006787B0 */
#include "vu0.h"
typedef struct {
    u8 b0, b1, b2, b3, b4, b5, b6, b7, b8, b9, bA;
    u8 pad[0x6A8 - 0xB];
    s32 f6A8;
} T_006787B0;
typedef struct {
    u8 pad0[0x180];
    s32 f180;
    s8 s184[4];
    s8 s188;
    u8 pad189[6];
    s8 s18F;
    u8 pad190[4];
    s8 s194;
    u8 pad195[5];
    s8 s19A;
    s8 s19B;
    s8 s19C;
    u8 pad19D[2];
    u8 u19F;
} O_006787B0;
extern O_006787B0 *D_L39_00241640_006787B0;
__asm__(".extern D_L39_00241640_006787B0, 16");

/* Marks which of the 11 rows of the match preview are hidden (1 = hidden), depending on the
   match mode and on rules left at their defaults. */
void func_L39_006787B0(void) {
    O_006787B0 *settings = D_L39_00241640_006787B0;
    switch (settings->f180) {
    case 0: {
        T_006787B0 *screen;
        *(u8 *)&D_L39_00352CE0 = 0;
        screen = (T_006787B0 *)&D_L39_00352CE0;
        screen->b1 = 0;
        screen->b2 = 1;
        screen->b3 = screen->f6A8 == 0;
        screen->b4 = settings->u19F != 0;
        screen->b5 = settings->s188 != 0;
        screen->b6 = settings->s18F != 0;
        screen->b7 = settings->s194 != 0;
        screen->b8 = settings->s19B == 0;
        screen->b9 = settings->s19A == 0;
        screen->bA = settings->s19C == 0;
        break;
    }
    case 1: {
        T_006787B0 *screen;
        *(u8 *)&D_L39_00352CE0 = 0;
        screen = (T_006787B0 *)&D_L39_00352CE0;
        screen->b1 = 0;
        screen->b2 = 0;
        screen->b3 = screen->f6A8 == 0;
        screen->b4 = settings->u19F != 0;
        screen->b5 = settings->s188 != 0;
        screen->b6 = settings->s18F != 0;
        screen->b7 = settings->s194 == 0;
        screen->b8 = settings->s19B == 0;
        screen->b9 = settings->s19A == 0;
        screen->bA = settings->s19C == 0;
        break;
    }
    case 2: {
        T_006787B0 *screen;
        *(u8 *)&D_L39_00352CE0 = 0;
        screen = (T_006787B0 *)&D_L39_00352CE0;
        screen->b1 = 0;
        screen->b2 = 0;
        screen->b3 = screen->f6A8 == 0;
        screen->b4 = settings->u19F != 0;
        screen->b5 = settings->s188 != 0;
        screen->b6 = settings->s18F == 0;
        screen->b7 = settings->s194 == 0;
        screen->b8 = settings->s19B == 0;
        screen->b9 = settings->s19A == 0;
        screen->bA = settings->s19C == 0;
        break;
    }
    }
}
/* localdecomp:end func_L39_006787B0 */

/* localdecomp:start func_L39_006788F8 */
typedef struct {
    u8 pad0[0x10];
    s32 f10;
    s32 f14;
} S_006788F8;
extern s32 func_0038CAD0(void *);
extern void func_003BE008(f32);
extern S_006788F8 D_L39_00352CE0_006788F8;

/* Per-frame update of the match loading screen: a first delay, a 25-frame fade in, a 250-frame
   hold, then a 25-frame fade out once the argument says loading is ready. Returns 1 when
   finished. */
s32 func_L39_006788F8(s32 ready) {
    S_006788F8 *screen = &D_L39_00352CE0_006788F8;
    s32 done = 0;
    switch (screen->f14) {
    case 0:
        if (func_0038CAD0(&screen->f10)) {
            screen->f14 = 1;
            screen->f10 = 25;
        }
        func_003BE008(1.0f);
        break;
    case 1:
        if (func_0038CAD0(&screen->f10)) {
            screen->f14 = 2;
            screen->f10 = 250;
        }
        func_003BE008((f32)screen->f10 / 25.0f);
        break;
    case 2:
        if (func_0038CAD0(&screen->f10)) {
            screen->f14 = 3;
            screen->f10 = 25;
        }
        func_003BE008(0.0f);
        break;
    case 3:
        if (ready != 0) {
            if (func_0038CAD0(&screen->f10)) {
                done = 1;
            }
        }
        func_003BE008(1.0f - (f32)screen->f10 / 25.0f);
        break;
    }
    return done;
}
/* localdecomp:end func_L39_006788F8 */

/* localdecomp:start func_L39_00678A50 */
extern G_00677FD8 D_L39_00352CE0_00678A50;
extern s32 D_L39_00240300_00678A50;
extern s32 D_L39_00240304_00678A50;
extern f32 D_L39_00246648_00678A50;
__asm__(".extern D_L39_00246648_00678A50, 4");
extern f32 D_L39_0024664C_00678A50;
__asm__(".extern D_L39_0024664C_00678A50, 4");
extern f32 D_L39_00246650_00678A50;
__asm__(".extern D_L39_00246650_00678A50, 4");
extern f32 D_L39_00246654_00678A50;
__asm__(".extern D_L39_00246654_00678A50, 4");
extern f32 D_L39_00246658_00678A50;
__asm__(".extern D_L39_00246658_00678A50, 4");
extern f32 D_L39_0024665C_00678A50;
__asm__(".extern D_L39_0024665C_00678A50, 4");
extern s32 D_L39_00246660_00678A50;
__asm__(".extern D_L39_00246660_00678A50, 4");
extern unsigned long func_L39_00589890_00678A50(s32);
extern void func_L39_0058B9F8_00678A50(f32, f32, f32, f32, s32, s32, s32, s32, long, unsigned long);

/* Draws the eight weapon icons of the match preview in two columns of four, tinted when the
   weapon is enabled and grey when it is not. */
void func_L39_00678A50(void) {
    if (D_L39_00352CE0_00678A50.f6AC) {
        func_L39_0058B9F8_00678A50(D_L39_00246658_00678A50 * (f32)D_L39_00240300_00678A50, D_L39_00246650_00678A50 * (f32)D_L39_00240304_00678A50,
                          D_L39_00246648_00678A50 * (f32)D_L39_00240300_00678A50, D_L39_0024664C_00678A50 * (f32)D_L39_00240304_00678A50,
                          0, 0, D_L39_00246660_00678A50, D_L39_00246660_00678A50, 0x8066CCFF, func_L39_00589890_00678A50(0x24));
    } else {
        func_L39_0058B9F8_00678A50(D_L39_00246658_00678A50 * (f32)D_L39_00240300_00678A50, D_L39_00246650_00678A50 * (f32)D_L39_00240304_00678A50,
                          D_L39_00246648_00678A50 * (f32)D_L39_00240300_00678A50, D_L39_0024664C_00678A50 * (f32)D_L39_00240304_00678A50,
                          0, 0, D_L39_00246660_00678A50, D_L39_00246660_00678A50, 0x80808080, func_L39_00589890_00678A50(0x24));
    }
    if (D_L39_00352CE0_00678A50.f6AD) {
        func_L39_0058B9F8_00678A50(D_L39_00246658_00678A50 * (f32)D_L39_00240300_00678A50, (D_L39_00246650_00678A50 + D_L39_00246654_00678A50) * (f32)D_L39_00240304_00678A50,
                          D_L39_00246648_00678A50 * (f32)D_L39_00240300_00678A50, D_L39_0024664C_00678A50 * (f32)D_L39_00240304_00678A50,
                          0, 0, D_L39_00246660_00678A50, D_L39_00246660_00678A50, 0x8066CCFF, func_L39_00589890_00678A50(0x25));
    } else {
        func_L39_0058B9F8_00678A50(D_L39_00246658_00678A50 * (f32)D_L39_00240300_00678A50, (D_L39_00246650_00678A50 + D_L39_00246654_00678A50) * (f32)D_L39_00240304_00678A50,
                          D_L39_00246648_00678A50 * (f32)D_L39_00240300_00678A50, D_L39_0024664C_00678A50 * (f32)D_L39_00240304_00678A50,
                          0, 0, D_L39_00246660_00678A50, D_L39_00246660_00678A50, 0x80808080, func_L39_00589890_00678A50(0x25));
    }
    if (D_L39_00352CE0_00678A50.f6AE) {
        func_L39_0058B9F8_00678A50(D_L39_00246658_00678A50 * (f32)D_L39_00240300_00678A50, (D_L39_00246650_00678A50 + D_L39_00246654_00678A50 * 2.0f) * (f32)D_L39_00240304_00678A50,
                          D_L39_00246648_00678A50 * (f32)D_L39_00240300_00678A50, D_L39_0024664C_00678A50 * (f32)D_L39_00240304_00678A50,
                          0, 0, D_L39_00246660_00678A50, D_L39_00246660_00678A50, 0x8066CCFF, func_L39_00589890_00678A50(0x26));
    } else {
        func_L39_0058B9F8_00678A50(D_L39_00246658_00678A50 * (f32)D_L39_00240300_00678A50, (D_L39_00246650_00678A50 + D_L39_00246654_00678A50 * 2.0f) * (f32)D_L39_00240304_00678A50,
                          D_L39_00246648_00678A50 * (f32)D_L39_00240300_00678A50, D_L39_0024664C_00678A50 * (f32)D_L39_00240304_00678A50,
                          0, 0, D_L39_00246660_00678A50, D_L39_00246660_00678A50, 0x80808080, func_L39_00589890_00678A50(0x26));
    }
    if (D_L39_00352CE0_00678A50.f6AF) {
        func_L39_0058B9F8_00678A50(D_L39_00246658_00678A50 * (f32)D_L39_00240300_00678A50, (D_L39_00246650_00678A50 + D_L39_00246654_00678A50 * 3.0f) * (f32)D_L39_00240304_00678A50,
                          D_L39_00246648_00678A50 * (f32)D_L39_00240300_00678A50, D_L39_0024664C_00678A50 * (f32)D_L39_00240304_00678A50,
                          0, 0, D_L39_00246660_00678A50, D_L39_00246660_00678A50, 0x8066CCFF, func_L39_00589890_00678A50(0x27));
    } else {
        func_L39_0058B9F8_00678A50(D_L39_00246658_00678A50 * (f32)D_L39_00240300_00678A50, (D_L39_00246650_00678A50 + D_L39_00246654_00678A50 * 3.0f) * (f32)D_L39_00240304_00678A50,
                          D_L39_00246648_00678A50 * (f32)D_L39_00240300_00678A50, D_L39_0024664C_00678A50 * (f32)D_L39_00240304_00678A50,
                          0, 0, D_L39_00246660_00678A50, D_L39_00246660_00678A50, 0x80808080, func_L39_00589890_00678A50(0x27));
    }
    if (D_L39_00352CE0_00678A50.f6B0) {
        func_L39_0058B9F8_00678A50(D_L39_0024665C_00678A50 * (f32)D_L39_00240300_00678A50, D_L39_00246650_00678A50 * (f32)D_L39_00240304_00678A50,
                          D_L39_00246648_00678A50 * (f32)D_L39_00240300_00678A50, D_L39_0024664C_00678A50 * (f32)D_L39_00240304_00678A50,
                          0, 0, D_L39_00246660_00678A50, D_L39_00246660_00678A50, 0x8066CCFF, func_L39_00589890_00678A50(0x28));
    } else {
        func_L39_0058B9F8_00678A50(D_L39_0024665C_00678A50 * (f32)D_L39_00240300_00678A50, D_L39_00246650_00678A50 * (f32)D_L39_00240304_00678A50,
                          D_L39_00246648_00678A50 * (f32)D_L39_00240300_00678A50, D_L39_0024664C_00678A50 * (f32)D_L39_00240304_00678A50,
                          0, 0, D_L39_00246660_00678A50, D_L39_00246660_00678A50, 0x80808080, func_L39_00589890_00678A50(0x28));
    }
    if (D_L39_00352CE0_00678A50.f6B1) {
        func_L39_0058B9F8_00678A50(D_L39_0024665C_00678A50 * (f32)D_L39_00240300_00678A50, (D_L39_00246650_00678A50 + D_L39_00246654_00678A50) * (f32)D_L39_00240304_00678A50,
                          D_L39_00246648_00678A50 * (f32)D_L39_00240300_00678A50, D_L39_0024664C_00678A50 * (f32)D_L39_00240304_00678A50,
                          0, 0, D_L39_00246660_00678A50, D_L39_00246660_00678A50, 0x8066CCFF, func_L39_00589890_00678A50(0x29));
    } else {
        func_L39_0058B9F8_00678A50(D_L39_0024665C_00678A50 * (f32)D_L39_00240300_00678A50, (D_L39_00246650_00678A50 + D_L39_00246654_00678A50) * (f32)D_L39_00240304_00678A50,
                          D_L39_00246648_00678A50 * (f32)D_L39_00240300_00678A50, D_L39_0024664C_00678A50 * (f32)D_L39_00240304_00678A50,
                          0, 0, D_L39_00246660_00678A50, D_L39_00246660_00678A50, 0x80808080, func_L39_00589890_00678A50(0x29));
    }
    if (D_L39_00352CE0_00678A50.f6B2) {
        func_L39_0058B9F8_00678A50(D_L39_0024665C_00678A50 * (f32)D_L39_00240300_00678A50, (D_L39_00246650_00678A50 + D_L39_00246654_00678A50 * 2.0f) * (f32)D_L39_00240304_00678A50,
                          D_L39_00246648_00678A50 * (f32)D_L39_00240300_00678A50, D_L39_0024664C_00678A50 * (f32)D_L39_00240304_00678A50,
                          0, 0, D_L39_00246660_00678A50, D_L39_00246660_00678A50, 0x8066CCFF, func_L39_00589890_00678A50(0x2A));
    } else {
        func_L39_0058B9F8_00678A50(D_L39_0024665C_00678A50 * (f32)D_L39_00240300_00678A50, (D_L39_00246650_00678A50 + D_L39_00246654_00678A50 * 2.0f) * (f32)D_L39_00240304_00678A50,
                          D_L39_00246648_00678A50 * (f32)D_L39_00240300_00678A50, D_L39_0024664C_00678A50 * (f32)D_L39_00240304_00678A50,
                          0, 0, D_L39_00246660_00678A50, D_L39_00246660_00678A50, 0x80808080, func_L39_00589890_00678A50(0x2A));
    }
    if (D_L39_00352CE0_00678A50.f6B3) {
        func_L39_0058B9F8_00678A50(D_L39_0024665C_00678A50 * (f32)D_L39_00240300_00678A50, (D_L39_00246650_00678A50 + D_L39_00246654_00678A50 * 3.0f) * (f32)D_L39_00240304_00678A50,
                          D_L39_00246648_00678A50 * (f32)D_L39_00240300_00678A50, D_L39_0024664C_00678A50 * (f32)D_L39_00240304_00678A50,
                          0, 0, D_L39_00246660_00678A50, D_L39_00246660_00678A50, 0x8066CCFF, func_L39_00589890_00678A50(0x2B));
    } else {
        func_L39_0058B9F8_00678A50(D_L39_0024665C_00678A50 * (f32)D_L39_00240300_00678A50, (D_L39_00246650_00678A50 + D_L39_00246654_00678A50 * 3.0f) * (f32)D_L39_00240304_00678A50,
                          D_L39_00246648_00678A50 * (f32)D_L39_00240300_00678A50, D_L39_0024664C_00678A50 * (f32)D_L39_00240304_00678A50,
                          0, 0, D_L39_00246660_00678A50, D_L39_00246660_00678A50, 0x80808080, func_L39_00589890_00678A50(0x2B));
    }
}
/* localdecomp:end func_L39_00678A50 */

/* localdecomp:start func_L39_006792F8 */
extern s32 func_00120884(char *);
extern void func_L39_005948D0(s32, s32, s32, s32, unsigned long, char *, s32);
extern f32 D_L39_00246664;
__asm__(".extern D_L39_00246664, 4");
extern f32 D_L39_00246668;
__asm__(".extern D_L39_00246668, 4");
extern f32 D_L39_0024666C;
__asm__(".extern D_L39_0024666C, 4");
extern f32 D_L39_00246670;
__asm__(".extern D_L39_00246670, 4");
extern s32 D_L39_00240300;
extern s32 D_L39_00240304;
extern u8 D_L39_00242854;
extern char D_L39_00353281[];

/* Draws the chosen tip in a box sized relative to the screen. */
void func_L39_006792F8(void) {
    f32 screen_width = (f32)D_L39_00240300;
    f32 screen_height = (f32)D_L39_00240304;
    s32 x = (s32)(D_L39_00246664 * screen_width);
    s32 y = (s32)(D_L39_00246668 * screen_height);
    s32 width = (s32)(D_L39_0024666C * screen_width);
    s32 height = (s32)(D_L39_00246670 * screen_height);
    D_L39_00242854 = 1;
    func_L39_005948D0(x, y, width, height, 0x8066CCFF, D_L39_00353281, func_00120884(D_L39_00353281));
    D_L39_00242854 = 0;
}
/* localdecomp:end func_L39_006792F8 */

/* localdecomp:start func_L39_006793D8 */
__asm__(".extern D_L39_00240300, 16");
__asm__(".extern D_L39_00240304, 16");
extern f32 D_L39_0024CFE8;
__asm__(".extern D_L39_0024CFE8, 4");
extern s32 D_L39_0024CFEC;
__asm__(".extern D_L39_0024CFEC, 4");
extern f32 D_L39_0024CFF0;
__asm__(".extern D_L39_0024CFF0, 4");
extern s32 D_L39_0024CFF4;
__asm__(".extern D_L39_0024CFF4, 4");
extern f32 D_L39_0024CFF8;
__asm__(".extern D_L39_0024CFF8, 4");
extern s32 D_L39_0024CFFC;
__asm__(".extern D_L39_0024CFFC, 4");
extern f32 D_L39_0024D000;
__asm__(".extern D_L39_0024D000, 4");
extern s32 D_L39_0024D004;
__asm__(".extern D_L39_0024D004, 4");
extern f32 D_L39_0024D008;
__asm__(".extern D_L39_0024D008, 4");
extern s32 D_L39_0024D00C;
__asm__(".extern D_L39_0024D00C, 4");
extern f32 D_L39_00246674;
__asm__(".extern D_L39_00246674, 4");
extern f32 D_L39_00246678;
__asm__(".extern D_L39_00246678, 4");
extern unsigned long func_L39_00589890(s32);
extern void func_L39_0058B9F8(f32, f32, f32, f32, s32, s32, s32, s32, long, unsigned long);

/* Scrolls two copies of the given map texture across the screen; a negative texture number draws
   nothing. */
void func_L39_006793D8(s32 texture) {
    double d;

    if (texture < 0) {
        return;
    }
    if (D_L39_0024CFEC == 0) {
        D_L39_0024CFEC = 1;
        D_L39_0024CFE8 = (f32)D_L39_00240300 + (f32)D_L39_00240300;
    }
    if (D_L39_0024CFF4 == 0) {
        D_L39_0024CFF4 = 1;
        D_L39_0024CFF0 = (f32)D_L39_00240300;
    }
    if (D_L39_0024CFFC == 0) {
        D_L39_0024CFFC = 1;
        D_L39_0024CFF8 = (f32)D_L39_00240304;
    }
    if (D_L39_0024D004 == 0) {
        D_L39_0024D004 = 1;
        D_L39_0024D000 = D_L39_0024CFE8;
    }
    if (D_L39_0024D00C == 0) {
        D_L39_0024D00C = 1;
        D_L39_0024D008 = (f32)D_L39_00240304 * 0.5f;
    }
    D_L39_00246674 += D_L39_00246678;
    D_L39_0024D000 += D_L39_00246678;
    d = D_L39_00246674;
    if (d < 0.0) d = -d;
    if (d > D_L39_0024CFE8) D_L39_00246674 = D_L39_0024D000 + D_L39_0024CFE8;
    d = D_L39_0024D000;
    if (d < 0.0) d = -d;
    if (d > D_L39_0024CFE8) D_L39_0024D000 = D_L39_00246674 + D_L39_0024CFE8;
    func_L39_0058B9F8(D_L39_00246674, 0.0f, D_L39_0024CFE8, (f32)D_L39_00240304, 0, 0, 0x100, 0x100, 0x69696969, func_L39_00589890(texture));
    func_L39_0058B9F8(D_L39_0024D000, 0.0f, D_L39_0024CFE8, (f32)D_L39_00240304, 0, 0, 0x100, 0x100, 0x69696969, func_L39_00589890(texture));
}
/* localdecomp:end func_L39_006793D8 */

/* localdecomp:start func_L39_00679630 */
__asm__(".extern D_L39_0024667C, 4");
__asm__(".extern D_L39_00246680, 4");
__asm__(".extern D_L39_00246684, 4");
__asm__(".extern D_L39_00246688, 4");
__asm__(".extern D_L39_0024668C, 4");
__asm__(".extern D_L39_00246690_00679630, 4");
__asm__(".extern D_L39_00246694, 4");
__asm__(".extern D_L39_00246698, 4");
__asm__(".extern D_L39_0024669C, 4");
__asm__(".extern D_L39_0024D010, 4");
__asm__(".extern D_L39_0024D014, 4");
__asm__(".extern D_L39_0024B9C8, 16");
extern f32 D_L39_0024667C;
extern f32 D_L39_00246680;
extern f32 D_L39_00246684;
extern f32 D_L39_00246688;
extern f32 D_L39_0024668C;
extern f32 D_L39_00246690_00679630;
extern f32 D_L39_00246694;
extern f32 D_L39_00246698;
extern f32 D_L39_0024669C;
extern f32 D_L39_0024D010;
extern s32 D_L39_0024D014;
extern s32 D_L39_0024B9C8;
__asm__(".extern D_L39_0024D03C, 16");
extern f32 D_L39_0024D03C;
extern void func_003A9440(s32, unsigned long);
extern unsigned long func_L39_00589890(s32);
extern void func_L39_0058B9F8(f32, f32, f32, f32, s32, s32, s32, s32, long, unsigned long);
extern void func_L39_0058B1B8(s32, s32, s32, s32);
extern void func_00397638(f32, f32, f32, f32, f32, s32, s32, unsigned long);

/* Draws the splash backdrop: a scrolling four-tile panorama, darkened by the splash fade, then
   the logo and a spinner that turns once every 120 frames. */
void func_L39_00679630(void) {
    f32 screen_width = (f32)D_L39_00240300;
    f32 half_height = (f32)D_L39_00240304 * 0.5f;
    f32 wrap_width = screen_width + screen_width;
    double d;
    f32 angle;
    f32 x, y, ww, hh;
    if (D_L39_0024D014 == 0) {
        D_L39_0024D010 = wrap_width;
        D_L39_0024D014 = 1;
    }
    D_L39_0024667C += D_L39_00246680;
    D_L39_0024D010 += D_L39_00246680;
    d = D_L39_0024667C;
    if (d < 0.0) d = -d;
    if (d > wrap_width) D_L39_0024667C = D_L39_0024D010 + wrap_width;
    d = D_L39_0024D010;
    if (d < 0.0) d = -d;
    if (d > wrap_width) D_L39_0024D010 = D_L39_0024667C + wrap_width;
    func_003A9440(8, 5);
    func_003A9440(0x42, 0x8000000044UL);
    func_003A9440(0x47, 0x3004B);
    func_L39_0058B9F8(D_L39_0024667C, 0.0f, screen_width, half_height, 0, 0, 0x100, 0x100, 0x69696969, func_L39_00589890(0x2D));
    func_L39_0058B9F8(D_L39_0024667C + screen_width, 0.0f, screen_width, half_height, 0, 0, 0x100, 0x100, 0x69696969, func_L39_00589890(0x2C));
    func_L39_0058B9F8(D_L39_0024667C, half_height, screen_width, half_height, 0, 0, 0x100, 0x100, 0x69696969, func_L39_00589890(0x2F));
    func_L39_0058B9F8(D_L39_0024667C + screen_width, half_height, screen_width, half_height, 0, 0, 0x100, 0x100, 0x69696969, func_L39_00589890(0x2E));
    func_L39_0058B9F8(D_L39_0024D010, 0.0f, screen_width, half_height, 0, 0, 0x100, 0x100, 0x69696969, func_L39_00589890(0x2D));
    func_L39_0058B9F8(D_L39_0024D010 + screen_width, 0.0f, screen_width, half_height, 0, 0, 0x100, 0x100, 0x69696969, func_L39_00589890(0x2C));
    func_L39_0058B9F8(D_L39_0024D010, half_height, screen_width, half_height, 0, 0, 0x100, 0x100, 0x69696969, func_L39_00589890(0x2F));
    func_L39_0058B9F8(D_L39_0024D010 + screen_width, half_height, screen_width, half_height, 0, 0, 0x100, 0x100, 0x69696969, func_L39_00589890(0x2E));
    func_L39_0058B1B8(0, 0, 0, (s32)((D_L39_0024D03C * 0.5f + 0.5f) * 128.0f));
    x = D_L39_00246684 * (f32)D_L39_00240300;
    y = D_L39_00246688 * (f32)D_L39_00240304;
    ww = D_L39_0024668C * (f32)D_L39_00240300;
    hh = D_L39_00246690_00679630 * (f32)D_L39_00240304;
    func_L39_0058B9F8(x, y, ww, hh, 0, 0, 0x100, 0x100, 0x8066CCFFL, func_L39_00589890(0x30));
    x = D_L39_00246694 * (f32)D_L39_00240300 * 16.0f;
    y = D_L39_00246698 * (f32)D_L39_00240304 * 16.0f;
    ww = D_L39_0024669C * (f32)D_L39_00240300 * 16.0f;
    angle = (f32)(D_L39_0024B9C8 % 120) * -6.2831855f / 120.0f;
    func_00397638(x, y, ww, ww, angle, 0x80, 0x80, func_L39_00589890(0x31));
}
/* localdecomp:end func_L39_00679630 */

/* localdecomp:start func_L39_00679AE0 */
extern void func_L39_00594BA0(s32, s32, s32, s32, s32, f32);
extern s32 D_L39_00246600[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_00246600, 4");
extern s32 D_L39_00240304;
extern u8 D_001A58C7[];
extern s32 D_L39_002466A0;
__asm__(".extern D_L39_002466A0, 4");
extern s32 D_L39_002466A4;
__asm__(".extern D_L39_002466A4, 4");
extern f32 D_L39_002466A8;
__asm__(".extern D_L39_002466A8, 4");

/* Draws the pulsing loading caption of the match loading screen, centered on the x that the
   first argument points to. */
void func_L39_00679AE0(s32 *center_x) {
    s32 color = (D_L39_002466A0 << 24) | 0x66CCFF;
    D_L39_002466A0 += D_L39_002466A4 * 2;
    if (D_L39_002466A0 < 32) { D_L39_002466A4 = 1; } else if (D_L39_002466A0 > 128) { D_L39_002466A4 = -1; }
    func_L39_00594BA0(*center_x, (s32)(D_L39_002466A8 * (f32)D_L39_00240304), color, D_L39_00246600[D_001A58C7[0]], -1, 1.2f);
}
/* localdecomp:end func_L39_00679AE0 */

/* localdecomp:start func_L39_00679B88 */
extern void func_L39_0058B2C8(s32, s32, s32, s32, unsigned long);
extern void func_L01_00412A98(s32, s32, s32, s32, s32, f32);
extern f32 D_L39_002466B8;
__asm__(".extern D_L39_002466B8, 4");
extern f32 D_L39_002466B4;
__asm__(".extern D_L39_002466B4, 4");
extern f32 D_L39_002466BC;
__asm__(".extern D_L39_002466BC, 4");
extern f32 D_L39_002466C0;
__asm__(".extern D_L39_002466C0, 4");
extern f32 D_L39_002466C4;
__asm__(".extern D_L39_002466C4, 4");
extern f32 D_L39_002466CC;
__asm__(".extern D_L39_002466CC, 4");
extern f32 D_L39_002466C8;
__asm__(".extern D_L39_002466C8, 4");
extern f32 D_L39_002466D4;
__asm__(".extern D_L39_002466D4, 4");
extern f32 D_L39_002466D0;
__asm__(".extern D_L39_002466D0, 4");
extern f32 D_L39_002466D8;
__asm__(".extern D_L39_002466D8, 4");
extern f32 D_L39_002466DC;
__asm__(".extern D_L39_002466DC, 4");
extern s32 D_L39_00240300;
extern s32 D_L39_00240304;

/* Draws the lines of the match preview panel: the given number of row dividers, a vertical rule
   with four horizontal ones, and the heading. */
void func_L39_00679B88(s32 divider_count) {
    s32 i;
    s32 j;
    s32 x;
    s32 w;
    s32 y;
    for (i = 0; i < divider_count; i++) {
        x = (s32)(D_L39_002466BC * (f32)D_L39_00240300);
        w = (s32)(D_L39_002466C0 * (f32)D_L39_00240300);
        y = (s32)((D_L39_002466B4 + (f32)i * D_L39_002466B8) * (f32)D_L39_00240304);
        func_L39_0058B2C8(y, y + 2, x, x + w, 0x332299DE);
    }
    x = (s32)(D_L39_002466C4 * (f32)D_L39_00240300);
    func_L39_0058B2C8((s32)(D_L39_002466C8 * (f32)D_L39_00240304), (s32)(D_L39_002466CC * (f32)D_L39_00240304), x, x + 2, 0x80808080);
    x = (s32)(D_L39_002466D0 * (f32)D_L39_00240300);
    w = (s32)(D_L39_002466D4 * (f32)D_L39_00240300);
    for (j = 0; j < 4; j++) {
        y = (s32)((D_L39_002466C8 + D_L39_002466D8 * (f32)j) * (f32)D_L39_00240304);
        func_L39_0058B2C8(y, y + 2, x, w, 0x80808080);
    }
    ((void (*)(s32, s32, unsigned long, char *, s32, f32))func_L01_00412A98)((s32)(D_L39_002466C4 * (f32)D_L39_00240300), (s32)(D_L39_002466DC * (f32)D_L39_00240304), 0x8066CCFF, D_L39_00352CE0.s2C1, -1, 0.9f);
}
/* localdecomp:end func_L39_00679B88 */

/* localdecomp:start func_L39_00679DA0 */
typedef struct {
    u8 pad0[0x174];
    s32 f174;
    s32 f178;
    s32 f17C;
    s32 f180;
    s32 f184;
    s32 f188;
} S_00679DA0;
extern void func_00139328(u8 *);
extern void func_0019D500(s32);
extern s32 func_L39_005B4398(s32);
extern u8 *D_L39_00241640;
__asm__(".extern D_L39_00241640, 16");
extern S_00679DA0 D_001FC6B0;

/* Returns the text id of the tip to show: the one for this match mode and variant the first
   time, marking it seen in the profile, and afterwards a random one of 36 general tips. */
s32 func_L39_00679DA0(void) {
    u8 buf[8];
    u8 *settings;
    func_00139328(buf);
    func_0019D500((buf[1] << 24 | buf[2] << 16 | buf[3] << 8 | buf[5]) ^ *(volatile s32 *)0x10000800 /* T0_COUNT */);
    settings = D_L39_00241640;
    switch (*(s32 *)(settings + 0x180)) {
    case 0:
        if (*(s8 *)(settings + 0x196) == 0) {
            if (D_001FC6B0.f174 == 0) {
                D_001FC6B0.f174 = 1;
                return 0x18DE;
            }
        } else {
            if (D_001FC6B0.f178 == 0) {
                D_001FC6B0.f178 = 1;
                return 0x18DF;
            }
        }
        break;
    case 1:
        if (*(s8 *)(settings + 0x196) == 0) {
            if (D_001FC6B0.f17C == 0) {
                D_001FC6B0.f17C = 1;
                return 0x18E0;
            }
        } else {
            if (D_001FC6B0.f180 == 0) {
                D_001FC6B0.f180 = 1;
                return 0x18E1;
            }
        }
        break;
    case 2:
        if (*(s8 *)(settings + 0x197) != 0) {
            if (D_001FC6B0.f184 == 0) {
                D_001FC6B0.f184 = 1;
                return 0x18E2;
            }
        } else {
            if (D_001FC6B0.f188 == 0) {
                D_001FC6B0.f188 = 1;
                return 0x18E3;
            }
        }
        break;
    }
    return func_L39_005B4398(0x24) + 0x18E4;
}
/* localdecomp:end func_L39_00679DA0 */

/* localdecomp:start func_L39_00679F08 */
extern f32 D_L39_002466AC;
__asm__(".extern D_L39_002466AC, 4");
extern f32 D_L39_002466B0;
__asm__(".extern D_L39_002466B0, 4");
extern f32 D_L39_002466B8;
__asm__(".extern D_L39_002466B8, 4");
extern f32 D_L39_002466BC;
__asm__(".extern D_L39_002466BC, 4");
extern f32 D_L39_002466E0;
__asm__(".extern D_L39_002466E0, 4");
extern s32 D_L39_00240300;
extern s32 D_L39_00240304;
/* Draws the rows of the match preview that are not hidden. The first four have a label and a
   right-hand value; the rest are single lines. */
void func_L39_00679F08(void) {
    extern void func_L01_00412BC0(unsigned long, char *, s32, f32, f32, f32);
    extern void func_L39_00594C00(s32, s32, unsigned long, s32, s32);
    s32 label_x = (s32)(D_L39_002466BC * (f32)D_L39_00240300);
    s32 value_x = (s32)((D_L39_002466BC + D_L39_002466B0) * (f32)D_L39_00240300);
    f32 top = D_L39_002466AC;
    f32 screen_height = (f32)D_L39_00240304;
    s32 y;
    s32 i;
    i = 0;
    if (D_L39_00352CE0.pad0[0] == 0) {
        y = (s32)((top + D_L39_002466B8 * (f32)i) * screen_height);
        func_L01_00412BC0(0x8066CCFFUL, D_L39_00352CE0.s2E1, -1, (f32)label_x, (f32)y, D_L39_002466E0);
        func_L39_00594C00(value_x, y, 0x8066CCFFUL, (s32)(D_L39_00352CE0.s40 + (D_L39_00352CE0.f0C << 5)), -1);
    }
    i = 1;
    if (D_L39_00352CE0.pad0[1] == 0) {
        y = (s32)((D_L39_002466AC + D_L39_002466B8 * (f32)i) * (f32)D_L39_00240304);
        func_L01_00412BC0(0x8066CCFFUL, D_L39_00352CE0.s301, -1, (f32)label_x, (f32)y, D_L39_002466E0);
        func_L39_00594C00(value_x, y, 0x8066CCFFUL, (s32)D_L39_00352CE0.s180, -1);
    }
    i = 2;
    if (D_L39_00352CE0.pad0[2] == 0) {
        y = (s32)((D_L39_002466AC + D_L39_002466B8 * (f32)i) * (f32)D_L39_00240304);
        func_L01_00412BC0(0x8066CCFFUL, D_L39_00352CE0.s321, -1, (f32)label_x, (f32)y, D_L39_002466E0);
        func_L39_00594C00(value_x, y, 0x8066CCFFUL, (s32)D_L39_00352CE0.s1C0, -1);
    }
    i = 3;
    if (D_L39_00352CE0.pad0[3] == 0) {
        y = (s32)((D_L39_002466AC + D_L39_002466B8 * (f32)i) * (f32)D_L39_00240304);
        func_L01_00412BC0(0x8066CCFFUL, D_L39_00352CE0.s341, -1, (f32)label_x, (f32)y, D_L39_002466E0);
        func_L39_00594C00(value_x, y, 0x8066CCFFUL, (s32)D_L39_00352CE0.s1A0, -1);
    }
    i = 4;
    if (D_L39_00352CE0.pad0[4] == 0) {
        y = (s32)((D_L39_002466AC + D_L39_002466B8 * (f32)i) * (f32)D_L39_00240304);
        func_L01_00412BC0(0x8066CCFFUL, D_L39_00352CE0.s1E0, -1, (f32)label_x, (f32)y, D_L39_002466E0);
    }
    i = 5;
    if (D_L39_00352CE0.pad0[5] == 0) {
        y = (s32)((D_L39_002466AC + D_L39_002466B8 * (f32)i) * (f32)D_L39_00240304);
        func_L01_00412BC0(0x8066CCFFUL, D_L39_00352CE0.s200, -1, (f32)label_x, (f32)y, D_L39_002466E0);
    }
    i = 6;
    if (D_L39_00352CE0.pad0[6] == 0) {
        y = (s32)((D_L39_002466AC + D_L39_002466B8 * (f32)i) * (f32)D_L39_00240304);
        func_L01_00412BC0(0x8066CCFFUL, D_L39_00352CE0.s220, -1, (f32)label_x, (f32)y, D_L39_002466E0);
    }
    i = 7;
    if (D_L39_00352CE0.pad0[7] == 0) {
        y = (s32)((D_L39_002466AC + D_L39_002466B8 * (f32)i) * (f32)D_L39_00240304);
        func_L01_00412BC0(0x8066CCFFUL, D_L39_00352CE0.s240, -1, (f32)label_x, (f32)y, D_L39_002466E0);
    }
    i = 8;
    if (D_L39_00352CE0.pad0[8] == 0) {
        y = (s32)((D_L39_002466AC + D_L39_002466B8 * (f32)i) * (f32)D_L39_00240304);
        func_L01_00412BC0(0x8066CCFFUL, D_L39_00352CE0.s261, -1, (f32)label_x, (f32)y, D_L39_002466E0);
    }
    i = 9;
    if (D_L39_00352CE0.pad0[9] == 0) {
        y = (s32)((D_L39_002466AC + D_L39_002466B8 * (f32)i) * (f32)D_L39_00240304);
        func_L01_00412BC0(0x8066CCFFUL, D_L39_00352CE0.s281, -1, (f32)label_x, (f32)y, D_L39_002466E0);
    }
    i = 10;
    if (D_L39_00352CE0.pad0[10] == 0) {
        y = (s32)((D_L39_002466AC + D_L39_002466B8 * (f32)i) * (f32)D_L39_00240304);
        func_L01_00412BC0(0x8066CCFFUL, D_L39_00352CE0.s2A1, -1, (f32)label_x, (f32)y, D_L39_002466E0);
    }
}
/* localdecomp:end func_L39_00679F08 */
