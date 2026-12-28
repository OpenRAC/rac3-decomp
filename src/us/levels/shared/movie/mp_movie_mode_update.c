#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_save.h"
#include "structs/globals_ui.h"
#include "structs/movie_types.h"
#include "structs/globals_render.h"
#include "structs/cutscene.h"

extern MovieToc mp_disc_directory_level_us;
extern s32 movie_queue_mp_us[];
extern s32 movie_sector_size_mp_us;
extern s32 movie_table_index_us(s32);
extern s32  movie_sector_mp_us;
extern s32  movie_toc_entry_mp_us;
extern s32  movie_audio_channel_mp_us;
extern s32 D_L39_0024CBC0 __attribute__((section(".sdata")));
extern void mp_flush_cache_us(s32 a);
extern void stream_reset_mp_us(void);
extern void sound_stop_all_mp_us(void);
extern s32 D_L39_002405E8_005F91C8;
extern void packet_buffers_reset_us(void);

/* localdecomp:start func_L39_005F91C8 */
#ifdef VERSION_JP
extern s32 queued_movie_size;
extern s32 popup_queue[];
extern void packet_wait_flags();
extern s32 front_vram_next_free;
extern s32 front_vram_free_start;
extern void hud_gauges_start(void);
extern void display_list_send();
extern void flush_cache_syscall(s32);
extern void func_L39_005F1248(void);
extern void func_L39_005BFDC8(void);
extern s32 snd_CheckLoadInProgress(s32);
extern void func_L39_005A43D8();
extern u8 disc_read_spindle_mode;
extern s32 cd_start_read(s32, s32, s32, void *);
extern CutscenePlayback cutscene_playback;
extern void init_movie_buffers(s32, s32, s32, s32);
extern s32 movie_play(s32, s32, s32 (*)(s32, s32), s32, s32);
extern s32 queued_movie_sector;
extern u32 movie_buffer_alloc(s32, u32);
extern s32 queued_movie_language;
extern s32 queued_movie_special;
extern s32 movie_play_flags;
extern s32 movie_table_index(s32);
extern s32 sceGsSyncVCallback(u8 *);
extern u8 game_vsync_callback[];
extern s32 WaitGsPathsIdle(s32, s32);
extern void packet_buffers_reset(void);
extern MovieDiscToc disc_toc;
extern MoviePopupQueue popup_queue_005F91C8;
extern s32 memory_regions[];
extern s32 memory_card_state[];
extern s32 packet_buffer_size;
extern u8 game_settings[];
extern struct TextureCacheEntries texture_cache_entries[];
extern struct DiscTocUnk08 *queued_movie_entry;
extern void gfx_draw_center_mask_rect(s32 *);
extern s32 game_mode_pop_mp(s32, s32);
extern s32 popup_queue_pop(void *, s32 *, s32 *);
extern void instance_draw_state_reset(void);
extern s32 game_mode_push_mp(s32, s32, s32, s32, u8 *);
extern s32 movie_without_subtitles;
__asm__(".extern movie_without_subtitles, 4");
void mp_movie_mode_update_us(void)
{
    u8 read_mode[16];
    s32 next_movie, next_flag;
    s32 buffer_a, buffer_b, subtitle_buffer;
    s32 result, quit;
    s32 movie_index;
    u8 *options;

    if (queued_movie_size == 0) {
        gfx_draw_center_mask_rect(popup_queue);
        game_mode_pop_mp(0, 0);
        return;
    }
    buffer_a = memory_regions[3];
    buffer_b = memory_regions[5];
    subtitle_buffer = buffer_b + 0xF8000;
    packet_wait_flags(1);
    front_vram_next_free = front_vram_free_start;
    hud_gauges_start();
    display_list_send();
    packet_wait_flags(1);
    flush_cache_syscall(0);
    func_L39_005F1248();
    func_L39_005BFDC8();
    snd_CheckLoadInProgress(0);
    while (memory_card_state[0x15C / 4] >= 3 || memory_card_state[0x164 / 4] >= 0)
        func_L39_005A43D8();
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
        init_movie_buffers(buffer_a, packet_buffer_size << 1, buffer_b, 0xF8000);
        result = movie_play(queued_movie_sector, queued_movie_size, (s32 (*)(s32, s32))movie_buffer_alloc, queued_movie_language, queued_movie_special);
        {
            MoviePopupQueue *queue = &popup_queue_005F91C8;
            s32 cancelled = result == 1;
            if (cancelled)
                queue->flag64 = 1;
            if (result && !(movie_play_flags & 0x40)) {
                queue->flag64 = 1;
                gfx_draw_center_mask_rect((s32 *)queue);
            }
        }
        if (popup_queue_005F91C8.counter) {
            options = game_settings;
            if (++popup_queue_005F91C8.counter + options[0xAD] >= 4)
                popup_queue_005F91C8.counter = 1;
            if (popup_queue_005F91C8.counter == 2) {
                movie_play_flags = 0;
                if (options[0xAD]) {
                    queued_movie_special = 0;
                    movie_index = movie_table_index(0x1D);
                } else {
                    queued_movie_special = 1;
                    movie_index = movie_table_index(0x1F);
                }
            } else if (popup_queue_005F91C8.counter == 3) {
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
        } else if (popup_queue_005F91C8.active == 0) {
            quit = 1;
        } else {
            popup_queue_pop(&popup_queue_005F91C8, &next_movie, &next_flag);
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
    instance_draw_state_reset();
    texture_cache_entries[2].tex0 = 0;
    packet_buffers_reset();
    if (result == 0 && next_flag == 1)
        game_mode_push_mp(2, 2, next_movie, 0, 0);
    else
        game_mode_pop_mp(0, 0);
}
#else


extern u8 mp_player_settings_us[];
extern s32 D_L39_0025F780_005F91C8[];
extern s32 texture_allocation_base_mp_us;
extern s32 D_001D4BE0_sda_005F91C8;
__asm__(".extern D_001D4BE0_sda_005F91C8, 4");
extern struct MpMemcardBlock mp_memcard_block_us;
extern MpMovieModeUpdateView scene_player_mp_us;
extern s32 D_L39_0024CBD8_005F91C8;
extern u8 disc_read_mode_mp_us;
extern long texture_table_mp_us[];
extern u8 mp_game_vsync_callback_us[];

extern void fonts_init_us(u8 *);
extern void packet_wait_flags_us(s32);
extern void func_L01_00478CA8_005F91C8(void);
extern void display_list_send(void);
extern void mp_flush_cache_us(s32);
extern s32 sound_disc_sync_us(s32);
extern void memcard_l39_update_us(void);
extern s32 sound_disc_read_us(s32, s32, s32, u8 *);
extern void init_movie_buffers_us(s32, s32, s32, s32);
extern s32 movie_buffer_alloc_us(s32, s32);
extern s32 func_003AA2E8(s32, s32, s32 (*)(s32, s32), s32, s32);
extern void popup_queue_pop_us(u8 *, s32 *, s32 *);
extern void sce_gs_sync_v_callback_us(u8 *);
extern void sce_gs_sync_path_us(s32, s32);
extern void instance_draw_state_reset(void);
extern void game_mode_push_mp(s32, s32, s32, s32, s32);
extern void game_mode_pop_mp(s32, s32);

/* Runs the movie mode: plays the current movie (loading its subtitle file first, probably), then
   chains on to the next one from the intro sequence or the movie queue until none is left, and
   pops the game mode. A queued entry of kind 1 pushes game mode 2 instead. */
void mp_movie_mode_update_us(void) {
    u8 buf[16];
    s32 sp10;
    s32 sp14;
    s32 spA;
    s32 spB;
    s32 r;
    s32 done;
    s32 idx;
    s32 end;
    s32 *p;

    if (movie_sector_size_mp_us == 0) {
        fonts_init_us((u8 *)movie_queue_mp_us);
        game_mode_pop_mp(0, 0);
        return;
    }
    spA = D_L39_0025F780_005F91C8[3];
    spB = D_L39_0025F780_005F91C8[5];
    end = spB + 0xF8000;
    packet_wait_flags_us(1);
    D_001D4BE0_sda_005F91C8 = texture_allocation_base_mp_us;
#ifndef VERSION_KR
    func_L01_00478CA8_005F91C8();
#endif
    display_list_send();
    packet_wait_flags_us(1);
    mp_flush_cache_us(0);
    sound_stop_all_mp_us();
    stream_reset_mp_us();
    sound_disc_sync_us(0);
    while (mp_memcard_block_us.state >= 3 || mp_memcard_block_us.request >= 0) {
        memcard_l39_update_us();
    }
    sp14 = -1;
    done = sp10 = 0;
    do {
        if (movie_toc_entry_mp_us != 0 && *(s32 *)movie_toc_entry_mp_us != 0) {
            buf[0] = 100;
            buf[2] = 0;
            buf[1] = disc_read_mode_mp_us;
            sound_disc_sync_us(0);
            sound_disc_read_us(*(s32 *)movie_toc_entry_mp_us + mp_disc_directory_level_us.base, 0x10, end, buf);
            sound_disc_sync_us(0);
            scene_player_mp_us.subtitle_buffer = end;
        } else {
            scene_player_mp_us.subtitle_buffer = 0;
        }
        scene_player_mp_us.unk_34 = 0;
        init_movie_buffers_us(spA, D_L39_0024CBD8_005F91C8 << 1, spB, 0xF8000);
        r = func_003AA2E8(movie_sector_mp_us, movie_sector_size_mp_us, movie_buffer_alloc_us, movie_audio_channel_mp_us, D_L39_0024CBC0);
        p = movie_queue_mp_us;
        if ((r ^ 1) == 0) {
            ((u8 *)p)[0x64] = 1;
        }
        if (r != 0) {
            if (!(D_L39_002405E8_005F91C8 & 0x40)) {
                ((u8 *)p)[0x64] = 1;
                fonts_init_us((u8 *)p);
            }
        }
        if (movie_queue_mp_us[0] != 0) {
            movie_queue_mp_us[0] = movie_queue_mp_us[0] + 1;
            if (movie_queue_mp_us[0] + mp_player_settings_us[0xAD] >= 4) {
                movie_queue_mp_us[0] = 1;
            }
            if (movie_queue_mp_us[0] == 2) {
                D_L39_002405E8_005F91C8 = 0;
                if (mp_player_settings_us[0xAD] != 0) {
                    D_L39_0024CBC0 = 0;
                    idx = movie_table_index_us(0x1D);
                } else {
                    D_L39_0024CBC0 = 1;
                    idx = movie_table_index_us(0x1F);
                }
            } else if (movie_queue_mp_us[0] == 3) {
                D_L39_0024CBC0 = 1;
                D_L39_002405E8_005F91C8 = 0;
                idx = movie_table_index_us(0x1E);
            } else {
                D_L39_0024CBC0 = 0;
                D_L39_002405E8_005F91C8 = 1;
                idx = movie_table_index_us(0);
            }
            movie_toc_entry_mp_us = (s32)&mp_disc_directory_level_us.files[idx * 2];
            movie_sector_mp_us = mp_disc_directory_level_us.files[idx * 2 + 1].sector + mp_disc_directory_level_us.base;
            movie_sector_size_mp_us = mp_disc_directory_level_us.files[idx * 2 + 1].size;
        } else if (movie_queue_mp_us[0x18] == 0) {
            done = 1;
        } else {
            popup_queue_pop_us((u8 *)movie_queue_mp_us, &sp10, &sp14);
            if (sp14 == 0) {
                D_L39_0024CBC0 = sp10 == 0x1F;
                idx = movie_table_index_us(sp10);
                movie_toc_entry_mp_us = (s32)&mp_disc_directory_level_us.files[idx * 2];
                movie_sector_mp_us = mp_disc_directory_level_us.files[idx * 2 + 1].sector + mp_disc_directory_level_us.base;
                movie_sector_size_mp_us = mp_disc_directory_level_us.files[idx * 2 + 1].size;
            } else if (sp14 == 1) {
                done = 1;
            }
        }
    } while (!done);
    sound_disc_sync_us(0);
    sce_gs_sync_v_callback_us(mp_game_vsync_callback_us);
    sce_gs_sync_path_us(0, 0);
    instance_draw_state_reset();
    texture_table_mp_us[4] = 0;
    packet_buffers_reset_us();
    if (r == 0 && sp14 == 1) {
        game_mode_push_mp(2, 2, sp10, 0, 0);
    } else {
        game_mode_pop_mp(0, 0);
    }
}
#endif
/* localdecomp:end func_L39_005F91C8 */
