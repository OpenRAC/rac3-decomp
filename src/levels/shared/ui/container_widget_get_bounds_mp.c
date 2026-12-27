#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00617CB8 */
typedef struct {
    /* 0x00 */ f32 v[4];
} ContainerWidgetRectMp;
typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 x;
    /* 0x14 */ f32 y;
    /* 0x18 */ f32 width;
    /* 0x1C */ f32 height;
    /* 0x20 */ f32 shadow_x;
    /* 0x24 */ f32 shadow_y;
} ContainerWidgetBoundsMp;
extern void gui_element_get_alignment_front(void *, s32 *, s32 *);
extern s32 gui_element_test_flags(void *, s32);
extern void mp_memset(void *, s32, s32);
/* Computes a widget's rectangle (left, top, right, bottom) inside parent_rect: its position is a
   fraction of the parent and its size is taken as is, centered on the position unless
   use_alignment lets the widget's alignment bits choose an edge. With flag 0x40 the rectangle
   grows to cover the drop shadow. */
void container_widget_get_bounds_mp(ContainerWidgetBoundsMp *widget, f32 *parent_rect, ContainerWidgetRectMp *bounds, s32 use_alignment) {
    ContainerWidgetRectMp shadow_bounds;
    s32 align_x, align_y;
    f32 divisor_x, divisor_y, anchor_x, anchor_y;
    f32 ax, ay, x, y;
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
    /* BUG: the sign of the horizontal anchor is wrong, so 1 puts the right edge at the position and 2 the left one. All other
       widgets, and the vertical direction here, do it the other way round. */
    x = ax - widget->width * ((anchor_x + 1.0f) / divisor_x);
    bounds->v[0] = x;
    y = (ay - widget->height / divisor_y) + anchor_y * widget->height / divisor_y;
    bounds->v[1] = y;
    bounds->v[2] = x + widget->width;
    bounds->v[3] = y + widget->height;
    if (gui_element_test_flags(widget, 0x40)) {
        f32 ox = widget->shadow_x;
        f32 oy = widget->shadow_y;
        mp_memset(&shadow_bounds, 0, 0x10);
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
