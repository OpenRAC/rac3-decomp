#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_text_box_draw.h"
#include "structs/gui.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"
#include "structs/text_types.h"
#include "structs/gui_handlers.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3EAB38.c's earlier functions (tools/port_from_us.py) */
extern s32 gui_element_test_flags();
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
extern f32 gui_screen_width;
extern f32 gui_screen_height;
extern s32 *gui_manager_init();
void **gui_manager_pool(s32 *, s32);
typedef struct O_3E8EC8 O_3E8EC8F;
typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ void (*unk_20)(O_3E8EC8F *, s32, f32 *, s32);
} V_3E8EC8;
typedef struct O_3E8EC8 { u8 unk_00[8]; V_3E8EC8 *unk_08; u8 unk_0C[0x20]; struct { s32 *e[1]; u8 pad[0x44]; s32 n; } *unk_2C; } O_3E8EC8;
extern void gui_element_apply_rect_stub();
extern void **gui_manager_pool();
s32 *gui_manager_init(s32 *);
void **gui_manager_pool(s32 *, s32);
void operator_delete(void *);
void text_box_widget_set_flag(void *, s32, s32);

/* localdecomp:start func_003F10A8 */


typedef struct {
    s16 y0, y1, x0, x1, tx, ty, w, h, line_height, flags, scroll_x, scroll_y_fraction, shadow_x, shadow_y;
} GuiTextBoxDrawTextPrintArea;

extern f32 gui_draw_offset_x;
extern f32 gui_draw_offset_y;
extern s32 font_current_glyphs;
extern s32 default_text_font[];
extern void font_select(s32);
extern void gui_element_apply_rect_stub(void *, f32 *);
extern void text_box_widget_get_alignment(void *, s32 *, s32 *);
extern void text_box_draw_list_forward();
extern void text_box_draw_scaled();
extern void font_color_codes_off(void);
extern void font_color_codes_on(void);
extern void gui_set_gs_test(void);
extern long fx_tex0(s32);

/* Prints the text box's cursor string into the rectangle, all given as screen fractions. Returns
   the drawn size and the position of the marked character through the out pointers. */
static __inline__ void TextA_3EB728(GuiTextBoxDrawTextPrintArea *desc, f32 line_height, f32 text_y, f32 *out_width, f32 *out_cursor_x, unsigned long color, s32 length, s32 cursor_index, f32 left, f32 text_x, s32 text, f32 top, unsigned long cursor_color, f32 right, f32 scroll_x, f32 *out_height, f32 scroll_y, f32 *out_cursor_y, f32 bottom, f32 scale, s32 flags) {
    s32 cursor_x_pixels, cursor_y_pixels;
    f32 scroll_pixels;
    s32 scroll_whole;
    s32 scroll_fraction;
    cursor_x_pixels = 0;
    cursor_y_pixels = 0;
    desc->x0 = left * gui_screen_width;
    desc->x1 = right * gui_screen_width;
    desc->y0 = top * gui_screen_height;
    desc->y1 = bottom * gui_screen_height;
    desc->tx = text_x * gui_screen_width;
    if (flags & 2) desc->ty = (top + (bottom - top) * 0.5f) * gui_screen_height;
    else desc->ty = text_y * gui_screen_height;
    scroll_pixels = scroll_y * gui_screen_height;
    scroll_whole = scroll_pixels;
    desc->ty += scroll_whole;
    desc->h = 0;
    desc->w = 0;
    desc->flags = flags;
    scroll_fraction = (scroll_pixels - scroll_whole) * 16.0f;
    if (scroll_x != 0.0f || scroll_y != 0.0f) desc->flags = flags | 8;
    desc->scroll_y_fraction = scroll_fraction;
    desc->line_height = line_height * gui_screen_height;
    desc->scroll_x = (s32)(scroll_x * gui_screen_width) << 4;
    ((void (*)(void *, unsigned long, s32, s32, long, void *, s32, unsigned long, f32, s32 *, s32 *))text_box_draw_list_forward)(desc, color, text, length, fx_tex0(1), default_text_font, cursor_index, cursor_color, scale, &cursor_x_pixels, &cursor_y_pixels);
    *out_width = desc->w;
    *out_height = desc->h;
    *out_cursor_x = (f32)cursor_x_pixels / gui_screen_width + gui_draw_offset_x;
    *out_cursor_y = (f32)cursor_y_pixels / gui_screen_height + gui_draw_offset_y;
    gui_set_gs_test();
}

/* Prints (or, with flag 4, probably only measures) the text box's string in the rectangle, with
   a shadow offset. All lengths are screen fractions; the drawn size comes back through out_width
   and out_height. */
static __inline__ void TextB_3EB728(GuiTextBoxDrawTextPrintArea *desc, f32 text_x, f32 *out_width, f32 left, s32 flags, f32 shadow_x, f32 line_height, s32 text, f32 top, f32 right, f32 *out_height, unsigned long color, f32 bottom, f32 scroll_x, f32 shadow_y, f32 text_y, f32 scroll_y, unsigned long shadow_color, f32 scale) {
    f32 scroll_pixels;
    s32 scroll_whole;
    s32 scroll_fraction;
    desc->x0 = left * gui_screen_width;
    desc->x1 = right * gui_screen_width;
    desc->y0 = top * gui_screen_height;
    desc->y1 = bottom * gui_screen_height;
    desc->tx = text_x * gui_screen_width;
    desc->shadow_x = shadow_x * gui_screen_width;
    desc->shadow_y = shadow_y * gui_screen_width;
    if (flags & 2) desc->ty = (top + (bottom - top) * 0.5f) * gui_screen_height;
    else desc->ty = text_y * gui_screen_height;
    scroll_pixels = scroll_y * gui_screen_height;
    scroll_whole = scroll_pixels;
    desc->ty += scroll_whole;
    desc->h = 0;
    desc->w = 0;
    desc->flags = flags;
    scroll_fraction = (scroll_pixels - scroll_whole) * 16.0f;
    if (scroll_x != 0.0f || scroll_y != 0.0f) desc->flags = flags | 8;
    desc->scroll_y_fraction = scroll_fraction;
    desc->line_height = line_height * gui_screen_height;
    desc->scroll_x = (s32)(scroll_x * gui_screen_width) << 4;
    ((void (*)(void *, unsigned long, s32, s32, s32, s32, unsigned long, f32))text_box_draw_scaled)(desc, color, text, -1, 0, font_current_glyphs, shadow_color, scale);
    *out_width = desc->w / gui_screen_width;
    *out_height = desc->h / gui_screen_height;
    gui_set_gs_test();
}

/* Draws a text box element inside the parent rectangle, with its drop shadow. A string taller
   than the box is scrolled upwards: it waits, moves up, rests, and starts over. */
void text_box_widget_draw(struct GuiTextBoxElement *element, s32 parent) {
    f32 bounds[4];
    GuiTextBoxDrawTextPrintArea desc;
    s32 center_x;
    s32 center_y;
    f32 text_width;
    f32 text_height;
    f32 text_x;
    f32 top;
    f32 shadow_x;
    f32 shadow_y;
    s32 flags;
    struct GuiTextBoxContent *p;

    if (element->content->text == 0 && element->content->cursor_text == 0) return;
    switch (element->content->font) {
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
    element->methods->get_bounds(element, parent, bounds, 1);
    gui_element_apply_rect_stub(element, bounds);
    {
        f32 dx;
        dx = bounds[2] - bounds[0];
        text_x = bounds[0];
        if (element->content->flags & 1) text_x += dx * 0.5f;
    }
    top = bounds[1];
    text_width = 0.0f;
    text_height = 0.0f;
    text_box_widget_get_alignment(element, &center_x, &center_y);
    flags = center_x == 1;
    if (center_y == 1) flags |= 2;
    if (gui_element_test_flags(element, 0x40)) flags |= 0x20;
    shadow_x = element->shadow_x;
    shadow_y = element->shadow_y;
    if (gui_element_test_flags(element, 0x40)) {
        if (element->content->cursor_length == 0) goto check4;
        font_color_codes_off();
        {
        struct GuiTextBoxContent *box = element->content;
        TextA_3EB728(&desc, box->line_height, top + shadow_y, &text_width, &box->cursor_x, element->shadow_colour, box->cursor_length, box->cursor_index, bounds[0] + shadow_x, text_x + shadow_x, box->cursor_text, bounds[1] + shadow_y, element->shadow_colour, bounds[2] + shadow_x, box->scroll_x, &text_height, box->scroll_y, &box->cursor_y, bounds[3] + shadow_y, box->scale, flags);
        }
        font_color_codes_on();
    }
    p = element->content;
    if (p->cursor_length == 0) {
check4:
        if (element->content->flags & 4) {
            /* A first pass measures the text's height, to decide whether it has to scroll. */
            flags |= 4;
            TextB_3EB728(&desc, text_x, &text_width, bounds[0], flags, shadow_x, element->content->line_height, element->content->text, bounds[1], bounds[2], &text_height, element->content->colour, bounds[3], element->content->scroll_x, shadow_y, top, element->content->scroll_y, element->shadow_colour, element->content->scale);
            flags &= ~4;
            if (bounds[3] - bounds[1] < text_height) {
                switch (element->content->scroll_state) {
                case 0:
                    if (element->content->scrolled_once == 0 && (element->content->flags & 0x40)) element->content->scroll_y = (bounds[3] - bounds[1]) + 0.005f;
                    if ((s16)--element->content->scroll_timer > 0) break;
                    element->content->scroll_timer = 0;
                    element->content->scroll_state++;
                    if (element->content->scrolled_once != 0) {
                        f32 start_offset;
                        f32 next_offset;
                        if (element->content->flags & 0x40) start_offset = (bounds[3] - bounds[1]) + 0.005f;
                        else start_offset = element->content->scroll_y;
                        next_offset = 0.0f;
                        if (!(element->content->flags & 0x10)) next_offset = start_offset;
                        element->content->scroll_y = next_offset;
                    } else {
                        element->content->scrolled_once = 1;
                    }
                    /* fallthrough */
                case 1:
                    if (text_height + bounds[1] + element->content->scroll_y < bounds[1]) {
                        element->content->scroll_y = element->content->scroll_y - element->content->scroll_speed;
                        element->content->scroll_timer = element->content->end_delay;
                        element->content->scroll_state++;
                    } else {
                        element->content->scroll_y = element->content->scroll_y - element->content->scroll_speed;
                    }
                    break;
                case 2:
                    if ((s16)--element->content->scroll_timer > 0) break;
                    element->content->scroll_timer = element->content->start_delay;
                    element->content->scroll_state = 0;
                    {
                        f32 start_offset;
                        struct GuiTextBoxContent *box = element->content;
                        if (!(box->flags & 0x10)) start_offset = (bounds[3] - bounds[1]) + 0.005f;
                        else start_offset = 0.0f;
                        box->scroll_y = start_offset;
                    }
                    break;
                }
            }
        }
        TextB_3EB728(&desc, text_x, &text_width, bounds[0], flags, shadow_x, element->content->line_height, element->content->text, bounds[1], bounds[2], &text_height, element->content->colour, bounds[3], element->content->scroll_x, shadow_y, top, element->content->scroll_y, element->shadow_colour, element->content->scale);
        element->height_valid = 1;
        element->text_height = text_height;

    } else {
        TextA_3EB728(&desc, p->line_height, top, &text_width, &p->cursor_x, p->colour, p->cursor_length, p->cursor_index, bounds[0], text_x, p->cursor_text, bounds[1], p->cursor_colour, bounds[2], p->scroll_x, &text_height, p->scroll_y, &p->cursor_y, bounds[3], p->scale, flags);
    }
}
/* localdecomp:end func_003F10A8 */
