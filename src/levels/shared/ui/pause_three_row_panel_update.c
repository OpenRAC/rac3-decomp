#include "common.h"
/* localdecomp:start func_L01_004845E8 */
extern s32 D_L01_001E0754_004845E8;
extern s32 D_L01_001E0758_004845E8;
extern char D_L01_001E0760_004845E8[8];
__asm__(".extern D_L01_001E0760_004845E8, 16");
extern char D_L01_001D8528_004845E8[];
extern char D_L01_001D8538_004845E8[];
extern char D_L01_001D8540_004845E8[];
extern char D_L01_001D8548_004845E8[];
extern s32 D_L01_001D852C_004845E8;
extern s32 D_L01_001D8530_004845E8;
extern s32 D_L01_001D8534_004845E8;
__asm__(".extern D_L01_001D8534_004845E8, 4");
extern u32 D_L01_001D8508_004845E8;
extern u8 *D_001D52FC;
__asm__(".extern D_L01_001E0754_004845E8, 16");
__asm__(".extern D_L01_001E0758_004845E8, 16");
__asm__(".extern D_L01_001D852C_004845E8, 4");
__asm__(".extern D_L01_001D8530_004845E8, 4");
__asm__(".extern D_L01_001D8508_004845E8, 4");
extern void func_L01_0047EC88_004845E8(void);
extern s32 func_L01_0047EBE0_004845E8(void);
extern int func_0011B2E8(char *, char *, ...);
extern s32 func_L01_00516FD8(s32, void *);
extern s32 func_L01_005170B8_004845E8(s32, u32);
extern s32 func_0038CAD0(void *);
extern void func_L01_00517748_004845E8(s32);
extern void func_L01_00516090_004845E8(void *);

/* Update callback of the three-row panel: sets the values to zero, fades it in, holds it (Cross
   skips the wait), fades it out and then leaves the pause menu. */
void func_L01_004845E8(void *screen) {

    func_L01_0047EC88_004845E8();
    switch (D_L01_001E0754_004845E8) {
    case 0:
        func_0011B2E8(D_L01_001E0760_004845E8, D_L01_001D8538_004845E8, 0);
        func_L01_00516FD8(0x100006, D_L01_001E0760_004845E8);
        func_L01_00516FD8(0x10000A, D_L01_001D8528_004845E8);
        func_0011B2E8(D_L01_001E0760_004845E8, D_L01_001D8540_004845E8, 0, 0);
        func_L01_00516FD8(0x10000C, D_L01_001E0760_004845E8);
        D_L01_001E0754_004845E8 = 1;
        D_L01_001E0758_004845E8 = D_L01_001D852C_004845E8 - 1;
        break;
    case 1: {
        f32 fade = (f32)D_L01_001E0758_004845E8 / (f32)D_L01_001D852C_004845E8;
        s32 alpha;
        fade = 1.0f - fade;
        alpha = (s32)(fade * 128.0f) << 24;
        func_L01_005170B8_004845E8(0x100005, (D_L01_001D8508_004845E8 & 0xFFFFFF) | alpha);
        func_L01_005170B8_004845E8(0x100008, (D_L01_001D8508_004845E8 & 0xFFFFFF) | alpha);
        func_L01_005170B8_004845E8(0x100009, (D_L01_001D8508_004845E8 & 0xFFFFFF) | alpha);
        func_L01_005170B8_004845E8(0x100006, (D_L01_001D8508_004845E8 & 0xFFFFFF) | alpha);
        func_L01_005170B8_004845E8(0x100007, (D_L01_001D8508_004845E8 & 0xFFFFFF) | alpha);
        func_L01_005170B8_004845E8(0x10000A, (D_L01_001D8508_004845E8 & 0xFFFFFF) | alpha);
        func_L01_005170B8_004845E8(0x10000B, (D_L01_001D8508_004845E8 & 0xFFFFFF) | alpha);
        func_L01_005170B8_004845E8(0x10000C, (D_L01_001D8508_004845E8 & 0xFFFFFF) | alpha);
        func_L01_005170B8_004845E8(0x10000D, (D_L01_001D8508_004845E8 & 0xFFFFFF) | alpha);
        if (func_0038CAD0(&D_L01_001E0758_004845E8) != 0) {
            D_L01_001E0758_004845E8 = 0;
            D_L01_001E0754_004845E8 = 2;
        }
        break;
    }
    case 2:
        func_0011B2E8(D_L01_001E0760_004845E8, D_L01_001D8538_004845E8, 0);
        func_L01_00516FD8(0x100006, D_L01_001E0760_004845E8);
        func_0011B2E8(D_L01_001E0760_004845E8, D_L01_001D8548_004845E8, 0);
        func_L01_00516FD8(0x10000A, D_L01_001E0760_004845E8);
        if (func_0038CAD0(&D_L01_001E0758_004845E8) != 0) {
            D_L01_001E0754_004845E8 = 3;
            D_L01_001E0758_004845E8 = D_L01_001D8534_004845E8 - 1;
        }
        break;
    case 3:
        func_L01_005170B8_004845E8(0x100006, D_L01_001D8508_004845E8);
        if (func_0038CAD0(&D_L01_001E0758_004845E8) != 0 || (*(s32 *)(D_001D52FC + 0x1C4) & 0x40) != 0) {
            D_L01_001E0754_004845E8 = 4;
            D_L01_001E0758_004845E8 = D_L01_001D8530_004845E8 - 1;
        }
        break;
    case 4: {
        s32 alpha = (s32)((f32)D_L01_001E0758_004845E8 / (f32)D_L01_001D8530_004845E8 * 128.0f) << 24;
        func_L01_005170B8_004845E8(0x100005, (D_L01_001D8508_004845E8 & 0xFFFFFF) | alpha);
        func_L01_005170B8_004845E8(0x100008, (D_L01_001D8508_004845E8 & 0xFFFFFF) | alpha);
        func_L01_005170B8_004845E8(0x100009, (D_L01_001D8508_004845E8 & 0xFFFFFF) | alpha);
        func_L01_005170B8_004845E8(0x100006, (D_L01_001D8508_004845E8 & 0xFFFFFF) | alpha);
        func_L01_005170B8_004845E8(0x100007, (D_L01_001D8508_004845E8 & 0xFFFFFF) | alpha);
        func_L01_005170B8_004845E8(0x10000A, (D_L01_001D8508_004845E8 & 0xFFFFFF) | alpha);
        func_L01_005170B8_004845E8(0x10000B, (D_L01_001D8508_004845E8 & 0xFFFFFF) | alpha);
        func_L01_005170B8_004845E8(0x10000C, (D_L01_001D8508_004845E8 & 0xFFFFFF) | alpha);
        func_L01_005170B8_004845E8(0x10000D, (D_L01_001D8508_004845E8 & 0xFFFFFF) | alpha);
        if (func_0038CAD0(&D_L01_001E0758_004845E8) != 0) {
            func_L01_00517748_004845E8(func_L01_0047EBE0_004845E8());
            func_L01_00516090_004845E8(screen);
        }
        break;
    }
    }
}
/* localdecomp:end func_L01_004845E8 */
