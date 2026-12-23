#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/text/text_box_widget_get_bounds.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void *model_widget_construct();
extern void **block_pool_construct(void **);
extern s32 gui_element_is_kind_front(s32 p, s32 k);
extern s32 gui_element_is_kind_front(s32, s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003F1998 */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 gui_element_test_flags();
extern void gui_element_get_alignment_front();
extern s32 gui_element_test_flags();
extern void gui_element_get_alignment_front();
extern s32 gui_element_test_flags();
extern void gui_element_get_alignment_front();
extern s32 gui_element_test_flags();
extern void gui_element_get_alignment_front();
extern s32 gui_element_test_flags();
extern void gui_element_get_alignment_front();
extern s32 gui_element_test_flags();
extern void gui_element_get_alignment_front();
s32 gui_element_test_flags(void *p, s32 mask);
void gui_element_get_alignment_front(void *p, s32 *a, s32 *b);
extern s32 gui_element_test_flags();
extern s32 gui_element_test_flags();
extern s32 gui_element_test_flags(void *, s32);
extern s32 func_0011A264(void *, s32, s32);
extern s32 func_0011A264(void *, s32, s32);
typedef struct { u8 b[16]; } WidgetRectCopy;
typedef struct { u8 pad[0x10]; f32 f10, f14, f18, f1C, f20, f24; } GuiTextBoxLayout;
extern s32 func_0011A264(void *, s32, s32);
extern s32 gui_element_test_flags();
extern s32 func_0011A264(void *, s32, s32);
extern s32 func_0011A264(void *, s32, s32);
extern s32 gui_element_test_flags(void *, s32);
extern void gui_element_get_alignment_front(void *, s32 *, s32 *);

/* Computes a text box widget's rectangle inside parent_rect from its position, size and
   alignment, growing it to cover the drop shadow if flag 0x40 is set. */
void text_box_widget_get_bounds(GuiTextBoxLayout *widget, f32 *parent_rect, f32 *bounds, s32 use_alignment) {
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
    x = widget->f10;
    x = (parent_rect[2] - parent_rect[0]) * x + parent_rect[0];
    y = widget->f14;
    y = (parent_rect[3] - parent_rect[1]) * y + parent_rect[1];
    bounds[0] = (x - widget->f18 / divisor_x) + (anchor_x * widget->f18) / divisor_x;
    height = widget->f1C;
    bounds[1] = (y - height / divisor_y) + (anchor_y * height) / divisor_y;
    bounds[2] = bounds[0] + widget->f18;
    bounds[3] = bounds[1] + widget->f1C;
    if (gui_element_test_flags(widget, 0x40)) {
        shadow_dx = widget->f20;
        shadow_dy = widget->f24;
        func_0011A264(shadow_bounds, 0, 0x10);
        *(WidgetRectCopy *)shadow_bounds = *(WidgetRectCopy *)bounds;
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
/* localdecomp:end func_003F1998 */

/* localdecomp:start func_003F1BF8 */
/* Updates a text box widget: calls the callback in its settings, if there is one, with a.
   Returns 0. */
s32 text_box_widget_update(void *widget, s32 arg) {
    void (*callback)(s32) = *(void (**)(s32))(*(u8 **)((u8 *)widget + 0x2C) + 0x8);
    if (callback != 0) {
        callback(arg);
    }
    return 0;
}
/* localdecomp:end func_003F1BF8 */

/* localdecomp:start func_003F1C28 */
/* Returns whether the text box widget is of type id k: its own id 3, or one its base class
   accepts. */
s32 text_box_widget_is_a(s32 widget, s32 type_id) {
    if (type_id != 3) {
        return gui_element_is_kind_front(widget, type_id);
    }
    return 1;
}
/* localdecomp:end func_003F1C28 */

LINKER_REMNANT("asm/remnants", func_003F1C58);

/* localdecomp:start func_003F1CA8 */
extern void gui_element_set_flags_front(void *, s32, s32);
extern void gui_element_init(void);
extern u8 model_widget_vtable[];
/* Constructs a model widget over the base widget: no model table or callback, centered position
   0.5, size 1 and flag 0x100 (full screen placement) set. Returns arg0. */
void *model_widget_construct(void *widget)
{
  gui_element_init();
  *((s32 *) (((u8 *) widget) + 0x2C)) = 0;
  *((s32 *) (((u8 *) widget) + 0x30)) = 0;
  *((s32 *) (((u8 *) widget) + 0x44)) = 0;
  *((s32 *) (((u8 *) widget) + 0x40)) = 0;
  *((s32 *) (((u8 *) widget) + 0x34)) = 0;
  *((s32 **) (((u8 *) widget) + 8)) = model_widget_vtable;
  *((f32 *) (((u8 *) widget) + 0x14)) = (*((f32 *) (((u8 *) widget) + 0x10)) = 0.5f);
  *((s32 *) (((u8 *) widget) + 0x38)) = 0x60F00000;
  *((f32 *) (((u8 *) widget) + 0x18)) = 1.0f;
  *((f32 *) (((u8 *) widget) + 0x1C)) = 1.0f;
  gui_element_set_flags_front(widget, 0x100, 1);
  return widget;
}
/* localdecomp:end func_003F1CA8 */

/* localdecomp:start func_003F1D28 */
__asm__(".extern D_001D97F0_g, 4");
extern s32 gui_model_class_id;
extern s32 gui_element_is_kind_front(s32, s32);
/* Returns whether the model widget is of type id k: its own id, or one its base class accepts. */
s32 model_widget_is_a(s32 widget, s32 type_id) {
    if (type_id != gui_model_class_id) return gui_element_is_kind_front(widget, type_id);
    return 1;
}
/* localdecomp:end func_003F1D28 */

/* localdecomp:start func_003F1D58 */
extern s32 gui_model_class_id;
/* Returns the type id of the model widget. */
s32 model_widget_get_type(void) {
    return gui_model_class_id;
}
/* localdecomp:end func_003F1D58 */

/* localdecomp:start func_003F1D60 */
/* Moves the model widget's position to the center of rect (left, top, right, bottom). */
void model_widget_center_on(u8 *widget, f32 *rect) {
    *(f32 *)(widget + 0x10) = rect[0] + (rect[2] - rect[0]) * 0.5f;
    *(f32 *)(widget + 0x14) = rect[1] + (rect[3] - rect[1]) * 0.5f;
}
/* localdecomp:end func_003F1D60 */

/* localdecomp:start func_003F1DA0 */
typedef struct {
    void *vt0; void *vt4; s32 (**vt)(); u8 pad0[0x4]; f32 f10, f14, f18, f1C; u8 pad20[0x18]; s32 f38; f32 f3C; s32 f40; s32 f44;
} ModelWidget;
extern f32 gui_width_scale[], gui_height_scale[], gui_offset_x[], gui_offset_y[], gui_screen_width[], gui_screen_height[];
extern s32 gui_element_test_flags();
extern void gui_element_apply_rect_stub();
extern s32 widget3d_archive_find();
extern void widget3d_draw_scaled(void *, s32, f32, f32, f32, f32, f32);
/* Draws the model picked by the widget's key from its table. With flag 0x100 it is placed at the
   widget's position, otherwise at the center of the widget's rectangle. Does nothing without a
   table or a matching entry. */
void model_widget_draw(ModelWidget *widget, s32 parent_rect) {
    f32 bounds[4];
    s32 model;
    f32 x, y;
    if (widget->f44 == 0) return;
    widget->vt[8](widget, parent_rect, bounds, 1);
    if (gui_element_test_flags(widget, 0x100) != 0) {
        f32 x, y;
        f32 width;
        f32 height;
        f32 anim_time;
        s32 color;
        s32 key = widget->f40;
        model = widget3d_archive_find(widget->f44, key);
        x = widget->f10; y = widget->f14; color = widget->f38; width = widget->f18; height = widget->f1C; anim_time = widget->f3C;
        if (model == 0) return;
        widget3d_draw_scaled((void *)model, color, (x + gui_offset_x[0]) * gui_screen_width[0], (y + gui_offset_y[0]) * gui_screen_height[0], width * gui_width_scale[0], height * gui_height_scale[0], anim_time);
    } else {
        s32 key;
        f32 width;
        f32 height;
        f32 anim_time;
        s32 color;
        gui_element_apply_rect_stub(widget, bounds);
        x = bounds[0] + (bounds[2] - bounds[0]) * 0.5f;
        y = bounds[1] + (bounds[3] - bounds[1]) * 0.5f;
        key = widget->f40;
        model = widget3d_archive_find(widget->f44, key);
        color = widget->f38; width = widget->f18; height = widget->f1C; anim_time = widget->f3C;
        if (model == 0) return;
        widget3d_draw_scaled((void *)model, color, (x + gui_offset_x[0]) * gui_screen_width[0], (y + gui_offset_y[0]) * gui_screen_height[0], width * gui_width_scale[0], height * gui_height_scale[0], anim_time);
    }
}
/* localdecomp:end func_003F1DA0 */

typedef struct { u8 p0[0x10]; f32 f10; f32 f14; f32 f18; f32 f1C; u8 p1[0x1C]; f32 f3C; s32 f40; u8 *f44; } ModelWidgetPlacement;
extern s32 widget3d_archive_find(u8 *, s32);
/* localdecomp:start func_003F1F28 */
/* `model_widget_get_bounds` log: draft from nonmatching/frontbin, divisors as `gui_screen_width`[0] / `gui_screen_height`[0] (the
   file's arrays), `widget3d_measure` declared. Only difference from retail: 2 nops before each of its six div.s
   (checked by stripping them: 124 instructions each, identical), PAL and US alike. */
extern void widget3d_measure(f32, f32, f32, s32, f32 *, f32 *);
/* Computes a model widget's rectangle from the on-screen size of its model, aligned around its
   position inside parent_rect. With flag 0x100 the rectangle is the whole screen. */
void model_widget_get_bounds(ModelWidgetPlacement *widget, f32 *parent_rect, f32 *bounds) {
    struct { s32 st[2]; f32 w[2]; } v;
    f32 one, x, y, divisor_x, divisor_y, anchor_x, anchor_y;
    f32 width, height;
    s32 model;
    v.st[0] = 0;
    v.st[1] = 0;
    gui_element_get_alignment_front(widget, &v.st[0], &v.st[1]);
    one = 1.0f;
    x = widget->f10;
    y = widget->f14;
    x = (parent_rect[2] - parent_rect[0]) * x + parent_rect[0];
    y = (parent_rect[3] - parent_rect[1]) * y + parent_rect[1];
    divisor_y = 2.0f;
    divisor_x = divisor_y;
    anchor_y = 0.0f;
    anchor_x = anchor_y;
    v.w[0] = one;
    v.w[1] = one;
    if (gui_element_test_flags(widget, 0x100)) {
        bounds[0] = anchor_y;
        bounds[3] = one;
        bounds[2] = one;
        bounds[1] = anchor_y;
        return;
    }
    if (v.st[0] != 3) {
        if (v.st[0] == 1) {
            divisor_x = 2.0f;
            anchor_x = 1.0f;
        } else {
            divisor_x = 2.0f;
            anchor_x = -1.0f;
        }
    }
    if (v.st[1] != 3) {
        if (v.st[1] == 2) {
            divisor_y = 2.0f;
            anchor_y = -1.0f;
        } else {
            divisor_y = 2.0f;
            anchor_y = 1.0f;
        }
    }
    model = widget3d_archive_find(widget->f44, widget->f40);
    widget3d_measure(widget->f18, widget->f1C, widget->f3C, model, &v.w[0], &v.w[1]);
    width = v.w[0] / gui_screen_width[0];
    height = v.w[1] / gui_screen_height[0];
    v.w[0] = width;
    v.w[1] = height;
    bounds[0] = x - width / divisor_x + anchor_x * width / divisor_x;
    bounds[1] = y - height / divisor_y + anchor_y * height / divisor_y;
    bounds[2] = bounds[0] + width;
    bounds[3] = bounds[1] + height;
}
/* localdecomp:end func_003F1F28 */

/* localdecomp:start func_003F2148 */
/* Updates a model widget: calls its callback, if it has one, with a. Returns 0. */
s32 model_widget_update(void *widget, s32 arg) {
    void (*callback)(s32) = *(void (**)(s32))((u8 *)widget + 0x34);
    if (callback != 0) {
        callback(arg);
    }
    return 0;
}
/* localdecomp:end func_003F2148 */

/* localdecomp:start func_003F2178 */
extern char gui_object_vtable[];
extern s32 operator_delete();
/* Destroys a model widget: restores the root vtable and frees it if bit 0 of f is set. */
void model_widget_destroy(u8 *widget, s32 flags) { *(u8 **)(widget + 8) = gui_object_vtable; if (flags & 1) operator_delete(widget); }
/* localdecomp:end func_003F2178 */

LINKER_REMNANT("asm/remnants", func_003F21A8);

/* localdecomp:start func_003F21E8 */
/* Sets up a fixed-size block pool over a buffer and empties it. */
void block_pool_init(s32 *pool, s32 block_size, s32 buffer, s32 buffer_size) {
    pool[1] = buffer;
    pool[2] = buffer_size;
    pool[3] = block_size;
    pool[6] = 0;
    pool[4] = 0;
    pool[5] = 0;
}
/* localdecomp:end func_003F21E8 */

/* localdecomp:start func_003F2208 */
extern u8 block_pool_vtable[];
/* Constructs an empty block pool: installs its vtable and zeroes its fields. Returns it. */
void **block_pool_construct(void **pool) { pool[1] = 0; pool[0] = block_pool_vtable; pool[2] = 0; pool[3] = 0; pool[6] = 0; pool[4] = 0; pool[5] = 0; return pool; }
/* localdecomp:end func_003F2208 */
