#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_save.h"
#include "structs/globals_ui.h"
#include "structs/movie_types.h"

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
    func_L01_00478CA8_005F91C8();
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
/* localdecomp:end func_L39_005F91C8 */
