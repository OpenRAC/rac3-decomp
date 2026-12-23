#include "common.h"

/* localdecomp:start func_L39_00617CB8 */
typedef struct { f32 v[4]; } V4_00617CB8;
typedef struct { u8 p0[0x10]; f32 x; f32 y; f32 width; f32 height; f32 shadow_x; f32 shadow_y; } O_00617CB8;
extern void func_003EDB40(void *, s32 *, s32 *);
extern s32 func_003EDAF8(void *, s32);
extern void func_0011D534(void *, s32, s32);
/* Computes a widget's rectangle (left, top, right, bottom) inside parent_rect: its position is a
   fraction of the parent and its size is taken as is, centered on the position unless
   use_alignment lets the widget's alignment bits choose an edge. With flag 0x40 the rectangle
   grows to cover the drop shadow. */
void func_L39_00617CB8(O_00617CB8 *widget, f32 *parent_rect, V4_00617CB8 *bounds, s32 use_alignment) {
    V4_00617CB8 shadow_bounds;
    s32 align_x, align_y;
    f32 divisor_x, divisor_y, anchor_x, anchor_y;
    f32 ax, ay, x, y;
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
                divisor_x = divisor_y;
                anchor_x = -1.0f;
            }
        }
        if (align_y != 3) {
            if (align_y == 2) {
                divisor_y = 2.0f;
                anchor_y = -1.0f;
            } else {
                divisor_y = 2.0f;
                anchor_y = 1.0f;
            }
        }
    }
    ax = widget->x;
    ax = (parent_rect[2] - parent_rect[0]) * ax + parent_rect[0];
    ay = widget->y;
    ay = (parent_rect[3] - parent_rect[1]) * ay + parent_rect[1];
    x = ax - widget->width * ((anchor_x + 1.0f) / divisor_x);
    bounds->v[0] = x;
    y = (ay - widget->height / divisor_y) + anchor_y * widget->height / divisor_y;
    bounds->v[1] = y;
    bounds->v[2] = x + widget->width;
    bounds->v[3] = y + widget->height;
    if (func_003EDAF8(widget, 0x40)) {
        f32 ox = widget->shadow_x;
        f32 oy = widget->shadow_y;
        func_0011D534(&shadow_bounds, 0, 0x10);
        shadow_bounds = *bounds;
        shadow_bounds.v[0] += ox;
        shadow_bounds.v[2] += ox;
        shadow_bounds.v[1] += oy;
        shadow_bounds.v[3] += oy;
        bounds->v[0] = shadow_bounds.v[0] < bounds->v[0] ? shadow_bounds.v[0] : bounds->v[0];
        bounds->v[2] = bounds->v[2] < shadow_bounds.v[2] ? shadow_bounds.v[2] : bounds->v[2];
        bounds->v[3] = bounds->v[3] < shadow_bounds.v[3] ? shadow_bounds.v[3] : bounds->v[3];
        bounds->v[1] = shadow_bounds.v[1] < bounds->v[1] ? shadow_bounds.v[1] : bounds->v[1];
    }
}
/* localdecomp:end func_L39_00617CB8 */
