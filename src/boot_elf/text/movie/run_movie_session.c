#include "common.h"
#include "version.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/movie/run_movie_session.h"
#include "structs/boot_elf_records.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_movie.h"
#include "structs/globals_render.h"
#include "structs/globals_save.h"
#include "structs/globals_system.h"
#include "structs/globals_ui.h"
#include "structs/pad.h"
#include "structs/movie_types.h"
#include "structs/stream.h"
#include "structs/cutscene.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void run_movie_session(void);
extern void vif0_send_chain(u32);
/* --- end of declarations from other files --- */

/* declarations of 3A56A8.c's earlier functions (tools/port_from_us.py) */
#define QZERO(p) __asm__ __volatile__("sq $0,0x0(%0)" : : "r"(p))
extern void flush_cache_syscall(s32);
extern void packet_buffer_kick();
extern void memcard_update();
extern void packet_wait_flags();
extern CutscenePlayback cutscene_playback;
extern u8 disc_read_spindle_mode;
extern u8 game_vsync_callback[];
extern s32 vram_alloc_ptr;
extern s32 vram_alloc_base;
extern void stream_stop_all(void);
extern s32 movie_table_index(s32);
extern void packet_wait_flags(s32);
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
extern s32 boot_movie_queue[];
extern s32 queued_movie_sector;
extern s32 queued_movie_language;
extern s32 queued_movie_special;
extern void flush_cache_syscall();
extern void sound_reset();
extern void stream_stop_all();
extern s32 movie_play_flags;

/* localdecomp:start func_003A8EC8 */
#ifdef VERSION_JP
extern s32 popup_queue[];
extern void func_003A96A8();
extern s32 front_vram_next_free;
extern s32 front_vram_free_start;
extern void func_003916C8(void);
extern void func_003A9588();
extern void func_003A5830(void);
extern void func_0039C7F0();
extern void func_003A8B90(s32, s32, s32, s32);
extern s32 func_003AFC48(s32, s32, s32 (*)(s32, s32), s32, s32);
extern s32 func_003A8B28(s32);
extern void func_003A94C0(void);
extern MovieDiscToc disc_toc;
extern MoviePopupQueue popup_queue_003A8EC8;
extern s32 memory_regions[];
extern s32 memory_card_state[];
extern s32 packet_buffer_size;
extern u8 game_settings[];
extern struct TextureCacheEntries texture_cache_entries[];
extern struct DiscTocUnk08 *queued_movie_entry;
extern void func_00393028(s32 *);
extern s32 func_003A1398(s32, s32);
extern s32 popup_queue_pop(void *, s32 *, s32 *);
extern void func_003DA160(void);
extern s32 func_003A12C0(s32, s32, s32, s32, u8 *);
extern s32 movie_without_subtitles;
__asm__(".extern movie_without_subtitles, 4");
void run_movie_session(void)
{
    u8 read_mode[16];
    s32 next_movie, next_flag;
    s32 buffer_a, buffer_b, subtitle_buffer;
    s32 result, quit;
    s32 movie_index;
    u8 *options;

    if (queued_movie_size == 0) {
        func_00393028(popup_queue);
        func_003A1398(0, 0);
        return;
    }
    buffer_a = memory_regions[3];
    buffer_b = memory_regions[5];
    subtitle_buffer = buffer_b + 0xF8000;
    func_003A96A8(1);
    front_vram_next_free = front_vram_free_start;
    func_003916C8();
    func_003A9588();
    func_003A96A8(1);
    flush_cache_syscall(0);
    func_003A5830();
    stream_stop_all();
    snd_CheckLoadInProgress(0);
    while (memory_card_state[0x15C / 4] >= 3 || memory_card_state[0x164 / 4] >= 0)
        func_0039C7F0();
    next_flag = -1;
    next_movie = 0;
    quit = 0;
    do {
        if (queued_movie_entry && queued_movie_entry->unk_00 && movie_without_subtitles == 0) {
            read_mode[0] = 100;
            read_mode[1] = disc_read_spindle_mode;
            read_mode[2] = 0;
            snd_CheckLoadInProgress(0);
            cd_start_read(queued_movie_entry->unk_00 + disc_toc.base, 16, subtitle_buffer, read_mode);
            snd_CheckLoadInProgress(0);
            cutscene_playback.subtitles = subtitle_buffer;
        } else {
            cutscene_playback.subtitles = 0;
        }
#ifdef VERSION_KR
        cutscene_playback.frame = movie_without_subtitles = 0;
#else
        cutscene_playback.frame = 0;
        movie_without_subtitles = 0;
#endif
        func_003A8B90(buffer_a, packet_buffer_size << 1, buffer_b, 0xF8000);
        result = func_003AFC48(queued_movie_sector, queued_movie_size, (s32 (*)(s32, s32))movie_buffer_alloc, queued_movie_language, queued_movie_special);
        {
            MoviePopupQueue *queue = &popup_queue_003A8EC8;
            s32 cancelled = result == 1;
            if (cancelled)
                queue->flag64 = 1;
            if (result && !(movie_play_flags & 0x40)) {
                queue->flag64 = 1;
                func_00393028((s32 *)queue);
            }
        }
        if (popup_queue_003A8EC8.counter) {
            options = game_settings;
            if (++popup_queue_003A8EC8.counter + options[0xAD] >= 4)
                popup_queue_003A8EC8.counter = 1;
            if (popup_queue_003A8EC8.counter == 2) {
                movie_play_flags = 0;
                if (options[0xAD]) {
                    queued_movie_special = 0;
                    movie_index = func_003A8B28(0x1D);
                } else {
                    queued_movie_special = 1;
                    movie_index = func_003A8B28(0x1F);
                }
            } else if (popup_queue_003A8EC8.counter == 3) {
                queued_movie_special = 1;
                movie_play_flags = 0;
                movie_index = func_003A8B28(0x1E);
            } else {
                queued_movie_special = 0;
                movie_play_flags = 1;
                movie_index = func_003A8B28(0);
            }
            queued_movie_entry = &disc_toc.e[movie_index * 2];
            queued_movie_sector = disc_toc.e[movie_index * 2 + 1].unk_00 + disc_toc.base;
            queued_movie_size = disc_toc.e[movie_index * 2 + 1].size;
        } else if (popup_queue_003A8EC8.active == 0) {
            quit = 1;
        } else {
            popup_queue_pop(&popup_queue_003A8EC8, &next_movie, &next_flag);
            if (next_flag == 0) {
                queued_movie_special = next_movie == 0x1F;
                movie_index = func_003A8B28(next_movie);
                queued_movie_entry = &disc_toc.e[movie_index * 2];
                queued_movie_sector = disc_toc.e[movie_index * 2 + 1].unk_00 + disc_toc.base;
                queued_movie_size = disc_toc.e[movie_index * 2 + 1].size;
            } else if (next_flag == 1) {
                quit = 1;
            }
        }
    } while (!quit);
    snd_CheckLoadInProgress(0);
    sceGsSyncVCallback(game_vsync_callback);
    WaitGsPathsIdle(0, 0);
    func_003DA160();
    texture_cache_entries[2].tex0 = 0;
    func_003A94C0();
    if (result == 0 && next_flag == 1)
        func_003A12C0(2, 2, next_movie, 0, 0);
    else
        func_003A1398(0, 0);
}
#else
extern MovieDiscToc disc_toc;
extern MoviePopupQueue boot_movie_queue_003A8EC8;
extern s32 packet_buffer_info[];
extern s32 memory_card_state[];
extern s32 packet_buffer_size;
extern u8 display_is_50hz[];
extern struct TextureCacheEntries texture_cache_entries[];
extern struct DiscTocUnk08 *queued_movie_entry;
extern void popup_queue_flush(s32 *);
extern s32 game_mode_pop(s32, s32);
extern s32 popup_queue_pop(void *, s32 *, s32 *);
extern void tie_draw_state_reset(void);
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
/* Plays the queued movie and any that should follow it in one session. While the counter at
   `boot_movie_queue` is set it rotates through movies 0x1D or 0x1F, 0x1E and 0 (probably an attract
   loop); otherwise it takes further requests from that object's queue, and leaves when there are
   none. */
void run_movie_session(void)
{
    u8 read_mode[16];
    s32 next_movie, next_flag;
    s32 buffer_a, buffer_b, subtitle_buffer;
    s32 result, quit;
    s32 movie_index;
    struct DisplayIs50hz *options;

    if (queued_movie_size == 0) {
        popup_queue_flush(boot_movie_queue);
        game_mode_pop(0, 0);
        return;
    }
    buffer_a = packet_buffer_info[3];
    buffer_b = packet_buffer_info[5];
    subtitle_buffer = buffer_b + 0xF8000;
    packet_wait_flags(1);
    vram_alloc_ptr = vram_alloc_base;
#ifndef VERSION_KR
    fonts_upload_forward();
#endif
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
        if (queued_movie_entry && queued_movie_entry->unk_00) {
            read_mode[0] = 100;
            read_mode[1] = disc_read_spindle_mode;
            read_mode[2] = 0;
            snd_CheckLoadInProgress(0);
            cd_start_read(queued_movie_entry->unk_00 + disc_toc.base, 16, subtitle_buffer, read_mode);
            snd_CheckLoadInProgress(0);
            cutscene_playback.subtitles = subtitle_buffer;
        } else {
            cutscene_playback.subtitles = 0;
        }
        cutscene_playback.frame = 0;
        init_movie_buffers(buffer_a, packet_buffer_size << 1, buffer_b, 0xF8000);
        result = movie_play(queued_movie_sector, queued_movie_size, (s32 (*)(s32, s32))movie_buffer_alloc, queued_movie_language, queued_movie_special);
        {
            MoviePopupQueue *queue = &boot_movie_queue_003A8EC8;
            s32 cancelled = result == 1;
            if (cancelled)
                queue->flag64 = 1;
            if (result && !(movie_play_flags & 0x40)) {
                queue->flag64 = 1;
                popup_queue_flush((s32 *)queue);
            }
        }
        if (boot_movie_queue_003A8EC8.counter) {
            options = display_is_50hz;
            if (++boot_movie_queue_003A8EC8.counter + options->unk_AD >= 4)
                boot_movie_queue_003A8EC8.counter = 1;
            if (boot_movie_queue_003A8EC8.counter == 2) {
                movie_play_flags = 0;
                if (options->unk_AD) {
                    queued_movie_special = 0;
                    movie_index = movie_table_index(0x1D);
                } else {
                    queued_movie_special = 1;
                    movie_index = movie_table_index(0x1F);
                }
            } else if (boot_movie_queue_003A8EC8.counter == 3) {
                queued_movie_special = 1;
                movie_play_flags = 0;
                movie_index = movie_table_index(0x1E);
            } else {
                queued_movie_special = 0;
                movie_play_flags = 1;
                movie_index = movie_table_index(0);
            }
            queued_movie_entry = &disc_toc.e[movie_index * 2];
            queued_movie_sector = disc_toc.e[movie_index * 2 + 1].unk_00 + disc_toc.base;
            queued_movie_size = disc_toc.e[movie_index * 2 + 1].size;
        } else if (boot_movie_queue_003A8EC8.active == 0) {
            quit = 1;
        } else {
            popup_queue_pop(&boot_movie_queue_003A8EC8, &next_movie, &next_flag);
            if (next_flag == 0) {
                queued_movie_special = next_movie == 0x1F;
                movie_index = movie_table_index(next_movie);
                queued_movie_entry = &disc_toc.e[movie_index * 2];
                queued_movie_sector = disc_toc.e[movie_index * 2 + 1].unk_00 + disc_toc.base;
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
    texture_cache_entries[2].tex0 = 0;
    packet_buffers_reset();
    if (result == 0 && next_flag == 1)
        game_mode_push(2, 2, next_movie, 0, 0);
    else
        game_mode_pop(0, 0);
}
#endif
/* localdecomp:end func_003A8EC8 */

/* localdecomp:start func_003A9308 */
extern s32 level_1_requested[];
extern s16 D_0016C5A8[];
extern void request_level_change(s32, s32);
/* Sets the flags `movie_play_flags`, D_0016C5A8 and `level_1_requested` to 1 and requests a change to level 1. */
void request_level_1(void) {
    movie_play_flags = 1;
    D_0016C5A8[0] = 1;
    level_1_requested[0] = 1;
    request_level_change(1, 1);
}
/* localdecomp:end func_003A9308 */
TEXT_PADDING(2);

/* localdecomp:start func_003A9348 */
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
/* localdecomp:end func_003A9348 */
