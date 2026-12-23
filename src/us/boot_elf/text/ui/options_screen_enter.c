#include "common.h"

/* NTSC-U boot counterpart of func_003B55D8. */
extern void *func_U_003B4500(s32);
extern s32 D_U_001D89EC;
extern s32 D_U_001D8A14;
extern u8 D_U_0037F910[];
extern f32 D_U_001D96D8_003B5428;
extern void func_U_003B5D40();
extern void func_U_0038E478(s32);
extern s32 func_U_003823F0();
extern s32 func_U_0038E870(f32, s32, s32);
extern f32 func_U_003C4308(f32, f32, f32);
extern void func_U_003B9578(s32, s32, s32, s32, s32, s32, s32, s32, f32, s32, s32, s32, s32, s32, s32);
extern s32 func_U_003E8448(s32, f32, f32);
extern void func_U_003B5A60();
extern s32 func_U_003E9240(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_U_003E7B80(s32, s32, s32);
extern s32 func_U_003E7A90(s32, s32, s32);
extern s32 func_U_003E8888(s32, s32);
extern s32 func_U_003E85A0(s32, s32);
extern s32 func_U_003E7C70(s32, s32);
extern s32 func_U_003E8968(s32, s32);
extern s32 func_U_003E80A0(s32, s32);
extern s32 func_U_003E8A10(s32, s32, s32);
extern void func_U_003B5F78();

/* localdecomp:start func_U_003B5428 */
__asm__(".extern D_U_001D89EC, 4");
__asm__(".extern D_U_001D8A14, 4");
extern void func_U_003B6220(void);
void func_U_003B5428(void) {
    s32 flag = 0;
    f32 lim = 0.49f;
    f32 scale = 0.0f;
    f32 base = 0.0f;
    f32 lo = 6.0f;
    f32 hi = 11.0f;
    f32 x, y;
    D_U_001D89EC = -1;
    D_U_001D8A14 = 0;
    func_U_003B5D40();
    func_U_0038E478(0);
    x = (f32)func_U_0038E870(1.2f, func_U_003823F0(0x107), -1) / D_U_001D96D8_003B5428;
    if (lim < x) {
        flag = 1;
        scale = 0.588000059f / x;
        x = lim;
    }
    y = func_U_003C4308(lo, hi, (x - base) / lim);
    if (hi < y) y = hi;
    else if (y < lo) y = lo;
    func_U_003B9578(0x10, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005, y, 0xD0008, func_U_003823F0(0x107), 0xD0006, 0xFF, 0xD0007, 0xCD5);
    if (flag) func_U_003E8448(0xD0005, scale, scale);
    func_U_003B5A60(D_U_0037F910);
    func_U_003E9240(0x1C0004, func_U_003823F0(0x1EBD), 0x8066CCFF, 0.5f, 0.932f, 0.9f, 0.9f);
    func_U_003E7B80(0x1C0004, 3, 3);
    func_U_003E7A90(0x1C0004, 0x2040, 1);
    func_U_003E8888(0x1C0000, 0x1C0004);
    func_U_003E85A0(0x11, 0x1C0000);
    func_U_003E7C70(0x1C0003, 0);
    func_U_003E8968(0x1C0003, func_U_003B4500(0));
    func_U_003E80A0(0x1C0003, 5);
    func_U_003E8A10(0x1C0003, 1, 10);
    func_U_003B5F78();
    func_U_003B6220();
}
/* localdecomp:end func_U_003B5428 */
