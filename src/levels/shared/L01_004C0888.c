#include "common.h"

/* localdecomp:start func_L01_004C0888 */
#include "vu0.h"
extern u8 D_L01_002446C0[0x780];
typedef int u128_004C0888 __attribute__((mode(TI)));
extern void func_00392350(s32);
extern void func_00388AF8(s32);
extern void func_003A92F0(s32);
extern s32 func_0012C908(s32);
extern void func_003A91D0(void);
extern void func_003A9150(void);
extern void func_L01_00404F00(s32);
extern void func_003861F0(void);
extern void func_0038CBA0(void *, s32);
extern void func_L01_004BF980(void);
extern void func_003873C0(void);
extern void func_L01_004C6030(s32, s32, s32);
extern void func_00389240(s32);
extern void func_00387F68(void);
extern void func_003C36C0(void);
extern void func_003C3638(void);
extern void func_003C3660(void);
extern void func_003A9440(s32, unsigned long);
extern void func_L01_004CB540(u8);
extern void func_L01_00478AA0(void);
extern void func_003B3158(s32);
extern void func_L01_00478AD8(void);
extern void func_L01_004C3448(void);
extern void func_L01_004BED50(void);
extern void func_L01_004BF948(void);
extern void func_003A9500(s32, s32, s32, s32);
extern void func_L01_00512BE0(s32, u8 *, u8 *, u8 *);
extern void func_003C3780(u8 *, s32);
extern void func_003C3690(void);
extern void func_003C3800(void);
extern void func_L01_004BEA70(void);
extern s32 func_003825F8(s32, s32, s32, s32, s32, s32);
extern unsigned long func_003C6F90(u8 *, u32, u32, u32, u32);
extern void func_00389370(void);
extern void func_L01_004BF518(void);
extern void func_L01_004BF538(void);
extern void func_L01_004BF5A0(void);
extern void func_L01_004BF5B8(void);
extern void func_L01_004BF4D0(void);
extern void func_L01_004BF5B0(void);
extern void func_L01_004BF5F8(void);
extern void func_L01_004BF4F8(void);
extern void func_L01_004BF578(void);
extern void func_L01_004BF558(void);
extern void func_L01_004BF5A8(void);
extern void func_L01_004BF5D8(void);
extern void func_L01_004BF4F0(void);
extern void func_003C31B0(void);
extern u8 D_L01_001E7580[];
extern s32 D_L01_001DF944;
extern s32 D_L01_001DF948;
extern s32 D_L01_001E1070;
extern u8 D_L01_001E29C0[];
extern u8 D_L01_001E2880[];
extern u8 D_L01_001E0FA0[8];
extern s32 D_001A1ED4[];
extern s32 D_001D4BC0;
extern s32 D_001D4BC4;
extern f32 D_L01_001DAC50;
__asm__(".extern D_L01_001DAC50, 4");
extern f32 D_L01_001E0FD0;
extern s32 D_L01_001E0F80;

typedef struct {
    u8 p0[8];
    s32 f8;
    s32 fC;
    s32 f10;
    u8 *f14;
    u8 *f18;
    u8 pad1C[4];
    u8 *f20;
    u8 *f24;
    u8 *f28;
    u8 *f2C;
    u8 pad30[4];
    s32 f34;
    u8 pad38[4];
    u8 *f3C;
    u8 pad40[16];
    s32 f50;
    s32 f54;
    s32 f58;
    s32 pad5C;
    s32 f60;
    u8 pad64[36];
    u8 b88;
    u8 pad89[3];
    s32 f8C;
    s32 f90;
    u8 pad94[76];
    u8 fE0[16];
    u8 padF0[0x744 - 0xF0];
    s32 f744;
} M_004C0888;

/* Draws one frame of the vendor screen. The first request saves the game picture to the vendor's
   background buffer and sets up its work buffers and camera; each later frame restores that
   picture and draws the current screen (vendor +0x50) with its item models on top. */
void func_L01_004C0888(void) {
    s32 tab[4];
    M_004C0888 *vendor;
    M_004C0888 *screen_vendor;
    M_004C0888 *run_vendor;
    M_004C0888 *draw_vendor;
    u128_004C0888 *camera;
    u8 *q;
    u128_004C0888 *camera_axes;
    u8 *g;
    u8 *g2;
    u128_004C0888 *saved_camera;
    s32 glow_color;
    s32 stage;
    func_00392350(0);
    vendor = (M_004C0888 *)D_L01_002446C0;
    stage = vendor->f8;
    g = D_L01_001E7580;
    *(f32 *)(g + 0xB0) = 0.62f;
    switch (stage) {
    case 0:
        if (vendor->fC != 0) {
            *(u16 *)(vendor->f28 + 0x34) |= 1;
        }
        D_L01_001DF944 = 0x100FF;
        if (vendor->fC != 0) {
            D_L01_001DF944 = 0x7F;
        }
        func_00388AF8(0);
        *(u16 *)(vendor->f28 + 0x34) &= 0xFFFE;
        if (vendor->fC == 0) {
            return;
        }
        vendor->f8 = 1;
        vendor->fC = 0;
        func_003A92F0(1);
        func_0012C908(0);
        D_L01_001DF948 = D_L01_001DF948 + 1;
        func_003A91D0();
        func_003A9150();
        D_L01_001E1070 = 0x60000;
        func_L01_00404F00(vendor->f10);
        if (vendor->f60 != 0) {
            saved_camera = (u128_004C0888 *)D_L01_001E0FA0;
            camera = (u128_004C0888 *)(D_L01_001E29C0 + 0x10);
            camera_axes = camera + 1;
            q = (u8 *)camera - 0x150;
            *(u128_004C0888 *)(vendor->fE0) = camera[0];
            saved_camera[0] = camera[1];
            saved_camera[1] = camera_axes[1];
            saved_camera[2] = camera_axes[2];
            qzero(&camera[1]);
            qzero(&camera[2]);
            qzero(&camera[3]);
            *(f32 *)(q + 0x160) = 1.0f;
            *(f32 *)(q + 0x174) = 1.0f;
            *(f32 *)(q + 0x188) = 1.0f;
            *(f32 *)(q + 0x18C) = 1.0f;
            func_003861F0();
        }
        vendor->f20 = vendor->f14;
        vendor->f24 = vendor->f14 + 0x800;
        vendor->f2C = vendor->f14 + 0x1000;
        vendor->f3C = vendor->f14 + 0x2400;
        func_0038CBA0(vendor->f3C, 0x400);
        vendor->f90 = 0;
        vendor->f8C = 0;
        vendor->f18 = vendor->f3C + 0x400;
        func_L01_004BF980();
    case 1:
    run_vendor = (M_004C0888 *)D_L01_002446C0;
    g2 = D_L01_001E7580;
    *(f32 *)(g2 + 0x238) = 255.0f;
    *(f32 *)(g2 + 0x23C) = 254.0f;
    func_003873C0();
    func_L01_004C6030(run_vendor->f10, D_001A1ED4[0], D_001D4BC4 << 11);
    func_00389240(0);
    func_003861F0();
    func_00387F68();
    if (D_L01_001DAC50 >= 1.0f && run_vendor->b88 != 0) {
        func_003C36C0();
        func_003C3638();
        func_003C3660();
    }
    func_003A9440(0x42, 0x8000000044UL);
    screen_vendor = (M_004C0888 *)D_L01_002446C0;
    if (screen_vendor->f50 == 0) {
        tab[0] = 0x13; tab[1] = 0x14; tab[2] = 0x15; tab[3] = 0x16;
    } else if (screen_vendor->f50 == 3 || screen_vendor->f50 == 5) {
        tab[0] = 0x17; tab[1] = 0x18; tab[2] = 0x19; tab[3] = 0x1A;
    } else if (screen_vendor->f50 == 2) {
        tab[0] = 0x1B; tab[1] = 0x1C; tab[2] = 0x1D; tab[3] = 0x1E;
    }
    func_L01_004CB540(0);
    func_L01_00478AA0();
    func_003B3158(0);
    func_L01_00478AD8();
    if (D_L01_001DAC50 >= 1.0f) {
        draw_vendor = (M_004C0888 *)D_L01_002446C0;
        if (draw_vendor->f50 == 0) {
            func_L01_004BF518();
            func_L01_004C3448();
            if (D_L01_001E0F80 == 0) {
                func_L01_004BED50();
            }
            if (draw_vendor->f744 != 0) {
                func_L01_004BF948();
            }
            if (draw_vendor->b88 != 0) {
                func_003A9500(0x9E, 0x168, 0x73, 0xCE);
            }
        } else if (draw_vendor->f50 == 3) {
            func_L01_004BF538();
            func_L01_004BF5A0();
            func_L01_004BF5B8();
            if (D_L01_001E0F80 == 0) {
                func_L01_004BF4D0();
            }
            if (draw_vendor->b88 != 0) {
                func_003A9500(0, D_001D4BC0 - 1, 0, D_001D4BC4 - 1);
                func_L01_00512BE0((s32)draw_vendor->f2C, draw_vendor->f2C + 0x100, draw_vendor->f2C + 0x200, draw_vendor->f2C + 0x300);
                func_003C3780(draw_vendor->f2C, draw_vendor->f34);
                func_003C3690();
                func_003C3800();
            }
        } else if (draw_vendor->f50 == 2) {
            func_L01_004BF5B0();
            func_L01_004BF5F8();
            if (D_L01_001E0F80 == 0) {
                func_L01_004BF4F8();
            }
            func_L01_004BEA70();
            if (draw_vendor->b88 != 0) {
                func_003A9500(0x38, 0x1C3, (s32)(D_L01_001E0FD0 * 68.0f + 0.5f), (s32)(D_L01_001E0FD0 * 245.0f + 0.5f));
                glow_color = func_003825F8(0xFFFFFF, 0x606060, 0x1E, 1, 0, 0);
                if (draw_vendor->f54 != -1) {
                    func_003C6F90(draw_vendor->f2C + (draw_vendor->f54 << 8), glow_color, 0xE, 0xE, 0);
                }
                if (draw_vendor->f58 != -1) {
                    func_003C6F90(draw_vendor->f2C + (draw_vendor->f58 << 8), glow_color, 0xE, 0xE, 0);
                }
                func_003C3780(draw_vendor->f2C, draw_vendor->f34);
                func_003C3690();
                func_003C3800();
                func_003A9500(0, D_001D4BC0 - 1, 0, D_001D4BC4 - 1);
                func_L01_004BF578();
            }
        } else if (draw_vendor->f50 == 5) {
            func_L01_004BF558();
            func_L01_004BF5A8();
            func_L01_004BF5D8();
            if (D_L01_001E0F80 == 0) {
                func_L01_004BF4F0();
            }
            if (draw_vendor->b88 != 0) {
                func_003A9500(0, D_001D4BC0 - 1, 0, D_001D4BC4 - 1);
                func_L01_00512BE0((s32)draw_vendor->f2C, draw_vendor->f2C + 0x100, draw_vendor->f2C + 0x200, draw_vendor->f2C + 0x300);
                func_003C3780(draw_vendor->f2C, draw_vendor->f34);
                func_003C3690();
                func_003C3800();
            }
        }
        func_003A9500(0, D_001D4BC0 - 1, 0, D_001D4BC4 - 1);
    }
    func_00389370();
    func_003A92F0(0x10);
    func_003C31B0();
    }
}
/* localdecomp:end func_L01_004C0888 */
