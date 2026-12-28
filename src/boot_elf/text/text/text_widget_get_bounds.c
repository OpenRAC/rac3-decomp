#include "common.h"
#include "version.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/text/text_widget_get_bounds.h"
#include "structs/boot_elf_records.h"
#include "structs/gui.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"
#include "structs/text_types.h"
#include "structs/gui_handlers.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 text_box_widget_set_alignment(u8 *arg0, s32, s32);
extern void *text_box_widget_construct();
extern void text_box_widget_set_color(void *, s32);
extern void text_box_widget_set_line_spacing(void *, f32);
extern void text_box_widget_set_font(void *, s32);
/* --- end of declarations from other files --- */

extern void text_box_widget_set_scroll_offset(u8 *, s32, f32, f32);

extern s32 gui_element_test_flags();
extern void gui_element_get_alignment_front();
typedef struct S_3E6CE8 S_3E6CE8;
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ s32 (*fn)(S_3E6CE8 *, s32);
} V_3E6CE8;
struct S_3E6CE8 {
    /* 0x00 */ u8 pad[8];
    /* 0x08 */ V_3E6CE8 *vt;
    /* 0x0C */ u8 p2[0x4A-0xC];
    /* 0x4A */ s16 unk_4A;
};
typedef struct S_3E7EC8 S_3E7EC8;
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ s32 (*unk_10)(S_3E7EC8 *, s32);
} V_3E7EC8;
struct S_3E7EC8 {
    /* 0x00 */ u8 pad[8];
    /* 0x08 */ V_3E7EC8 *vt;
};
extern s32 gui_element_test_flags(void *, s32);
extern char gui_object_vtable[];
extern f32 gui_screen_width;
extern s32 *gui_manager_init();
typedef struct {
    /* 0x00 */ s32 (*unk_00)();
    /* 0x04 */ s32 (*unk_04)();
    /* 0x08 */ s32 (*unk_08)();
} VT_3E89F0;
void **gui_manager_pool(s32 *, s32);
extern s32 mem_set(void *, s32, s32);
typedef struct O_3E8EC8 O_3E8EC8F;
typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ void (*unk_20)(O_3E8EC8F *, s32, f32 *, s32);
} V_3E8EC8;
typedef struct O_3E8EC8 { u8 unk_00[8]; V_3E8EC8 *unk_08; u8 unk_0C[0x20]; struct { s32 *e[1]; u8 pad[0x44]; s32 n; } *unk_2C; } O_3E8EC8;
extern s32 gui_element_is_kind_front(s32, s32);
extern s32 operator_delete();

/* localdecomp:start func_003F05C8 */
typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 y0;
    /* 0x08 */ f32 x1;
    /* 0x0C */ f32 y1;
} TextWidgetGetBoundsGuiRect;
extern f32 gui_font_line_height;
extern void font_select(s32);
extern s32 text_width_forward(s32, s32, f32);
extern s32 text_widget_test_flag(void *, s32);
extern f32 font_fit_scale(s32, s32, s32, f32);
extern void gui_screen_get_scale_front(f32 *, f32 *);
/* Computes a text element's screen rectangle, as fractions of the screen, inside its parent
   rectangle. The string is measured (and shrunk to a maximum width if the element asks for it);
   with apply_align set, the element's alignment bits choose which side of its position the text
   hangs from. Flag 0x40 widens the rectangle to cover the drop shadow. */
void text_widget_get_bounds(struct GuiTextElement *text, TextWidgetGetBoundsGuiRect *parent, TextWidgetGetBoundsGuiRect *bounds, s32 apply_align)
{
    TextWidgetGetBoundsGuiRect shadow_rect;
    s32 h_align, v_align;
    f32 global_scale_x, global_scale_y;
    f32 y_divisor, y_anchor, x_anchor, text_width, x_divisor;

    switch (text->state) {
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
    if (text->text)
        text_width = (f32)text_width_forward(text->text, -1, 1.0f) / gui_screen_width;
    else
        text_width = 0.0f;
    y_divisor = 2.0f;
    y_anchor = 0.0f;
    x_divisor = 2.0f;
    x_anchor = 0.0f;
    if (apply_align) {
        h_align = 0;
        v_align = 0;
        gui_element_get_alignment_front(text, &h_align, &v_align);
        if (h_align != 3) {
            if (h_align == 1) {
                x_anchor = 1.0f;
            } else {
                x_divisor = -2.0f;
                x_anchor = 1.0f;
            }
        }
        if (v_align != 3) {
            if (v_align == 2) {
                y_divisor = -2.0f;
                y_anchor = 1.0f;
            } else {
                y_divisor = 2.0f;
                y_anchor = 1.0f;
            }
        }
    }
    text->scale_x = text->width;
    text->scale_y = text->height;
    if (text_widget_test_flag(text, 1)) {
        f32 shrink;
        if (text->text)
            shrink = font_fit_scale(text->text, -1, (s32)(text->max_width * gui_screen_width), text->min_scale);
        else
            shrink = 0.0f;
        text->scale_x *= shrink;
        text->scale_y *= shrink;
    }
    if (gui_element_test_flags(text, 0x2000)) {
        global_scale_x = 0.0f;
        global_scale_y = 0.0f;
        gui_screen_get_scale_front(&global_scale_x, &global_scale_y);
        text->scale_x *= global_scale_x;
        text->scale_y *= global_scale_y;
    }
    {
        f32 half_width = text->scale_x * text_width / x_divisor;
        f32 half_height = text->scale_y * gui_font_line_height / y_divisor;
        f32 offset_x = half_width * x_anchor, offset_y = half_height * y_anchor;
        bounds->unk_00 = text->x - half_width + offset_x;
        bounds->y0 = text->y - half_height + offset_y;
        bounds->x1 = text->x + half_width + offset_x;
        bounds->y1 = text->y + half_height + offset_y;
    }
    if (parent->unk_00 != 0.0f || parent->x1 != 1.0f || parent->y0 != 0.0f || parent->y1 != 1.0f) {
        f32 x0 = bounds->unk_00, y0 = bounds->y0, x1 = bounds->x1, y1 = bounds->y1;
        f32 nx = (parent->x1 - parent->unk_00) * x0 + parent->unk_00;
        f32 ny;
        bounds->unk_00 = nx;
        ny = (parent->y1 - parent->y0) * y0 + parent->y0;
        bounds->x1 = x1 + (nx - x0);
        bounds->y0 = ny;
        bounds->y1 = y1 + (ny - y0);
        if (gui_element_test_flags(text, 0x40)) {
            f32 shadow_x = text->shadow_x, shadow_y = text->shadow_y;
            mem_set(&shadow_rect, 0, 16);
            shadow_rect = *bounds;
            shadow_rect.unk_00 += shadow_x;
            shadow_rect.x1 += shadow_x;
            shadow_rect.y0 += shadow_y;
            shadow_rect.y1 += shadow_y;
            bounds->unk_00 = (shadow_rect.unk_00 < bounds->unk_00) ? shadow_rect.unk_00 : bounds->unk_00;
            bounds->x1 = (bounds->x1 < shadow_rect.x1) ? shadow_rect.x1 : bounds->x1;
            bounds->y1 = (bounds->y1 < shadow_rect.y1) ? shadow_rect.y1 : bounds->y1;
            bounds->y0 = (shadow_rect.y0 < bounds->y0) ? shadow_rect.y0 : bounds->y0;
        }
    }
}
/* localdecomp:end func_003F05C8 */

/* localdecomp:start func_003F0A10 */
/* Calls the function stored of the element, if there is one, with arg. Returns 0. */
s32 text_widget_update(void *element, s32 arg) {
    void (*callback_fn)(s32) = ((struct GuiSpriteElement *) element)->on_update;
    if (callback_fn != 0) {
        callback_fn(arg);
    }
    return 0;
}
/* localdecomp:end func_003F0A10 */

/* localdecomp:start func_003F0A40 */
/* Class test for the text element: returns 1 for class 2 and otherwise asks the base class
   (`gui_element_is_kind_front`). */
s32 text_widget_is_a(s32 element, s32 class_id) {
    if (class_id != 2) {
        return gui_element_is_kind_front(element, class_id);
    }
    return 1;
}
/* localdecomp:end func_003F0A40 */

/* localdecomp:start func_003F0A70 */
/* Destructor of the text element: restores the base element's virtual table and frees the object
   when bit 0 of flags is set. */
void gui_text_destroy_front(struct BarWidgetDestroyRecord *element, s32 flags) { element->block_8 = gui_object_vtable; if (flags & 1) operator_delete(element); }
/* localdecomp:end func_003F0A70 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003F0AA0);

/* localdecomp:start func_003F0AB8 */
/* Returns 3, the class number that the text box's class test (`text_box_widget_is_a`) accepts. */
s32 text_box_widget_get_type(void) {
    return 3;
}
/* localdecomp:end func_003F0AB8 */

typedef struct {
    s32 unk_00, unk_04, unk_08, unk_0C, unk_10, unk_14;
    s16 unk_18, unk_1A;
    s32 unk_1C;
    u8 unk_20;
    s16 unk_22;
    f32 unk_24, scale;
    s32 unk_2C, unk_30;
    u32 color, cursor_color;
    s32 unk_3C, unk_40, unk_44;
    u8 unk_48[2];
    u8 unk_4A;
    u8 unk_4B[0x56 - 0x4B];
    s16 scroll_timer;
    u8 font;
    u8 scroll_state, scrolled_once;
} O_3EB180;
typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ void *methods;
    /* 0x0C */ u8 unk_0C[0x2C - 0xC];
    /* 0x2C */ O_3EB180 *box;
    /* 0x30 */ u8 height_valid;
    /* 0x34 */ s32 text_height;
} T_3EB180;
extern CardScreenRecheckGuiManager gui_manager[];
extern void *gui_element_init();
extern void **gui_manager_pool();
/* localdecomp:start func_003F0AC0 */
extern u8 gui_text_box_vtable[];
extern void text_box_widget_set_scroll_speed(u8 *, f32);
extern void text_box_widget_set_start_delay(void *, s32);
extern void text_box_widget_set_end_delay(void *, s32);
extern void text_box_widget_set_flag(u8 *, s32, s32);
/* Constructs a text box element: allocates its 0x5C-byte text block and sets the defaults (grey
   color, scale 1, line height 0.03846 of the screen, scroll speed, alignment and flags). The
   block stays 0 if the allocator is missing. */
void *text_box_widget_construct(T_3EB180 *element) {
    extern void *__nw(s32, void *) __asm__("func_003F2740");
    void **allocator;
    O_3EB180 *box;
    CardScreenRecheckGuiManager *manager;
    s32 word;
    gui_element_init(element);
    {
        CardScreenRecheckGuiManager *global_manager;
        element->box = 0;
        element->methods = gui_text_box_vtable;
        global_manager = gui_manager;
        word = global_manager->unk_04;
        manager = global_manager;
        if (word == 0) manager = (CardScreenRecheckGuiManager *)gui_manager_init(manager);
    }
    allocator = gui_manager_pool((s32 *)manager, 1);
    element->height_valid = 0;
    element->text_height = 0;
    if (allocator != 0) {
        word = (s32)*allocator;
        box = __nw(0x5C, (void *)((VT_3E89F0 *)word)->unk_08(allocator, 0x5C));
        box->color = 0x80808080;
        box->unk_00 = 0;
        box->unk_04 = 0;
        box->unk_3C = 0;
        box->unk_40 = 0;
        box->unk_44 = 0;
        element->box = box;
        box->unk_24 = 1.0f;
        box->unk_0C = 0;
        box->unk_10 = 0;
        box->unk_14 = 0;
        box->unk_18 = 0;
        box->unk_1C = 0;
        box->unk_20 = 0;
        box->unk_22 = 0;
        box->unk_2C = 0;
        box->unk_30 = 0;
        box->unk_08 = 0;
        box->cursor_color = 0x80808080;
        box->unk_1A = -1;
        box->unk_4A = 0x10;
        box->scale = 1.0f;
        text_box_widget_set_color(element, 0x80808080);
        text_box_widget_set_scroll_offset((u8 *)element, 1, 0.0f, 0.0f);
        text_box_widget_set_alignment((u8 *)element, 0, 0);
        text_box_widget_set_line_spacing(element, BY_VERSION(0.03846f, 0.03846f, 0.050480768f));
        text_box_widget_set_font(element, 2);
        text_box_widget_set_scroll_speed((u8 *)element, 0.0005f);
        text_box_widget_set_start_delay(element, 0);
        text_box_widget_set_end_delay(element, 0);
        element->box->scroll_timer = 0;
        element->box->scroll_state = 0;
        text_box_widget_set_flag((u8 *)element, 4, 0);
        text_box_widget_set_flag((u8 *)element, 8, 0);
        text_box_widget_set_flag((u8 *)element, 0x10, 0);
        text_box_widget_set_flag((u8 *)element, 0x40, 1);
        element->box->scrolled_once = 0;
    }
    return element;
}
/* localdecomp:end func_003F0AC0 */
