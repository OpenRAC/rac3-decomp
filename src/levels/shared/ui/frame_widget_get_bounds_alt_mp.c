#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0061B4A8 */
/* from rac3's `frame_widget_get_bounds` (src/frontbin/3EE160.c), the same code as `frame_widget_get_bounds_mp` */
typedef struct {
    /* 0x00 */ u8 b[16];
} AltFrameWidgetBoundsRect;
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ f32 x;
    /* 0x14 */ f32 y;
    /* 0x18 */ f32 width;
    /* 0x1C */ f32 height;
    /* 0x20 */ f32 shadow_x;
    /* 0x24 */ f32 shadow_y;
} AltFrameWidgetBoundsInput;
extern void gui_element_get_alignment_front(void *, s32 *, s32 *);
extern s32 gui_element_test_flags(void *, s32);
extern void mp_memset(void *, s32, s32);
/* Computes a widget's rectangle (left, top, right, bottom) inside parent_rect: its position is a
   fraction of the parent and its size is taken as is, centered on the position unless
   use_alignment lets the widget's alignment bits choose an edge. With flag 0x40 the rectangle
   grows to cover the drop shadow. */
void frame_widget_get_bounds_alt_mp(AltFrameWidgetBoundsInput *widget, f32 *parent_rect, f32 *bounds, s32 use_alignment) {
    f32 divisor_y = 2.0f;
    f32 anchor_y = 0.0f;
    f32 divisor_x = 2.0f;
    f32 anchor_x = 0.0f;
    f32 shadow_bounds[4];
    f32 x, y, height, shadow_dx, shadow_dy;
    s32 align_x, align_y;
    if (use_alignment) do {
        align_x = 0;
        align_y = 0;
        gui_element_get_alignment_front(widget, &align_x, &align_y);
        if (align_x != 3) {
            if (align_x == 1) {
                anchor_x = 1.0f;
            } else {
                divisor_x = 2.0f;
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
    } while (0);
    x = widget->x;
    x = (parent_rect[2] - parent_rect[0]) * x + parent_rect[0];
    y = widget->y;
    y = (parent_rect[3] - parent_rect[1]) * y + parent_rect[1];
    bounds[0] = (x - widget->width / divisor_x) + (anchor_x * widget->width) / divisor_x;
    height = widget->height;
    bounds[1] = (y - height / divisor_y) + (anchor_y * height) / divisor_y;
    bounds[2] = bounds[0] + widget->width;
    bounds[3] = bounds[1] + widget->height;
    if (gui_element_test_flags(widget, 0x40)) {
        shadow_dx = widget->shadow_x;
        shadow_dy = widget->shadow_y;
        mp_memset(shadow_bounds, 0, 0x10);
        *(AltFrameWidgetBoundsRect *)shadow_bounds = *(AltFrameWidgetBoundsRect *)bounds;
        shadow_bounds[0] += shadow_dx;
        shadow_bounds[2] += shadow_dx;
        shadow_bounds[1] += shadow_dy;
        shadow_bounds[3] += shadow_dy;
        bounds[0] = (shadow_bounds[0] < bounds[0]) ? shadow_bounds[0] : bounds[0];
        bounds[2] = (bounds[2] < shadow_bounds[2]) ? shadow_bounds[2] : bounds[2];
        bounds[3] = (bounds[3] < shadow_bounds[3]) ? shadow_bounds[3] : bounds[3];
        bounds[1] = (shadow_bounds[1] < bounds[1]) ? shadow_bounds[1] : bounds[1];
    }
}
/* localdecomp:end func_L39_0061B4A8 */
