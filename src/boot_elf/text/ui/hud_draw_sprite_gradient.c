#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_00397230(s32, s32, s32, s32, s32, s32 *);
extern void func_003974B8();
/* --- end of declarations from other files --- */

/* declarations of 397040.c's earlier functions */
extern u32 *D_001DA050;
extern s32 D_001D9E94;
typedef struct { s16 a; s16 b; } P_392108;
typedef struct { s32 w; s32 pad; } W_392108;
extern s32 D_001D4BD0;
extern s32 D_001D4BD4;

typedef int u128_3925F0 __attribute__((mode(TI)));
extern u8 D_001D76F0[];
extern P_392108 *D_001D9EA8_00397230;
extern W_392108 *D_001D9EAC_00397230;
extern s32 D_001DA050_00397230;
extern s32 D_001D9E94;
extern s32 D_001D4BD0;
extern s32 D_001D4BD4;
extern unsigned long func_00396E18(s32);
/* localdecomp:start func_00397230 */
/* Draws a whole HUD texture as a w by h quad at (x, y), with a separate color for each corner:
   top left, top right, bottom left, bottom right. */
void func_00397230(s32 texture, s32 x, s32 y, s32 w, s32 h, s32 *colors) {
    P_392108 *pair = (P_392108 *)((texture << 2) + (s32)D_001D9EA8_00397230);
    u8 *image = (u8 *)&D_001D9EAC_00397230[pair->b];
    s32 tex_width = 1 << image[6];
    s32 tex_height = 1 << image[7];
    u8 *dma_head;
    u8 *body;
    u8 *regs;
    *(s32 *)(D_001DA050_00397230 + 0) = 0x10000008;
    *(s32 *)(D_001DA050_00397230 + 4) = 0;
    *(s32 *)(D_001DA050_00397230 + 8) = 0;
    *(s32 *)(D_001DA050_00397230 + 0xC) = 0x50000008;
    dma_head = (u8 *)D_001DA050_00397230;
    D_001DA050_00397230 = (s32)dma_head + 0x10;
    *(u128_3925F0 *)(dma_head + 0x10) = *(u128_3925F0 *)D_001D76F0;
    body = (u8 *)D_001DA050_00397230;
    regs = body + 0x10;
    D_001DA050_00397230 = (s32)regs;
    *(unsigned long *)(body + 0x10) = func_00396E18(texture);
    *(unsigned long *)(regs + 8) = 0x15C;
    *(unsigned long *)(regs + 0x10) = colors[0];
    *(unsigned long *)(regs + 0x18) = 0;
    *(unsigned long *)(regs + 0x20) = (unsigned long)((x << 4) + D_001D4BD0 - 8) | ((unsigned long)((y << 4) + D_001D4BD4 - 8) << 16) | ((unsigned long)D_001D9E94 << 32);
    *(unsigned long *)(regs + 0x28) = colors[1];
    *(unsigned long *)(regs + 0x30) = tex_width << 4;
    *(unsigned long *)(regs + 0x38) = (unsigned long)(((x + w) << 4) + D_001D4BD0 - 8) | ((unsigned long)((y << 4) + D_001D4BD4 - 8) << 16) | ((unsigned long)D_001D9E94 << 32);
    *(unsigned long *)(regs + 0x40) = colors[2];
    *(unsigned long *)(regs + 0x48) = tex_height << 20;
    *(unsigned long *)(regs + 0x50) = (unsigned long)((x << 4) + D_001D4BD0 - 8) | ((unsigned long)(((y + h) << 4) + D_001D4BD4 - 8) << 16) | ((unsigned long)D_001D9E94 << 32);
    *(unsigned long *)(regs + 0x58) = colors[3];
    *(unsigned long *)(regs + 0x60) = (tex_height << 20) + (tex_width << 4);
    *(unsigned long *)(regs + 0x68) = (unsigned long)(((x + w) << 4) + D_001D4BD0 - 8) | ((unsigned long)(((y + h) << 4) + D_001D4BD4 - 8) << 16) | ((unsigned long)D_001D9E94 << 32);
    D_001DA050_00397230 = D_001DA050_00397230 + 0x70;
}
/* localdecomp:end func_00397230 */

/* localdecomp:start func_003974B8 */
extern u32 *D_001DA050;
extern unsigned long func_00396E18_003974B8();
extern s32 D_001D4BD0;
extern s32 D_001D4BD4;
extern s32 D_001D9E94;
/* Draws the top-left w by h texels of a HUD texture at (x, y) without scaling, with the given
   alpha. */
void func_003974B8(s32 texture, s32 x, s32 y, s32 w, s32 h, s32 alpha) {
    unsigned long *packet;
    D_001DA050[0] = 0x10000005;
    D_001DA050[1] = 0;
    D_001DA050[2] = 0;
    D_001DA050[3] = 0x50000005;
    packet = (unsigned long *)(D_001DA050 + 4);
    D_001DA050 = (u32 *)packet;
    packet[0] = 0xE800UL << 47 | 0x8001;
    packet[1] = 0x5353106;
    packet[2] = func_00396E18_003974B8(texture);
    packet[3] = 0x156;
    packet[4] = ((long)alpha << 24) | 0x7F7F7F;
    packet[5] = 0;
    packet[6] = (unsigned long)((x * 16 + D_001D4BD0 - 8) | ((long)(y * 16 + D_001D4BD4 - 8) << 16)) | ((long)D_001D9E94 << 32);
    packet[7] = (h << 20) + (w << 4);
    packet[8] = (unsigned long)(((x + w) * 16 + D_001D4BD0 - 8) | ((long)((y + h) * 16 + D_001D4BD4 - 8) << 16)) | ((long)D_001D9E94 << 32);
    packet[9] = 0;
    D_001DA050 += 0x14;
}
/* localdecomp:end func_003974B8 */
