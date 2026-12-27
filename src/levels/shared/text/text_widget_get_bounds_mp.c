#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/text/text_widget_get_bounds_mp.h"

/* localdecomp:start func_L39_00619D20 */
typedef struct MpTextWidget {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 x;
    /* 0x14 */ f32 y;
    /* 0x18 */ f32 base_scale_x;
    /* 0x1C */ f32 base_scale_y;
    /* 0x20 */ f32 shadow_x;
    /* 0x24 */ f32 shadow_y;
    /* 0x28 */ u8 pad28[0x14];
    /* 0x3C */ s32 string;
    /* 0x40 */ u8 pad40[8];
    /* 0x48 */ f32 max_width;
    /* 0x4C */ f32 min_scale;
    /* 0x50 */ u8 pad50[8];
    /* 0x58 */ s32 font;
    /* 0x5C */ f32 w;
    /* 0x60 */ f32 base_scale_y2;
} MpTextWidget;

typedef struct MpTextBounds {
    f32 v[4];
} MpTextBounds;

extern f32 mp_text_screen_width;
extern f32 mp_text_line_height;
__asm__(".extern D_L39_00245C38, 16");
__asm__(".extern D_L39_00245C50, 16");
extern f32 mp_text_screen_width_sda;
extern void font_select(s32);
extern s32 colour_lerp_forward(s32, s32, f32);
extern f32 font_fit_scale(s32, s32, s32, f32);
extern void gui_element_get_alignment_front(MpTextWidget *, s32 *, s32 *);
extern s32 text_widget_test_flag(MpTextWidget *, s32);
extern s32 gui_element_test_flags(MpTextWidget *, s32);
extern void gui_screen_get_scale_front(f32 *, f32 *);
extern void mp_memset(void *, s32, s32);

/* Computes a text widget's rectangle from the width of its string and the line height, anchored
   at its position by its alignment bits, and stores the final x and y scale (shrunk to fit the
   width limit, or multiplied by global factors with flag 0x2000). The rectangle is then moved
   into parent_rect and grown to cover a drop shadow, unless parent_rect is the full screen. */
void text_widget_get_bounds_mp(MpTextWidget *widget, f32 *parent_rect, f32 *bounds, s32 use_alignment) {
    MpTextBounds shadow_bounds;
    f32 divisor_y;
    f32 divisor_x;
    f32 anchor_y;
    f32 anchor_x;
    f32 fit;
    f32 half_width, half_height;
    s32 align_x, align_y;
    f32 global_scale_x, global_scale_y;
    f32 text_width;

    switch (widget->font) {
    case 1:
        font_select(1);
        break;
    case 2:
        font_select(0);
        break;
    case 0:
    default:
        font_select(0);
        break;
    }
    if (widget->string != 0) {
        text_width = (f32)colour_lerp_forward(widget->string, -1, 1.0f) / mp_text_screen_width;
    } else {
        text_width = 0.0f;
    }
    divisor_x = divisor_y = 2.0f;
    anchor_x = anchor_y = 0.0f;
    if (use_alignment != 0) {
        align_x = 0;
        align_y = 0;
        gui_element_get_alignment_front(widget, &align_x, &align_y);
        if (align_x != 3) {
            if (align_x == 1) {
                anchor_x = 1.0f;
            } else {
                divisor_x = -2.0f;
                anchor_x = 1.0f;
            }
        }
        if (align_y != 3) {
            if (align_y == 2) {
                divisor_y = -2.0f;
                anchor_y = 1.0f;
            } else {
                divisor_y = 2.0f;
                anchor_y = 1.0f;
            }
        }
    }
    widget->w = widget->base_scale_x;
    widget->base_scale_y2 = widget->base_scale_y;
    if (text_widget_test_flag(widget, 1) != 0) {
        if (widget->string != 0) {
            fit = font_fit_scale(widget->string, -1, (s32)(widget->max_width * mp_text_screen_width_sda), widget->min_scale);
        } else {
            fit = 0.0f;
        }
        widget->w *= fit;
        widget->base_scale_y2 *= fit;
    }
    if (gui_element_test_flags(widget, 0x2000) != 0) {
        global_scale_x = 0.0f;
        global_scale_y = 0.0f;
        gui_screen_get_scale_front(&global_scale_x, &global_scale_y);
        widget->w *= global_scale_x;
        widget->base_scale_y2 *= global_scale_y;
    }
    half_width = widget->w * text_width / divisor_x;
    half_height = widget->base_scale_y2 * mp_text_line_height / divisor_y;
    bounds[0] = widget->x - half_width + half_width * anchor_x;
    bounds[1] = widget->y - half_height + half_height * anchor_y;
    bounds[2] = widget->x + half_width + half_width * anchor_x;
    bounds[3] = widget->y + half_height + half_height * anchor_y;
    if (parent_rect[0] == 0.0f && parent_rect[2] == 1.0f && parent_rect[1] == 0.0f && parent_rect[3] == 1.0f) {
        return;
    }
    {
        f32 x0 = bounds[0];
        f32 y0 = bounds[1];
        bounds[0] = (parent_rect[2] - parent_rect[0]) * x0 + parent_rect[0];
        bounds[1] = (parent_rect[3] - parent_rect[1]) * y0 + parent_rect[1];
        bounds[2] += bounds[0] - x0;
        bounds[3] += bounds[1] - y0;
    }
    if (gui_element_test_flags(widget, 0x40) != 0) {
        f32 ox = widget->shadow_x;
        f32 oy = widget->shadow_y;
        mp_memset(&shadow_bounds, 0, 16);
        shadow_bounds = *(MpTextBounds *)bounds;
        shadow_bounds.v[0] += ox;
        shadow_bounds.v[2] += ox;
        shadow_bounds.v[1] += oy;
        shadow_bounds.v[3] += oy;
        bounds[0] = shadow_bounds.v[0] < bounds[0] ? shadow_bounds.v[0] : bounds[0];
        bounds[2] = bounds[2] < shadow_bounds.v[2] ? shadow_bounds.v[2] : bounds[2];
        bounds[3] = bounds[3] < shadow_bounds.v[3] ? shadow_bounds.v[3] : bounds[3];
        bounds[1] = shadow_bounds.v[1] < bounds[1] ? shadow_bounds.v[1] : bounds[1];
    }
}
/* localdecomp:end func_L39_00619D20 */
