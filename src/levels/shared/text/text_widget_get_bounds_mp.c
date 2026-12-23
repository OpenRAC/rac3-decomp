#include "common.h"

/* localdecomp:start func_L39_00619D20 */
typedef struct S_00619D20 {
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
    /* 0x60 */ f32 h;
} S_00619D20;

typedef struct R_00619D20 {
    f32 v[4];
} R_00619D20;

extern f32 D_L39_00245C38;
extern f32 D_L39_00245C50;
__asm__(".extern D_L39_00245C38, 16");
__asm__(".extern D_L39_00245C50, 16");
extern f32 D_001DA528_sda;
extern void func_0038E150(s32);
extern s32 func_L01_00447470_00619D20(s32, s32, f32);
extern f32 func_00390BF8(s32, s32, s32, f32);
extern void func_003EDB40(S_00619D20 *, s32 *, s32 *);
extern s32 func_003EFFD0(S_00619D20 *, s32);
extern s32 func_003EDAF8(S_00619D20 *, s32);
extern void func_003E72A0(f32 *, f32 *);
extern void func_0011D534(void *, s32, s32);

/* Computes a text widget's rectangle from the width of its string and the line height, anchored
   at its position by its alignment bits, and stores the final x and y scale (shrunk to fit the
   width limit, or multiplied by global factors with flag 0x2000). The rectangle is then moved
   into parent_rect and grown to cover a drop shadow, unless parent_rect is the full screen. */
void func_L39_00619D20(S_00619D20 *widget, f32 *parent_rect, f32 *bounds, s32 use_alignment) {
    R_00619D20 shadow_bounds;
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
        func_0038E150(1);
        break;
    case 2:
        func_0038E150(0);
        break;
    case 0:
    default:
        func_0038E150(0);
        break;
    }
    if (widget->string != 0) {
        text_width = (f32)func_L01_00447470_00619D20(widget->string, -1, 1.0f) / D_L39_00245C38;
    } else {
        text_width = 0.0f;
    }
    divisor_x = divisor_y = 2.0f;
    anchor_x = anchor_y = 0.0f;
    if (use_alignment != 0) {
        align_x = 0;
        align_y = 0;
        func_003EDB40(widget, &align_x, &align_y);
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
    widget->h = widget->base_scale_y;
    if (func_003EFFD0(widget, 1) != 0) {
        if (widget->string != 0) {
            fit = func_00390BF8(widget->string, -1, (s32)(widget->max_width * D_001DA528_sda), widget->min_scale);
        } else {
            fit = 0.0f;
        }
        widget->w *= fit;
        widget->h *= fit;
    }
    if (func_003EDAF8(widget, 0x2000) != 0) {
        global_scale_x = 0.0f;
        global_scale_y = 0.0f;
        func_003E72A0(&global_scale_x, &global_scale_y);
        widget->w *= global_scale_x;
        widget->h *= global_scale_y;
    }
    half_width = widget->w * text_width / divisor_x;
    half_height = widget->h * D_L39_00245C50 / divisor_y;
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
    if (func_003EDAF8(widget, 0x40) != 0) {
        f32 ox = widget->shadow_x;
        f32 oy = widget->shadow_y;
        func_0011D534(&shadow_bounds, 0, 16);
        shadow_bounds = *(R_00619D20 *)bounds;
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
