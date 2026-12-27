#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0060E0C0 */
extern s32 vram_layout_mp[];
#define PUT(v) (*(*pp)++ = (unsigned long)(v))

/* from rac4-decomp's func_L00_0068A708 */
/* Appends to the packet at pp a blended w by h rectangle from (x0, y0) to (x1, y1), drawn into
   the buffer at `vram_layout_mp` word 2 as a 24-bit target of width fbw, leaving alpha unchanged. */
void depth_packet_blend_rect_mp(unsigned long **pp, s32 width, s32 height, s32 buffer_width, s32 x0, s32 y0, s32 x1, s32 y1) {
    PUT(0x7000000000000001UL);
    PUT(0xEEEEEEEEEEEEEEEEUL);
    PUT(0);
    PUT(0x3F);
    PUT(0);
    PUT(0x19);
    PUT(((unsigned long)(width - 1) << 16) | ((unsigned long)(height - 1) << 48));
    PUT(0x41);
    PUT((unsigned long)(vram_layout_mp[2] >> 13) | ((unsigned long)buffer_width << 16) | (1UL << 24) | (0xFF000000UL << 32));
    PUT(0x4D);
    PUT(0x30802);
    PUT(0x48);
    PUT((unsigned long)(vram_layout_mp[2] >> 13) | (0x31UL << 24) | (1UL << 32));
    PUT(0x4F);
    PUT(0x80000000A4UL);
    PUT(0x43);
    PUT(0x4400000000000001UL);
    PUT(0x5510);
    PUT(0x346);
    PUT(0xFFFFFFFFUL);
    PUT((unsigned long)x0 | ((unsigned long)y0 << 16));
    PUT((unsigned long)x1 | ((unsigned long)y1 << 16));
    PUT(0x3000000000000001UL);
    PUT(0xEEEEEEEEEEEEEEEEUL);
    PUT(0);
    PUT(0x3F);
    PUT((unsigned long)(vram_layout_mp[2] >> 13) | (0x31UL << 24));
    PUT(0x4F);
    PUT(0);
    PUT(0x3F);
}
/* localdecomp:end func_L39_0060E0C0 */

/* localdecomp:start func_L39_0060E3A0 */
/* Reads the depth buffer back as a texture and draws it into the frame in 32 narrow columns
   through a write mask, probably moving depth bits into the alpha channel. The flag picks the
   texture register value and vertex alpha (0x40 or 0x80). */
/* same code as `front_emit_depth_to_alpha` in src/boot_elf/text/3D80E8.c (the steps are long locals kept in registers, as there) */
void emit_depth_to_alpha_mp(unsigned long **pp, s32 flag) {
    s32 i;
    s32 column_x, column_u;
    long step_x, step_u;
    PUT(0x8000000000000001UL);
    PUT(0xEEEEEEEEEEEEEEEEUL);
    PUT((unsigned long)(vram_layout_mp[1] >> 13) | 0x2080000 | 0x3FFF00000000UL);
    PUT(0x4D);
    PUT((unsigned long)(vram_layout_mp[2] >> 13) | 0x31000000 | 0x100000000UL);
    PUT(0x4F);
    PUT(0x30000);
    PUT(0x48);
    PUT(0);
    PUT(0x19);
    PUT(0x33F000001FF0000UL);
    PUT(0x41);
    PUT(0);
    PUT(0x3F);
    PUT(0);
    PUT(0x15);
    if (flag) {
        PUT((unsigned long)(vram_layout_mp[2] >> 8) | 0x2B220000 | 0x680000000UL);
        PUT(7);
    } else {
        PUT(7);
        PUT((unsigned long)(vram_layout_mp[2] >> 8) | 0x2B220000 | 0xE80000000UL);
    }
    PUT(0x2400000000000001UL);
    PUT(1);
    if (flag) PUT(0x3F80000040808080UL);
    else PUT(0x3F80000080808080UL);
    PUT(0x316);
    PUT(0x4400000000008020UL);
    PUT(0x5353);
    column_x = 8;
    column_u = 8;
    step_x = 0x10;
    step_u = 0x10;
    for (i = 0; i < 32; i++) {
        PUT(((column_x << 4) - 0x78) | 0x80000);
        PUT(column_u << 4);
        PUT(((column_x << 4) + 8) | 0x34080000);
        PUT(((column_u << 4) + 0x80) | 0x34000000);
        column_x += step_x;
        column_u += step_u;
    }
}
/* localdecomp:end func_L39_0060E3A0 */
