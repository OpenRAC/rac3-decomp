#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_003A12C0(s32, s32, s32, s32, u8 *);
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3A0EC0.c's earlier functions (tools/port_from_us.py) */
extern s32 D_001D5B94_003A1148;
extern s32 D_001D5B90_003A1148;
extern s32 D_001D5B8C;
extern s32 D_001D6D98;
extern s32 D_001D6D9C_003A1148;
extern s32 D_001D6DA0_003A1148;
extern u8 *D_001D6DA8_003A1148;
extern f32 D_002259B0[];
extern void func_003A8E10(void);
extern void func_00382BF0(s32, s32, s32, f32, f32, f32, f32);
extern void func_003877A0();
extern void func_003A8C70();
extern void func_003B35D0();
extern s32 D_001D6D98;
extern s32 D_001D5B90[];

extern s32 D_001D5B90[];
extern s32 D_001D5B94[];
extern s32 D_001D4CEC[];
extern u8  D_001D5B78[];
extern s32 D_001D9FD0[];
extern s32 D_001A7430[];
extern s32 D_001D6DA4[];
extern s32 D_001D6D9C[];
extern s32 D_001D6DA0[];
extern s32 D_001D6DA8[];

extern s32 D_001D5B90[];
extern s32 D_001D5B94[];
extern s32 D_001D4CEC[];
extern u8  D_001D5B78[];
extern s32 D_001D9FD0[];
extern s32 D_001A7430[];
extern s32 D_001D6DA4[];
extern s32 D_001D6D9C[];
extern s32 D_001D6DA0[];
extern s32 D_001D6DA8[];

/* localdecomp:start func_003A12C0 */
extern u8 D_001D5B78[];
extern s32 D_001A7430[];
extern s32 D_001D9FD0_003A12C0[1];
__asm__(".extern D_001D6DA4_003A12C0, 4");
__asm__(".extern D_001D6D9C_003A12C0, 4");
__asm__(".extern D_001D6DA0_003A12C0, 4");
__asm__(".extern D_001D6DA8_003A12C0, 4");
extern s32 D_001D5B90_003A12C0;
extern s32 D_001D5B94_003A12C0;
extern s32 D_001D4CEC_003A12C0;
extern s32 D_001D6DA4_003A12C0;
extern s32 D_001D6D9C_003A12C0;
extern s32 D_001D6DA0_003A12C0;
extern s32 D_001D6DA8_003A12C0;

/* Requests a change to game mode new_mode with two arguments for it; push 1 keeps the current
   mode on a stack to return to. Returns 0 if accepted, -1 if a change is already pending or the
   hero is dead (with one exception in mode 0), -2 if the stack is full, and -3 if the mode is
   flagged in D_001D5B78. done_flag, if not 0, is cleared now and set when the change is applied. */
s32 func_003A12C0(s32 new_mode, s32 push, s32 mode_arg, s32 mode_arg2, u8 *done_flag) {
    s32 result;
    s32 blocked;

    if (done_flag != 0) {
        *done_flag = 0;
    }
    result = (D_001D5B90_003A12C0 == -2) ? 0 : -1;
    if (push == 1) {
        result = (D_001D6DA4_003A12C0 < 8) ? result : -2;
    }
    do {
        blocked = 0;
    } while (0);
    if (new_mode >= 0) blocked = D_001D5B78[new_mode];
    if (blocked) {
        result = -3;
    }
    if (D_001A7430[0] == 0) {
        if ((D_001D5B94_003A12C0 != 0) || ((D_001D4CEC_003A12C0 & 1) == 0)) {
            result = -1;
        }
    }
    if (result == 0) {
        D_001D5B90_003A12C0 = new_mode;
        D_001D6D9C_003A12C0 = mode_arg;
        D_001D6DA0_003A12C0 = mode_arg2;
        D_001D6DA8_003A12C0 = (s32)done_flag;
        if (push == 1) {
            D_001D9FD0_003A12C0[D_001D6DA4_003A12C0++] = D_001D5B94_003A12C0;
        }
    }
    return result;
}
/* localdecomp:end func_003A12C0 */

/* localdecomp:start func_003A1398 */
__asm__(".extern D_001D6DA4_003A1398, 4");
__asm__(".extern D_001D6D9C_003A1398, 4");
__asm__(".extern D_001D6DA0_003A1398, 4");
__asm__(".extern D_001D6DA8_003A1398, 4");
extern s32 D_001D5B90_003A1398;
extern s32 D_001D5B94_003A1398;
extern s32 D_001A7430_003A1398[];
extern s32 D_001D9FD0_003A1398[1];
extern s32 D_001D6DA4_003A1398;
extern s32 D_001D6D9C_003A1398;
extern s32 D_001D6DA0_003A1398;
extern s32 D_001D6DA8_003A1398;
/* Requests a return to the game mode on top of the stack, with two arguments for it. Returns 0
   if accepted, 1 if a change is already pending or the stack is empty, and -1 if the hero is
   dead outside mode 4. */
s32 func_003A1398(s32 mode_arg, s32 mode_arg2) {
    s32 result;
    if (D_001D5B90_003A1398 != -2) result = 1; else result = 0;
    if (D_001D6DA4_003A1398 == 0) result = 1;
    if (D_001D5B94_003A1398 != 4) {
        if (D_001A7430_003A1398[0] == 0) result = -1;
    }
    if (result == 0) {
        s32 depth = D_001D6DA4_003A1398 - 1;
        D_001D6D9C_003A1398 = mode_arg;
        D_001D6DA0_003A1398 = mode_arg2;
        D_001D6DA4_003A1398 = depth;
        D_001D5B90_003A1398 = D_001D9FD0_003A1398[depth];
        D_001D6DA8_003A1398 = 0;
    }
    return result;
}
/* localdecomp:end func_003A1398 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A1420);

/* US draft of func_003A1428 (rac3-uya-decomp func_003A12E8, commit 13cf5c5), names moved to PAL addresses
   where known. PAL rename: the US func_0038A8A0 is func_0038A8F8 in PAL. */


/* localdecomp:start func_003A1428 */
extern u32 D_001D4CF8_003A1428_lui;
__asm__(".extern D_001DA050_0039C02A, 4");
extern u32 *D_001DA050_003A1428;
extern u32 *D_001DA050_0039C02A;
extern s32 D_00227400_003A1428[];
extern s32 D_00225700_003A1428[];
extern u32 D_001D4CF8_003A1428;
extern u8 D_001D0560[];
extern void func_0038A798();
extern void func_0038A8F8();
/* Writes the start of the frame's DMA chain at packet: two referenced data blocks sent to VIF1,
   then whatever func_0038A798 or func_0038A8F8 appends (chosen by D_00227400), then the end tag. */
void func_003A1428(u32 *packet) {
    D_001DA050_003A1428 = packet;
    packet[0] = 0x30000009;
    D_001DA050_003A1428[1] = (D_001D4CF8_003A1428_lui + 0xC0) & 0x0FFFFFFF;
    D_001DA050_003A1428[2] = 0;
    D_001DA050_003A1428[3] = 0x50000009;
    D_001DA050_003A1428[4] = 0x30000025;
    D_001DA050_003A1428[5] = (u32)D_001D0560;
    D_001DA050_003A1428[6] = 0;
    D_001DA050_003A1428[7] = 0x50000025;
    D_001DA050_003A1428 += 8;
    D_00225700_003A1428[13] += 1;
    if (D_00227400_003A1428[0] != 0) {
        func_0038A798();
        packet = D_001DA050_0039C02A;
    } else {
        func_0038A8F8();
        packet = D_001DA050_003A1428;
    }
    packet[0] = 0x70000000;
    D_001DA050_003A1428[1] = 0;
    D_001DA050_003A1428 += 4;
}
/* localdecomp:end func_003A1428 */
