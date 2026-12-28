#include "common.h"
#include "version.h"
#include "names/us/boot_elf.h"
#include "structs/globals_ui.h"
#include "structs/hero.h"
#include "structs/save_types.h"
#include "structs/pad.h"

/* localdecomp:start func_U_00381CC0 */
extern BootMemoryCardState D_00142430_00381CC0;
extern struct DisplayIs50hz D_00143950_00381CC0;
extern void *hero_pad_us;
extern s32 screen_width_us;
extern s32 boot_prompt_active_us;
extern s32 boot_prompt_step_us;
extern s32 boot_prompt_frames_us;
extern s32 boot_card_check_skip_us;
extern s32 boot_movie_queue_us[];
extern s32 movie_play_flags_us;
__asm__(".extern D_U_001D568C, 4");
__asm__(".extern D_U_001D5690, 4");
__asm__(".extern D_U_001D5694, 4");
__asm__(".extern D_U_001D5784, 4");
extern s32 popup_queue_push();
extern s32 popup_queue_show_next();
extern void font_select(s32);
extern s32 text_get(s32);

/* Updates and draws the boot screen's memory card check, one step per frame: it waits for the
   card status, shows a warning for a missing or unsuitable card, and continues on a button press
   or after a time limit. The text fades in and out on a frame timer. */
void update_boot_card_check(void) {
    extern void font_set_window_forward(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
    extern void text_box_draw_boot_us(s32, long, s32, s32, f32, f32, unsigned long);
    extern void font_draw_string(f32, f32, f32, unsigned long, s32, s32, f32, s32, s32, unsigned long, f32, f32);
    extern void boot_screen_step_set(s32);
    extern void front_end_exec_program(void);
    extern s32 text_get_alternate(s32);
    s16 box[16];
    s32 x;
    s32 s;

    if (boot_prompt_frames_us < 90) x = (boot_prompt_frames_us - 15) * 224 / 30;
    else x = (165 - boot_prompt_frames_us) * 224 / 30;
    if (x < 0) x = 0;
    if (x > 224) x = 224;
    boot_prompt_frames_us++;
    x = (x | (((x << 16) | 0x80000000) | (x << 8)));
    font_select(1);

    switch (boot_prompt_step_us) {
    case 0:
        boot_prompt_active_us = 1;
        if (D_00142430_00381CC0.unk_15C != 2 || D_00142430_00381CC0.unk_164 >= 0) {
            boot_prompt_step_us = 1;
        }
        break;

    case 1:
    case 2:
    case 3:
        boot_prompt_active_us = 1;
        if (D_00142430_00381CC0.unk_15C == 2 && D_00142430_00381CC0.unk_164 < 0) {
            if (D_00142430_00381CC0.unk_08 != 2 || (D_00142430_00381CC0.unk_14 != 0 && D_00142430_00381CC0.unk_18 < -1 && D_00142430_00381CC0.unk_0C < 600)) {
                if (D_00142430_00381CC0.unk_08 != 2) {
                    boot_prompt_step_us = 2;
                } else if (D_00142430_00381CC0.unk_18 != -4) {
                    boot_prompt_step_us = 3;
                }
                D_00142430_00381CC0.unk_10 = 0;
                if (D_00142430_00381CC0.unk_164 < 0) {
                    D_00142430_00381CC0.unk_168 = 0;
                    D_00142430_00381CC0.unk_164 = 7;
                }
            } else {
                D_00142430_00381CC0.unk_10 = 0;
                if (D_00142430_00381CC0.unk_164 < 0) {
                    D_00142430_00381CC0.unk_168 = 0;
                    D_00142430_00381CC0.unk_164 = 7;
                }
                boot_prompt_frames_us = 0;
                boot_prompt_step_us = BY_VERSION(4, 5, 4);
            }
        }
        if (boot_prompt_frames_us >= 91 && (((struct Pad *)hero_pad_us)->pressed & 0xFFFF0FFF)) {
            D_00142430_00381CC0.unk_10 = 0;
            if (D_00142430_00381CC0.unk_164 < 0) {
                D_00142430_00381CC0.unk_168 = 0;
                D_00142430_00381CC0.unk_164 = 7;
            }
            boot_prompt_frames_us = 0;
            boot_prompt_step_us = BY_VERSION(4, 5, 4);
        }
        if (boot_prompt_step_us == 2) {
            f32 sc;
            font_set_window_forward(box, 0, 0x1E0, 0x2C, 0x1D4, 0x100, 0xC8, BY_VERSION(0x10, 0x10, 0x15), 3);
            sc = 1.0f;
            text_box_draw_boot_us((s32)box, 0x80E0E0E0, ASIA_OR(text_get_alternate(0x1FDB), text_get(0x19D)), -1, sc, sc, 0x80000000);
            if (boot_prompt_frames_us >= 91) {
                font_draw_string((f32)(screen_width_us >> 1), ASIA_OR(288.0f, 272.0f), sc, 0x80E0E0E0,
                                       text_get(0x24F), -1, sc, 1, 0, 0x80000000, 0.0f, 0.0f);
            }
        } else if (boot_prompt_step_us == 3) {
            f32 sc;
            sc = 1.0f;
            font_set_window_forward(box, 0, 0x1E0, 0x2C, 0x1D4, 0x100, 0xC8, BY_VERSION(0x10, 0x10, 0x15), 3);
            text_box_draw_boot_us((s32)box, 0x80E0E0E0, ASIA_OR(text_get_alternate(0x1FD9), text_get(0x198)), -1, sc, sc, 0x80000000);
            if (boot_prompt_frames_us >= 91) {
                font_draw_string((f32)(screen_width_us >> 1), ASIA_OR(288.0f, 272.0f), sc, 0x80E0E0E0,
                                       text_get(0x24F), -1, sc, 1, 0, 0x80000000, 0.0f, 0.0f);
            }
        }
        break;

#ifdef VERSION_ASIA
    /* The legal text has a screen of its own, before the one about saving. */
    case 5:
        font_set_window_forward(box, 0, 0x1E0, 0xC, 0x1F4, 0x100, 0xC8, 0x12, 3);
        s = text_get(0x1827);
        text_box_draw_boot_us((s32)box, x, s, -1, 1.25f, 1.25f, 0x80000000);
        boot_prompt_active_us = 1;
        if (boot_prompt_frames_us >= 181) {
            boot_prompt_frames_us = 0;
            boot_prompt_step_us = 4;
        }
        break;

    case 4:
        font_set_window_forward(box, 0, 0x1E0, 0xC, 0x1F4, 0x100, 0xC8, 0x12, 3);
#else
    case 4:
        font_set_window_forward(box, 0, 0x1E0, 0x2C, 0x1D4, 0x100, 0x168, BY_VERSION(0x10, 0x10, 0x15), 3);
#endif
        s = text_get(0x243);
        text_box_draw_boot_us((s32)box, x, s, -1, 1.0f, 1.0f, 0x80000000);
#ifndef VERSION_ASIA
        font_set_window_forward(box, 0, 0x1E0, 0xC, 0x1F4, 0x100, 0xC8, 0x12, 3);
        s = text_get(0x1827);
        text_box_draw_boot_us((s32)box, x, s, -1, 1.25f, 1.25f, 0x80000000);
#endif
        if (D_00142430_00381CC0.unk_18 == -1 && (((struct Pad *)hero_pad_us)->pressed & 0xFFFF0FFF)) {
            boot_card_check_skip_us = 1;
        }
        boot_prompt_active_us = 1;
        if (boot_prompt_frames_us >= 181) {
            if (boot_card_check_skip_us != 0) {
                boot_prompt_frames_us = 0;
                boot_prompt_step_us = 8;
            } else {
                boot_prompt_frames_us = 0;
                boot_prompt_step_us = 6;
            }
        }
        break;

    case 6:
        boot_prompt_active_us = 1;
        font_set_window_forward(box, 0, 0x1E0, 0x20, 0x1E0, 0x100, 0xC8, 0x12, 3);
        text_box_draw_boot_us((s32)box, x, text_get(0x1B75), -1, 1.2f, 1.2f, 0x80000000);
        if (D_00142430_00381CC0.unk_18 == -1 && (((struct Pad *)hero_pad_us)->pressed & 0xFFFF0FFF)) {
            boot_prompt_frames_us = 0;
            boot_prompt_step_us = 8;
        } else if (boot_prompt_frames_us >= 181) {
            if (D_00142430_00381CC0.unk_18 == -1) {
                movie_play_flags_us = 0;
            } else {
                movie_play_flags_us = 0x80;
            }
            boot_movie_queue_us[0] = 3;
            if (D_00143950_00381CC0.unk_AD != 0) {
                popup_queue_push(boot_movie_queue_us, 0x1D);
            } else {
                popup_queue_push(boot_movie_queue_us, 0x1F);
            }
            popup_queue_show_next(boot_movie_queue_us);
            boot_prompt_frames_us = 0;
            boot_prompt_step_us = 8;
        }
        break;

    case 7:
        movie_play_flags_us = 0;
        if (D_00143950_00381CC0.unk_AD != 0) {
            popup_queue_push(boot_movie_queue_us, 0x1D);
        } else {
            popup_queue_push(boot_movie_queue_us, 0x1F);
        }
        boot_movie_queue_us[0] = 4;
        popup_queue_show_next(boot_movie_queue_us);
        boot_prompt_frames_us = 0;
        boot_prompt_step_us = 8;
        break;

    case 8:
        boot_prompt_active_us = 0;
        boot_screen_step_set(10);
        if (D_00142430_00381CC0.unk_15C == 2 && D_00142430_00381CC0.unk_164 < 0) {
            D_00142430_00381CC0.unk_168 = 0;
            D_00142430_00381CC0.unk_164 = 0x18;
        }
        break;

    case 9:
        boot_prompt_active_us = 1;
        font_set_window_forward(box, 0, 0x1E0, 0x20, 0x1E0, 0x100, 0xC8, BY_VERSION(0x10, 0x10, 0x15), 3);
        text_box_draw_boot_us((s32)box, x, text_get(0x1700), -1, 1.0f, 1.0f, 0x80000000);
        if (boot_prompt_frames_us >= 181) {
            front_end_exec_program();
        }
        break;
    }
}
/* localdecomp:end func_U_00381CC0 */
