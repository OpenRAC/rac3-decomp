#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_model_center_in.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void **block_pool_construct(void **);
/* --- end of declarations from other files --- */

/* declarations of 3F1FB0.c's earlier functions */
extern s32 gui_element_test_flags();
extern void gui_element_get_alignment_front();
extern s32 gui_element_test_flags(void *, s32);
extern char gui_object_vtable[];
extern void gui_element_apply_rect_stub();
extern s32 operator_delete();
extern void gui_element_apply_rect_stub(void *, f32 *);

/* localdecomp:start func_003F2118 */
/* Moves the element to the center of rect (left, top, right, bottom). */
void model_widget_center_on(u8 *element, f32 *rect) {
    *(f32 *)(element + 0x10) = rect[0] + (rect[2] - rect[0]) * 0.5f;
    *(f32 *)(element + 0x14) = rect[1] + (rect[3] - rect[1]) * 0.5f;
}
/* localdecomp:end func_003F2118 */

/* localdecomp:start func_003F2158 */
typedef struct {
    void *vt0; void *vt4; s32 (**vt)(); u8 pad0[0x4]; f32 x, y, scale_x, scale_y; u8 pad20[0x18]; s32 color; f32 frame; s32 model_id; s32 model_set;
} ModelWidget;
extern f32 gui_draw_scale_x[], gui_draw_scale_y[], gui_draw_offset_x[], gui_draw_offset_y[], gui_screen_width_003F2158[], gui_screen_height_003F2158[];
extern s32 gui_element_test_flags();
extern void gui_element_apply_rect_stub();
extern s32 widget3d_archive_find();
extern void widget3d_draw_scaled(void *, s32, f32, f32, f32, f32, f32);
/* Draws a model element: looks up its model by id in its model set and draws it with its color,
   scale and animation frame. With flag 0x100 it is placed at its own position, otherwise at the
   center of its bounds in the parent rectangle. */
void model_widget_draw(ModelWidget *element, s32 parent) {
    f32 bounds[4];
    s32 model;
    f32 x, y;
    if (element->model_set == 0) return;
    element->vt[8](element, parent, bounds, 1);
    if (gui_element_test_flags(element, 0x100) != 0) {
        f32 x, y;
        f32 scale_x;
        f32 scale_y;
        f32 frame;
        s32 color;
        s32 model_id = element->model_id;
        model = widget3d_archive_find(element->model_set, model_id);
        x = element->x; y = element->y; color = element->color; scale_x = element->scale_x; scale_y = element->scale_y; frame = element->frame;
        if (model == 0) return;
        widget3d_draw_scaled((void *)model, color, (x + gui_draw_offset_x[0]) * gui_screen_width_003F2158[0], (y + gui_draw_offset_y[0]) * gui_screen_height_003F2158[0], scale_x * gui_draw_scale_x[0], scale_y * gui_draw_scale_y[0], frame);
    } else {
        s32 model_id;
        f32 scale_x;
        f32 scale_y;
        f32 frame;
        s32 color;
        gui_element_apply_rect_stub(element, bounds);
        x = bounds[0] + (bounds[2] - bounds[0]) * 0.5f;
        y = bounds[1] + (bounds[3] - bounds[1]) * 0.5f;
        model_id = element->model_id;
        model = widget3d_archive_find(element->model_set, model_id);
        color = element->color; scale_x = element->scale_x; scale_y = element->scale_y; frame = element->frame;
        if (model == 0) return;
        widget3d_draw_scaled((void *)model, color, (x + gui_draw_offset_x[0]) * gui_screen_width_003F2158[0], (y + gui_draw_offset_y[0]) * gui_screen_height_003F2158[0], scale_x * gui_draw_scale_x[0], scale_y * gui_draw_scale_y[0], frame);
    }
}
/* localdecomp:end func_003F2158 */

typedef struct { u8 p0[0x10]; f32 f10; f32 f14; f32 f18; f32 f1C; u8 p1[0x1C]; f32 f3C; s32 f40; u8 *f44; } ModelWidgetPlacement;
extern s32 widget3d_archive_find(u8 *, s32);
/* localdecomp:start func_003F22E0 */
typedef struct { u8 p0[0x10]; f32 x; f32 y; f32 scale_x; f32 scale_y; u8 p1[0x1C]; f32 frame; s32 model_id; u8 *model_set; } ModelWidgetBoundsView;
extern s32 widget3d_archive_find(u8 *, s32);
extern f32 gui_screen_width_003F2158[], gui_screen_height_003F2158[];
extern s32 gui_element_test_flags(void *, s32);
extern void gui_element_get_alignment_front();
extern void widget3d_measure(f32, f32, f32, s32, f32 *, f32 *);
/* Computes a model element's rectangle inside the parent rectangle from the model's drawn size,
   anchored according to the alignment bits. With flag 0x100 the result is the whole screen (0,
   0, 1, 1). */
void model_widget_get_bounds(ModelWidgetBoundsView *element, f32 *parent, f32 *bounds) {
    struct { s32 st[2]; f32 w[2]; } v;
    f32 one, x, y, x_divisor, y_divisor, x_anchor, y_anchor;
    f32 width, height;
    s32 model;
    v.st[0] = 0;
    v.st[1] = 0;
    gui_element_get_alignment_front(element, &v.st[0], &v.st[1]);
    one = 1.0f;
    x = element->x;
    y = element->y;
    x = (parent[2] - parent[0]) * x + parent[0];
    y = (parent[3] - parent[1]) * y + parent[1];
    y_divisor = 2.0f;
    x_divisor = y_divisor;
    y_anchor = 0.0f;
    x_anchor = y_anchor;
    v.w[0] = one;
    v.w[1] = one;
    if (gui_element_test_flags(element, 0x100)) {
        bounds[0] = y_anchor;
        bounds[3] = one;
        bounds[2] = one;
        bounds[1] = y_anchor;
        return;
    }
    if (v.st[0] != 3) {
        if (v.st[0] == 1) {
            x_divisor = 2.0f;
            x_anchor = 1.0f;
        } else {
            x_divisor = 2.0f;
            x_anchor = -1.0f;
        }
    }
    if (v.st[1] != 3) {
        if (v.st[1] == 2) {
            y_divisor = 2.0f;
            y_anchor = -1.0f;
        } else {
            y_divisor = 2.0f;
            y_anchor = 1.0f;
        }
    }
    model = widget3d_archive_find(element->model_set, element->model_id);
    widget3d_measure(element->scale_x, element->scale_y, element->frame, model, &v.w[0], &v.w[1]);
    width = v.w[0] / gui_screen_width_003F2158[0];
    height = v.w[1] / gui_screen_height_003F2158[0];
    v.w[0] = width;
    v.w[1] = height;
    bounds[0] = x - width / x_divisor + x_anchor * width / x_divisor;
    bounds[1] = y - height / y_divisor + y_anchor * height / y_divisor;
    bounds[2] = bounds[0] + width;
    bounds[3] = bounds[1] + height;
}
/* localdecomp:end func_003F22E0 */

/* localdecomp:start func_003F2500 */
/* Calls the function stored at +0x34 of the element, if there is one, with arg. Returns 0. */
s32 model_widget_update(void *element, s32 arg) {
    void (*callback_fn)(s32) = *(void (**)(s32))((u8 *)element + 0x34);
    if (callback_fn != 0) {
        callback_fn(arg);
    }
    return 0;
}
/* localdecomp:end func_003F2500 */

/* localdecomp:start func_003F2530 */
extern char gui_object_vtable[];
extern s32 operator_delete();
/* Destructor of the model element: restores the base element's virtual table and frees the
   object when bit 0 of flags is set. */
void model_widget_destroy(u8 *element, s32 flags) { *(u8 **)(element + 8) = gui_object_vtable; if (flags & 1) operator_delete(element); }
/* localdecomp:end func_003F2530 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003F2560);

/* localdecomp:start func_003F25A0 */
/* Sets up a fixed-size block pool over the buffer: stores the block size, buffer and buffer
   size, and empties the free list and counters. */
void block_pool_init(s32 *pool, s32 block_size, s32 buffer, s32 buffer_size) {
    pool[1] = buffer;
    pool[2] = buffer_size;
    pool[3] = block_size;
    pool[6] = 0;
    pool[4] = 0;
    pool[5] = 0;
}
/* localdecomp:end func_003F25A0 */

/* localdecomp:start func_003F25C0 */
extern u8 block_pool_vtable_boot[];
/* Constructs an empty block pool: sets its virtual table and zeroes all its fields. Returns it. */
void **block_pool_construct(void **pool) { pool[1] = 0; pool[0] = block_pool_vtable_boot; pool[2] = 0; pool[3] = 0; pool[6] = 0; pool[4] = 0; pool[5] = 0; return pool; }
/* localdecomp:end func_003F25C0 */
