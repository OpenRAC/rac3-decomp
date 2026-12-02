/* NTSC-U counterpart of func_00381C98 (src/boot_elf/text/381B98.c). */
#include "common.h"

/* localdecomp:start func_U_00381CC0 */
typedef struct {
    u8 p0[8]; s32 f8; s32 fC; s32 f10; s32 f14; s16 h18; u8 p1A[0x15C - 0x1A];
    s32 f15C; u8 p160[4]; s32 f164; s32 f168;
} S_142430_00381C98;
typedef struct { u8 p0[0xAD]; u8 bAD; } S_143950_00381C98;
typedef struct { u8 p0[0x1A4]; s32 f1A4; } S_1D52FC_00381C98;
extern S_142430_00381C98 D_00142430_00381CC0;
extern S_143950_00381C98 D_00143950_00381CC0;
extern void *D_001D52FC;
extern s32 D_001D4BC0;
extern s32 D_U_001D568C;
extern s32 D_U_001D5690;
extern s32 D_U_001D5694;
extern s32 D_U_001D5784;
extern s32 D_U_00227480[];
extern s32 D_001D4D40;
__asm__(".extern D_U_001D568C, 4");
__asm__(".extern D_U_001D5690, 4");
__asm__(".extern D_U_001D5694, 4");
__asm__(".extern D_U_001D5784, 4");
extern s32 func_U_00392E40();
extern s32 func_U_00392F98();
extern void func_U_0038E478(s32);
extern s32 func_U_003823F0(s32);

void func_U_00381CC0(void) {
    extern void func_U_003913E0(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
    extern void func_U_0038FD40(s32, long, s32, s32, f32, f32, unsigned long);
    extern void func_U_0038EB10(f32, f32, f32, unsigned long, s32, s32, f32, s32, s32, unsigned long, f32, f32);
    extern void func_0013D3C0(s32);
    extern void func_U_003824C8(void);
    s16 box[16];
    s32 x;
    s32 s;

    if (D_U_001D5694 < 90) x = (D_U_001D5694 - 15) * 224 / 30;
    else x = (165 - D_U_001D5694) * 224 / 30;
    if (x < 0) x = 0;
    if (x > 224) x = 224;
    D_U_001D5694++;
    x = (x | (((x << 16) | 0x80000000) | (x << 8)));
    func_U_0038E478(1);

    switch (D_U_001D5690) {
    case 0:
        D_U_001D568C = 1;
        if (D_00142430_00381CC0.f15C != 2 || D_00142430_00381CC0.f164 >= 0) {
            D_U_001D5690 = 1;
        }
        break;

    case 1:
    case 2:
    case 3:
        D_U_001D568C = 1;
        if (D_00142430_00381CC0.f15C == 2 && D_00142430_00381CC0.f164 < 0) {
            if (D_00142430_00381CC0.f8 != 2 || (D_00142430_00381CC0.f14 != 0 && D_00142430_00381CC0.h18 < -1 && D_00142430_00381CC0.fC < 600)) {
                if (D_00142430_00381CC0.f8 != 2) {
                    D_U_001D5690 = 2;
                } else if (D_00142430_00381CC0.h18 != -4) {
                    D_U_001D5690 = 3;
                }
                D_00142430_00381CC0.f10 = 0;
                if (D_00142430_00381CC0.f164 < 0) {
                    D_00142430_00381CC0.f168 = 0;
                    D_00142430_00381CC0.f164 = 7;
                }
            } else {
                D_00142430_00381CC0.f10 = 0;
                if (D_00142430_00381CC0.f164 < 0) {
                    D_00142430_00381CC0.f168 = 0;
                    D_00142430_00381CC0.f164 = 7;
                }
                D_U_001D5694 = 0;
                D_U_001D5690 = 4;
            }
        }
        if (D_U_001D5694 >= 91 && (((S_1D52FC_00381C98 *)D_001D52FC)->f1A4 & 0xFFFF0FFF)) {
            D_00142430_00381CC0.f10 = 0;
            if (D_00142430_00381CC0.f164 < 0) {
                D_00142430_00381CC0.f168 = 0;
                D_00142430_00381CC0.f164 = 7;
            }
            D_U_001D5694 = 0;
            D_U_001D5690 = 4;
        }
        if (D_U_001D5690 == 2) {
            f32 sc;
            func_U_003913E0(box, 0, 0x1E0, 0x2C, 0x1D4, 0x100, 0xC8, 0x10, 3);
            sc = 1.0f;
            func_U_0038FD40((s32)box, 0x80E0E0E0, func_U_003823F0(0x19D), -1, sc, sc, 0x80000000);
            if (D_U_001D5694 >= 91) {
                func_U_0038EB10((f32)(D_001D4BC0 >> 1), 272.0f, sc, 0x80E0E0E0,
                                       func_U_003823F0(0x24F), -1, sc, 1, 0, 0x80000000, 0.0f, 0.0f);
            }
        } else if (D_U_001D5690 == 3) {
            f32 sc;
            sc = 1.0f;
            func_U_003913E0(box, 0, 0x1E0, 0x2C, 0x1D4, 0x100, 0xC8, 0x10, 3);
            func_U_0038FD40((s32)box, 0x80E0E0E0, func_U_003823F0(0x198), -1, sc, sc, 0x80000000);
            if (D_U_001D5694 >= 91) {
                func_U_0038EB10((f32)(D_001D4BC0 >> 1), 272.0f, sc, 0x80E0E0E0,
                                       func_U_003823F0(0x24F), -1, sc, 1, 0, 0x80000000, 0.0f, 0.0f);
            }
        }
        break;

    case 4:
        func_U_003913E0(box, 0, 0x1E0, 0x2C, 0x1D4, 0x100, 0x168, 0x10, 3);
        s = func_U_003823F0(0x243);
        func_U_0038FD40((s32)box, x, s, -1, 1.0f, 1.0f, 0x80000000);
        func_U_003913E0(box, 0, 0x1E0, 0xC, 0x1F4, 0x100, 0xC8, 0x12, 3);
        s = func_U_003823F0(0x1827);
        func_U_0038FD40((s32)box, x, s, -1, 1.25f, 1.25f, 0x80000000);
        if (D_00142430_00381CC0.h18 == -1 && (((S_1D52FC_00381C98 *)D_001D52FC)->f1A4 & 0xFFFF0FFF)) {
            D_U_001D5784 = 1;
        }
        D_U_001D568C = 1;
        if (D_U_001D5694 >= 181) {
            if (D_U_001D5784 != 0) {
                D_U_001D5694 = 0;
                D_U_001D5690 = 8;
            } else {
                D_U_001D5694 = 0;
                D_U_001D5690 = 6;
            }
        }
        break;

    case 6:
        D_U_001D568C = 1;
        func_U_003913E0(box, 0, 0x1E0, 0x20, 0x1E0, 0x100, 0xC8, 0x12, 3);
        func_U_0038FD40((s32)box, x, func_U_003823F0(0x1B75), -1, 1.2f, 1.2f, 0x80000000);
        if (D_00142430_00381CC0.h18 == -1 && (((S_1D52FC_00381C98 *)D_001D52FC)->f1A4 & 0xFFFF0FFF)) {
            D_U_001D5694 = 0;
            D_U_001D5690 = 8;
        } else if (D_U_001D5694 >= 181) {
            if (D_00142430_00381CC0.h18 == -1) {
                D_001D4D40 = 0;
            } else {
                D_001D4D40 = 0x80;
            }
            D_U_00227480[0] = 3;
            if (D_00143950_00381CC0.bAD != 0) {
                func_U_00392E40(D_U_00227480, 0x1D);
            } else {
                func_U_00392E40(D_U_00227480, 0x1F);
            }
            func_U_00392F98(D_U_00227480);
            D_U_001D5694 = 0;
            D_U_001D5690 = 8;
        }
        break;

    case 7:
        D_001D4D40 = 0;
        if (D_00143950_00381CC0.bAD != 0) {
            func_U_00392E40(D_U_00227480, 0x1D);
        } else {
            func_U_00392E40(D_U_00227480, 0x1F);
        }
        D_U_00227480[0] = 4;
        func_U_00392F98(D_U_00227480);
        D_U_001D5694 = 0;
        D_U_001D5690 = 8;
        break;

    case 8:
        D_U_001D568C = 0;
        func_0013D3C0(10);
        if (D_00142430_00381CC0.f15C == 2 && D_00142430_00381CC0.f164 < 0) {
            D_00142430_00381CC0.f168 = 0;
            D_00142430_00381CC0.f164 = 0x18;
        }
        break;

    case 9:
        D_U_001D568C = 1;
        func_U_003913E0(box, 0, 0x1E0, 0x20, 0x1E0, 0x100, 0xC8, 0x10, 3);
        func_U_0038FD40((s32)box, x, func_U_003823F0(0x1700), -1, 1.0f, 1.0f, 0x80000000);
        if (D_U_001D5694 >= 181) {
            func_U_003824C8();
        }
        break;
    }
}
/* localdecomp:end func_U_00381CC0 */
