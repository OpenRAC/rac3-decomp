#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/fade_to_black.h"

/* localdecomp:start func_L39_0058A5D0 */
__asm__(".extern D_L39_0024B9C8_b, 4");
__asm__(".extern D_L39_0024CAD0_b, 4");
extern s32 mp_menu_frame_count;
extern s32 mp_menu_frame_count_b;
extern u32 *draw_chain_next_mp;
extern u32 *draw_chain_next_mp_b;
extern u8 mp_fade_packet[];
extern void packet_wait_flags(s32);
extern s32 mp_sce_gs_sync_v(s32);
extern void packet_buffers_reset(void);
extern void packet_buffer_swap(void);
extern void gfx_put_draw_env_mp(void);
extern void queue_clear_packet(s32);
extern void gfx_queue_second_draw_env(void);
extern void packet_set_gs_register(s32, unsigned long);
extern void display_list_send(void);

/* Fades the screen to black over the given number of frames, drawing and presenting each one,
   and leaves the next frame started. */
void fade_to_black_mp(s32 frame_count) {
    s32 i;
    s32 alpha_complement;

    packet_wait_flags(1);
    i = frame_count - 1;
    mp_sce_gs_sync_v(0);
    mp_menu_frame_count_b = mp_menu_frame_count + 1;
    packet_buffers_reset();

    while (i >= 0) {
        gfx_put_draw_env_mp();
        queue_clear_packet(1);
        gfx_queue_second_draw_env();
        packet_set_gs_register(0x42, 0x8000000044UL);
        alpha_complement = (i << 7) / (i + 1);
        i--;
        packet_set_gs_register(1, (long)(0x80 - alpha_complement) << 24);

        draw_chain_next_mp[0] = 0x30000014;
        draw_chain_next_mp[1] = (u32)mp_fade_packet;
        draw_chain_next_mp[2] = 0;
        draw_chain_next_mp[3] = 0x50000014;
        draw_chain_next_mp_b = draw_chain_next_mp + 4;

        packet_wait_flags(1);
        mp_sce_gs_sync_v(0);
        mp_menu_frame_count_b = mp_menu_frame_count + 1;
        display_list_send();
        packet_buffer_swap();
    }

    packet_wait_flags(1);
    mp_sce_gs_sync_v(0);
    mp_menu_frame_count_b = mp_menu_frame_count + 1;
    packet_buffers_reset();
    gfx_put_draw_env_mp();
    queue_clear_packet(1);
}
/* localdecomp:end func_L39_0058A5D0 */

/* localdecomp:start func_L39_0058A750 */
extern s32 movie_playback_flags_mp;
extern s32 cutscene_scene_time_mp[];
extern s32 font_index_mp;
extern u8 mp_default_full_height[];
extern f32 fast_cos(f32);
extern s32 colour_lerp(f32, s32, s32);
extern void font_select(s32);
extern s32 text_get(s32);
extern void font_draw_string(long, f32, s32, f32, s32, f32, f32, s32, s32, unsigned long, f32, f32);

/* When `movie_playback_flags_mp` is 1, draws text 0x244 right-aligned near the top, its color pulsing
   between two shades every 100 frames of scene time. Probably the prompt to skip a cutscene. */
void cutscene_prompt_draw_mp(void) {
    s32 color;
    f32 y;
    f32 phase;
    s32 saved_font;

    if (movie_playback_flags_mp == 1) {
        /* col holds the text's y position until the color is computed. */
        color = 0x5A;
        phase = (f32)(cutscene_scene_time_mp[0] % 100) / 50.0f - 1.0f;
        if (mp_default_full_height[0] != 0) {
            color = 0x30;
        }
        if (phase < -1.0f) phase = -1.0f;
        if (phase > 1.0f) phase = 1.0f;
        y = (f32)color;
        color = colour_lerp((fast_cos(phase * 3.14159274f) + 1.0f) * 0.5f, 0x7FE0E0E0, 0x5F66CCFF);
        saved_font = font_index_mp;
        font_select(0);
        font_draw_string(color, 480.0f, text_get(0x244), y, -1, 1.0f, 1.0f, 2, 1, 0x80000000, 1.0f, 1.0f);
        font_select(saved_font);
    }
}
/* localdecomp:end func_L39_0058A750 */

/* localdecomp:start func_L39_0058A8B0 */
typedef struct { s16 start, end, text[7]; } SubtitleRecord;
typedef struct { u8 pad[0x34]; s32 scene_time; u8 pad38[0x14]; u8 *subtitles; } SubtitleScene;
extern SubtitleScene scene_player_mp;
extern u8 mp_player_settings[];
typedef struct { s32 w, h; } SubtitleScreenSize;
extern SubtitleScreenSize screen_width_l39;
extern void font1_draw_centered(s32, s32, unsigned long, u8 *, s32);
extern void font1_draw_string(s32, s32, s32, u8 *, s32);
extern void font_set_window_forward(u16 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void font1_text_box_draw(u16 *, unsigned long, u8 *, s32);
extern u32 mp_strlen(u8 *);
extern void draw_rounded_box(s32, s32, s32, s32, s32, s32);

/* Draws the scene's subtitle for the current time in the player's language. Strings starting
   with '*' show even with subtitles off; '**' strings go at the top or bottom corner. Plain
   subtitles are centered with a backing box, and all of them fade in and out. */
void subtitles_draw_mp(void) {
    SubtitleRecord *records_end;
    SubtitleRecord *record;
    s32 language_slot;
    s32 line_y;
    s32 time, start_time, end_time;

    if (!scene_player_mp.subtitles) return;
    language_slot = 0;
    if (mp_player_settings[0xB7] == 5) language_slot = mp_player_settings[0xB7] - 2;
    else if (mp_player_settings[0xB7] == 4) language_slot = mp_player_settings[0xB7];
    else if (mp_player_settings[0xB7] >= 2 && mp_player_settings[0xB7] < 6) language_slot = mp_player_settings[0xB7] - 1;

    records_end = (SubtitleRecord *)(scene_player_mp.subtitles + ((SubtitleRecord *)scene_player_mp.subtitles)->text[0]);
    record = (SubtitleRecord *)scene_player_mp.subtitles;
    line_y = 0xD0;
    for (; record < records_end; record++) {
        time = scene_player_mp.scene_time;
        start_time = (record->start * 5 + 2) / 6;
        if (time < start_time) continue;
        end_time = (record->end * 5 + 2) / 6;
        if (end_time < time) continue;
        if (!mp_player_settings[6] && scene_player_mp.subtitles[record->text[language_slot]] != '*') continue;
        if (scene_player_mp.subtitles[record->text[language_slot]] == '*') {
            s32 y = 0x40;
            s32 alpha = 0xB0000000;
            s32 now;
            if (scene_player_mp.subtitles[record->text[language_slot] + 1] != '*') y = screen_width_l39.h - 0xC8;
            else if (mp_player_settings[0xAD]) y = 0x18;
            now = scene_player_mp.scene_time;
            if ((record->end * 5 + 2) / 6 - now < 0x12)
                alpha = (s32)((record->end * 5 + 2) / 6 - (long)(now - 1)) << 27;
            else if (now - (record->start * 5 + 2) / 6 < 0x12)
                alpha = (s32)(now - (long)((record->start * 5 + 2) / 6 - 1)) << 27;
            if ((scene_player_mp.subtitles + record->text[language_slot])[1] != '*') {
                font1_draw_centered(0x100, line_y, alpha | 0xE0E0E0, (scene_player_mp.subtitles + record->text[language_slot]) + 1, -1);
                line_y += 0x14;
            } else {
                font1_draw_string(0x20, y, alpha | 0xE0E0E0, (scene_player_mp.subtitles + record->text[language_slot]) + 2, -1);
            }
        } else {
            u16 window[16];
            s32 fade = 0x80;
            s32 c, color, half_height, box_half_width, half_width, text_y;
            s32 display_height = screen_width_l39.h;
            text_y = mp_player_settings[0xAD] ? display_height - 0x36 : display_height - 0x64;
            if (end_time - time < 8) fade = (s32)(end_time - (long)(time - 1)) << 4;
            else if (time - start_time < 8) fade = (s32)(time - (long)(start_time - 1)) << 4;
            font_set_window_forward(window, 0xC8, 0x1A4, 0x28, 0x1D8, 0x100,
                          text_y, 0x12, 7);
            color = fade + (fade >> 1);
            color = color | (color << 8) | (color << 16) | (fade << 24);
            font1_text_box_draw(window, color, scene_player_mp.subtitles + record->text[language_slot], -1);
            window[5] -= 4;
            half_height = ((s16)window[7] >> 1) + 5;
            half_width = (s16)window[6] >> 1;
            box_half_width = half_width + 10;
            if ((s16)window[5] + half_height > screen_width_l39.h - 0x14)
                window[5] = screen_width_l39.h - (((s16)window[7] >> 1) + 0x19);
            window[9] &= ~4;
            if (mp_strlen(scene_player_mp.subtitles + record->text[language_slot]) < 0x96) {
                draw_rounded_box((s16)window[5] - half_height, (s16)window[5] + half_height, 0x100 - box_half_width, 0x100 + box_half_width,
                              (fade >> 1) + (fade >> 2), 0x40404);
                font1_text_box_draw(window, color, scene_player_mp.subtitles + record->text[language_slot], -1);
            }
            return;
        }
    }
}
/* localdecomp:end func_L39_0058A8B0 */

/* localdecomp:start func_L39_0058ACE0 */
typedef int u128_t __attribute__((mode(TI)));
__asm__(".extern D_L39_0024B9E0_0058ACE0, 4");
extern s32 letterbox_height_mp_0058ACE0;
__asm__(".extern D_L39_0024CAD0_0058ACE0, 4");
extern u32 *draw_chain_next_mp_0058ACE0;
/* Retail stores the packet pointer back with lui; this file's `draw_chain_next_mp_b` is $gp-small. */
extern u32 *draw_chain_next_mp_0058ACE0_b;
extern s32 letterbox_active_mp;
extern s32 letterbox_height_mp;
extern s32 letterbox_height_mp_b;
extern u8 mp_default_full_height_short __attribute__((section(".data")));
extern u128_t letterbox_state_giftag;
extern u128_t letterbox_vertex_giftag;
extern s32 screen_left_fixed;
extern s32 screen_top_fixed;
extern s32 letterbox_right_x;
extern s32 letterbox_bottom_y;

/* Slides the letterbox bars in while `letterbox_active_mp` is set and out again afterwards, then draws
   the top and bottom bars at their current height. Nothing is drawn with the full-height
   setting. */
void letterbox_bars_draw_mp(void) {
    s32 bar_height;
    u32 *tmp;
    u32 *p;
    long *tmp2;
    long *packet_words;
    long *n;
    long *packet_longs;
    if (letterbox_active_mp != 0) {
        if (letterbox_height_mp_0058ACE0 < 0x34) {
            letterbox_height_mp_0058ACE0++;
        }
    } else {
        if (letterbox_height_mp == 0) return;
        letterbox_height_mp_b = letterbox_height_mp - 1;
    }
    bar_height = letterbox_height_mp;
    if (bar_height == 0) return;
    if (mp_default_full_height_short != 0) return;
    draw_chain_next_mp_0058ACE0[0] = 0x10000007;
    draw_chain_next_mp[1] = 0;
    draw_chain_next_mp[2] = 0;
    draw_chain_next_mp[3] = 0x50000007;
    p = draw_chain_next_mp;
    draw_chain_next_mp_0058ACE0_b = p + 4;
    *(u128_t *)(p + 4) = letterbox_state_giftag;
    *(short *)draw_chain_next_mp = -0x7FFF;
    packet_longs = (long *)draw_chain_next_mp;
    tmp2 = packet_longs + 2;
    n = tmp2;
    draw_chain_next_mp_0058ACE0_b = (u32 *)n;
    packet_longs[2] = 0x104;
    n[1] = 0x80000000L;
    tmp = draw_chain_next_mp;
    p = tmp;
    draw_chain_next_mp_0058ACE0_b = p + 4;
    *(u128_t *)(p + 4) = letterbox_vertex_giftag;
    *(short *)draw_chain_next_mp = -0x7FF8;
    packet_words = (long *)draw_chain_next_mp;
    n = packet_words + 2;
    draw_chain_next_mp_0058ACE0_b = (u32 *)n;
    packet_words[2] = (long)screen_left_fixed | ((long)screen_top_fixed << 16) | 0xFFFFF300000000L;
    n[1] = (long)screen_left_fixed | ((long)(screen_top_fixed + (bar_height << 4)) << 16) | 0xFFFFF300000000L;
    n[2] = (long)letterbox_right_x | ((long)screen_top_fixed << 16) | 0xFFFFF300000000L;
    n[3] = (long)letterbox_right_x | ((long)(screen_top_fixed + (bar_height << 4)) << 16) | 0xFFFFF300000000L;
    n[4] = (long)letterbox_right_x | ((long)letterbox_bottom_y << 16) | 0xFFFFF300000000L;
    n[5] = (long)letterbox_right_x | ((long)(letterbox_bottom_y - (bar_height << 4)) << 16) | 0xFFFFF300000000L;
    n[6] = (long)screen_left_fixed | ((long)letterbox_bottom_y << 16) | 0xFFFFF300000000L;
    n[7] = (long)screen_left_fixed | ((long)(letterbox_bottom_y - (bar_height << 4)) << 16) | 0xFFFFF300000000L;
    draw_chain_next_mp_0058ACE0_b = draw_chain_next_mp + 0x10;
}
/* localdecomp:end func_L39_0058ACE0 */
