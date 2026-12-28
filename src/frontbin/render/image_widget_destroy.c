#include "common.h"
#include "version.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/render/image_widget_destroy.h"
#include "structs/frontbin_records.h"
#include "structs/boot_elf_records.h"
#include "structs/gui.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void text_widget_set_flag(u8 *p, u8, s32);
extern s32 text_box_widget_set_alignment(u8 *arg0, s32, s32);
extern void *text_box_widget_construct();
extern void text_box_widget_set_color(void *, s32);
extern void text_box_widget_set_line_spacing(void *, f32);
extern void text_box_widget_set_font(void *, s32);
/* --- end of declarations from other files --- */

extern struct GuiTextElement *gui_text_construct_front();
extern void text_widget_set_fit(struct GuiTextElement *p, f32, f32);
extern void text_box_widget_set_scroll_offset(u8 *, s32, f32, f32);

/* declarations of 3EE160.c's earlier functions */
extern s32 mem_set(void *, s32, s32);
extern s32 gui_element_test_flags(void *p, s32 mask);
extern void gui_element_get_alignment_front(void *p, s32 *a, s32 *b);
extern s32 gui_element_is_kind_front(s32 p, s32 k);
extern void gui_element_apply_rect_stub(void *a, f32 *b);

/* localdecomp:start func_003EFEB8 */
extern char gui_object_vtable[];
extern s32 operator_delete();
/* Destroys an image widget: restores the root vtable and frees it if bit 0 of f is set. */
void image_widget_destroy(struct BarWidgetDestroyRecord *widget, s32 flags) { widget->block_8 = gui_object_vtable; if (flags & 1) operator_delete(widget); }
/* localdecomp:end func_003EFEB8 */

LINKER_REMNANT("asm/remnants", func_003EFEE8);

/* localdecomp:start func_003EFF10 */
/* Returns 2, the type id of the text widget. */
s32 text_widget_get_type(void) {
    return 2;
}
/* localdecomp:end func_003EFF10 */

/* localdecomp:start func_003EFF18 */
extern void gui_element_init_003EFF18(void);
extern u8 gui_text_vtable[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x44];
    /* 0x44 */ u8 unk_44;
} ImageWidgetDestroyWidget;

/* Constructs a text widget over the base widget: no string or callback, gray color, font 2 and
   scale 1. Returns arg0. */
struct GuiTextElement *gui_text_construct_front(struct GuiTextElement *widget) {
    gui_element_init_003EFF18();
    ((s32 *)widget->methods) = gui_text_vtable;
    (widget->colour) = 0x80808080;
#ifdef VERSION_ASIA
    (widget->unk_44) = 2;
#endif
    (widget->unk_54) = 0x10;
    (widget->children) = 0;
    (widget->unk_30) = 0;
    (widget->unk_38) = 0;
    (widget->text) = 0;
    (widget->unk_40) = 0;
#ifndef VERSION_ASIA
    (widget->unk_44) = 0;
#endif
    (widget->max_width) = 0;
    (widget->min_scale) = 1.0f;
    (widget->on_update) = 0;
    (widget->scale_x) = 1.0f;
    (widget->scale_y) = 1.0f;
    (widget->state) = 2;
    return widget;
}
/* localdecomp:end func_003EFF18 */

/* localdecomp:start func_003EFFA0 */
/* Sets or clears the mask bits in the text widget's own flag byte. */
void text_widget_set_flag(u8 *widget, u8 mask, s32 set) {
    if (set != 0) {
        widget[0x44] |= mask;
    } else {
        widget[0x44] &= ~mask;
    }
}
/* localdecomp:end func_003EFFA0 */

/* localdecomp:start func_003EFFD0 */
/* Returns whether any of the mask bits are set in the text widget's flag byte. */
s32 text_widget_test_flag(ImageWidgetDestroyWidget *widget, s32 mask) {
    s32 mask_byte = mask & 0xff;
    return (widget->unk_44 & mask_byte) != 0;
}
/* localdecomp:end func_003EFFD0 */

/* localdecomp:start func_003EFFE8 */
/* Sets the text widget's width limit (a screen fraction) and the smallest scale it may be shrunk
   to in order to fit it. */
void text_widget_set_fit(struct GuiTextElement *widget, f32 max_width, f32 min_scale) {
    widget->max_width = max_width;
    widget->min_scale = min_scale;
}
/* localdecomp:end func_003EFFE8 */

/* localdecomp:start func_003EFFF8 */
/* Moves the text widget's position to the center of rect (left, top, right, bottom). */
void text_widget_center_on(struct GuiElement *widget, f32 *rect) {
    widget->x = rect[0] + (rect[2] - rect[0]) * 0.5f;
    widget->y = rect[1] + (rect[3] - rect[1]) * 0.5f;
}
/* localdecomp:end func_003EFFF8 */

/* localdecomp:start func_003F0038 */
typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ struct GuiElementMethods *vt;
    /* 0x0C */ u8 unk_0C[0x14];
    /* 0x20 */ f32 shadow_dx;
    /* 0x24 */ f32 shadow_dy;
    /* 0x28 */ u32 shadow_color;
    /* 0x2C */ u8 unk_2C[0x10];
    /* 0x3C */ s32 text;
    /* 0x40 */ u8 unk_40[0x10];
    /* 0x50 */ u32 color;
    /* 0x54 */ u8 unk_54[8];
    /* 0x5C */ f32 scale_x;
    /* 0x60 */ f32 scale_y;
} GuiTextDrawView;
extern f32 gui_screen_width;
extern f32 gui_screen_height;
extern f32 gui_font_center_offset;
extern void font_draw_string(unsigned long, s32, s32, s32, s32, unsigned long, f32, f32, f32, f32, f32, f32);
/* Draws a text widget's string centered in its rectangle at the scale the bounds computed, with
   a drop shadow if flag 0x40 is set. Does nothing without a string. */
void gui_text_draw_front(GuiTextDrawView *widget, s32 parent_rect) {
    f32 bounds[4];
    f32 center_y, center_x, scale_y, half_line;
    f32 shadow_dx, shadow_dy, zero;
    s32 has_shadow;
    unsigned long color, shadow_color; s32 text; f32 scale_x;
    if (widget->text == 0) return;
    zero = 0.0f; shadow_dx = 0.0f; has_shadow = 0; shadow_dy = 0.0f;
    widget->vt->get_bounds(widget, parent_rect, bounds, 1);
    gui_element_apply_rect_stub(widget, bounds);
    center_x = bounds[0] + (bounds[2] - bounds[0]) * 0.5f;
    center_y = bounds[1] + (bounds[3] - bounds[1]) * 0.5f;
    if (gui_element_test_flags(widget, 0x40)) {
        shadow_dx = widget->shadow_dx;
        has_shadow = 1;
        shadow_dy = widget->shadow_dy;
    }
    scale_y = widget->scale_y;
    half_line = gui_font_center_offset * scale_y;
    shadow_color = widget->shadow_color; text = widget->text; scale_x = widget->scale_x; color = widget->color;
    if (has_shadow) {
        font_draw_string(color, text, -1, 1, has_shadow, shadow_color,
            (f32)(s32)(center_x * gui_screen_width), (f32)(s32)((center_y - half_line) * gui_screen_height),
            scale_x, scale_y * 1.0769231f, shadow_dx * gui_screen_width, shadow_dy * gui_screen_height);
    } else {
        font_draw_string(color, text, -1, 1, has_shadow, shadow_color,
            (f32)(s32)(center_x * gui_screen_width), (f32)(s32)((center_y - half_line) * gui_screen_height),
            scale_x, scale_y * 1.0769231f, zero, zero);
    }
}
/* localdecomp:end func_003F0038 */

extern void gui_element_apply_rect_stub();
/* localdecomp:start func_003F0210 */
typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 shadow_dx;
    /* 0x24 */ f32 shadow_dy;
    /* 0x28 */ u8 pad28[0x14];
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ u8 pad40[8];
    /* 0x48 */ f32 max_width;
    /* 0x4C */ f32 min_scale;
    /* 0x50 */ u8 pad50[8];
    /* 0x58 */ s32 state;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
} GuiTextBoundsView;
extern f32 gui_font_line_height;
extern f32 gui_screen_width_003F0210[];
extern void font_select(s32);
extern s32 text_width_forward(s32, s32, f32);
extern f32 font_fit_scale(s32, s32, s32, f32);
extern void gui_screen_get_scale_front(f32 *, f32 *);
__asm__(".extern D_001D9698, 4");
/* Computes a text widget's rectangle from the width of its string and the line height, anchored
   at its position by its alignment bits, and stores the final x and y scale. The scale may be
   shrunk to fit the width limit (widget flag 1) and multiplied by two global factors (flag
   0x2000); the result is then moved into parent_rect and grown to cover a drop shadow. */
void text_widget_get_bounds(GuiTextBoundsView *widget, f32 *parent_rect, f32 *bounds, s32 use_alignment) {
    f32 shadow_bounds[4];
    f32 divisor_y;
    f32 anchor_y;
    f32 divisor_x;
    f32 anchor_x;
    f32 text_width;
    f32 fit;
    f32 global_scale_x, global_scale_y;
    f32 half_width, half_height, shadow_dx, shadow_dy;
    f32 x0, y0, x1, y1, nx, ny;
    s32 align_x, align_y;

    switch (widget->state) {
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
    if (widget->unk_3C) {
        text_width = (f32)text_width_forward(widget->unk_3C, -1, 1.0f) / gui_screen_width_003F0210[0];
    } else {
        text_width = 0.0f;
    }
    divisor_y = 2.0f;
    anchor_y = 0.0f;
    divisor_x = divisor_y;
    anchor_x = anchor_y;
    if (use_alignment) {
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
    widget->unk_5C = widget->unk_18;
    widget->unk_60 = widget->unk_1C;
    if (text_widget_test_flag(widget, 1)) {
        if (widget->unk_3C) {
            fit = font_fit_scale(widget->unk_3C, -1, (s32)(widget->max_width * gui_screen_width), widget->min_scale);
        } else {
            fit = 0.0f;
        }
        widget->unk_5C *= fit;
        widget->unk_60 *= fit;
    }
    if (gui_element_test_flags(widget, 0x2000)) {
        global_scale_x = 0.0f;
        global_scale_y = 0.0f;
        gui_screen_get_scale_front(&global_scale_x, &global_scale_y);
        widget->unk_5C *= global_scale_x;
        widget->unk_60 *= global_scale_y;
    }
    half_width = widget->unk_5C * text_width / divisor_x;
    half_height = widget->unk_60 * gui_font_line_height / divisor_y;
    bounds[0] = (widget->unk_10 - half_width) + half_width * anchor_x;
    bounds[1] = (widget->unk_14 - half_height) + half_height * anchor_y;
    bounds[2] = (widget->unk_10 + half_width) + half_width * anchor_x;
    bounds[3] = (widget->unk_14 + half_height) + half_height * anchor_y;
    /* A full-screen parent leaves the rectangle as it is, and also skips the shadow expansion. */
    if (parent_rect[0] == 0.0f && parent_rect[2] == 1.0f && parent_rect[1] == 0.0f && parent_rect[3] == 1.0f) {
        return;
    }
    x0 = bounds[0];
    y0 = bounds[1];
    x1 = bounds[2];
    y1 = bounds[3];
    nx = (parent_rect[2] - parent_rect[0]) * x0 + parent_rect[0];
    bounds[0] = nx;
    ny = (parent_rect[3] - parent_rect[1]) * y0 + parent_rect[1];
    bounds[2] = x1 + (nx - x0);
    bounds[1] = ny;
    bounds[3] = y1 + (ny - y0);
    if (gui_element_test_flags(widget, 0x40)) {
        shadow_dx = widget->shadow_dx;
        shadow_dy = widget->shadow_dy;
        mem_set(shadow_bounds, 0, 0x10);
        *(GuiSpriteBoundsCopy *)shadow_bounds = *(GuiSpriteBoundsCopy *)bounds;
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
/* localdecomp:end func_003F0210 */

/* localdecomp:start func_003F0658 */
/* Updates a text widget: calls its callback, if it has one, with a. Returns 0. */
s32 text_widget_update(void *widget, s32 arg) {
    void (*callback)(s32) = ((struct GuiSpriteElement *) widget)->on_update;
    if (callback != 0) {
        callback(arg);
    }
    return 0;
}
/* localdecomp:end func_003F0658 */

/* localdecomp:start func_003F0688 */
/* Returns whether the text widget is of type id k: its own id 2, or one its base class accepts. */
s32 text_widget_is_a(s32 widget, s32 type_id) {
    if (type_id != 2) {
        return gui_element_is_kind_front(widget, type_id);
    }
    return 1;
}
/* localdecomp:end func_003F0688 */

/* localdecomp:start func_003F06B8 */
/* Destroys a text widget: restores the root vtable and frees it if bit 0 of f is set. */
void gui_text_destroy_front(struct BarWidgetDestroyRecord *widget, s32 flags) { widget->block_8 = gui_object_vtable; if (flags & 1) operator_delete(widget); }
/* localdecomp:end func_003F06B8 */

LINKER_REMNANT("asm/remnants", func_003F06E8);

/* localdecomp:start func_003F0700 */
/* Returns 3, the type id of the text box widget. */
s32 text_box_widget_get_type(void) {
    return 3;
}
/* localdecomp:end func_003F0700 */

extern CardScreenRecheckGuiManager gui_manager[];
extern s32 *gui_manager_init();
extern void *gui_element_init_003F0708();
extern void **gui_manager_pool();
/* localdecomp:start func_003F0708 */
extern u8 text_box_widget_vtable[];
extern void *__nw(s32, s32) __asm__("func_003F2388");
extern void text_box_widget_set_scroll_speed(u8 *, f32);
extern void text_box_widget_set_start_delay(struct GuiTextBoxElement *, s32);
extern void text_box_widget_set_end_delay(u8 *, s32);
extern void text_box_widget_set_flag(u8 *, s32, s32);
/* Constructs a text box widget over the base widget and allocates its text settings from the
   second allocator of the GUI, then sets the defaults: gray text, top left alignment, font 2 and
   scroll restart on a new string. Returns p; the settings are left unallocated if there is no
   allocator. */
void *text_box_widget_construct(struct GuiTextBoxElement *widget) {
    void **allocator;
    struct GuiTextBoxContent *settings;
    CardScreenRecheckGuiManager *gui_ref;
    s32 v;
    gui_element_init_003F0708(widget);
    {
        CardScreenRecheckGuiManager *gui;
        widget->content = 0;
        widget->methods = text_box_widget_vtable;
        gui = gui_manager;
        v = gui->unk_04;
        gui_ref = gui;
        if (v == 0) gui_ref = (CardScreenRecheckGuiManager *)gui_manager_init(gui_ref);
    }
    allocator = gui_manager_pool(gui_ref, 1);
    widget->height_valid = 0;
    widget->text_height = 0;
    if (allocator != 0) {
        v = (s32)*allocator;
        settings = __nw(0x5C, ((GuiHeapAllocVtable *)v)->unk_08(allocator, 0x5C));
        settings->colour = 0x80808080;
        settings->unk_00 = 0;
        settings->unk_04 = 0;
        settings->scroll_x = 0;
        settings->scroll_y = 0;
        settings->line_height = 0;
        widget->content = settings;
        settings->unk_24 = 1.0f;
        settings->unk_0C = 0;
        settings->text = 0;
        settings->cursor_text = 0;
        settings->cursor_length = 0;
        settings->unk_1C = 0;
        settings->unk_20 = 0;
        settings->unk_22 = 0;
        settings->cursor_x = 0;
        settings->cursor_y = 0;
        settings->unk_08 = 0;
        settings->cursor_colour = 0x80808080;
        settings->cursor_index = -1;
        settings->unk_4A = 0x10;
        settings->scale = 1.0f;
        text_box_widget_set_color(widget, 0x80808080);
        text_box_widget_set_scroll_offset((u8 *)widget, 1, 0.0f, 0.0f);
        text_box_widget_set_alignment((u8 *)widget, 0, 0);
        text_box_widget_set_line_spacing(widget, BY_VERSION(0.03846f, 0.03846f, 0.050480768f));
        text_box_widget_set_font(widget, 2);
        text_box_widget_set_scroll_speed((u8 *)widget, 0.0005f);
        text_box_widget_set_start_delay(widget, 0);
        text_box_widget_set_end_delay((u8 *)widget, 0);
        widget->content->scroll_timer = 0;
        widget->content->scroll_state = 0;
        text_box_widget_set_flag((u8 *)widget, 4, 0);
        text_box_widget_set_flag((u8 *)widget, 8, 0);
        text_box_widget_set_flag((u8 *)widget, 0x10, 0);
        text_box_widget_set_flag((u8 *)widget, 0x40, 1);
        widget->content->scrolled_once = 0;
    }
    return widget;
}
/* localdecomp:end func_003F0708 */

s32 *gui_manager_init(s32 *);
void **gui_manager_pool(s32 *, s32);
void operator_delete_003F08E0(void *);
