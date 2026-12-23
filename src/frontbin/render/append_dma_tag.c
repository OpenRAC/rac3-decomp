#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/render/append_dma_tag.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
typedef struct {
    u8 pad[0x84];
    s32 f84;
} PacketBufferInfo;
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);


typedef struct { u32 a, b, c, d; } DmaTag;
extern DmaTag *front_dma_cursor_003A9C70;
/* localdecomp:start func_003A9C70 */
extern u8 *particle_pool_slots_003A9C70;
extern s32 func_0038DFB8_003A9C70(s32, s32, f32);
extern f32 func_0038DE98_003A9C70(f32, f32);
extern f32 func_003828C0_003A9C70(f32, f32);
extern void func_0038D200_003A9C70(f32 *, void *, f32);
extern s32 func_0038CEB0_003A9C70(void *);
typedef struct { u8 pad0[0x24]; f32 f24; f32 f28; u8 pad2C[4]; s32 f30; u8 pad34[4]; s32 f38; s32 f3C; u8 pad40[8]; s32 f48; s32 f4C; } E_3A3028_003A9C70;
extern E_3A3028_003A9C70 *particle_pool_slots_003A8850_003A9C70;
extern f32 screen_particle_alpha_scale;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; } E_3A3128_003A9C70;
extern s32 iop_upload_base;
extern s32 iop_upload_size;
extern s32 iop_upload_cursor;
extern s32 iop_upload_record_count;
extern E_3A3128_003A9C70 iop_upload_records[];
extern s32 sif_set_dma_syscall();
extern u8 movie_id_bases;
extern s32 front_movie_ring_first_base;
extern s32 front_movie_ring_first_size_003A9C70;
extern s32 front_movie_ring_second_base;
extern s32 front_movie_ring_second_size;
extern s32 front_movie_ring_offset_003A9C70;
extern void func_0038CFA8_003A9C70(s32, s32);
extern u32 front_movie_ring_offset_003A8BE8_003A9C70;
extern u32 front_movie_ring_first_size_003A8BE8_003A9C70;
extern s32 front_movie_ring_first_base;
extern s32 front_movie_ring_second_base;
extern s32 func_003A8B28_003A9C70(s32);
extern s32 queued_movie_size;
extern u8 movie_seen_flags[];
extern s32 popup_queue[];
extern u8 current_language[];
extern u8 disc_toc[];
extern void func_00392F98_003A9C70(s32 *);
extern void func_003A8D38_003A9C70(s32, s32, s32, s32, s32);
extern u8 sound_slots_base[];
extern s32 queued_movie_sector;
extern s32 queued_movie_size;
extern s32 queued_movie_entry;
extern s32 queued_movie_language;
extern s32 queued_movie_special;
extern s32 front_movie_saved_music_track_003A9C70;
extern s16 music_primary_track[];
extern s32 snd_queue_command_50();
extern void flush_cache_syscall();
extern void func_003A5830_003A9C70();
extern void func_003A2028_003A9C70();
extern void func_0038A618_003A9C70();
extern void func_003A1140_003A9C70();
extern s32 movie_play_flags;
extern void *front_movie_saved_music_track_003A8E10_003A9C70;
extern u8 sound_slots_base[];
extern void (*front_movie_done_callback)(s32);
extern s32 D_00227460_003A9C70[];
extern s32 game_mode_pending;
extern s32 front_movie_done_callback_arg;
extern void func_0038A618_003A9C70(s32);
extern void func_003A1D30_003A9C70(void *, s32, s32);
extern void func_003A2100_003A9C70(void);
extern void func_003A94C0(void);
extern s32 level_1_requested[];
extern s16 D_0016C5A8_003A9C70[];
extern s32 movie_play_flags;
extern void func_003931D0_003A9C70(s32, s32);
extern void func_0038CF30_003A9C70();
extern u32 level_current;
extern u32 level_packet_buffer_sizes[];
extern s32 packet_buffer_size_003A9C70;
extern s32 packet_limit_reserve;
extern void func_003A9458(void);
extern s32 packet_buffer_index_003A9C70;
extern s32 packet_buffers_003A9C70[];
extern s32 packet_buffer_size_003A9C70;
extern s32 packet_limit_reserve;
extern s32 packet_hard_limit_reserve;
extern s32 packet_limit;
extern s32 packet_hard_limit;
extern s32 packet_early_limit;
extern PacketBufferInfo memory_regions;
extern s32 packet_buffers_003A9C70[];
extern u32 *front_dma_cursor_g_003A9C70;
extern s32 packet_buffer_index_g_003A9C70;
extern void func_003A9458(void);
extern s32 packet_limit_reserve;
extern s32 packet_hard_limit_reserve;
extern s32 packet_limit;
extern s32 packet_hard_limit;
extern s32 packet_early_limit;
extern u8 packet_buffers_003A9508[];
extern s32 front_dma_cursor_003A9C70b;
extern s32 packet_buffer_size_003A9C70;
extern s32 packet_buffer_index_003A9C70;
extern s32 packet_busy_flags_003A9588;
extern s32 D_001DA060_g_003A3C80;
extern s32 D_001DA060_003A9588;
extern s32 packet_buffer_size_003A9588;
extern s32 packet_buffer_index_003A9588;
extern s32 packet_buffers_003A9588[];
extern u32 *front_dma_cursor_003A9588;
extern s32 sce_dma_get_chan();
extern void sce_dma_send();
extern void flush_cache_syscall();
extern void func_003DA160();
extern void func_003A9508();
extern void func_003A96A8(s32);
extern s32 packet_busy_flags_003A9C70;
extern void func_0038CF30_003A9C70(s32);
extern u32 *front_dma_cursor_003A96F0;
extern u32 *front_dma_cursor_003A9748;
extern void func_0038D108(u32 *, s32, s32);
extern u32 *front_dma_cursor_003A97F8;
typedef struct { u8 pad[0x150]; s16 w; s16 h; } S_1CFEC0_3A3FB0_003A9C70;
extern S_1CFEC0_3A3FB0_003A9C70 front_display_settings;
extern u32 *front_dma_cursor_003A98B8;
extern u32 *front_dma_cursor_g_003A9C70;
extern u8 gif_packet_texflush_tex0[];
extern u32 *front_dma_cursor_g_003A9C70;
extern u8 gif_packet_test_alpha[];
extern u32 *front_dma_cursor_g_003A9C70;
extern u8 gif_packet_test_alpha_tex1[];
extern u32 *front_dma_cursor_003A9AF8;
extern u8 draw_env_packet[];
extern u8 scissor_packet[];
extern void func_0038D068();
extern int sceGsSetDefLoadImage(s32, s16, s16, s16, s16, s16, s16, s16);
extern s32 vif1_dma_handler_id;
extern s32 dmac_bus_error_handler_id;
extern void func_003A9EF8();
extern void func_003A9FF8();
extern s32 add_dmac_handler_syscall();
extern void unmask_dma_interrupt_boot();
extern s32 vif1_dma_handler_id;
extern s32 dmac_bus_error_handler_id;
extern void remove_dmac_handler_syscall(s32, s32);
extern void mask_dma_interrupt_boot(s32);

typedef struct { u32 a, b, c, d; } S_3A4720_003A9C70;
extern S_3A4720_003A9C70 *front_dma_cursor_003A9C70_003A9C70;
/* Appends an empty DMA cnt tag with the interrupt bit set, for `qwords` quadwords of following
   data. */
void packet_add_irq_tag(u32 qwords) {
    S_3A4720_003A9C70 *tag = front_dma_cursor_003A9C70_003A9C70++;
    tag->a = qwords + 0x90000000;
    tag->b = 0; tag->c = 0; tag->d = 0;
}
/* localdecomp:end func_003A9C70 */
