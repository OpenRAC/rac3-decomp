#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/save/card_message_draw.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3B3750.c's earlier functions */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void card_message_draw(void);

/* localdecomp:start func_003B39E0 */
extern s32 overlay_message_id;
extern u8 save_card_is_load;
extern u8 front_end_active;
extern u8 D_001D5BDD;
extern u8 memcard_prompt_empty_text[];
extern u8 memcard_prompt_format[];
extern u8 memcard_prompt_buffer[];
extern s32 front_screen_width[4] __attribute__((section(".sdata")));
extern s32 text_get(s32);
extern s32 libc_sprintf();
extern void font_draw_string(f32, f32, f32, unsigned long, u8 *, s32, f32, s32, s32, unsigned long, f32, f32);

/* Draws the memory card message for the card state `overlay_message_id`, with its button prompts. */
void card_message_draw(void) {
    u8 *text;
    s32 left_prompt = 0, show = 1, right_prompt = 0;

    text = memcard_prompt_empty_text;
    switch (overlay_message_id) {
    case 8:
        left_prompt = text_get(0x8e3); right_prompt = text_get(0x8df);
        text = (u8 *)text_get(0x1a3); break;
    case 14:
        if (save_card_is_load) goto msg196;
    case 15:
        left_prompt = text_get(0x8e3); right_prompt = text_get(0x8df);
        text = (u8 *)text_get(0x1a0); break;
    case 12: case 13: case 31: case 32: text = (u8 *)text_get(0x1af); break;
    case 9: case 10: text = (u8 *)text_get(0x1ad); break;
    case 16: case 17: text = (u8 *)text_get(0x1ae); break;
    case 25: case 29: text = (u8 *)text_get(0x1ab); break;
    case 23: case 30: text = (u8 *)text_get(0x1ac); break;
    case 19: text = (u8 *)text_get(0x1b0); left_prompt = text_get(0x8de); break;
    case 20: text = (u8 *)text_get(0x1b2); left_prompt = text_get(0x8de); break;
    case 3: text = (u8 *)text_get(0x194); break;
    case 21: {
        if (save_card_is_load) goto msg196;
        if (front_end_active) {
            u8 *dst = memcard_prompt_buffer, *fmt = memcard_prompt_format;
            libc_sprintf(dst, fmt, text_get(0x199), 1, 1, text_get(0x19a));
            text = dst;
            left_prompt = text_get(0x8e2); right_prompt = text_get(0x8df);
        } else {
            u8 *dst = memcard_prompt_buffer, *fmt = memcard_prompt_format;
            libc_sprintf(dst, fmt, text_get(0x199), 1, 1, text_get(0x19a));
            text = dst;
            left_prompt = text_get(0x8e2);
        }
        break;
    }
    case 24:
        text = (u8 *)text_get(0x1b3);
        left_prompt = text_get(0x8de); break;
    case 22: text = (u8 *)text_get(0x1b1); left_prompt = text_get(0x8de); break;
    case 27: {
        u8 *dst, *fmt;
        left_prompt = text_get(0x8e2); right_prompt = text_get(0x8df);
        dst = memcard_prompt_buffer; fmt = memcard_prompt_format;
        libc_sprintf(dst, fmt, text_get(0x1a2), 1, 1, text_get(0x11e8));
        text = dst; break;
    }
    case 26:
        left_prompt = text_get(0x8e2); right_prompt = text_get(0x8df);
        text = (u8 *)text_get(0x1a5); break;
    case 4: case 5: case 6:
        if (front_end_active && !save_card_is_load) {
            left_prompt = text_get(0x8e2); right_prompt = text_get(0x8df);
            text = (u8 *)text_get(0x19c);
        } else if (D_001D5BDD) {
            left_prompt = text_get(0x8e2); text = (u8 *)text_get(0x19c);
        } else {
            if (save_card_is_load) text = (u8 *)text_get(0x196);
            else text = (u8 *)text_get(0x19e);
            left_prompt = text_get(0x197);
        }
        break;
    case 7:
    msg196: text = (u8 *)text_get(0x196); left_prompt = text_get(0x197); break;
    default: show = 0; break;
    }
    if (show) {
        if (text) {
            font_draw_string((f32)front_screen_width[2], (f32)front_screen_width[3], 1.0f, 0x8066ccff, text, -1, 1.0f, 1, 0, 0x80000000, 0.0f, 0.0f);
        }
        if (left_prompt) {
            font_draw_string((f32)(front_screen_width[2] - 100), (f32)(front_screen_width[3] + 70), 1.0f, 0x8066ccff, (u8 *)left_prompt, -1, 1.0f, 1, 0, 0x80000000, 0.0f, 0.0f);
        }
        if (right_prompt) {
            font_draw_string((f32)(front_screen_width[2] + 100), (f32)(front_screen_width[3] + 70), 1.0f, 0x8066ccff, (u8 *)right_prompt, -1, 1.0f, 1, 0, 0x80000000, 0.0f, 0.0f);
        }
    }
}
/* localdecomp:end func_003B39E0 */
