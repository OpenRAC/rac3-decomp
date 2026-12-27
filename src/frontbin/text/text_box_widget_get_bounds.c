#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/text/text_box_widget_get_bounds.h"
#include "structs/frontbin_records.h"
#include "structs/boot_elf_records.h"
#include "structs/gui.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void **block_pool_construct(void **);
extern s32 gui_element_is_kind_front(s32 p, s32 k);
extern s32 gui_element_is_kind_front(s32, s32);
/* --- end of declarations from other files --- */

extern struct GuiModelElement *model_widget_construct();

/* localdecomp:start func_003F1998 */
extern s32 gui_element_test_flags();
extern void gui_element_get_alignment_front();
s32 gui_element_test_flags(void *p, s32 mask);
void gui_element_get_alignment_front(void *p, s32 *a, s32 *b);
extern s32 gui_element_test_flags(void *, s32);
extern s32 mem_set(void *, s32, s32);
extern void gui_element_get_alignment_front(void *, s32 *, s32 *);

/* Computes a text box widget's rectangle inside parent_rect from its position, size and
   alignment, growing it to cover the drop shadow if flag 0x40 is set. */
void text_box_widget_get_bounds(struct GuiTextBoxElement *widget, f32 *parent_rect, f32 *bounds, s32 use_alignment) {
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
        mem_set(shadow_bounds, 0, 0x10);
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
s32 text_box_widget_update(struct GuiTextBoxElement *widget, s32 arg) {
    void (*callback)(s32) = *(void (**)(s32))(&widget->content->unk_08);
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
struct GuiModelElement *model_widget_construct(struct GuiModelElement *widget)
{
  gui_element_init();
  widget->children = 0;
  widget->unk_30 = 0;
  widget->unk_44 = 0;
  widget->unk_40 = 0;
  widget->on_update = 0;
  widget->methods = model_widget_vtable;
  widget->y = (widget->x = 0.5f);
  widget->unk_38 = 0x60F00000;
  widget->width = 1.0f;
  widget->height = 1.0f;
  gui_element_set_flags_front(widget, 0x100, 1);
  return widget;
}
/* localdecomp:end func_003F1CA8 */

/* localdecomp:start func_003F1D28 */
__asm__(".extern D_001D97F0_g, 4");
extern s32 gui_model_class_id;
/* Returns whether the model widget is of type id k: its own id, or one its base class accepts. */
s32 model_widget_is_a(s32 widget, s32 type_id) {
    if (type_id != gui_model_class_id) return gui_element_is_kind_front(widget, type_id);
    return 1;
}
/* localdecomp:end func_003F1D28 */

/* localdecomp:start func_003F1D58 */
/* Returns the type id of the model widget. */
s32 model_widget_get_type(void) {
    return gui_model_class_id;
}
/* localdecomp:end func_003F1D58 */

/* localdecomp:start func_003F1D60 */
/* Moves the model widget's position to the center of rect (left, top, right, bottom). */
void model_widget_center_on(struct GuiElement *widget, f32 *rect) {
    widget->x = rect[0] + (rect[2] - rect[0]) * 0.5f;
    widget->y = rect[1] + (rect[3] - rect[1]) * 0.5f;
}
/* localdecomp:end func_003F1D60 */

/* localdecomp:start func_003F1DA0 */
typedef struct {
    void *vt0; void *vt4; s32 (**vt)(); u8 pad0[0x4]; f32 unk_10, unk_14, width, height; u8 pad20[0x18]; s32 color; f32 anim_time; s32 unk_40; s32 archive;
} ModelWidget;
extern f32 gui_width_scale[], gui_height_scale[], gui_offset_x[], gui_offset_y[], gui_screen_width[], gui_screen_height[];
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
    if (widget->archive == 0) return;
    widget->vt[8](widget, parent_rect, bounds, 1);
    if (gui_element_test_flags(widget, 0x100) != 0) {
        f32 x, y;
        f32 width;
        f32 height;
        f32 anim_time;
        s32 color;
        s32 key = widget->unk_40;
        model = widget3d_archive_find(widget->archive, key);
        x = widget->unk_10; y = widget->unk_14; color = widget->color; width = widget->width; height = widget->height; anim_time = widget->anim_time;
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
        key = widget->unk_40;
        model = widget3d_archive_find(widget->archive, key);
        color = widget->color; width = widget->width; height = widget->height; anim_time = widget->anim_time;
        if (model == 0) return;
        widget3d_draw_scaled((void *)model, color, (x + gui_offset_x[0]) * gui_screen_width[0], (y + gui_offset_y[0]) * gui_screen_height[0], width * gui_width_scale[0], height * gui_height_scale[0], anim_time);
    }
}
/* localdecomp:end func_003F1DA0 */

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 model;
    /* 0x1C */ f32 out_width;
    /* 0x20 */ u8 p1[0x1C];
    /* 0x3C */ f32 out_height;
    /* 0x40 */ s32 model_id;
    /* 0x44 */ u8 *archive;
} ModelWidgetPlacement;
extern s32 widget3d_archive_find(u8 *, s32);
/* localdecomp:start func_003F1F28 */
/*
 * Only difference from retail: 2 nops before each of its six div.s (checked by stripping them: 124
 * instructions each, identical), PAL and US alike.
 */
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
    x = widget->unk_10;
    y = widget->unk_14;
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
    model = widget3d_archive_find(widget->archive, widget->model_id);
    widget3d_measure(widget->model, widget->out_width, widget->out_height, model, &v.w[0], &v.w[1]);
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
    void (*callback)(s32) = ((struct GuiSpriteElement *) widget)->on_update;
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
void model_widget_destroy(struct BarWidgetDestroyRecord *widget, s32 flags) { widget->block_8 = gui_object_vtable; if (flags & 1) operator_delete(widget); }
/* localdecomp:end func_003F2178 */

LINKER_REMNANT("asm/remnants", func_003F21A8);

/* localdecomp:start func_003F21E8 */
/* Sets up a fixed-size block pool over a buffer and empties it. */
void block_pool_init(struct BlockPoolRecord2 *pool, s32 block_size, s32 buffer, s32 buffer_size) {
    pool->buffer = buffer;
    pool->buffer_size = buffer_size;
    pool->block_size = block_size;
    pool->unk_18 = 0;
    pool->unk_10 = 0;
    pool->unk_14 = 0;
}
/* localdecomp:end func_003F21E8 */

/* localdecomp:start func_003F2208 */
extern u8 block_pool_vtable[];
/* Constructs an empty block pool: installs its vtable and zeroes its fields. Returns it. */
void **block_pool_construct(void **pool) { pool[1] = 0; pool[0] = block_pool_vtable; pool[2] = 0; pool[3] = 0; pool[6] = 0; pool[4] = 0; pool[5] = 0; return pool; }
/* localdecomp:end func_003F2208 */
