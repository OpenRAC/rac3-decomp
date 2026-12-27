#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/info_slideshow_update_mp.h"
#include "structs/pad.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L39_00584698 */


extern struct InfoSlideshowStateMp info_slideshow_state_mp;
extern InfoSlideshowUpdateDiscToc disc_toc_mp;
extern struct Pad *mp_active_pad;
__asm__(".extern D_L39_00241164, 16");
extern s32 card_dialog_flags_mp;
__asm__(".extern D_L39_002403FC, 16");
extern s32 screen_width_l39;
__asm__(".extern D_L39_00240300, 16");
extern s16 disc_read_state_mp[];
extern s32 info_slideshow_page_count_mp[];
extern u8 movie_queue_mp[];
extern f32 screen_fade_mp;
extern u8 mp_menu_language_index[];
extern u32 D_001A4B6C[];
extern u8 D_001D6D84_sda;
__asm__(".extern D_001D6D84_sda, 1");

extern s32 game_mode_push_mp(int, int, int, int, int);
extern void text_screen_set_page(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 game_mode_stacked(void);
extern s32 disc_read_start_mp(s32, s32, s32);
extern void text_screen_fix_table(void);
extern s32 timer_tick(void *);
extern f32 approach_float(f32 *, f32, f32);
extern s32 miniturret_list_pick_nearest(void);
extern void text_screen_next(void);
extern s32 game_mode_pop_mp(s32, s32);
extern s32 popup_queue_push(void *, s32);
extern s32 popup_queue_show_next_mp(void *);
extern s32 game_mode_in_cutscene(void);
extern void sound_update_mp(void);

/* Runs one frame of a slideshow of 17 text pages over 13 pictures, a state machine in
   `info_slideshow_state_mp`: loads the current language's text, then keeps loading the next picture into
   the spare buffer while the pages play. Certain pad buttons end it. Probably the help or
   attract screens. */
void info_slideshow_update_mp(void) {
    s32 page_count;
    D_001D6D84_sda = 0;
    if (card_dialog_flags_mp & 1) {
        D_001D6D84_sda = 1;
        game_mode_push_mp(4, 1, 1, 0, 0);
        return;
    }
    if (info_slideshow_state_mp.state >= 1 && info_slideshow_state_mp.state <= 4) {
        if (*(unsigned long *)&mp_active_pad->held & 0xF000000000UL) {
            info_slideshow_state_mp.state = 5;
        }
    }
    switch (info_slideshow_state_mp.state) {
    case 0:
        if (disc_read_state_mp[0] == 0) {
            page_count = 0;
            text_screen_set_page(0x1FDC, 0x1FDD, 0x2056, 1, 0x28, 0x50, 1, 0xA, 0x20, 0, page_count++);
            text_screen_set_page(0x20B9, 0x20BA, 0x20BB, 2, 0x28, 0x50, 0, 2, 0x82, 2, page_count++);
            text_screen_set_page(0x2090, 0x2091, 0x2096, 3, 0x28, 0x50, 0, 6, 0x38, 6, page_count++);
            text_screen_set_page(0x2097, 0x2098, 0x2099, 4, 0x28, 0x50, 0, 2, 0x50, 2, page_count++);
            text_screen_set_page(0x209A, 0x209B, 0x20A4, 5, 0x28, 0x50, 0, 0xA, 0x20, 0xA, page_count++);
            text_screen_set_page(0x2090, 0x20A5, 0x20B4, 6, 0x28, 0x50, 0, 2, 0xA0, 6, page_count++);
            text_screen_set_page(0x20B5, 0x20B6, 0x20B8, 7, 0x28, 0x50, 0, 2, 0xA0, 6, page_count++);
            text_screen_set_page(0x20C2, 0x20C3, 0x20D0, 8, 0x28, 0x50, 0, 2, 0x96, 5, page_count++);
            text_screen_set_page(0x20BC, 0x20BD, 0x20C1, 9, 0x28, 0x50, 0, 5, 0x38, 5, page_count++);
            text_screen_set_page(0, 0x208B, 0x208B, 0xA, 0, 0xA0, 0, 1, 0x64, 1, page_count++);
            text_screen_set_page(0, 0x20E8, 0x20E8, 0xB, 0, 0xA0, 0, 1, 0x64, 1, page_count++);
            text_screen_set_page(0, 0x208A, 0x208A, 0xC, 0, 0xA0, 0, 1, 0x64, 1, page_count++);
            text_screen_set_page(0, 0x20D2, 0x20D2, 0xD, 0, 0xA0, 0, 1, 0x64, 1, page_count++);
            text_screen_set_page(0, 0x20D4, 0x20D4, 0xE, 0, 0x50, 0, 1, 0xC8, 6, page_count++);
            text_screen_set_page(0x20D5, 0x20D6, 0x20E5, 0xF, 0x28, 0x50, 0, 5, 0x38, 5, page_count++);
            text_screen_set_page(0x20D5, 0x20E6, 0x20E7, 0x10, 0x28, 0x50, 0, 2, 0x96, 9, page_count++);
            text_screen_set_page(0, 0x20E9, 0x20E9, 0x11, 0, 0x50, 0, 1, 0xC8, 6, page_count++);
            info_slideshow_state_mp.image_index = 0;
            info_slideshow_page_count_mp[0] = page_count;
            info_slideshow_state_mp.image_buffer = 0;
            info_slideshow_state_mp.image_ready = 0;
            if (game_mode_stacked() == 3) {
                info_slideshow_state_mp.timer = 0;
            } else {
                info_slideshow_state_mp.timer = 100;
            }
            info_slideshow_state_mp.page = -1;
            info_slideshow_state_mp.unk_24 = -1;
            info_slideshow_state_mp.unk_370 = 8;
            info_slideshow_state_mp.unk_374 = 0x17F;
            info_slideshow_state_mp.slide = (f32)screen_width_l39 * 2.2f * 1.2f;
            info_slideshow_state_mp.unk_37C = 0.1305483f;
            info_slideshow_state_mp.unk_380 = 5;
            info_slideshow_state_mp.unk_384 = 0.03f;
            info_slideshow_state_mp.style = 0x12;
            disc_read_start_mp(info_slideshow_state_mp.z,
                              disc_toc_mp.t0[mp_menu_language_index[0]].a + disc_toc_mp.base,
                              disc_toc_mp.t0[mp_menu_language_index[0]].b);
            info_slideshow_state_mp.state = 1;
        }
        break;
    case 1:
        if (disc_read_state_mp[0] == 0) {
            text_screen_fix_table();
            info_slideshow_state_mp.state = 2;
        }
        break;
    case 2:
        disc_read_start_mp(info_slideshow_state_mp.w[info_slideshow_state_mp.image_buffer],
                          disc_toc_mp.t1[info_slideshow_state_mp.image_index].a + disc_toc_mp.base,
                          disc_toc_mp.t1[info_slideshow_state_mp.image_index].b);
        info_slideshow_state_mp.state = 3;
        break;
    case 3:
        if (disc_read_state_mp[0] == 0) {
            if (timer_tick(&info_slideshow_state_mp.timer)) {
                info_slideshow_state_mp.image_ready = 1;
                info_slideshow_state_mp.image_buffer ^= 1;
                info_slideshow_state_mp.image_index++;
                if (info_slideshow_state_mp.image_index >= 0xD) {
                    info_slideshow_state_mp.image_index -= 0xD;
                }
                disc_read_start_mp(info_slideshow_state_mp.w[info_slideshow_state_mp.image_buffer],
                                  disc_toc_mp.t1[info_slideshow_state_mp.image_index].a + disc_toc_mp.base,
                                  disc_toc_mp.t1[info_slideshow_state_mp.image_index].b);
                info_slideshow_state_mp.state = 4;
            }
        }
        break;
    case 4:
        approach_float(&screen_fade_mp, 0.0f, 0.080000006f);
        if (miniturret_list_pick_nearest()) {
            text_screen_next();
            if (info_slideshow_state_mp.state != 5) {
                info_slideshow_state_mp.frame_count++;
                if (info_slideshow_state_mp.frame_count >= 5) {
                    info_slideshow_state_mp.frame_count = 0;
                    info_slideshow_state_mp.state = 3;
                }
            }
        }
        break;
    case 5:
        if (game_mode_stacked() == 3) {
            game_mode_pop_mp(0, 0);
            info_slideshow_state_mp.state = 0;
        } else if (popup_queue_push(movie_queue_mp, 0x1C)) {
            popup_queue_show_next_mp(movie_queue_mp);
            info_slideshow_state_mp.state = 6;
        }
        break;
    case 6:
        if (D_001A4B6C[0] & 0x10000000) {
            if (game_mode_in_cutscene() == 0) {
                game_mode_push_mp(3, 1, 7, 0, 0);
                info_slideshow_state_mp.state = 0;
            }
        }
        break;
    }
    sound_update_mp();
}
/* localdecomp:end func_L39_00584698 */

/* localdecomp:start func_L39_00584E70 */
extern struct InfoSlideshowPagesMp info_slideshow_pages_mp[];
extern s32 mp_draw_frame_base[];
extern s32 mp_unlock_scan_second_format_3;
__asm__(".extern D_001D6D80_sda, 4");
extern void texture_paging_begin_mp(s32);
extern void display_list_add_image_upload(s32, s32, s32, s32);
extern void text_screen_draw_title(void);
extern void text_screen_draw_fading_line(s32, f32);
extern void text_screen_draw_sliding_line(s32, f32);
extern void dma_close_draw_section(void);
extern void screen_fill_rgba_mp(s32, s32, s32, s32);
/* Draws the slideshow: once a picture is ready it copies it to the frame, draws the page title
   and then the lines, fading them in and out together (style 0) or sliding them through one
   after another (styles 1 and 2). The fade to black is drawn on top. */
void info_slideshow_draw_mp(void) {
    s32 i;
    s32 timer;
    s32 next_line;
    s32 line;
    s32 fade_frames;
    f32 opacity;
    if (info_slideshow_state_mp.image_ready != 0) {
        texture_paging_begin_mp(0);
        display_list_add_image_upload(info_slideshow_state_mp.w[(s16)(info_slideshow_state_mp.image_buffer ^ 1)] + 0x10, mp_draw_frame_base[0], 0x200, 0x1A0);
        text_screen_draw_title();
        switch (info_slideshow_pages_mp[info_slideshow_state_mp.page].type) {
        case 0:
            for (i = 0; i < info_slideshow_pages_mp[info_slideshow_state_mp.page].count; i++) {
                fade_frames = (mp_unlock_scan_second_format_3 * 5 + 2) / 6;
                timer = info_slideshow_state_mp.timer;
                if (timer < fade_frames) {
                    opacity = (f32)timer / (f32)fade_frames;
                } else if (info_slideshow_pages_mp[info_slideshow_state_mp.page].duration - fade_frames < timer) {
                    opacity = (f32)(info_slideshow_pages_mp[info_slideshow_state_mp.page].duration - timer) / (f32)fade_frames;
                } else {
                    opacity = 1.0f;
                }
                text_screen_draw_fading_line(i, opacity);
            }
            break;
        case 1:
        case 2:
            line = 0;
            while (line < info_slideshow_pages_mp[info_slideshow_state_mp.page].count) {
                next_line = line + 1;
                text_screen_draw_sliding_line(line, 1.0f - ((f32)info_slideshow_state_mp.timer - (f32)(info_slideshow_pages_mp[info_slideshow_state_mp.page].count - next_line) * (f32)info_slideshow_state_mp.unk_370) / (f32)info_slideshow_state_mp.unk_374);
                line = next_line;
            }
            break;
        }
        dma_close_draw_section();
    }
    screen_fill_rgba_mp(0, 0, 0, (s32)(screen_fade_mp * 128.0f));
}
/* localdecomp:end func_L39_00584E70 */
