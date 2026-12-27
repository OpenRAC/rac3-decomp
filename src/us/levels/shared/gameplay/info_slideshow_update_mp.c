#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/pad.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L39_005836F0 */


extern struct InfoSlideshowStateMp info_slideshow_state_mp_us;
extern InfoSlideshowUpdateDiscToc mp_disc_directory_level_us;
extern struct Pad *mp_active_pad_us;
__asm__(".extern D_L39_002412E4, 16");
extern s32 card_dialog_flags_mp_us;
__asm__(".extern D_L39_0024057C, 16");
extern s32 D_L39_00240480;
__asm__(".extern D_L39_00240480, 16");
extern s16 D_L39_002257E4[];
extern s32 info_slideshow_page_count_mp_us[];
extern u8 movie_queue_mp_us[];
extern f32 screen_fade_mp_us;
extern u8 mp_menu_language_index_us[];
extern u32 D_001A4CEC[];
extern u8 D_001D6D84_sda_005836F0;
__asm__(".extern D_001D6D84_sda_005836F0, 1");

extern s32 game_mode_push_mp(int, int, int, int, int);
extern void text_screen_set_page_us(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 game_mode_stacked(void);
extern s32 disc_read_start_mp_us(s32, s32, s32);
extern void text_screen_fix_table(void);
extern s32 timer_tick_us(void *);
extern f32 approach_float_us(f32 *, f32, f32);
extern s32 miniturret_list_pick_nearest(void);
extern void text_screen_next(void);
extern s32 game_mode_pop_mp(s32, s32);
extern s32 popup_queue_push_us(void *, s32);
extern s32 popup_queue_show_next_mp(void *);
extern s32 game_mode_in_cutscene(void);
extern void sound_update_mp_us(void);

/* Runs one frame of a slideshow of 17 text pages over 13 pictures, a state machine in
   `info_slideshow_state_mp`: loads the current language's text, then keeps loading the next
   picture into the spare buffer while the pages play. Certain pad buttons end it. Probably the
   help or attract screens. */
void info_slideshow_update_mp_us(void) {
    s32 n;
    D_001D6D84_sda_005836F0 = 0;
    if (card_dialog_flags_mp_us & 1) {
        D_001D6D84_sda_005836F0 = 1;
        game_mode_push_mp(4, 1, 1, 0, 0);
        return;
    }
    if (info_slideshow_state_mp_us.state >= 1 && info_slideshow_state_mp_us.state <= 4) {
        if (*(unsigned long *)&mp_active_pad_us->held & 0xF000000000UL) {
            info_slideshow_state_mp_us.state = 5;
        }
    }
    switch (info_slideshow_state_mp_us.state) {
    case 0:
        if (D_L39_002257E4[0] == 0) {
            n = 0;
            text_screen_set_page_us(0x1EC1, 0x1EC2, 0x1F3B, 0x1, 0x28, 0x50, 0x1, 0xA, 0x20, 0, n++);
            text_screen_set_page_us(0x1F9E, 0x1F9F, 0x1FA0, 0x2, 0x28, 0x50, 0, 0x2, 0x82, 0x2, n++);
            text_screen_set_page_us(0, 0x1F3C, 0x1F3C, 0x3, 0, 0xA0, 0, 0x1, 0x64, 0x1, n++);
            text_screen_set_page_us(0x1F3D, 0x1F3E, 0x1F41, 0x4, 0x28, 0x50, 0, 0x4, 0x50, 0x5, n++);
            text_screen_set_page_us(0x1F42, 0x1F43, 0x1F45, 0x5, 0x28, 0x50, 0, 0x3, 0x68, 0x4, n++);
            text_screen_set_page_us(0x1F42, 0x1F46, 0x1F46, 0x6, 0x28, 0x50, 0, 0x1, 0xC8, 0x5, n++);
            text_screen_set_page_us(0x1F47, 0x1F48, 0x1F49, 0x7, 0x28, 0x50, 0, 0x2, 0x54, 0x2, n++);
            text_screen_set_page_us(0x1F4A, 0x1F4B, 0x1F4F, 0x8, 0x28, 0x50, 0, 0x2, 0xA0, 0x1, n++);
            text_screen_set_page_us(0x1F50, 0x1F51, 0x1F55, 0x9, 0x28, 0x50, 0, 0x5, 0x40, 0x6, n++);
            text_screen_set_page_us(0x1F50, 0x1F56, 0x1F57, 0xA, 0x28, 0x50, 0, 0x2, 0xA0, 0x6, n++);
            text_screen_set_page_us(0x1F50, 0x1F58, 0x1F5A, 0xB, 0x28, 0x50, 0, 0x1, 0x12C, 0xA, n++);
            text_screen_set_page_us(0x1F5B, 0x1F5C, 0x1F60, 0xC, 0x28, 0x50, 0, 0x5, 0x38, 0x6, n++);
            text_screen_set_page_us(0x1F5B, 0x1F61, 0x1F61, 0xD, 0x28, 0x50, 0, 0x1, 0xC8, 0x9, n++);
            text_screen_set_page_us(0x1F5B, 0x1F62, 0x1F65, 0xE, 0x28, 0x50, 0, 0x4, 0x38, 0x4, n++);
            text_screen_set_page_us(0x1F5B, 0x1F66, 0x1F66, 0xF, 0x28, 0x50, 0, 0x1, 0xC8, 0x6, n++);
            text_screen_set_page_us(0x1F5B, 0x1F67, 0x1F69, 0x10, 0x28, 0x50, 0, 0x3, 0x54, 0x3, n++);
            text_screen_set_page_us(0x1F5B, 0x1F6A, 0x1F6A, 0x11, 0x28, 0x50, 0, 0x1, 0xC8, 0x4, n++);
            text_screen_set_page_us(0x1F5B, 0x1F6B, 0x1F6E, 0x12, 0x28, 0x50, 0, 0x4, 0x38, 0x4, n++);
            text_screen_set_page_us(0x1FA7, 0x1FA8, 0x1FB5, 0x13, 0x28, 0x50, 0, 0x2, 0x96, 0x5, n++);
            text_screen_set_page_us(0x1FA1, 0x1FA2, 0x1FA6, 0x14, 0x28, 0x50, 0, 0x5, 0x38, 0x5, n++);
            text_screen_set_page_us(0, 0x1F70, 0x1F70, 0x15, 0, 0xA0, 0, 0x1, 0x64, 0x1, n++);
            text_screen_set_page_us(0, 0x1FCC, 0x1FCC, 0x16, 0, 0xA0, 0, 0x1, 0x64, 0x1, n++);
            text_screen_set_page_us(0, 0x1F6F, 0x1F6F, 0x17, 0, 0xA0, 0, 0x1, 0x64, 0x1, n++);
            text_screen_set_page_us(0, 0x1FB6, 0x1FB6, 0x18, 0, 0xA0, 0, 0x1, 0x64, 0x1, n++);
            text_screen_set_page_us(0, 0x1FB8, 0x1FB8, 0x19, 0, 0x50, 0, 0x1, 0xC8, 0x6, n++);
            text_screen_set_page_us(0x1FB9, 0x1FBA, 0x1FC9, 0x1A, 0x28, 0x50, 0, 0x5, 0x38, 0x5, n++);
            text_screen_set_page_us(0x1FB9, 0x1FCA, 0x1FCB, 0x1B, 0x28, 0x50, 0, 0x2, 0x96, 0x9, n++);
            text_screen_set_page_us(0, 0x1FCD, 0x1FCD, 0x1C, 0, 0x50, 0, 0x1, 0xC8, 0x6, n++);
            info_slideshow_state_mp_us.image_index = 0;
            info_slideshow_page_count_mp_us[0] = n;
            info_slideshow_state_mp_us.image_buffer = 0;
            info_slideshow_state_mp_us.image_ready = 0;
            if (game_mode_stacked() == 3) {
                info_slideshow_state_mp_us.timer = 0;
            } else {
                info_slideshow_state_mp_us.timer = 120;
            }
            info_slideshow_state_mp_us.page = -1;
            info_slideshow_state_mp_us.unk_24 = -1;
            info_slideshow_state_mp_us.unk_370 = 10;
            info_slideshow_state_mp_us.unk_374 = 0x1CC;
            info_slideshow_state_mp_us.slide = (f32)D_L39_00240480 * 2.2f;
            info_slideshow_state_mp_us.unk_37C = 0.10869564861059189f;
            info_slideshow_state_mp_us.unk_380 = 5;
            info_slideshow_state_mp_us.unk_384 = 0.03f;
            info_slideshow_state_mp_us.style = 0x12;
            disc_read_start_mp_us(info_slideshow_state_mp_us.z,
                              mp_disc_directory_level_us.t0[mp_menu_language_index_us[0]].a + mp_disc_directory_level_us.base,
                              mp_disc_directory_level_us.t0[mp_menu_language_index_us[0]].b);
            info_slideshow_state_mp_us.state = 1;
        }
        break;
    case 1:
        if (D_L39_002257E4[0] == 0) {
            text_screen_fix_table();
            info_slideshow_state_mp_us.state = 2;
        }
        break;
    case 2:
        disc_read_start_mp_us(info_slideshow_state_mp_us.w[info_slideshow_state_mp_us.image_buffer],
                          mp_disc_directory_level_us.t1[info_slideshow_state_mp_us.image_index].a + mp_disc_directory_level_us.base,
                          mp_disc_directory_level_us.t1[info_slideshow_state_mp_us.image_index].b);
        info_slideshow_state_mp_us.state = 3;
        break;
    case 3:
        if (D_L39_002257E4[0] == 0) {
            if (timer_tick_us(&info_slideshow_state_mp_us.timer)) {
                info_slideshow_state_mp_us.image_ready = 1;
                info_slideshow_state_mp_us.image_buffer ^= 1;
                info_slideshow_state_mp_us.image_index++;
                if (info_slideshow_state_mp_us.image_index >= 0xD) {
                    info_slideshow_state_mp_us.image_index -= 0xD;
                }
                disc_read_start_mp_us(info_slideshow_state_mp_us.w[info_slideshow_state_mp_us.image_buffer],
                                  mp_disc_directory_level_us.t1[info_slideshow_state_mp_us.image_index].a + mp_disc_directory_level_us.base,
                                  mp_disc_directory_level_us.t1[info_slideshow_state_mp_us.image_index].b);
                info_slideshow_state_mp_us.state = 4;
            }
        }
        break;
    case 4:
        approach_float_us(&screen_fade_mp_us, 0.0f, 0.06666667f);
        if (miniturret_list_pick_nearest()) {
            text_screen_next();
            if (info_slideshow_state_mp_us.state != 5) {
                info_slideshow_state_mp_us.frame_count++;
                if (info_slideshow_state_mp_us.frame_count >= 5) {
                    info_slideshow_state_mp_us.frame_count = 0;
                    info_slideshow_state_mp_us.state = 3;
                }
            }
        }
        break;
    case 5:
        if (game_mode_stacked() == 3) {
            game_mode_pop_mp(0, 0);
            info_slideshow_state_mp_us.state = 0;
        } else if (popup_queue_push_us(movie_queue_mp_us, 0x1C)) {
            popup_queue_show_next_mp(movie_queue_mp_us);
            info_slideshow_state_mp_us.state = 6;
        }
        break;
    case 6:
        if (D_001A4CEC[0] & 0x10000000) {
            if (game_mode_in_cutscene() == 0) {
                game_mode_push_mp(3, 1, 7, 0, 0);
                info_slideshow_state_mp_us.state = 0;
            }
        }
        break;
    }
    sound_update_mp_us();
}
/* localdecomp:end func_L39_005836F0 */
