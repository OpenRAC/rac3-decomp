#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/movie/mp_movie_start.h"

/* localdecomp:start func_L39_005FB708 */
typedef struct { s32 sector; s32 size; } MovieTocEntry;
typedef struct {
    s32 header;
    s32 base;
    MovieTocEntry files[1];
} MovieToc;
extern MovieToc mp_disc_directory;
extern u32 mp_seen_movies[];
extern u8 mp_menu_language_index[];
extern s32 movie_queue_mp[];
extern s32 movie_sector_size_mp;
extern s32 movie_table_index(s32);
extern void popup_queue_mark_seen_mp(void *);
extern void mp_movie_mode_enter(s32, s32, s32, s32, s32);

/* from rac2-decomp's func_002F5D40 */
/* Starts movie n: marks it (and any movies still queued) as seen and enters the movie mode with
   its sectors from the disc directory. A negative n only zeroes the movie size, so nothing is
   played. */
void mp_movie_start(s32 movie_id)
{
    s32 disc_index;
    s32 is_movie_1f;
    s32 entry;
    u8 audio_channel;
    s32 start_sector;

    if (movie_id < 0) {
        movie_sector_size_mp = 0;
        return;
    }
    disc_index = movie_table_index(movie_id);
    mp_seen_movies[(u32)movie_id >> 2] |= 1 << (movie_id & 0x1F);
    popup_queue_mark_seen_mp(movie_queue_mp);
    is_movie_1f = disc_index == 0x1F;
    start_sector = mp_disc_directory.files[disc_index * 2 + 1].sector + mp_disc_directory.base;
    audio_channel = mp_menu_language_index[0];
    if (movie_queue_mp[0] != 0) {
        audio_channel = 0;
    }
    entry = disc_index * 2;
    mp_movie_mode_enter(start_sector, mp_disc_directory.files[entry + 1].size, (s32)&mp_disc_directory.files[entry], audio_channel, is_movie_1f);
}
/* localdecomp:end func_L39_005FB708 */

/* localdecomp:start func_L39_005FB7D0 */
extern s32  movie_sector_mp;
extern s32  movie_saved_music_track_mp;
extern s32  movie_sector_size_mp;
extern s32  movie_toc_entry_mp;
extern s32  movie_audio_channel_mp;
extern s32 D_L39_0024CAC0 __attribute__((section(".sdata")));
extern u8 mp_sound_state[];
extern s16 mp_playing_track[];
extern void mp_flush_cache(s32 a);
extern void sound_set_reverb(s32 a, s32 b, s32 c, s32 d, s32 e);
extern void fade_to_black_mp(s32 a);
extern void help_reset(void);
extern void stream_reset_mp(void);
extern void sound_stop_all_mp(void);

/* from rac2-decomp's func_002F5E20 */
/* Prepares for movie playback: sets reverb, stops other audio (probably), records the movie's
   start sector, size, directory entry, audio channel and flag plus the current music track,
   fades to black and resets the help messages. */
void mp_movie_mode_enter(s32 start_sector, s32 size, s32 disc_entry, s32 audio_channel, s32 flag)
{
    u8 *sound_state;
    sound_state = mp_sound_state;
    sound_state[0x43] = sound_state[0x43] | 8;
    sound_set_reverb(2, 0, 0, 0, 0);
    mp_flush_cache(0);
    sound_stop_all_mp();
    stream_reset_mp();
    movie_sector_mp = start_sector;
    movie_saved_music_track_mp = (s32) mp_playing_track[0];
    movie_sector_size_mp = size;
    movie_toc_entry_mp = disc_entry;
    movie_audio_channel_mp = audio_channel;
    D_L39_0024CAC0 = flag;
    fade_to_black_mp(4);
    help_reset();
}
/* localdecomp:end func_L39_005FB7D0 */

/* localdecomp:start func_L39_005FB8A8 */
extern s32 movie_playback_flags_mp;
extern s32 movie_saved_music_track_mp;
extern s32 movie_queue_count_mp[];
extern s32 mp_pending_game_mode;
extern s32 D_L39_002429A8;
extern void (*movie_done_callback_mp)(s32);
extern s32 D_001D7298_sda;
extern u8 mp_sound_state_short[];
extern void fade_to_black_mp(s32 a0);
extern void music_play_mp(s32 a0, s32 a1, s32 a2);
extern void stream_resume(void);
extern void packet_buffers_reset(void);

/* Leaves movie playback: restarts the saved music track and, unless a movie is still queued or
   game mode 1 or 2 is pending, runs and clears the pending completion callback. */
void mp_movie_mode_exit(void) {
    u8 *sound_state;

    if (movie_playback_flags_mp == 0) {
        movie_playback_flags_mp = 1;
    }
    fade_to_black_mp(4);
    music_play_mp(movie_saved_music_track_mp, 1, 0x400);
    stream_resume();
    sound_state = mp_sound_state_short;
    sound_state[0x43] |= 0x10;
    packet_buffers_reset();
    if (movie_done_callback_mp != 0) {
        if (movie_queue_count_mp[0] == 0) {
            if (mp_pending_game_mode == 2)
                goto done;
            if (mp_pending_game_mode == 1)
                goto done;
            movie_done_callback_mp(D_001D7298_sda);
            movie_done_callback_mp = 0;
            D_L39_002429A8 = 0;
        }
    }
done:
    ;
}
/* localdecomp:end func_L39_005FB8A8 */

/* localdecomp:start func_L39_005FB960 */
typedef struct S_005FB960_Slot {
    u8 pad00[0x34];
    s32 w34;
    u8 pad38[0x14];
    s32 w4C;
} S_005FB960_Slot;

typedef struct S_005FB960_Sav {
    u8 pad00[0x15C];
    s32 a15C;
    u8 pad160[4];
    s32 a164;
} S_005FB960_Sav;

extern u8 mp_player_settings[];
extern s32 movie_queue_mp[];
extern s32 memory_slots_mp[];
extern s32 texture_allocation_base_mp;
extern s32 vram_alloc_next_mp;
__asm__(".extern D_001D4BE0_sda, 4");
extern S_005FB960_Sav mp_memcard_block;
extern S_005FB960_Slot scene_player_mp;
extern s32 display_list_size_limit_mp;
extern u8 disc_read_mode_mp;
extern s32 movie_playback_flags_mp;
extern long texture_table_mp[];
extern u8 mp_game_vsync_callback[];

extern void popup_queue_flush(u8 *);
extern void packet_wait_flags(s32);
extern void hud_gauges_start(void);
extern void display_list_send(void);
extern void mp_flush_cache(s32);
extern void sound_stop_all_mp(void);
extern void stream_reset_mp(void);
extern s32 sound_disc_sync(s32);
extern void memcard_l39_update(void);
extern s32 sound_disc_read(s32, s32, s32, u8 *);
extern void init_movie_buffers(s32, s32, s32, s32);
extern s32 movie_buffer_alloc(s32, s32);
extern s32 movie_play(s32, s32, s32 (*)(s32, s32), s32, s32);
extern s32 movie_table_index(s32);
extern void popup_queue_pop(u8 *, s32 *, s32 *);
extern void sce_gs_sync_v_callback(u8 *);
extern void sce_gs_sync_path(s32, s32);
extern void instance_draw_state_reset(void);
extern void packet_buffers_reset(void);
extern void game_mode_push_mp(s32, s32, s32, s32, s32);
extern void game_mode_pop_mp(s32, s32);

/* Runs the movie mode: plays the current movie (loading its subtitle file first, probably), then
   chains on to the next one from the intro sequence or the movie queue until none is left, and
   pops the game mode. A queued entry of kind 1 pushes game mode 2 instead. */
void mp_movie_mode_update(void) {
    u8 read_mode[16];
    s32 next_id;
    s32 next_kind;
    s32 buffer_a;
    s32 buffer_b;
    s32 play_result;
    s32 done;
    s32 disc_index;
    s32 subtitle_buffer;
    s32 *queue;

    if (movie_sector_size_mp == 0) {
        popup_queue_flush((u8 *)movie_queue_mp);
        game_mode_pop_mp(0, 0);
        return;
    }
    buffer_a = memory_slots_mp[3];
    buffer_b = memory_slots_mp[5];
    subtitle_buffer = buffer_b + 0xF8000;
    packet_wait_flags(1);
    vram_alloc_next_mp = texture_allocation_base_mp;
    hud_gauges_start();
    display_list_send();
    packet_wait_flags(1);
    mp_flush_cache(0);
    sound_stop_all_mp();
    stream_reset_mp();
    sound_disc_sync(0);
    while (mp_memcard_block.a15C >= 3 || mp_memcard_block.a164 >= 0) {
        memcard_l39_update();
    }
    next_kind = -1;
    done = next_id = 0;
    do {
        if (movie_toc_entry_mp != 0 && *(s32 *)movie_toc_entry_mp != 0) {
            read_mode[0] = 100;
            read_mode[2] = 0;
            read_mode[1] = disc_read_mode_mp;
            sound_disc_sync(0);
            sound_disc_read(*(s32 *)movie_toc_entry_mp + mp_disc_directory.base, 0x10, subtitle_buffer, read_mode);
            sound_disc_sync(0);
            scene_player_mp.w4C = subtitle_buffer;
        } else {
            scene_player_mp.w4C = 0;
        }
        scene_player_mp.w34 = 0;
        init_movie_buffers(buffer_a, display_list_size_limit_mp << 1, buffer_b, 0xF8000);
        play_result = movie_play(movie_sector_mp, movie_sector_size_mp, movie_buffer_alloc, movie_audio_channel_mp, D_L39_0024CAC0);
        queue = movie_queue_mp;
        if ((play_result ^ 1) == 0) {
            ((u8 *)queue)[0x64] = 1;
        }
        if (play_result != 0) {
            if (!(movie_playback_flags_mp & 0x40)) {
                ((u8 *)queue)[0x64] = 1;
                popup_queue_flush((u8 *)queue);
            }
        }
        /* A nonzero first word is the step of a chain of movies played one after another;
           otherwise the next one comes from the queue. */
        if (movie_queue_mp[0] != 0) {
            movie_queue_mp[0] = movie_queue_mp[0] + 1;
            if (movie_queue_mp[0] + mp_player_settings[0xAD] >= 4) {
                movie_queue_mp[0] = 1;
            }
            if (movie_queue_mp[0] == 2) {
                movie_playback_flags_mp = 0;
                if (mp_player_settings[0xAD] != 0) {
                    D_L39_0024CAC0 = 0;
                    disc_index = movie_table_index(0x1D);
                } else {
                    D_L39_0024CAC0 = 1;
                    disc_index = movie_table_index(0x1F);
                }
            } else if (movie_queue_mp[0] == 3) {
                D_L39_0024CAC0 = 1;
                movie_playback_flags_mp = 0;
                disc_index = movie_table_index(0x1E);
            } else {
                D_L39_0024CAC0 = 0;
                movie_playback_flags_mp = 1;
                disc_index = movie_table_index(0);
            }
            movie_toc_entry_mp = (s32)&mp_disc_directory.files[disc_index * 2];
            movie_sector_mp = mp_disc_directory.files[disc_index * 2 + 1].sector + mp_disc_directory.base;
            movie_sector_size_mp = mp_disc_directory.files[disc_index * 2 + 1].size;
        } else if (movie_queue_mp[0x18] == 0) {
            done = 1;
        } else {
            popup_queue_pop((u8 *)movie_queue_mp, &next_id, &next_kind);
            if (next_kind == 0) {
                D_L39_0024CAC0 = next_id == 0x1F;
                disc_index = movie_table_index(next_id);
                movie_toc_entry_mp = (s32)&mp_disc_directory.files[disc_index * 2];
                movie_sector_mp = mp_disc_directory.files[disc_index * 2 + 1].sector + mp_disc_directory.base;
                movie_sector_size_mp = mp_disc_directory.files[disc_index * 2 + 1].size;
            } else if (next_kind == 1) {
                done = 1;
            }
        }
    } while (!done);
    sound_disc_sync(0);
    sce_gs_sync_v_callback(mp_game_vsync_callback);
    sce_gs_sync_path(0, 0);
    instance_draw_state_reset();
    texture_table_mp[4] = 0;
    packet_buffers_reset();
    if (play_result == 0 && next_kind == 1) {
        game_mode_push_mp(2, 2, next_id, 0, 0);
    } else {
        game_mode_pop_mp(0, 0);
    }
}
/* localdecomp:end func_L39_005FB960 */

/* localdecomp:start func_L39_005FBDA0 */
void level_request_mp(s32, s32);
extern s32 mp_first_level_save_enabled[];
extern s16 D_001FC368[];
extern s32 movie_playback_flags_mp_sda;

/* from rac4-decomp's func_004E5550 */
/* Sets the first-level save flags and requests a change to level 1. */
void mp_l39_request_first_level(void) {
    D_001FC368[0] = (mp_first_level_save_enabled[0] = 1);
    movie_playback_flags_mp_sda = 1;
    level_request_mp(1, 1);
}
/* localdecomp:end func_L39_005FBDA0 */

/* localdecomp:start func_L39_005FBDD8 */
extern s32 D_L39_0024BA08;
extern s32 D_L39_0024BA10;
extern s32 D_L39_0024BA14;
extern s32 D_L39_0024BA0C;
extern s32 D_L39_0024BA38;
extern s32 D_L39_0024BA60;
/* Clears six global flags; the drawing code tests at least two of them, so they are probably
   per-frame draw requests. */
void draw_requests_clear_mp(void) {
    D_L39_0024BA08 = 0;
    D_L39_0024BA10 = 0;
    D_L39_0024BA14 = 0;
    D_L39_0024BA0C = 0;
    D_L39_0024BA38 = 0;
    D_L39_0024BA60 = 0;
}
/* localdecomp:end func_L39_005FBDD8 */

/* localdecomp:start func_L39_005FBE08 */
typedef struct FrameCounterPad {
    u8 pad00[0x100];
    f32 f100;
    f32 f104;
    f32 f108;
    f32 f10C;
    u8 pad110[0x90];
    s32 i1A0;
} FrameCounterPad;

extern FrameCounterPad *mp_active_pad;
extern s32 D_001D9718_sda;
__asm__(".extern D_001D9718_sda, 4");
extern s32 frame_count_mp;
extern s32 level_frame_counter_mp;
extern s32 level_frame_counter_mp_sda;
__asm__(".extern D_001D4C78_sda, 4");
extern s32 play_time_counting_enabled_mp;
extern s32 D_001D5BCC_sda;
__asm__(".extern D_001D5BCC_sda, 4");
extern s32 level_play_time_frames[];
extern s32 D_L39_0024C018;
extern s32 D_L39_00243260;

/* Per-frame counters: counts frames with no pad input, advances the frame counter and adds to
   the current play-time slot while the pad has not been idle for 750 frames. */
void mp_frame_counters_update(void) {
    FrameCounterPad *pad = mp_active_pad;

    if (pad->i1A0 != 0 || pad->f108 != 0.0f || pad->f10C != 0.0f || pad->f100 != 0.0f || pad->f104 != 0.0f) {
        D_001D9718_sda = 0;
    } else {
        D_001D9718_sda = D_001D9718_sda + 1;
    }
    frame_count_mp = frame_count_mp + 1;
    level_frame_counter_mp_sda = level_frame_counter_mp + 1;
    if (play_time_counting_enabled_mp != 0 && D_001D9718_sda < 0x2EE) {
        level_play_time_frames[D_001D5BCC_sda]++;
    }
    if (D_L39_0024C018 != level_frame_counter_mp - 1) {
        D_L39_00243260 = -1;
    }
}
/* localdecomp:end func_L39_005FBE08 */
