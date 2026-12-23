#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/movie/movie_build_frame_upload.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

extern s32 gs_frame_buffer_address[];
extern s32 movie_upload_packets[2];
extern void frame_dma_chain_build(s32, s32);
/* localdecomp:start func_003B0BB8 */
extern s32 gs_frame_buffer_address[];
extern void frame_dma_chain_build(s32, s32);
/* Builds a DMA packet at `packet` that uploads a decoded movie frame of `width` by `height`
   pixels to video memory in 16x16 blocks stored column by column, ends it with a tag pointing at
   entry `buffer_index` of `movie_upload_packets` and passes that buffer to `frame_dma_chain_build`. */
void movie_build_frame_upload(unsigned long *packet, s32 pixels, s32 buffer_index, s32 width, s32 height) {
    s32 row, column;
    s32 columns = width >> 4;
    s32 rows = height >> 4;
    packet[0] = 0x10000003;
    packet[1] = 0;
    packet[2] = 0x1000000000000002UL;
    packet[3] = 0xE;
    packet[4] = (((long)gs_frame_buffer_address[0] >> 8) << 32) | 0x8000000000000L;
    packet[5] = 0x50;
    packet[6] = 0x1000000010UL;
    packet[7] = 0x52;
    packet += 8;
    for (column = 0; column < columns; column++) {
        for (row = 0; row < rows; row++) {
            packet[0] = 0x10000004;
            packet[1] = 0;
            packet[2] = 0x1000000000000002UL;
            packet[3] = 0xE;
            packet[4] = ((unsigned long)(column << 4) << 32) | ((unsigned long)(row << 4) << 48);
            packet[5] = 0x51;
            packet[6] = 0;
            packet[7] = 0x53;
            packet[8] = 0x800000000000040UL;
            packet[9] = 0;
            ((u32 *)packet)[20] = 0x30000040;
            ((u32 *)packet)[21] = pixels & 0xFFFFFFF;
            packet[11] = 0;
            pixels += 0x400;
            packet += 12;
        }
    }
    {
    s32 *buffer_slot = (s32 *)((buffer_index << 2) + (s32)movie_upload_packets);
    ((u32 *)packet)[0] = 0x20000000;
    ((u32 *)packet)[1] = *buffer_slot;
    ((u32 *)packet)[2] = 0;
    ((u32 *)packet)[3] = 0;
    frame_dma_chain_build((*buffer_slot & 0xFFFFFFF) | 0x20000000, 1);
    }
}
/* localdecomp:end func_003B0BB8 */
