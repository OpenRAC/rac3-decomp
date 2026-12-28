#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/pad.h"
#include "structs/globals_ui.h"
#include "structs/text_types.h"
#include "structs/globals_save.h"

extern s32 text_screen_state_us[];
extern f32 screen_fade_level_us;

/* localdecomp:start func_L01_003FC8C0 */


extern struct DiscToc disc_toc_us;
extern u8 movie_language_us[];
extern s16 D_001CCFD4[];
extern u32 D_00142BBC __attribute__((section(".data")));
extern s32 save_screen_flags_us;
extern struct Pad *hero_pad_us;
extern s32 screen_width_us;
extern u8 D_L01_001D60C4_003FC8C0;
__asm__(".extern D_L01_001D60C4_003FC8C0, 1");
extern struct TextScreenPages text_screen_pages_us[];
extern u8 popup_queue_us[];

extern s32 game_mode_push_us(s32, s32, s32, s32, s32);
extern void text_screen_set_page_us(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, u32);
extern s32 game_mode_stacked(void);
extern s32 disc_read_start_us(s32, s32, s32);
extern void text_screen_fix_table(void);
void timer_tick_us(void *);
extern f32 approach_float_us(f32 *, f32, f32);
extern void text_screen_timer_tick(void);
extern void text_screen_next(void);
extern s32 game_mode_pop_us(s32, s32);
extern s32 popup_queue_push_us(void *, s32);
extern s32 popup_queue_show_next_us(void *);
extern s32 game_mode_in_cutscene(void);
extern void func_0039EE68(void);

/* from rac2-decomp's func_00278FC0 */
void text_screen_update_us(void)
{
    s32 lang;
    s32 n;

    D_L01_001D60C4_003FC8C0 = 0;
    if (save_screen_flags_us & 1) {
        D_L01_001D60C4_003FC8C0 = 1;
        game_mode_push_us(4, 1, 1, 0, 0);
        return;
    }

    if (((TextScreen *)text_screen_state_us)->state >= 1 && ((TextScreen *)text_screen_state_us)->state <= 4 && (*(unsigned long *)&hero_pad_us->held & 0xF000000000UL)) {
        ((TextScreen *)text_screen_state_us)->state = 5;
    }
    switch (((TextScreen *)text_screen_state_us)->state) {
    case 0:
        if (D_001CCFD4[0])
            break;
        n = 0;
#ifdef VERSION_ASIA
        text_screen_set_page_us(0x1FF1, 0x1FF2, 0x206B, 1, 40, 80, 1, 10, 32, 0, n++);
        text_screen_set_page_us(0x20CE, 0x20CF, 0x20D0, 2, 40, 80, 0, 2, 130, 2, n++);
        text_screen_set_page_us(0x2127, 0x2128, 0x212B, 3, 40, 80, 0, 4, 80, 6, n++);
        text_screen_set_page_us(0x2127, 0x212C, 0x212D, 4, 40, 80, 0, 1, 240, 10, n++);
        text_screen_set_page_us(0x2127, 0x212E, 0x2130, 5, 40, 80, 0, 3, 80, 5, n++);
        text_screen_set_page_us(0x2127, 0x2131, 0x2131, 6, 40, 80, 0, 1, 220, 7, n++);
        text_screen_set_page_us(0x2127, 0x2132, 0x2136, 7, 40, 80, 0, 2, 160, 5, n++);
        text_screen_set_page_us(0x2137, 0x2138, 0x214C, 8, 40, 80, 0, 4, 80, 5, n++);
        text_screen_set_page_us(0x20D1, 0x20D2, 0x20D6, 9, 40, 80, 0, 5, 56, 5, n++);
        text_screen_set_page_us(0, 0x20A0, 0x20A0, 10, 0, 160, 0, 1, 100, 1, n++);
        text_screen_set_page_us(0, 0x20FD, 0x20FD, 11, 0, 160, 0, 1, 100, 1, n++);
        text_screen_set_page_us(0, 0x209F, 0x209F, 12, 0, 160, 0, 1, 100, 1, n++);
        text_screen_set_page_us(0, 0x20E7, 0x20E7, 13, 0, 160, 0, 1, 100, 1, n++);
        text_screen_set_page_us(0, 0x20E8, 0x20E8, 14, 0, 80, 0, 1, 200, 6, n++);
        text_screen_set_page_us(0, 0x214D, 0x214D, 15, 40, 80, 0, 1, 260, 5, n++);
        text_screen_set_page_us(0, 0x20FE, 0x20FE, 16, 0, 80, 0, 1, 200, 6, n++);
#else
        text_screen_set_page_us(0x1EC1, 0x1EC2, 0x1F3B, 1, 40, 80, 1, 10, 32, 0, n++);
        text_screen_set_page_us(0x1F9E, 0x1F9F, 0x1FA0, 2, 40, 80, 0, 2, 130, 2, n++);
        text_screen_set_page_us(0, 0x1F3C, 0x1F3C, 3, 0, 160, 0, 1, 100, 1, n++);
        text_screen_set_page_us(0x1F3D, 0x1F3E, 0x1F41, 4, 40, 80, 0, 4, 80, 5, n++);
        text_screen_set_page_us(0x1F42, 0x1F43, 0x1F45, 5, 40, 80, 0, 3, 104, 4, n++);
        text_screen_set_page_us(0x1F42, 0x1F46, 0x1F46, 6, 40, 80, 0, 1, 200, 5, n++);
        text_screen_set_page_us(0x1F47, 0x1F48, 0x1F49, 7, 40, 80, 0, 2, 84, 2, n++);
        text_screen_set_page_us(0x1F4A, 0x1F4B, 0x1F4F, 8, 40, 80, 0, 2, 160, 1, n++);
        text_screen_set_page_us(0x1F50, 0x1F51, 0x1F55, 9, 40, 80, 0, 5, 64, 6, n++);
        text_screen_set_page_us(0x1F50, 0x1F56, 0x1F57, 10, 40, 80, 0, 2, 160, 6, n++);
        text_screen_set_page_us(0x1F50, 0x1F58, 0x1F5A, 11, 40, 80, 0, 1, 0x12C, 10, n++);
        text_screen_set_page_us(0x1F5B, 0x1F5C, 0x1F60, 12, 40, 80, 0, 5, 56, 6, n++);
        text_screen_set_page_us(0x1F5B, 0x1F61, 0x1F61, 13, 40, 80, 0, 1, 200, 9, n++);
        text_screen_set_page_us(0x1F5B, 0x1F62, 0x1F65, 14, 40, 80, 0, 4, 56, 4, n++);
        text_screen_set_page_us(0x1F5B, 0x1F66, 0x1F66, 15, 40, 80, 0, 1, 200, 6, n++);
        text_screen_set_page_us(0x1F5B, 0x1F67, 0x1F69, 16, 40, 80, 0, 3, 84, 3, n++);
        text_screen_set_page_us(0x1F5B, 0x1F6A, 0x1F6A, 17, 40, 80, 0, 1, 200, 4, n++);
        text_screen_set_page_us(0x1F5B, 0x1F6B, 0x1F6E, 18, 40, 80, 0, 4, 56, 4, n++);
        text_screen_set_page_us(0x1FA7, 0x1FA8, 0x1FB5, 19, 40, 80, 0, 2, 150, 5, n++);
        text_screen_set_page_us(0x1FA1, 0x1FA2, 0x1FA6, 20, 40, 80, 0, 5, 56, 5, n++);
        text_screen_set_page_us(0, 0x1F70, 0x1F70, 21, 0, 160, 0, 1, 100, 1, n++);
        text_screen_set_page_us(0, 0x1FCC, 0x1FCC, 22, 0, 160, 0, 1, 100, 1, n++);
        text_screen_set_page_us(0, 0x1F6F, 0x1F6F, 23, 0, 160, 0, 1, 100, 1, n++);
        text_screen_set_page_us(0, 0x1FB6, 0x1FB6, 24, 0, 160, 0, 1, 100, 1, n++);
        text_screen_set_page_us(0, 0x1FB8, 0x1FB8, 25, 0, 80, 0, 1, 200, 6, n++);
        text_screen_set_page_us(0x1FB9, 0x1FBA, 0x1FC9, 26, 40, 80, 0, 5, 56, 5, n++);
        text_screen_set_page_us(0x1FB9, 0x1FCA, 0x1FCB, 27, 40, 80, 0, 2, 150, 9, n++);
        text_screen_set_page_us(0, 0x1FCD, 0x1FCD, 28, 0, 80, 0, 1, 200, 6, n++);
#endif
        text_screen_pages_us[32].unk_00 = n;
        ((TextScreen *)text_screen_state_us)->frame = 0;
        ((TextScreen *)text_screen_state_us)->buffer = 0;
        ((TextScreen *)text_screen_state_us)->ready = 0;
        if (game_mode_stacked() == 3)
            ((TextScreen *)text_screen_state_us)->timer = 0;
        else
            ((TextScreen *)text_screen_state_us)->timer = 120;
        ((TextScreen *)text_screen_state_us)->row = -1;
        ((TextScreen *)text_screen_state_us)->subrow = -1;
        ((TextScreen *)text_screen_state_us)->step = 10;
        ((TextScreen *)text_screen_state_us)->base = 460;
        ((TextScreen *)text_screen_state_us)->duration = (f32)screen_width_us * 2.2f;
        ((TextScreen *)text_screen_state_us)->rate = 0.10869565f;
        ((TextScreen *)text_screen_state_us)->repeats = 5;
        ((TextScreen *)text_screen_state_us)->speed = 0.03f;
        ((TextScreen *)text_screen_state_us)->limit = 18;
#ifndef VERSION_ASIA
        lang = movie_language_us[0];
#endif
        disc_read_start_us(((TextScreen *)text_screen_state_us)->buffers[2], disc_toc_us.intro[ASIA_OR(ASIA_LANGUAGE, lang)].offset + disc_toc_us.base_694,
                      disc_toc_us.intro[ASIA_OR(ASIA_LANGUAGE, lang)].size);
        ((TextScreen *)text_screen_state_us)->state = 1;
        break;
    case 1:
        if (D_001CCFD4[0])
            break;
        text_screen_fix_table();
        ((TextScreen *)text_screen_state_us)->state = 2;
        break;
    case 2:
        disc_read_start_us(((TextScreen *)text_screen_state_us)->buffers[((TextScreen *)text_screen_state_us)->buffer], disc_toc_us.frames[((TextScreen *)text_screen_state_us)->frame].offset + disc_toc_us.base_694,
                      disc_toc_us.frames[((TextScreen *)text_screen_state_us)->frame].size);
        ((TextScreen *)text_screen_state_us)->state = 3;
        break;
    case 3:
        if (D_001CCFD4[0])
            break;
#ifdef VERSION_ASIA
        approach_float_us(&screen_fade_level_us, 0.0f, 0.06666667f);
#endif
        if (((s32 (*)(void *))timer_tick_us)(&((TextScreen *)text_screen_state_us)->timer)) {
            ((TextScreen *)text_screen_state_us)->ready = 1;
            ((TextScreen *)text_screen_state_us)->buffer ^= 1;
            ((TextScreen *)text_screen_state_us)->frame++;
            if (((TextScreen *)text_screen_state_us)->frame >= 13)
                ((TextScreen *)text_screen_state_us)->frame -= 13;
            disc_read_start_us(((TextScreen *)text_screen_state_us)->buffers[((TextScreen *)text_screen_state_us)->buffer], disc_toc_us.frames[((TextScreen *)text_screen_state_us)->frame].offset + disc_toc_us.base_694,
                          disc_toc_us.frames[((TextScreen *)text_screen_state_us)->frame].size);
            ((TextScreen *)text_screen_state_us)->state = 4;
        }
        break;
    case 4:
        approach_float_us(&screen_fade_level_us, 0.0f, 0.06666667f);
        if (((s32 (*)(void))text_screen_timer_tick)()) {
            text_screen_next();
            if (((TextScreen *)text_screen_state_us)->state != 5) {
                if (++((TextScreen *)text_screen_state_us)->tries >= 5) {
                    ((TextScreen *)text_screen_state_us)->tries = 0;
                    ((TextScreen *)text_screen_state_us)->state = 3;
                }
            }
        }
        break;
    case 5:
        if (game_mode_stacked() == 3) {
            game_mode_pop_us(0, 0);
            ((TextScreen *)text_screen_state_us)->state = 0;
        } else if (popup_queue_push_us(popup_queue_us, 0x1C)) {
            popup_queue_show_next_us(popup_queue_us);
            ((TextScreen *)text_screen_state_us)->state = 6;
        }
        break;
    case 6:
        if (D_00142BBC & 0x10000000) {
            if (!game_mode_in_cutscene()) {
                game_mode_push_us(3, 1, 7, 0, 0);
                ((TextScreen *)text_screen_state_us)->state = 0;
            }
        }
        break;
    }
    func_0039EE68();
}
/* localdecomp:end func_L01_003FC8C0 */
