#include "common.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003D89F8(void);
extern void func_003D89F8();
/* --- end of declarations from other files --- */

/* declarations of 3D6C70.c's earlier functions (tools/port_from_us.py) */
extern void func_003D6E98(long **, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 D_001D5600;
extern s32 D_001D5604;
extern s32 D_001D4BD0_003D6F78;
extern s32 D_001D4BD4_003D6F78;
extern void func_003D6E98(long **, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003D7790(s32, s32, s32, s32, s32);
extern void func_003D7790(s32, s32, s32, s32, s32);
extern void func_003D7790(s32, s32, s32, s32, s32);

/* localdecomp:start func_003D80E8 */
extern s32 func_003D6DD8(s32 *, s32);
extern void func_003D81A0(void);
extern void func_003D88B8(void);
__asm__(".extern D_001D5608, 4");
__asm__(".extern D_001D5610, 4");
__asm__(".extern D_001D5614, 4");
__asm__(".extern D_001D561C, 4");
extern s32 D_001D5608, D_001D5610, D_001D5614, D_001D561C;
extern s32 D_001D5624, D_001D560C, D_001D5620, D_001D55EC;
extern s32 D_001A1ED4[];
/* Sets up the screen blur effect (probably bloom): allocates its buffers in graphics memory,
   takes the frame buffer address from D_001A1ED4, builds both fixed DMA packets and sets bit 0
   of D_001D55EC. */
void func_003D80E8(void) {
    s32 vram_cursor, full_buffer, quarter_buffer, half_buffer;
    D_001D5608 = 0x3FA000;
    D_001D560C = 0x3FE000;
    D_001D5624 = 0x400000;
    vram_cursor = 0x379000;
    full_buffer = func_003D6DD8(&vram_cursor, 0x40000);
    vram_cursor = 0x379000;
    D_001D5614 = full_buffer;
    quarter_buffer = func_003D6DD8(&vram_cursor, 0x40000);
    D_001D561C = quarter_buffer;
    half_buffer = func_003D6DD8(&vram_cursor, 0x40000);
    D_001D5620 = half_buffer;
    D_001D5610 = D_001A1ED4[0];
    func_003D81A0();
    func_003D88B8();
    D_001D55EC = D_001D55EC | 1;
}
/* localdecomp:end func_003D80E8 */

/* localdecomp:start func_003D81A0 */
__asm__(".extern D_001D936C, 1");
__asm__(".extern D_001D9350, 4");
__asm__(".extern D_001D9354, 4");
__asm__(".extern D_001D9358, 4");
__asm__(".extern D_001D935C, 4");
extern s32 D_001D0A50[];
extern s32 D_001D5600, D_001D5604, D_001D5608_003D81A0, D_001D5610_003D81A0, D_001D5614_003D81A0, D_001D561C_003D81A0, D_001D5620, D_001D55F0;
extern u8 D_001D936C;
extern s32 D_001D9350, D_001D9354, D_001D9358, D_001D935C;
extern void func_003D6DF8(long **, s32, s32, s32, s32, s32);
extern void func_003D7668(u8 **, s32, s32, s32, s32, s32, s32);
extern void func_003D72A0(long **, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003D7C08(s32, s32, s32);
extern void func_003D7C30(s32, s32, s32);
extern void func_003D7C58(s32, s32, s32);
extern void func_003D7C98(long **, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
/* Builds the fixed packet in D_001D0A50 that extracts the bright parts of the frame and reduces
   and blurs them through 256, 128 and 64 pixel buffers, and stores its length in D_001D55F0.
   D_001D936C == 1 adds extra blur passes. */
void func_003D81A0(void) {
    long *packet_start = (long *)D_001D0A50;
    long *packet;
    s32 log2_width, log2_height, size;
    packet_start[0] = 0x5000000000000001UL;
    packet_start[1] = 0xEEEEEEEEEEEEEEEEUL;
    packet_start[2] = 0;
    packet_start[3] = 0x3F;
    packet_start[4] = 0xA0000000A0UL;
    packet_start[5] = 0x19;
    packet_start[6] = 0x100000000UL;
    packet_start[7] = 0x4F;
    packet_start[8] = 0x60;
    packet_start[9] = 0x15;
    packet_start[10] = 5;
    packet_start[11] = 9;
    packet_start[12] = 0x3000000000000001UL;
    packet_start[13] = 0xEEEEEEEEEEEEEEEEUL;
    packet_start[14] = (D_001D5614_003D81A0 >> 13) | 0x40000;
    packet_start[15] = 0x4D;
    packet_start[16] = 0xFF000000FF0000UL;
    packet_start[17] = 0x41;
    packet_start[18] = 0x3040C;
    packet_start[19] = 0x48;
    packet_start[20] = 0x2400000000000001UL;
    packet_start[21] = 1;
    packet_start[22] = 0;
    packet_start[23] = 0x306;
    packet = packet_start + 24;
    func_003D6DF8(&packet, 0xA0, 0xA0, 0x10A0, 0x10A0, 0);
    *packet++ = 0x5000000000000001UL;
    *packet++ = 0xEEEEEEEEEEEEEEEEUL;
    size = D_001D5600;
    if (size & (size - 1)) {
        log2_width = 0x1F - plzcw_asm(size);
    } else {
        log2_width = 0x1E - plzcw_asm(size);
    }
    size = D_001D5604;
    if (size & (size - 1)) {
        log2_height = 0x1F - plzcw_asm(size);
    } else {
        log2_height = 0x1E - plzcw_asm(size);
    }
    *packet++ = ((long)D_001D5610_003D81A0 >> 8) | (((long)D_001D5600 >> 6) << 14) | ((long)log2_width << 26) | ((long)log2_height << 30) | 0x400000000UL;
    *packet++ = 7;
    *packet++ = (D_001D5614_003D81A0 >> 13) | 0x40000;
    *packet++ = 0x4D;
    *packet++ = 0xFF000000FF0000UL;
    *packet++ = 0x41;
    *packet++ = 0x3040D;
    *packet++ = 0x48;
    *packet++ = 0x8000000088UL;
    *packet++ = 0x43;
    *packet++ = 0x2400000000000001UL;
    *packet++ = 1;
    *packet++ = D_001D9350 | ((long)D_001D9354 << 8) | ((long)D_001D9358 << 16) | ((long)D_001D935C << 24);
    *packet++ = 0x316;
    func_003D6E98(&packet, 0x98, 0x98, 0, 0, 0x1098, 0x1098, D_001D5600 << 4, D_001D5604 << 4);
    *packet++ = 0x1000000000008001UL;
    *packet++ = 0xEEEEEEEEEEEEEEEEUL;
    *packet++ = 0;
    *packet++ = 0x3F;
    *packet++ = 0x1000000000000001UL;
    *packet++ = 0xEEEEEEEEEEEEEEEEUL;
    *packet++ = 0x30802;
    *packet++ = 0x48;
    if (D_001D936C == 1) {
        func_003D7C08((s32)&packet, D_001D5614_003D81A0, D_001D5620);
        func_003D7C08((s32)&packet, D_001D5614_003D81A0, D_001D5620);
    }
    func_003D7668((u8 **)&packet, D_001D5614_003D81A0, 0x100, 0x100, D_001D5620, 0x80, 0x80);
    func_003D7C30((s32)&packet, D_001D5620, D_001D561C_003D81A0);
    if (D_001D936C == 1) {
        func_003D7C30((s32)&packet, D_001D5620, D_001D561C_003D81A0);
    }
    func_003D7668((u8 **)&packet, D_001D561C_003D81A0, 0x80, 0x80, D_001D5620, 0x40, 0x40);
    func_003D7C58((s32)&packet, D_001D5620, D_001D561C_003D81A0);
    func_003D7C58((s32)&packet, D_001D5620, D_001D561C_003D81A0);
    func_003D7C58((s32)&packet, D_001D5620, D_001D561C_003D81A0);
    func_003D72A0(&packet, D_001D561C_003D81A0, 0x40, 0x40, 1, 0xA0, 0xA0, 0x4A0, 0x4A0, 0, 0, 0, 0);
    func_003D72A0(&packet, D_001D5608_003D81A0, 0x40, 0x40, 1, 0xA0, 0xA0, 0x4A0, 0x4A0, 0, 0, 0, 0);
    func_003D7C98(&packet, D_001D5620, 0x40, 0x40, 1, 6, 6, D_001D561C_003D81A0, 0x40, 0x40, 1, 0xA0, 0xA0, 0x4A0, 0x4A0, 0, 0,
                  0x400, 0x400, 0x10, 0, 0x410, 0x400, 0, 0x10, 0x400, 0x410, 0x10, 0x10, 0x410, 0x410);
    func_003D7C98(&packet, D_001D561C_003D81A0, 0x40, 0x40, 1, 6, 6, D_001D5608_003D81A0, 0x40, 0x40, 1, 0xA0, 0xA0, 0x4A0, 0x4A0, 0, 0,
                  0x400, 0x400, 0x10, 0, 0x410, 0x400, 0, 0x10, 0x400, 0x410, 0x10, 0x10, 0x410, 0x410);
    D_001D55F0 = (u8 *)packet - (u8 *)packet_start;
}
/* localdecomp:end func_003D81A0 */

/* localdecomp:start func_003D88B8 */
__asm__(".extern D_001D9360, 4");
extern s32 D_001D5608_003D88B8, D_001D5620, D_001D561C_003D88B8, D_001D9360, D_001D55F4;
extern u8 D_001D2A50[];
extern void func_003D7668(u8 **, s32, s32, s32, s32, s32, s32);
extern void func_003D7C08();
extern void func_003D6F78(u8 **, s32, s32, s32, s32, s32, s32);
/* Builds the fixed packet in D_001D2A50 that enlarges the blurred buffers again and draws the
   result additively over the screen with strength D_001D9360, and stores its length in
   D_001D55F4. */
void func_003D88B8(void) {
    u8 *packet = D_001D2A50;
    func_003D7668(&packet, D_001D5608_003D88B8, 0x40, 0x40, D_001D5620, 0x80, 0x80);
    func_003D7668(&packet, D_001D5620, 0x80, 0x80, D_001D561C_003D88B8, 0x100, 0x100);
    func_003D7C08(&packet, D_001D561C_003D88B8, D_001D5620);
    func_003D6F78(&packet, D_001D561C_003D88B8, 0x100, 0x100, 1, 0, D_001D9360);
    D_001D55F4 = packet - D_001D2A50;
}
/* localdecomp:end func_003D88B8 */

/* localdecomp:start func_003D8978 */
extern s32 D_001D55F0;
extern u32 *D_001DA050;
__asm__(".extern D_001D934C, 4");
extern s32 D_001D934C;
extern s32 D_001D0A50[];
/* Queues the first blur packet (D_001D0A50) on the DMA list and sets D_001D934C to 0x6000. */
void func_003D8978(void) {
    D_001D934C = 0x6000;
    D_001DA050[0] = (D_001D55F0 >> 4) | 0x30000000;
    D_001DA050[1] = (u32)D_001D0A50;
    D_001DA050[2] = 0;
    D_001DA050[3] = (D_001D55F0 >> 4) | 0x50000000;
    D_001DA050 += 4;
}
/* localdecomp:end func_003D8978 */

/* localdecomp:start func_003D89F8 */
__asm__(".extern D_001D934C, 4");
extern u32 *D_001DA050;
extern s32 D_001D55F4;
extern u8 D_001D2A50[];
extern s32 D_001D934C;
/* Queues the composite blur packet (D_001D2A50) on the DMA list and clears D_001D934C. */
void func_003D89F8(void) {
    D_001DA050[0] = (D_001D55F4 >> 4) | 0x30000000;
    D_001DA050[1] = (u32)D_001D2A50;
    D_001DA050[2] = 0;
    D_001DA050[3] = (D_001D55F4 >> 4) | 0x50000000;
    D_001D934C = 0;
    D_001DA050 += 4;
}
/* localdecomp:end func_003D89F8 */

/* localdecomp:start func_003D8A70 */
extern s32 D_001A1ED0[];
/* Draws a white rectangle into the depth buffer, treated as a color frame, with a subtracting
   blend, which inverts the stored depth; the depth buffer address comes from D_001A1ED0 word 2. */
void func_003D8A70(unsigned long **packet, s32 width, s32 height, s32 buffer_width, s32 x0, s32 y0, s32 x1, s32 y1) {
    *(*packet)++ = 0x7000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = 0;
    *(*packet)++ = 0x19;
    *(*packet)++ = ((long)(width - 1) << 16) | ((long)(height - 1) << 48);
    *(*packet)++ = 0x41;
    *(*packet)++ = ((long)D_001A1ED0[2] >> 13) | ((long)buffer_width << 16) | 0xFF00000001000000UL;
    *(*packet)++ = 0x4D;
    *(*packet)++ = 0x30802;
    *(*packet)++ = 0x48;
    *(*packet)++ = (D_001A1ED0[2] >> 13) | 0x31000000 | 0x100000000UL;
    *(*packet)++ = 0x4F;
    *(*packet)++ = 0x80000000A4UL;
    *(*packet)++ = 0x43;
    *(*packet)++ = 0x4400000000000001UL;
    *(*packet)++ = 0x5510;
    *(*packet)++ = 0x346;
    *(*packet)++ = 0xFFFFFFFFUL;
    *(*packet)++ = (long)x0 | ((long)y0 << 16);
    *(*packet)++ = (long)x1 | ((long)y1 << 16);
    *(*packet)++ = 0x3000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = (D_001A1ED0[2] >> 13) | 0x31000000;
    *(*packet)++ = 0x4F;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
}
/* localdecomp:end func_003D8A70 */

/* localdecomp:start func_003D8D50 */
extern s32 D_001A1ED0[];
/* Reads the depth buffer back as a texture and draws it into the frame in 32 narrow columns
   through a write mask, probably moving depth bits into the alpha channel. The flag picks the
   texture register value and vertex alpha (0x40 or 0x80). */
void func_003D8D50(unsigned long **packet, s32 flag) {
    s32 i;
    s32 column_x, column_u;
    long step_x, step_u; /* steps kept in registers, not folded into the adds */
    *(*packet)++ = 0x8000000000000001UL;
    *(*packet)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*packet)++ = (D_001A1ED0[1] >> 13) | 0x2080000 | 0x3FFF00000000UL;
    *(*packet)++ = 0x4D;
    *(*packet)++ = (D_001A1ED0[2] >> 13) | 0x31000000 | 0x100000000UL;
    *(*packet)++ = 0x4F;
    *(*packet)++ = 0x30000;
    *(*packet)++ = 0x48;
    *(*packet)++ = 0;
    *(*packet)++ = 0x19;
    *(*packet)++ = 0x33F000001FF0000UL;
    *(*packet)++ = 0x41;
    *(*packet)++ = 0;
    *(*packet)++ = 0x3F;
    *(*packet)++ = 0;
    *(*packet)++ = 0x15;
    if (flag) {
        *(*packet)++ = (D_001A1ED0[2] >> 8) | 0x2B220000 | 0x680000000UL;
        *(*packet)++ = 7;
    } else {
        *(*packet)++ = 7;
        *(*packet)++ = (D_001A1ED0[2] >> 8) | 0x2B220000 | 0xE80000000UL;
    }
    *(*packet)++ = 0x2400000000000001UL;
    *(*packet)++ = 1;
    if (flag) {
        *(*packet)++ = 0x3F80000040808080UL;
    } else {
        *(*packet)++ = 0x3F80000080808080UL;
    }
    *(*packet)++ = 0x316;
    *(*packet)++ = 0x4400000000008020UL;
    *(*packet)++ = 0x5353;
    column_x = 8;
    column_u = 8;
    step_x = 0x10;
    step_u = 0x10;
    for (i = 0; i < 32; i++) {
        *(*packet)++ = ((column_x << 4) - 0x78) | 0x80000;
        *(*packet)++ = column_u << 4;
        *(*packet)++ = ((column_x << 4) + 8) | 0x34080000;
        *(*packet)++ = ((column_u << 4) + 0x80) | 0x34000000;
        column_x += step_x;
        column_u += step_u;
    }
}
/* localdecomp:end func_003D8D50 */
