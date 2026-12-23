#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/movie/movie_play.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern s32 movie_play(s32, s32, s32 (*)(s32, s32), s32, s32);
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
extern s32 movie_vo_buf;
extern s32 movie_read_buffer_003AFC48;
extern s32 movie_stream_file;
extern s32 movie_video_dec;
extern s32 movie_audio_dec;
extern s32 movie_display_list_buffers[];
extern s32 movie_play_flags;
extern void gfx_build_frame_blit();
extern s32 movie_playback_loop();
extern void movie_player_shutdown();
extern void movie_player_init();
/* localdecomp:start func_003AFC48 */
extern s32 movie_vo_frame_memory;
extern s32 movie_vo_tag_memory;
extern s32 movie_vi_dma_tags;
extern s32 movie_mpeg_work_area;
extern s32 movie_audio_buffer;
extern s32 movie_vi_data;
extern s32 movie_decode_thread_stack;
extern s32 movie_vi_time_stamps;
extern s32 movie_vo_buf;
extern s32 movie_read_buffer_003AFC48;
extern s32 movie_stream_file;
extern s32 movie_video_dec;
extern s32 movie_audio_dec;
extern s32 movie_play_flags;
extern s32 movie_display_list_buffers[];
extern s32 movie_read_buffer;
__asm__(".extern D_001DA0B4_003AFC48, 16");
__asm__(".extern D_001DA0B8_003AFC48, 16");
__asm__(".extern D_001DA09C_003AFC48, 16");
__asm__(".extern D_001D4D40, 16");
/* Plays a movie: allocates the movie player's buffers through `alloc` (size, alignment), sets up
   the decoders for the stream of size_bytes at start_sector with the given audio channel, runs
   playback and shuts everything down. Returns nonzero if the movie was skipped. */
s32 movie_play(s32 start_sector, s32 size_bytes, s32 (*alloc)(s32, s32), s32 audio_channel, s32 setup_flag) {
    extern void gfx_build_frame_blit();
    extern void movie_player_init();
    extern s32 movie_playback_loop();
    extern void movie_player_shutdown();
    s32 i;
    s32 *display_list = movie_display_list_buffers;
    s32 result;
    movie_vo_frame_memory = alloc(0x1A0000, 0x40);
    movie_vo_tag_memory = alloc(0x4FC80, 0x40);
    movie_vi_dma_tags = alloc(0x1010, 0x40);
    movie_vo_buf = alloc(0x14, 0x40);
    movie_mpeg_work_area = alloc(0xEC800, 0x40);
    movie_read_buffer = alloc(0x5000C, 0x40);
    movie_audio_buffer = alloc(0xC000, 0x40);
    movie_vi_data = alloc(0x80000, 0x40);
    movie_decode_thread_stack = alloc(0x4000, 0x40);
    movie_vi_time_stamps = alloc(0x3000, 0x40);
    movie_stream_file = alloc(0xC, 0x40);
    movie_video_dec = alloc(0xB8, 0x40);
    movie_audio_dec = alloc(0x68, 0x40);
    for (i=1; i>=0; i--) *display_list++ = alloc(0x4000, 0x80);
    gfx_build_frame_blit(setup_flag != 0, setup_flag != 0);
    movie_player_init(start_sector,size_bytes,audio_channel);
    result = movie_playback_loop(movie_video_dec,movie_read_buffer_003AFC48,movie_stream_file);
    movie_player_shutdown();
    movie_play_flags &= ~0x80;
    return result;
}
/* localdecomp:end func_003AFC48 */
