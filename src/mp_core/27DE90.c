#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void func_0027DE90(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0027DE90 */
/* Port of frontbin's func_00387F68: three DMA tags into the packet at D_002446A8, the view's
 * scissor rectangle as a GS SCISSOR value in the two register blocks of D_002411B0, copied into
 * the packet, then GS register 0x3D from the colour at 0x250. */
typedef struct { s32 x0, x1, y0, y1; } Rect_0027DE90;
typedef struct { u8 pad[0x240]; Rect_0027DE90 scissor; s32 r, g, b; } View_0027DE90;
extern u32 *D_002446A8;
extern u8 D_001A4160[];
extern u8 D_001A40D0[];
extern unsigned long D_002411B0[];
extern View_0027DE90 D_00246000;
extern void func_00280180(void *, void *, s32);
extern void func_00299158(s32, unsigned long);

void func_0027DE90(void) {
    D_002446A8[0] = 0x30000013;
    D_002446A8[1] = (u32)D_001A4160;
    D_002446A8[2] = 0;
    D_002446A8[3] = 0x50000013;
    D_002446A8 += 4;
    D_002446A8[0] = 0x30000009;
    D_002446A8[1] = (u32)D_001A40D0;
    D_002446A8[2] = 0;
    D_002446A8[3] = 0x50000009;
    D_002446A8 += 4;
    D_002446A8[0] = 0x10000003;
    D_002446A8[1] = 0;
    D_002446A8[2] = 0;
    D_002446A8[3] = 0x50000003;
    D_002411B0[2] = (long)D_00246000.scissor.x0 | ((long)D_00246000.scissor.x1 << 16)
                  | ((long)D_00246000.scissor.y0 << 32) | ((long)D_00246000.scissor.y1 << 48);
    D_002446A8 += 4;
    D_002411B0[4] = (long)D_00246000.scissor.x0 | ((long)D_00246000.scissor.x1 << 16)
                  | ((long)D_00246000.scissor.y0 << 32) | ((long)D_00246000.scissor.y1 << 48);
    func_00280180(D_002446A8, D_002411B0, 0x30);
    D_002446A8 = (u32 *)((u8 *)D_002446A8 + 0x30);
    func_00299158(0x3D, (long)D_00246000.r | ((long)D_00246000.g << 8) | ((long)D_00246000.b << 16));
    func_00299158(0x51, 0);
}
/* localdecomp:end func_0027DE90 */
