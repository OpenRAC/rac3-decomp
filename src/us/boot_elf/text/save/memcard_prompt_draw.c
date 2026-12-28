#include "common.h"
#include "version.h"
#include "names/us/boot_elf.h"

/* localdecomp:start func_U_003B3BF8 */
/* the copy of `card_message_draw` */
extern s32 save_card_step;
extern u8 save_card_is_load_us;
extern u8 front_end_active_us;
extern u8 D_U_001D5BDD;
extern u8 D_U_001D88A0[];
extern u8 D_U_001D88A8[];
extern u8 memcard_prompt_empty_text_us[];
extern u8 memcard_prompt_format_us[];
extern u8 memcard_prompt_buffer_us[];
extern s32 screen_width_us[4] __attribute__((section(".sdata")));
extern s32 text_get(s32);
extern void libc_sprintf();
extern void font_draw_string(f32, f32, f32, unsigned long, u8 *, s32, f32, s32, s32, unsigned long, f32, f32);

/* Draws the message of the memory card's current step with the texts of its one or two buttons. */
extern s32 text_get_alternate(s32);
extern s32 save_screen_flags;
void memcard_prompt_draw_us(void) {
    u8 *text;
    s32 left = 0, show = 1, right = 0;

    text = D_U_001D88A0;
    switch (save_card_step) {
    case 8:
        left = text_get(0x8e3); right = text_get(0x8df);
        text = (u8 *)text_get(0x1a3); break;
    case 14:
        if (save_card_is_load_us) goto msg196;
    case 15:
        left = text_get(0x8e3); right = text_get(0x8df);
        text = (u8 *)text_get(0x19f); break;
    case 12: case 13:
#ifndef VERSION_ASIA
    case 31: case 32:
#endif
        text = (u8 *)text_get(0x1af); break;
    case 9: case 10: text = (u8 *)text_get(0x1ad); break;
    case 16: case 17: text = (u8 *)text_get(0x1ae); break;
    case 25: case 29: text = (u8 *)text_get(0x1ab); break;
    case 23: case 30: text = (u8 *)text_get(0x1ac); break;
    case 19: text = (u8 *)text_get(0x1b0); left = text_get(ASIA_OR(0x8dd, 0x8de)); break;
    case 20: text = (u8 *)text_get(0x1b2); left = text_get(ASIA_OR(0x8dd, 0x8de)); break;
    case 3: text = (u8 *)text_get(0x194); break;
    case 21: {
        if (save_card_is_load_us) goto msg196;
        if (front_end_active_us) {
            u8 *dst = memcard_prompt_buffer_us, *fmt = D_U_001D88A8;
            libc_sprintf(dst, fmt, memcard_prompt_empty_text_us, 1, 1, text_get(0x19a));
            text = dst;
            left = text_get(ASIA_OR(0x8e3, 0x8e2)); right = text_get(0x8df);
        } else {
            u8 *dst = memcard_prompt_buffer_us, *fmt = D_U_001D88A8;
            libc_sprintf(dst, fmt, memcard_prompt_empty_text_us, 1, 1, text_get(0x19a));
            text = dst;
            left = text_get(ASIA_OR(0x8e3, 0x8e2));
        }
        break;
    }
    case 24:
#ifdef VERSION_ASIA
        if (save_screen_flags & 0x400) text = (u8 *)text_get_alternate(0x1b3);
        else text = (u8 *)text_get_alternate(0x1b2);
#else
        text = (u8 *)text_get(0x1b3);
#endif
        left = text_get(ASIA_OR(0x8dd, 0x8de)); break;
    case 22: text = (u8 *)text_get(0x1b1); left = text_get(ASIA_OR(0x8dd, 0x8de)); break;
    case 27: {
        u8 *dst, *fmt;
        left = text_get(ASIA_OR(0x8e3, 0x8e2)); right = text_get(0x8df);
        dst = memcard_prompt_buffer_us; fmt = D_U_001D88A8;
        libc_sprintf(dst, fmt, memcard_prompt_format_us, 1, 1, text_get(0x11e8));
        text = dst; break;
    }
    case 26:
        left = text_get(ASIA_OR(0x8e3, 0x8e2)); right = text_get(0x8df);
        text = (u8 *)text_get(0x1a5); break;
    case 4: case 5: case 6:
        if (front_end_active_us && !save_card_is_load_us) {
            left = text_get(ASIA_OR(0x8e3, 0x8e2)); right = text_get(0x8df);
            text = (u8 *)text_get(0x19b);
        } else if (D_U_001D5BDD) {
            left = text_get(ASIA_OR(0x8e3, 0x8e2)); text = (u8 *)text_get(0x19b);
        } else {
            if (save_card_is_load_us) text = (u8 *)text_get(0x195);
            else text = (u8 *)text_get(0x19d);
            left = text_get(0x197);
        }
        break;
    case 7:
    msg196: text = (u8 *)text_get(0x195); left = text_get(0x197); break;
    default: show = 0; break;
    }
    if (show) {
        if (text) {
            font_draw_string((f32)screen_width_us[2], (f32)screen_width_us[3], 1.0f, 0x8066ccff, text, -1, 1.0f, 1, 0, 0x80000000, 0.0f, 0.0f);
        }
        if (left) {
            font_draw_string((f32)(screen_width_us[2] - 100), (f32)(screen_width_us[3] + 70), 1.0f, 0x8066ccff, (u8 *)left, -1, 1.0f, 1, 0, 0x80000000, 0.0f, 0.0f);
        }
        if (right) {
            font_draw_string((f32)(screen_width_us[2] + 100), (f32)(screen_width_us[3] + 70), 1.0f, 0x8066ccff, (u8 *)right, -1, 1.0f, 1, 0, 0x80000000, 0.0f, 0.0f);
        }
    }
}
/* localdecomp:end func_U_003B3BF8 */
