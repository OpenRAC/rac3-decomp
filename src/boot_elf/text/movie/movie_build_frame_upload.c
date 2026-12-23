#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/movie/movie_build_frame_upload.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

extern s32 gs_frame_buffer_address[];
extern s32 movie_display_list_buffers[2];
extern void frame_dma_chain_build(s32, s32);
/* localdecomp:start func_003B0F70 */
/* from rac3's func_L39_00608C08 (the same function in level 39) */
extern s32 gs_frame_buffer_address[];
extern s32 movie_display_list_buffers[2];
extern void frame_dma_chain_build(s32, s32);
/* Builds the DMA packet list that uploads one decoded frame to video memory as 16x16 blocks,
   column by column, links it to drawing list `list_index` and has `frame_dma_chain_build` build that list. */
void movie_build_frame_upload(unsigned long *packet, s32 pixels, s32 list_index, s32 width, s32 height) {
    s32 row, column;
    s32 columns = width >> 4;
    s32 rows = height >> 4;
    packet[0] = 0x10000003;
    packet[1] = 0;
    packet[2] = 0x1000000000000002L;
    packet[3] = 0xE;
    packet[4] = (((long)gs_frame_buffer_address[0] >> 8) << 32) | 0x8000000000000L;
    packet[5] = 0x50;
    packet[6] = 0x1000000010L;
    packet[7] = 0x52;
    packet += 8;
    for (column = 0; column < columns; column++) {
        for (row = 0; row < rows; row++) {
            packet[0] = 0x10000004;
            packet[1] = 0;
            packet[2] = 0x1000000000000002L;
            packet[3] = 0xE;
            packet[4] = ((unsigned long)(column << 4) << 32) | ((unsigned long)(row << 4) << 48);
            packet[5] = 0x51;
            packet[6] = 0;
            packet[7] = 0x53;
            packet[8] = 0x800000000000040L;
            packet[9] = 0;
            ((u32 *)packet)[20] = 0x30000040;
            ((u32 *)packet)[21] = pixels & 0xFFFFFFF;
            packet[11] = 0;
            pixels += 0x400;
            packet += 12;
        }
    }
    {
    s32 slot_offset = list_index << 2;
    u32 *list_slot;
    ((u32 *)packet)[0] = 0x20000000;
    list_slot = (u32 *)((u8 *)movie_display_list_buffers + slot_offset);
    ((u32 *)packet)[1] = *list_slot;
    ((u32 *)packet)[2] = 0;
    ((u32 *)packet)[3] = 0;
    frame_dma_chain_build((*list_slot & 0xFFFFFFF) | 0x20000000, 1);
    }
}
/* localdecomp:end func_003B0F70 */
