#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00602930 */
typedef struct {
    s16 top;
    s16 bottom;
    s16 unk_04;
    s16 unk_06;
    s16 center_x;
    s16 center_y;
    s16 width;
    s16 height;
    s16 unk_10;
    s16 flags;
    s16 unk_14;
    s16 unk_16;
    s16 shadow_x;
    s16 shadow_y;
} PromptTextBox;

extern s32 screen_width_l39[2];
extern char prompt_format_two_args_alt[];
extern char prompt_format_two_args_alt_swapped[];
extern char prompt_format_two_args[];
extern char prompt_format_two_args_swapped[];
extern char prompt_format_one_arg[];
extern char prompt_format_one_arg_swapped[];
extern char prompt_format_no_args[];
extern s32 mp_sprintf(u8 *, u8 *, ...);
extern void font1_text_box_draw();
extern void text_box_draw_unscaled(s32 a, s32 b, s32 c, s32 d, s32 e, s32 g);
extern void font_print_window_mp(void *, f32, f32, s32, char *, s32, unsigned long);
extern void draw_rounded_box(s32, s32, s32, s32, s32, s32);
extern void box_frame_draw_mp(u8 *, s32, u32, f32, f32, f32, f32);

/* Draws a centered prompt box: builds the string from a3 and up to two inserted strings,
   measures it, draws the background and frame around it, then the text with a shadow. mode picks
   one of three text routines. */
void prompt_box_draw_mp(void *models, PromptTextBox *box, s32 color, char *format, s32 mode, s32 center, s32 length,
                       s32 arg_order, char *arg1, char *arg2, u8 alt_format) {
    char buf[0x200];
    s32 saved_flags = box->flags;
    s32 l, r, t, b;
    s32 w, h;
    s32 x, y;

    box->flags |= 3;
    if (arg1 != 0) {
        if (arg2 != 0) {
            if (alt_format != 0) {
                if (arg_order != 0) {
                    mp_sprintf(buf, prompt_format_two_args_alt, format, 1, arg1, 1, arg2);
                } else {
                    mp_sprintf(buf, prompt_format_two_args_alt_swapped, format, 1, 1, arg1, 1, arg2);
                }
            } else {
                if (arg_order != 0) {
                    mp_sprintf(buf, prompt_format_two_args, format, 1, arg1, arg2);
                } else {
                    mp_sprintf(buf, prompt_format_two_args_swapped, format, 1, 1, arg1, arg2);
                }
            }
        } else {
            if (arg_order != 0) {
                mp_sprintf(buf, prompt_format_one_arg, format, 1, arg1);
            } else {
                mp_sprintf(buf, prompt_format_one_arg_swapped, format, 1, 1, arg1);
            }
        }
    } else {
        mp_sprintf(buf, prompt_format_no_args, format);
    }
    box->flags |= 4;
    switch (mode) {
    case 0:
        font1_text_box_draw(box, color, buf, length);
        break;
    case 1:
        font_print_window_mp(box, 1.0f, 1.0f, color, buf, length, 0x80000000UL);
        break;
    case 2:
        ((void (*)(void *, s32, char *, s32))text_box_draw_unscaled)(box, color, buf, length);
        break;
    }
#ifdef VERSION_KR
    box->height += 8;
#endif
    if (center) {
        box->top = (screen_width_l39[1] - box->height) >> 1;
        box->bottom = box->top + box->height;
        box->center_y = box->top + (box->height >> 1);
    }
    switch (mode) {
    case 0:
        font1_text_box_draw(box, color, buf, length);
        break;
    case 1:
        font_print_window_mp(box, 1.0f, 1.0f, color, buf, length, 0x80000000UL);
        break;
    case 2:
        ((void (*)(void *, s32, char *, s32))text_box_draw_unscaled)(box, color, buf, length);
        break;
    }
    h = (box->width >> 1) + 10;
    w = (box->height >> 1) + 5;
    box->flags &= ~4;
    y = box->center_x;
    x = box->center_y;
    l = x - w;
    r = x + w;
    t = y - h;
    b = y + h;
#ifdef VERSION_KR
    b += 10;
    t -= 10;
#endif
    draw_rounded_box(l, r, t, b, 0x60, 0x600E5092);
    box_frame_draw_mp(models, 0x60, 0x332299DE, l, r, t, b);
    box->flags |= 0x20;
    box->shadow_x = 2;
    box->shadow_y = 2;
    switch (mode) {
    case 0:
        font1_text_box_draw(box, color, buf, length);
        break;
    case 1:
        font_print_window_mp(box, 1.0f, 1.0f, color, buf, length, 0x80000000UL);
        break;
    case 2:
        ((void (*)(void *, s32, char *, s32))text_box_draw_unscaled)(box, color, buf, length);
        break;
    }
    box->flags = saved_flags;
}
/* localdecomp:end func_L39_00602930 */
