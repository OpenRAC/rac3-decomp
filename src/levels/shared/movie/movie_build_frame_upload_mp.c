#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "cpu.h"

/* localdecomp:start func_L39_00608C08 */
extern u32 movie_field_draw_lists_mp[2];
extern s32 mp_draw_frame_base[];
extern void frame_dma_chain_build(u32, s32);

/* Builds the DMA packet list that uploads one decoded frame to video memory as 16x16 blocks,
   column by column, links it to drawing list list_index and has `frame_dma_chain_build` build that list. */
void movie_build_frame_upload_mp(void *packet, int pixels, int list_index, int width, int height)
{
    u8 *out = (u8 *)packet;
    int column_count = width >> 4;
    int row_count = height >> 4;
    int column, row;
    u32 *list_slot;
    int slot_offset;
    unsigned long c00, c10, c18, c28, c38, c40;

    *(unsigned long *)(out + 0x00) = 0x10000003;
    *(unsigned long *)(out + 0x08) = 0;
    *(unsigned long *)(out + 0x10) = 0x1000000000000002UL;
    *(unsigned long *)(out + 0x18) = 0xE;
    *(unsigned long *)(out + 0x20) = ((unsigned long)((long)mp_draw_frame_base[0] >> 8) << 32) | 0x8000000000000UL;
    *(unsigned long *)(out + 0x28) = 0x50;
    *(unsigned long *)(out + 0x30) = 0x1000000010UL;
    *(unsigned long *)(out + 0x38) = 0x52;

    out += 0x40;
    for (column = 0; column < column_count; column++) {
        for (row = 0; row < row_count; row++) {
            c00 = 0x10000004;
            c10 = 0x1000000000000002UL;
            c18 = 0xE;
            c28 = 0x51;
            c38 = 0x53;
            c40 = 0x0800000000000040UL;
            *(unsigned long *)(out + 0x00) = c00;
            *(unsigned long *)(out + 0x08) = 0;
            *(unsigned long *)(out + 0x10) = c10;
            *(unsigned long *)(out + 0x18) = c18;
            *(unsigned long *)(out + 0x20) = (((unsigned long)(column << 4)) << 32) | (((unsigned long)(row << 4)) << 48);
            *(unsigned long *)(out + 0x28) = c28;
            *(unsigned long *)(out + 0x30) = 0;
            *(unsigned long *)(out + 0x38) = c38;
            *(unsigned long *)(out + 0x40) = c40;
            *(unsigned long *)(out + 0x48) = 0;
            *(u32 *)(out + 0x50) = 0x30000040;
            *(u32 *)(out + 0x54) = pixels & 0x0FFFFFFF;
            *(unsigned long *)(out + 0x58) = 0;
            pixels += 0x400;
            out += 0x60;
        }
    }

    slot_offset = list_index << 2;
    *(u32 *)(out + 0x00) = 0x20000000;
    list_slot = (u32 *)((u8 *)movie_field_draw_lists_mp + slot_offset);
    *(u32 *)(out + 0x04) = *list_slot;
    *(u32 *)(out + 0x08) = 0;
    *(u32 *)(out + 0x0C) = 0;
    frame_dma_chain_build((*list_slot & 0x0FFFFFFF) | 0x20000000, 1);
}
/* localdecomp:end func_L39_00608C08 */

/* localdecomp:start func_L39_00608DB0 */
extern s32 video_mode_flag_mp;
__asm__(".extern D_L39_002413A0, 16");
extern volatile s32 movie_fields_sent_count_mp;
__asm__(".extern D_L39_0024CC24, 16");
extern volatile s32 movie_display_on_mp;
__asm__(".extern D_L39_0024CC28, 16");
extern volatile s32 movie_blank_count_mp;
__asm__(".extern D_L39_0024CC2C, 16");
extern volatile s32 movie_frame_shown_mp;
__asm__(".extern D_L39_0024CC30, 16");
extern volatile s32 movie_display_field_mp;
__asm__(".extern D_L39_0024CC34, 16");
extern volatile s32 movie_gs_path_status_mp;
__asm__(".extern D_L39_0024CC38, 16");
extern s32 movie_video_output_queue_mp;
extern u32 *mp_sce_dma_get_chan(s32);
extern void mp_sce_dma_send(u32 *, s32 *);
extern s32 sce_gs_sync_path(int, int);
typedef struct { s32 state; u8 pad4[0x3C]; u8 buf0[0x13F00]; u8 buf1[0x13F00]; } MovieFrameTagEntryMp;
extern MovieFrameTagEntryMp *vo_buf_get_tag(s32);

/* Vertical blank handler of the movie player: tracks the display field and, while display is on
   and the GS path is idle, sends the upload list of the oldest queued frame for the matching
   field, one field per blank. Returns 0. */
s32 movie_vblank_handler_mp(void)
{
    u32 *gif_channel = mp_sce_dma_get_chan(2);
    MovieFrameTagEntryMp *entry;
    s32 v;

    movie_display_field_mp = video_mode_flag_mp ? movie_display_field_mp ^ 1 : (*(volatile unsigned long *)0x12001000 >> 13) & 1;
    if (movie_display_on_mp != 0) {
        movie_blank_count_mp++;
        movie_gs_path_status_mp = sce_gs_sync_path(1, 0);
        if (movie_gs_path_status_mp == 0) {
            entry = vo_buf_get_tag(movie_video_output_queue_mp);
            if (entry == 0) {
                CpuSync();
                CpuEnableInt();
                return 0;
            }
            if (movie_display_field_mp == 0 && entry->state == 2) {
                sce_gs_sync_path(0, 0);
                frame_dma_chain_build((movie_field_draw_lists_mp[0] & 0x0FFFFFFF) | 0x20000000, 0);
                mp_sce_dma_send(gif_channel, (s32 *)entry->buf0);
                entry->state = 1;
                movie_fields_sent_count_mp++;
            } else if (movie_display_field_mp == 1 && entry->state == 1) {
                sce_gs_sync_path(0, 0);
                frame_dma_chain_build((movie_field_draw_lists_mp[1] & 0x0FFFFFFF) | 0x20000000, 0);
                mp_sce_dma_send(gif_channel, (s32 *)entry->buf1);
                entry->state = 0;
                movie_fields_sent_count_mp++;
                movie_frame_shown_mp = 1;
            }
        }
    }
    CpuSync();
    CpuEnableInt();
    return 0;
}
/* localdecomp:end func_L39_00608DB0 */
