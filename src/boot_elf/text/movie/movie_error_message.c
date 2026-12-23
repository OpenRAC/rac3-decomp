#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/movie/movie_error_message.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3AF4B8.c's earlier functions (tools/port_from_us.py) */
extern u8 gui_math_util_source_path[];
extern u8 gui_hermite_range_assert_text[];
extern void assert_fail(void *, s32, void *);
extern void hud_gui_update_message_box(void *, s32);
extern void draw_framed_message();
typedef s32 (*FN_A9EF0)();
typedef struct { FN_A9EF0 a; s32 b; } HudGuiUpdateHook;
typedef struct { u8 pad[0x24DD0]; void (*cb24DD0)(); u8 padA[0x14]; FN_A9EF0 cb24DE8; u8 padB[4]; HudGuiUpdateHook e1[4]; HudGuiUpdateHook e2[3]; } HudGuiUpdateView;
extern HudGuiUpdateView *hud_gui_003AF850;
extern s32 front_gui_hidden;
extern s32 game_mode;
extern s32 overlay_state_get();
extern void gui_update_message_boxes();
extern s32 hud_gui;
extern s32 current_view_index;
typedef s32 (*FN_AA0B8)();
typedef struct { s32 a; FN_AA0B8 f; } HudGuiDrawHook;
typedef struct { u8 pad[0x24DCC]; void (*cb24DCC)(); u8 pad2[0x1C]; FN_AA0B8 cb24DEC; HudGuiDrawHook e1[4]; HudGuiDrawHook e2[3]; } HudGuiDrawView;
extern HudGuiDrawView *hud_gui_003AFA18;
extern s32 front_gui_hidden;
extern s32 game_mode;
typedef struct { u8 p0[0xB0]; f32 fB0; } RenderViewTangentField;
extern RenderViewTangentField render_view_state[];
extern void screen_dim_update();
extern s32 overlay_state_get();
extern void view_projection_setup();
extern void gui_draw_current_message_box();
extern s32 hud_gui;
extern s32 D_0031D050[];
extern int hud_widgets_update();
extern void gui_update_hooks();
extern s32 movie_vo_frame_memory;
extern s32 movie_vo_tag_memory;
extern s32 movie_vi_dma_tags;
extern s32 movie_mpeg_work_area;
extern s32 movie_audio_buffer;
extern s32 movie_vi_data;
extern s32 movie_decode_thread_stack;
extern s32 movie_vi_time_stamps;
extern s32 movie_vo_buf_003AFC48;
extern s32 movie_read_buffer_003AFC48;
extern s32 movie_stream_file_003AFC48;
extern s32 movie_video_dec_003AFC48;
extern s32 movie_audio_dec_003AFC48;
extern s32 movie_display_list_buffers[];
extern s32 movie_play_flags;
extern void gfx_build_frame_blit();
extern s32 movie_playback_loop();
extern void movie_player_shutdown();
extern void movie_player_init();
typedef struct { u8 p0[0x1A0]; s32 f1A0; s32 f1A4; } MoviePadButtons;
extern MoviePadButtons *hero_pad;
extern s32 movie_play_flags;
extern volatile s32 movie_vblank_count;
extern s32 movie_vo_buf_003AFC48;
extern s32 movie_video_dec_003AFC48;
extern s32 movie_audio_dec_003AFC48;
extern void update_all_pads(void);
extern void audio_decoder_start();
extern void video_dec_abort(void *);
extern s32 read_buf_begin_put(u8 *, void **);
extern s32 movie_file_read();
extern void read_buffer_end_put(u8 *, s32);
extern void movie_yield(void);
extern s32 read_buf_begin_get(u8 *, u8 **);
extern s32 func_00139A70(void *, u8 *, s32, u8 *, s32);
extern s32 read_buf_end_get();
extern void movie_audio_update(void);
extern s32 vo_buf_is_full(void *);
extern void movie_audio_is_ready(void);
extern void movie_display_start(s32);
extern s32 video_dec_get_state(void *);
extern s32 video_dec_flush();
extern s32 video_dec_is_flushed(void *);
extern void movie_display_stop(void);
extern void audio_decoder_reset(s32 *);
extern void rotate_thread_ready_queue_syscall(s32 parameter);
extern s32 audio_decoder_is_preloaded();
extern s32 movie_audio_dec[];
extern s32 movie_vo_frame_memory;
extern s32 movie_vo_tag_memory;
extern s32 movie_vo_buf_003B0188;
extern s32 movie_vi_dma_tags;
extern s32 movie_mpeg_work_area;
extern s32 movie_read_buffer_003B0188;
extern s32 movie_audio_buffer;
extern s32 movie_vi_data;
extern s32 movie_decode_thread_stack;
extern s32 movie_vi_time_stamps;
extern s32 movie_stream_file_003B0188;
extern s32 movie_video_dec_003B0188;
extern s32 movie_audio_dec_003B0188;
extern s32 movie_decode_thread_id_003B0188;
extern u8 boot_gp[1];
extern void read_buffer_create();
extern s32 func_135B50();
extern s32 video_dec_create(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 audio_decoder_init();
extern s32 video_dec_set_stream();
extern s32 movie_video_callback();
extern s32 movie_audio_callback();
extern void vo_buf_create();
extern void video_dec_thread();
extern s32 create_thread_syscall();
extern s32 start_thread_clean_context();
extern s32 movie_file_open();
extern s32 sceGsSyncVCallback();
extern void movie_vsync_handler();
extern s32 add_dmac_handler_syscall();
extern s32 movie_vblank_handler();
extern void unmask_dma_interrupt_boot();
typedef struct { s32 f0; void *f4; s32 f8; s32 fC; void *f10; s32 f14; s32 f18; s32 f1C; s32 f20; s32 pad[3]; } MovieThreadParam;
typedef struct { u8 pad[0xB0]; s32 wB0; } VideoDecDmaHandler;
extern void *movie_read_buffer;
extern void *movie_vo_buf;
extern void *movie_decode_thread_id;
extern VideoDecDmaHandler *movie_video_dec;
extern void *movie_audio_dec_003B0360;
extern void *movie_stream_file;
extern u8 game_vsync_callback[];
extern s32 read_buffer_delete();
extern s32 vo_buf_delete();
extern void terminate_thread_syscall(void *);
extern void delete_thread_syscall(void *);
extern void remove_dmac_handler_syscall(s32, s32);
extern s32 sceGsSyncVCallback(u8 *);
extern s32 video_dec_delete();
extern s32 audio_decoder_destroy();
extern s32 movie_file_close();

/* localdecomp:start func_003B03F8 */
/* Empty here: called with an error message string when a movie player step fails, so probably a
   stripped error report. */
s32 movie_error_message_front(void) {
}
/* localdecomp:end func_003B03F8 */
