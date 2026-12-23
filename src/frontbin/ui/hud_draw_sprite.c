#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_00396E50(s32, s32, s32, s32, s32, s32 *);
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_00396C60();
extern void func_003970D8();
typedef struct {
    u8 f0;
    u8 p1[0x37];
    u16 f38;
    u8 p3A[0x50];
    u16 f8A;
    u8 p8C[0xF0 - 0x8C];
} S_391E78;
typedef struct { s16 a; s16 b; } P_392108;
typedef struct { s32 w; s32 pad; } W_392108;


typedef struct { s32 w; u8 pad[2]; u8 b6; u8 b7; } W_392400;
extern P_392108 *D_001D9EA8_00396C60;
extern W_392400 *D_001D9EAC_00396C60;
extern u32 *D_001DA050;
extern unsigned long func_00396A38_00396C60();
extern s32 D_001D4BD0;
extern s32 D_001D4BD4;
extern s32 D_001D9E94;
/* localdecomp:start func_00396C60 */
extern u8 D_001D5EA4_00396C60;
extern s32 D_001D5E98_00396C60;
extern s32 D_001D5E9C_00396C60;
extern s32 D_001D5EA0_00396C60;
extern u8 D_001A4BE0_00396C60[];
extern u8 D_001425C0_00396C60[];
extern s32 D_001427F0_00396C60[];
extern S_391E78 D_001DAA40_00396AB8[];
extern s32 func_00396A70(void);
extern void func_00393990(s32 id, s32 v);
extern void func_00396770();
extern void func_00397EF0();
extern s32 func_003967A0(void);
extern void func_00393CD8();
extern s32 func_00396658();
typedef struct { u8 p0[0x18]; void (*f18)(void *); u8 p1c[0x74]; } S_391FD8_00396C60;
extern S_391FD8_00396C60 D_00331AE0_00396C18[];
extern s32 D_001D9EC0_00396C60;
extern s32 D_001D9BDC_00396C60;
extern s32 D_001D9E94_00396C60;
extern s32 D_001D9DF8_00396C60;
extern s32 D_001D9DFC_00396C60;
extern s32 D_001D9E00_00396C60;
extern s32 D_001D5B94_00396C60;
typedef struct { s16 a; s16 b; } P_392108_00396C60;
typedef struct { s32 w; s32 pad; } W_392108_00396C60;
extern u8 D_001D5EA5_00396C60;
extern P_392108_00396C60 *D_001D9EA8_00396C60b[];
extern W_392108_00396C60 *D_001D9EAC_00396C60b[];
extern W_392108_00396C60 *D_001D9EB0_00396C60[];

typedef struct { s32 w; u8 pad[2]; u8 b6; u8 b7; } W_392400_00396C60;
extern P_392108_00396C60 *D_001D9EA8_00396C60_00396C60;
extern W_392400_00396C60 *D_001D9EAC_00396C60_00396C60;
extern u32 *D_001DA050_00396C60;
extern s32 func_00396A38_00396C60_00396C60();
extern s32 D_001D4BD0_00396C60;
extern s32 D_001D4BD4_00396C60;
extern s32 D_001D9E94_00396C60;
/* Draws a whole HUD texture as a w by h sprite with its top-left corner at (x, y), with the
   given alpha. */
void func_00396C60(s32 texture, s32 x, s32 y, s32 w, s32 h, s32 alpha) {
    unsigned long *packet;
    P_392108_00396C60 *pair = (P_392108_00396C60 *)((texture << 2) + (s32)D_001D9EA8_00396C60_00396C60);
    W_392400_00396C60 *image = &D_001D9EAC_00396C60_00396C60[pair->b];
    s32 tex_width = 1 << image->b6;
    s32 tex_height = 1 << image->b7;
    D_001DA050_00396C60[0] = 0x10000005;
    D_001DA050_00396C60[1] = 0;
    D_001DA050_00396C60[2] = 0;
    D_001DA050_00396C60[3] = 0x50000005;
    packet = (unsigned long *)(D_001DA050_00396C60 + 4);
    D_001DA050_00396C60 = (u32 *)packet;
    packet[0] = 0xE800UL << 47 | 0x8001;
    packet[1] = 0x5353106;
    packet[2] = func_00396A38_00396C60_00396C60(texture);
    packet[3] = 0x156;
    packet[4] = ((long)alpha << 24) | 0x7F7F7F;
    packet[5] = 0;
    packet[6] = (unsigned long)((x * 16 + D_001D4BD0_00396C60 - 8) | ((long)(y * 16 + D_001D4BD4_00396C60 - 8) << 16)) | ((long)D_001D9E94_00396C60 << 32);
    packet[7] = (tex_height << 20) + (tex_width << 4);
    packet[8] = (unsigned long)(((x + w) * 16 + D_001D4BD0_00396C60 - 8) | ((long)((y + h) * 16 + D_001D4BD4_00396C60 - 8) << 16)) | ((long)D_001D9E94_00396C60 << 32);
    packet[9] = 0;
    D_001DA050_00396C60 += 0x14;
}
/* localdecomp:end func_00396C60 */

typedef int u128_3925F0 __attribute__((mode(TI)));
extern u8 D_001D76F0[];
extern P_392108 *D_001D9EA8_00396E50;
extern W_392108 *D_001D9EAC_00396E50;
extern s32 D_001DA050_00396E50;
extern s32 D_001D9E94;
extern s32 D_001D4BD0;
extern s32 D_001D4BD4;
extern unsigned long func_00396A38(s32);
/* localdecomp:start func_00396E50 */
/* Draws a whole HUD texture as a w by h quad at (x, y) with a separate color for each corner:
   top left, top right, bottom left, bottom right. */
void func_00396E50(s32 texture, s32 x, s32 y, s32 w, s32 h, s32 *colors) {
    P_392108 *pair = (P_392108 *)((texture << 2) + (s32)D_001D9EA8_00396E50);
    u8 *image = (u8 *)&D_001D9EAC_00396E50[pair->b];
    s32 tex_width = 1 << image[6];
    s32 tex_height = 1 << image[7];
    u8 *dma_head;
    u8 *body;
    u8 *regs;
    *(s32 *)(D_001DA050_00396E50 + 0) = 0x10000008;
    *(s32 *)(D_001DA050_00396E50 + 4) = 0;
    *(s32 *)(D_001DA050_00396E50 + 8) = 0;
    *(s32 *)(D_001DA050_00396E50 + 0xC) = 0x50000008;
    dma_head = (u8 *)D_001DA050_00396E50;
    D_001DA050_00396E50 = (s32)dma_head + 0x10;
    *(u128_3925F0 *)(dma_head + 0x10) = *(u128_3925F0 *)D_001D76F0;
    body = (u8 *)D_001DA050_00396E50;
    regs = body + 0x10;
    D_001DA050_00396E50 = (s32)regs;
    *(unsigned long *)(body + 0x10) = func_00396A38(texture);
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
    D_001DA050_00396E50 = D_001DA050_00396E50 + 0x70;
}
/* localdecomp:end func_00396E50 */

extern u32 *D_001DA050;
extern unsigned long func_00396A38_003970D8();
extern s32 D_001D4BD0;
extern s32 D_001D4BD4;
extern s32 D_001D9E94;
/* localdecomp:start func_003970D8 */
extern u32 *D_001DA050_003970D8;
extern s32 func_00396A38_003970D8_003970D8();
extern s32 D_001D4BD0_003970D8;
extern s32 D_001D4BD4_003970D8;
extern s32 D_001D9E94_003970D8;
/* Draws the top-left w by h texels of a HUD texture at (x, y) without scaling, with the given
   alpha. */
void func_003970D8(s32 texture, s32 x, s32 y, s32 w, s32 h, s32 alpha) {
    unsigned long *packet;
    D_001DA050_003970D8[0] = 0x10000005;
    D_001DA050_003970D8[1] = 0;
    D_001DA050_003970D8[2] = 0;
    D_001DA050_003970D8[3] = 0x50000005;
    packet = (unsigned long *)(D_001DA050_003970D8 + 4);
    D_001DA050_003970D8 = (u32 *)packet;
    packet[0] = 0xE800UL << 47 | 0x8001;
    packet[1] = 0x5353106;
    packet[2] = func_00396A38_003970D8_003970D8(texture);
    packet[3] = 0x156;
    packet[4] = ((long)alpha << 24) | 0x7F7F7F;
    packet[5] = 0;
    packet[6] = (unsigned long)((x * 16 + D_001D4BD0_003970D8 - 8) | ((long)(y * 16 + D_001D4BD4_003970D8 - 8) << 16)) | ((long)D_001D9E94_003970D8 << 32);
    packet[7] = (h << 20) + (w << 4);
    packet[8] = (unsigned long)(((x + w) * 16 + D_001D4BD0_003970D8 - 8) | ((long)((y + h) * 16 + D_001D4BD4_003970D8 - 8) << 16)) | ((long)D_001D9E94_003970D8 << 32);
    packet[9] = 0;
    D_001DA050_003970D8 += 0x14;
}
/* localdecomp:end func_003970D8 */
