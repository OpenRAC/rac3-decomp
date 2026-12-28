#include "common.h"
#include "version.h"
#include "names/us/mp_core.h"
#include "structs/save_types.h"

/* NTSC-U version of func_00299C88 (src/mp_core/card/prompt.c): text ids 0x196, 0x199 (the second), 0x19C, 0x19E and 0x1A0 one lower; two messages print the strings `mp_card_state21_text_us` and `mp_card_state27_text_us` where PAL prints texts 0x199 and 0x1A2 */

extern void mp_draw_card_prompt_us(void);

/* localdecomp:start func_U_00299C68 */
#ifdef VERSION_ASIA
extern s32 D_L39_00240578;
extern ScreenLayout D_L39_00240480 __attribute__((section(".sdata")));
extern u8 D_L39_00242B2C;
extern u8 D_L39_0024BF70_00299C68;
extern char D_L39_00243B38[];
extern char card_dialog_message_format_mp_us[];
extern char card_dialog_message_buffer_mp_us[];
extern char D_L39_00243B68[];
extern char D_L39_002B5D70[];
extern u8 D_L39_00242B2D;
extern char *text_get_us(s32);
extern s32 mp_sprintf_us(char *, char *, ...);
extern void font_draw_string_us(f32, f32, unsigned long, char *, s32, f32, f32, s32, s32, unsigned long, f32, f32);
void mp_draw_card_prompt_us(void) {
    char *a = D_L39_00243B38;
    char *b = 0;
    s32 ok = 1;
    char *c = 0;
    switch (D_L39_00240578) {
    case 8:
        b = text_get_us(0x8E3);
        c = text_get_us(0x8DF);
        a = text_get_us(0x1A3);
        break;
    case 14:
        if (D_L39_0024BF70_00299C68 != 0) {
            a = text_get_us(0x195);
            b = text_get_us(0x11E8);
            break;
        }
    case 15:
        b = text_get_us(0x8E3);
        c = text_get_us(0x8DF);
        a = text_get_us(0x19F);
        break;
    case 12: case 13:
        a = text_get_us(0x1AF);
        break;
    case 9: case 10:
        a = text_get_us(0x1AD);
        break;
    case 16: case 17:
        a = text_get_us(0x1AE);
        break;
    case 25: case 29:
        a = text_get_us(0x1AB);
        break;
    case 23: case 30:
        a = text_get_us(0x1AC);
        break;
    case 19:
        a = text_get_us(0x1B0);
        b = text_get_us(ASIA_OR(0x8DD, 0x8DE));
        break;
    case 20:
        a = text_get_us(0x1B2);
        b = text_get_us(ASIA_OR(0x8DD, 0x8DE));
        break;
    case 3:
        a = text_get_us(0x194);
        break;
    case 21:
        if (D_L39_0024BF70_00299C68 != 0) {
            a = text_get_us(0x195);
            b = text_get_us(0x11E8);
            break;
        }
        if (D_L39_00242B2C != 0) {
            mp_sprintf_us(D_L39_002B5D70, card_dialog_message_format_mp_us, card_dialog_message_buffer_mp_us, 1, 1, text_get_us(0x19A));
            a = D_L39_002B5D70;
            b = text_get_us(ASIA_OR(0x8E3, 0x8E2));
            c = text_get_us(0x8DF);
        } else {
            a = text_get_us(0x198);
            b = text_get_us(0x11E8);
        }
        break;
    case 24:
        a = text_get_us(0x1B2);
        b = text_get_us(ASIA_OR(0x8DD, 0x8DE));
        break;
    case 22:
        a = text_get_us(0x1B1);
        b = text_get_us(ASIA_OR(0x8DD, 0x8DE));
        break;
    case 27:
        b = text_get_us(ASIA_OR(0x8E3, 0x8E2));
        c = text_get_us(0x8DF);
        mp_sprintf_us(D_L39_002B5D70, card_dialog_message_format_mp_us, D_L39_00243B68, 1, 1, text_get_us(0x11E8));
        a = D_L39_002B5D70;
        break;
    case 26:
        b = text_get_us(ASIA_OR(0x8E3, 0x8E2));
        c = text_get_us(0x8DF);
        a = text_get_us(0x1A5);
        break;
    case 4: case 5: case 6:
        if (D_L39_00242B2C != 0 && D_L39_0024BF70_00299C68 == 0) {
            b = text_get_us(ASIA_OR(0x8E3, 0x8E2));
            c = text_get_us(0x8DF);
            a = text_get_us(0x19B);
        } else if (D_L39_00242B2D != 0) {
            b = text_get_us(ASIA_OR(0x8E3, 0x8E2));
            a = text_get_us(0x19B);
        } else {
            if (D_L39_0024BF70_00299C68 != 0) {
                a = text_get_us(0x195);
            } else {
                a = text_get_us(0x19D);
            }
            b = text_get_us(0x11E8);
        }
        break;
    case 7:
        a = text_get_us(0x195);
        b = text_get_us(0x11E8);
        break;
    default:
        ok = 0;
        break;
    }
    if (ok) {
        if (a != 0) font_draw_string_us((f32)D_L39_00240480.x, (f32)D_L39_00240480.y, 0x8066CCFF, a, -1, 1.0f, 1.0f, 1, 0, 0x80000000, 0.0f, 0.0f);
        if (b != 0) font_draw_string_us((f32)(D_L39_00240480.x - 100), (f32)(D_L39_00240480.y + 70), 0x8066CCFF, b, -1, 1.0f, 1.0f, 1, 0, 0x80000000, 0.0f, 0.0f);
        if (c != 0) font_draw_string_us((f32)(D_L39_00240480.x + 100), (f32)(D_L39_00240480.y + 70), 0x8066CCFF, c, -1, 1.0f, 1.0f, 1, 0, 0x80000000, 0.0f, 0.0f);
    }
}
#else
extern s32 mp_card_dialog_state_us;
typedef struct {
    /* 0x00 */ s32 w;
    /* 0x04 */ s32 h;
    /* 0x08 */ s32 x;
    /* 0x0C */ s32 y;
} PromptScreenUs;
extern PromptScreenUs mp_screen_width_us __attribute__((section(".sdata")));
extern u8 mp_front_end_card_prompts_us;
extern u8 mp_card_load_mode_us;
extern char mp_default_card_message_us[];
extern char mp_card_prompt_format_us[];
extern char mp_card_state21_text_us[];
extern char mp_card_state27_text_us[];
extern char mp_card_prompt_text_us[];
extern u8 mp_card_return_on_cancel_us;
extern char *func_U_0027B958(s32);
extern s32 func_U_00120048(char *, char *, ...);
extern void func_U_00281280(f32, f32, unsigned long, char *, s32, f32, f32, s32, s32, unsigned long, f32, f32);
/* Choose localized text for the card worker's current state. Center the message and place up to
   two response labels below it. */
void mp_draw_card_prompt_us(void) {
    char *a = mp_default_card_message_us;
    char *b = 0;
    s32 ok = 1;
    char *c = 0;
    switch (mp_card_dialog_state_us) {
    case 8:
        b = func_U_0027B958(0x8E3);
        c = func_U_0027B958(0x8DF);
        a = func_U_0027B958(0x1A3);
        break;
    case 14:
        if (mp_card_load_mode_us != 0) {
            a = func_U_0027B958(0x195);
            b = func_U_0027B958(0x11E8);
            break;
        }
    case 15:
        b = func_U_0027B958(0x8E3);
        c = func_U_0027B958(0x8DF);
        a = func_U_0027B958(0x19F);
        break;
    case 12: case 13: case 31: case 32:
        a = func_U_0027B958(0x1AF);
        break;
    case 9: case 10:
        a = func_U_0027B958(0x1AD);
        break;
    case 16: case 17:
        a = func_U_0027B958(0x1AE);
        break;
    case 25: case ASIA_OR(0x1B, 0x1D):
        a = func_U_0027B958(0x1AB);
        break;
    case 23: case 30:
        a = func_U_0027B958(0x1AC);
        break;
    case 19:
        a = func_U_0027B958(0x1B0);
        b = func_U_0027B958(ASIA_OR(0x8DD, 0x8DE));
        break;
    case 20:
        a = func_U_0027B958(0x1B2);
        b = func_U_0027B958(ASIA_OR(0x8DD, 0x8DE));
        break;
    case 3:
        a = func_U_0027B958(0x194);
        break;
    case 21:
        if (mp_card_load_mode_us != 0) {
            a = func_U_0027B958(0x195);
            b = func_U_0027B958(0x11E8);
            break;
        }
        if (mp_front_end_card_prompts_us != 0) {
            func_U_00120048(mp_card_prompt_text_us, mp_card_prompt_format_us, mp_card_state21_text_us, 1, 1, func_U_0027B958(0x19A));
            a = mp_card_prompt_text_us;
            b = func_U_0027B958(ASIA_OR(0x8E3, 0x8E2));
            c = func_U_0027B958(0x8DF);
        } else {
            a = func_U_0027B958(0x198);
            b = func_U_0027B958(0x11E8);
        }
        break;
    case 24:
        a = func_U_0027B958(0x1B2);
        b = func_U_0027B958(ASIA_OR(0x8DD, 0x8DE));
        break;
    case 22:
        a = func_U_0027B958(0x1B1);
        b = func_U_0027B958(ASIA_OR(0x8DD, 0x8DE));
        break;
    case 27:
        b = func_U_0027B958(ASIA_OR(0x8E3, 0x8E2));
        c = func_U_0027B958(0x8DF);
        func_U_00120048(mp_card_prompt_text_us, mp_card_prompt_format_us, mp_card_state27_text_us, 1, 1, func_U_0027B958(0x11E8));
        a = mp_card_prompt_text_us;
        break;
    case 26:
        b = func_U_0027B958(ASIA_OR(0x8E3, 0x8E2));
        c = func_U_0027B958(0x8DF);
        a = func_U_0027B958(0x1A5);
        break;
    case 4: case 5: case 6:
        if (mp_front_end_card_prompts_us != 0 && mp_card_load_mode_us == 0) {
            b = func_U_0027B958(ASIA_OR(0x8E3, 0x8E2));
            c = func_U_0027B958(0x8DF);
            a = func_U_0027B958(0x19B);
        } else if (mp_card_return_on_cancel_us != 0) {
            b = func_U_0027B958(ASIA_OR(0x8E3, 0x8E2));
            a = func_U_0027B958(0x19B);
        } else {
            if (mp_card_load_mode_us != 0) {
                a = func_U_0027B958(0x195);
            } else {
                a = func_U_0027B958(0x19D);
            }
            b = func_U_0027B958(0x11E8);
        }
        break;
    case 7:
        a = func_U_0027B958(0x195);
        b = func_U_0027B958(0x11E8);
        break;
    default:
        ok = 0;
        break;
    }
    if (ok) {
        if (a != 0) func_U_00281280((f32)mp_screen_width_us.x, (f32)mp_screen_width_us.y, 0x8066CCFF, a, -1, 1.0f, 1.0f, 1, 0, 0x80000000, 0.0f, 0.0f);
        if (b != 0) func_U_00281280((f32)(mp_screen_width_us.x - 100), (f32)(mp_screen_width_us.y + 70), 0x8066CCFF, b, -1, 1.0f, 1.0f, 1, 0, 0x80000000, 0.0f, 0.0f);
        if (c != 0) func_U_00281280((f32)(mp_screen_width_us.x + 100), (f32)(mp_screen_width_us.y + 70), 0x8066CCFF, c, -1, 1.0f, 1.0f, 1, 0, 0x80000000, 0.0f, 0.0f);
    }
}
#endif
/* localdecomp:end func_U_00299C68 */
