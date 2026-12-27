#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/shared.h"
#include "structs/shared_render_records.h"
#include "structs/render_types.h"

LINKER_REMNANT("asm/levels", func_L01_00406208);

/* localdecomp:start func_L01_00406210 */
extern long *dma_packet_cursor;
extern s32 screen_offset_x;
extern s32 screen_offset_y;


__asm__(".extern D_001D4BD0, 16");
__asm__(".extern D_001D4BD4, 16");

/* Appends a GIF packet drawing a textured, four-color rectangle at (x, y, w, h) pixels with
   texels (u, v, tw, th) and the given TEX0. Returns 0 without drawing when it is wholly off
   screen. */
s32 gs_textured_rect_add(f32 x, f32 y, f32 w, f32 h, s32 u, s32 v, s32 tw, s32 th, struct GsTexturedRectCornerColours *corner_colours, long tex0) {
    s32 x0, x1, y0, y1;
    s32 uv0, uv1, uv2, uv3;
    long *regs;

    x0 = (s32)(x * 16.0f) + screen_offset_x - 8;
    x1 = (s32)((x + w) * 16.0f) + screen_offset_x - 9;
    y0 = (s32)(y * 16.0f) + screen_offset_y - 8;
    y1 = (s32)((y + h) * 16.0f) + screen_offset_y - 9;
    if (x0 > 0x9000 || x1 < 0x7000 || y0 > 0x9000 || y1 < 0x7000) {
        return 0;
    }
    uv0 = (v << 20) + (u << 4);
    uv1 = (v << 20) + ((u + tw) << 4);
    uv2 = ((v + th) << 20) + (u << 4);
    uv3 = ((v + th) << 20) + ((u + tw) << 4);
    *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_00 = 0x10000009;
    *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_04 = 0;
    *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_08 = 0;
    *(s32 *)&((DmaPacketCursorData *)dma_packet_cursor)->unk_0C = 0x50000009;
    dma_packet_cursor += 2;
    dma_packet_cursor[0] = 0x0400000000008001L;
    dma_packet_cursor[1] = 0x8531531531531068L;
    dma_packet_cursor += 2;
    regs = dma_packet_cursor;
    regs[0] = 2 | (2 << 2) | ((long)u << 4) | ((long)(u + tw - 1) << 14) | ((long)v << 24) | ((long)(v + th - 1) << 34);
    regs[1] = tex0;
    regs[2] = 0x15C;
    regs[3] = corner_colours->unk_00;
    regs[4] = uv0;
    regs[5] = x0 | ((long)y0 << 16) | 0xFFFFF000000000L;
    regs[6] = corner_colours->unk_04;
    regs[7] = uv1;
    regs[8] = x1 | ((long)y0 << 16) | 0xFFFFF000000000L;
    regs[9] = corner_colours->unk_08;
    regs[10] = uv2;
    regs[11] = x0 | ((long)y1 << 16) | 0xFFFFF000000000L;
    regs[12] = corner_colours->unk_0C;
    regs[13] = uv3;
    regs[14] = x1 | ((long)y1 << 16) | 0xFFFFF000000000L;
    regs[15] = 5;
    dma_packet_cursor = dma_packet_cursor + 16;
    return 1;
}
/* localdecomp:end func_L01_00406210 */

LINKER_REMNANT("asm/levels", func_L01_004064A0);
