#include "common.h"

/* localdecomp:start func_L01_00415A58 */
extern int *D_L01_001E1068;
extern void func_003A9440(unsigned int, unsigned long);
extern void func_L01_004C5B48(int);
/* from rac2-decomp's func_00285548 */
void func_L01_00415A58(int left, int top, int right, int bottom, int screen_width, int screen_height, unsigned int rgba) {
    long *packet;
    int left_fixed, top_fixed, right_fixed, bottom_fixed;
    int half_width, half_height;
    func_L01_004C5B48(0x13000000);
    func_003A9440(0x42, 0x64);
    *(int *)((char *)D_L01_001E1068 + 0) = 0x10000006;
    *(int *)((char *)D_L01_001E1068 + 4) = 0;
    *(int *)((char *)D_L01_001E1068 + 8) = 0;
    *(int *)((char *)D_L01_001E1068 + 12) = 0x50000006;
    left_fixed = (left << 4) + 0x8000;
    top_fixed = (top << 4) + 0x8000;
    right_fixed = (right << 4) + 0x8000;
    bottom_fixed = (bottom << 4) + 0x8000;
    half_width = screen_width << 3;
    half_height = screen_height << 3;
    D_L01_001E1068 += 4;
    packet = (long *)D_L01_001E1068;
    *(long *)((char *)packet + 0) = 0x1000000000000001L;
    *(long *)((char *)packet + 8) = 0xE;
    *(long *)((char *)packet + 16) = 0x33003;
    *(long *)((char *)packet + 24) = 0x47;
    *(long *)((char *)packet + 32) = 0x2400000000000001L;
    *(long *)((char *)packet + 40) = 0x10;
    *(long *)((char *)packet + 48) = 0x106;
    *(long *)((char *)packet + 56) = rgba;
    *(long *)((char *)packet + 64) = 0x2400000000008001L;
    *(long *)((char *)packet + 72) = 0x44;
    {
        long X1 = right_fixed - half_width;
        long X0 = left_fixed - half_width;
        long Y0 = top_fixed - half_height;
        long Y1 = bottom_fixed - half_height;
        *(long *)((char *)packet + 80) = X0 | (Y0 << 16);
        *(long *)((char *)packet + 88) = X1 | (Y1 << 16);
    }
    D_L01_001E1068 += 0x18;
    func_003A9440(0x42, 0x8000000044L);
    func_L01_004C5B48(0x13000000);
}
/* localdecomp:end func_L01_00415A58 */

/* localdecomp:start func_L01_00415C18 */
extern s32 func_0012CB88(void *, s32, s32, s32, s32, s32, s32, s32);
extern void func_0011F0A0(s32);
extern s32 func_0012CE48(void *, u8 *);
extern s32 D_001A1ED8[];
extern s32 D_001D4BC0;
__asm__(".extern D_001D4BC0, 16");

/* from rac2-decomp's func_00285708 */
void func_L01_00415C18(s32 x, s32 y, s32 w, s32 h, u8 *destination) {
    u8 image[112];
    func_0012CB88(image, (D_001A1ED8[0] << 8) >> 16, (D_001D4BC0 << 10) >> 16,
                  0x30, (s16)x, (s16)y, (s16)w, (s16)h);
    func_0011F0A0(0);
    func_0012CE48(image, destination);
}
/* localdecomp:end func_L01_00415C18 */

/* localdecomp:start func_L01_00415C98 */
extern int D_L01_001EA6C0[];

/* Stores two values at +0x8C and +0x90 of the screen state D_L01_001EA6C0, using 64 and 16 where
   an argument is 0. */
void func_L01_00415C98(int first, int second)
{
    int first_value = 64;
    int second_value = 16;
    if (first) first_value = first;
    if (second) second_value = second;
    D_L01_001EA6C0[35] = first_value;
    D_L01_001EA6C0[36] = second_value;
}
/* localdecomp:end func_L01_00415C98 */

/* localdecomp:start func_L01_00415CC0 */
extern s32 D_L01_001D655C;
/* Returns D_L01_001D655C, the screen type last passed to func_L01_00415DD8. */
s32 func_L01_00415CC0(void) {
    return D_L01_001D655C;
}
/* localdecomp:end func_L01_00415CC0 */
