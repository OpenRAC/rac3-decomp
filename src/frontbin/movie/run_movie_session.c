#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/movie/run_movie_session.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void run_movie_session(void);
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);


typedef struct { u8 p0[0x34]; s32 f34; u8 p38[0x14]; s32 f4C; } MoviePlaybackState;
extern void run_movie_session(void);
extern void flush_cache_syscall(s32);
extern void packet_buffer_kick();
extern void memcard_update();
extern void packet_wait_flags();
extern MoviePlaybackState moby_display_holder;
extern u8 disc_read_spindle_mode;
extern u8 game_vsync_callback[];
extern s32 front_vram_next_free;
extern s32 front_vram_free_start;
extern void stream_stop_all(void);
extern s32 movie_table_index(s32);
extern void fonts_upload_forward(void);
extern void sound_reset(void);
extern s32 snd_CheckLoadInProgress(s32);
extern s32 cd_start_read(s32, s32, s32, void *);
extern void init_movie_buffers(s32, s32, s32, s32);
extern u32 movie_buffer_alloc(s32, u32);
extern s32 movie_play(s32, s32, s32 (*)(s32, s32), s32, s32);
extern s32 WaitGsPathsIdle(s32, s32);
extern s32 sceGsSyncVCallback(u8 *);
extern void packet_buffers_reset(void);
extern s32 queued_movie_size;
extern s32 popup_queue[];
extern s32 queued_movie_sector;
extern s32 queued_movie_language;
extern s32 queued_movie_special;
extern s32 movie_play_flags;
/* localdecomp:start func_003A8B10 */
typedef struct { s32 f0; u8 pad4[0x5C]; s32 active; u8 flag64; u8 pad65[3]; } MoviePopupQueue;
typedef struct { s32 off; s32 size; } MovieTocExtent;
typedef struct { s32 f0; s32 base; MovieTocExtent e[1]; } MovieDiscToc;
extern MovieDiscToc disc_toc;
extern MoviePopupQueue popup_queue_003A8B10;
extern s32 memory_regions[];
extern s32 memory_card_state[];
extern s32 packet_buffer_size;
extern u8 game_settings[];
typedef struct { unsigned long v; u16 h8; u16 hA; u8 bC; u8 bD; s16 hE; } MovieTextureCacheEntry;
extern MovieTextureCacheEntry texture_cache_entries[];
extern MovieTocExtent *queued_movie_entry;
extern void popup_queue_flush(s32 *);
extern s32 game_mode_pop(s32, s32);
extern s32 popup_queue_pop(void *, s32 *, s32 *);
extern void tie_draw_state_reset(void);
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
/* Plays the queued movie and any that should follow it in one session. While the counter at
   `popup_queue` is set it rotates through movies 0x1D or 0x1F, 0x1E and 0 (probably an attract
   loop); otherwise it takes further requests from that object's queue, and leaves when there are
   none. */
void run_movie_session(void)
{
    u8 read_mode[16];
    s32 next_movie, next_flag;
    s32 buffer_a, buffer_b, subtitle_buffer;
    s32 result, quit;
    s32 movie_index;
    u8 *options;

    if (queued_movie_size == 0) {
        popup_queue_flush(popup_queue);
        game_mode_pop(0, 0);
        return;
    }
    buffer_a = memory_regions[3];
    buffer_b = memory_regions[5];
    subtitle_buffer = buffer_b + 0xF8000;
    packet_wait_flags(1);
    front_vram_next_free = front_vram_free_start;
    fonts_upload_forward();
    packet_buffer_kick();
    packet_wait_flags(1);
    flush_cache_syscall(0);
    sound_reset();
    stream_stop_all();
    snd_CheckLoadInProgress(0);
    while (memory_card_state[0x15C / 4] >= 3 || memory_card_state[0x164 / 4] >= 0)
        memcard_update();
    next_flag = -1;
    next_movie = 0;
    quit = 0;
    do {
        if (queued_movie_entry && queued_movie_entry->off) {
            read_mode[0] = 100;
            read_mode[1] = disc_read_spindle_mode;
            read_mode[2] = 0;
            snd_CheckLoadInProgress(0);
            cd_start_read(queued_movie_entry->off + disc_toc.base, 16, subtitle_buffer, read_mode);
            snd_CheckLoadInProgress(0);
            moby_display_holder.f4C = subtitle_buffer;
        } else {
            moby_display_holder.f4C = 0;
        }
        moby_display_holder.f34 = 0;
        init_movie_buffers(buffer_a, packet_buffer_size << 1, buffer_b, 0xF8000);
        result = movie_play(queued_movie_sector, queued_movie_size, (s32 (*)(s32, s32))movie_buffer_alloc, queued_movie_language, queued_movie_special);
        {
            MoviePopupQueue *queue = &popup_queue_003A8B10;
            s32 cancelled = result == 1;
            if (cancelled)
                queue->flag64 = 1;
            if (result && !(movie_play_flags & 0x40)) {
                queue->flag64 = 1;
                popup_queue_flush((s32 *)queue);
            }
        }
        if (popup_queue_003A8B10.f0) {
            options = game_settings;
            if (++popup_queue_003A8B10.f0 + options[0xAD] >= 4)
                popup_queue_003A8B10.f0 = 1;
            if (popup_queue_003A8B10.f0 == 2) {
                movie_play_flags = 0;
                if (options[0xAD]) {
                    queued_movie_special = 0;
                    movie_index = movie_table_index(0x1D);
                } else {
                    queued_movie_special = 1;
                    movie_index = movie_table_index(0x1F);
                }
            } else if (popup_queue_003A8B10.f0 == 3) {
                queued_movie_special = 1;
                movie_play_flags = 0;
                movie_index = movie_table_index(0x1E);
            } else {
                queued_movie_special = 0;
                movie_play_flags = 1;
                movie_index = movie_table_index(0);
            }
            queued_movie_entry = &disc_toc.e[movie_index * 2];
            queued_movie_sector = disc_toc.e[movie_index * 2 + 1].off + disc_toc.base;
            queued_movie_size = disc_toc.e[movie_index * 2 + 1].size;
        } else if (popup_queue_003A8B10.active == 0) {
            quit = 1;
        } else {
            popup_queue_pop(&popup_queue_003A8B10, &next_movie, &next_flag);
            if (next_flag == 0) {
                queued_movie_special = next_movie == 0x1F;
                movie_index = movie_table_index(next_movie);
                queued_movie_entry = &disc_toc.e[movie_index * 2];
                queued_movie_sector = disc_toc.e[movie_index * 2 + 1].off + disc_toc.base;
                queued_movie_size = disc_toc.e[movie_index * 2 + 1].size;
            } else if (next_flag == 1) {
                quit = 1;
            }
        }
    } while (!quit);
    snd_CheckLoadInProgress(0);
    sceGsSyncVCallback(game_vsync_callback);
    WaitGsPathsIdle(0, 0);
    tie_draw_state_reset();
    texture_cache_entries[2].v = 0;
    packet_buffers_reset();
    if (result == 0 && next_flag == 1)
        game_mode_push(2, 2, next_movie, 0, 0);
    else
        game_mode_pop(0, 0);
}
/* localdecomp:end func_003A8B10 */

/* localdecomp:start func_003A8F50 */
extern s32 level_1_requested[];
extern s16 D_0016C5A8[];
extern s32 movie_play_flags;
extern void request_level_change(s32, s32);
/* Sets the flags `movie_play_flags`, D_0016C5A8 and `level_1_requested` to 1 and requests a change to level 1. */
void request_level_1(void) {
    movie_play_flags = 1;
    D_0016C5A8[0] = 1;
    level_1_requested[0] = 1;
    request_level_change(1, 1);
}
/* localdecomp:end func_003A8F50 */
TEXT_PADDING(2);

/* localdecomp:start func_003A8F90 */
extern void spin_delay();
/* Sends the DMA source chain at address a on the VIF0 channel: waits for the channel to be idle,
   starts the transfer and waits for it to finish. */
void vif0_send_chain(u32 chain_addr) {
    while (*(volatile u32 *)0x10008000 & 0x100) {
        spin_delay(0x10);
    }
    *(volatile u32 *)0x10008020 = 0;
    *(volatile u32 *)0x10008030 = chain_addr & 0xFFFFFFF;
    *(volatile u32 *)0x10008000 = 0x145;
    while (*(volatile u32 *)0x10008000 & 0x100) {
        spin_delay(0x10);
    }
}
/* localdecomp:end func_003A8F90 */
