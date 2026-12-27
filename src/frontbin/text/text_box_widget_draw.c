#include "common.h"
#include "names/frontbin.h"
#include "structs/gui.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_003F0CF0 */


typedef struct {
    s16 y0, y1, x0, x1, tx, ty, w, h, f30, flags, f34, sixteenths, f38, f3A;
} TextPrintArea;

extern f32 gui_offset_x;
extern f32 gui_offset_y;
extern f32 gui_screen_width;
extern f32 gui_screen_height;
extern s32 current_font_tables;
extern s32 gui_default_font[];
extern void font_select(s32);
extern void gui_element_apply_rect_stub(void *, f32 *);
extern void text_box_widget_get_alignment(void *, s32 *, s32 *);
extern s32 gui_element_test_flags(void *, s32);
extern void text_box_draw_list_forward();
extern void text_box_draw_scaled();
extern void font_color_codes_off(void);
extern void font_color_codes_on(void);
extern void gui_set_gs_test(void);
extern long fx_tex0(s32);

/* Fills the text box layout record from screen fractions and draws the string through the path
   that also reports the position where the text ended. Stores that position and the measured
   size. */
static __inline__ void TextA_3EB728(TextPrintArea *box, f32 line_spacing, f32 text_y, f32 *width, f32 *end_x, unsigned long color, s32 dd, s32 g, f32 left, f32 text_x, s32 text, f32 top, unsigned long shadow_color, f32 right, f32 scroll_x, f32 *height, f32 scroll_y, f32 *end_y, f32 bottom, f32 scale, s32 flags) {
    s32 end_pixel_x, end_pixel_y;
    f32 scroll_y_pixels;
    s32 whole_pixels;
    s32 sixteenths;
    end_pixel_x = 0;
    end_pixel_y = 0;
    box->x0 = left * gui_screen_width;
    box->x1 = right * gui_screen_width;
    box->y0 = top * gui_screen_height;
    box->y1 = bottom * gui_screen_height;
    box->tx = text_x * gui_screen_width;
    if (flags & 2) box->ty = (top + (bottom - top) * 0.5f) * gui_screen_height;
    else box->ty = text_y * gui_screen_height;
    scroll_y_pixels = scroll_y * gui_screen_height;
    whole_pixels = scroll_y_pixels;
    box->ty += whole_pixels;
    box->h = 0;
    box->w = 0;
    box->flags = flags;
    sixteenths = (scroll_y_pixels - whole_pixels) * 16.0f;
    if (scroll_x != 0.0f || scroll_y != 0.0f) box->flags = flags | 8;
    box->sixteenths = sixteenths;
    box->f30 = line_spacing * gui_screen_height;
    box->f34 = (s32)(scroll_x * gui_screen_width) << 4;
    ((void (*)(void *, unsigned long, s32, s32, long, void *, s32, unsigned long, f32, s32 *, s32 *))text_box_draw_list_forward)(box, color, text, dd, fx_tex0(1), gui_default_font, g, shadow_color, scale, &end_pixel_x, &end_pixel_y);
    *width = box->w;
    *height = box->h;
    *end_x = (f32)end_pixel_x / gui_screen_width + gui_offset_x;
    *end_y = (f32)end_pixel_y / gui_screen_height + gui_offset_y;
    gui_set_gs_test();
}

/* Fills the text box layout record from screen fractions, draws the string (or only measures it
   when flag 4 is set) and stores its size as screen fractions. */
static __inline__ void TextB_3EB728(TextPrintArea *box, f32 text_x, f32 *width, f32 left, s32 flags, f32 shadow_dx, f32 line_spacing, s32 text, f32 top, f32 right, f32 *height, unsigned long color, f32 bottom, f32 scroll_x, f32 shadow_dy, f32 text_y, f32 scroll_y, unsigned long shadow_color, f32 scale) {
    f32 scroll_y_pixels;
    s32 whole_pixels;
    s32 sixteenths;
    box->x0 = left * gui_screen_width;
    box->x1 = right * gui_screen_width;
    box->y0 = top * gui_screen_height;
    box->y1 = bottom * gui_screen_height;
    box->tx = text_x * gui_screen_width;
    box->f38 = shadow_dx * gui_screen_width;
    box->f3A = shadow_dy * gui_screen_width;
    if (flags & 2) box->ty = (top + (bottom - top) * 0.5f) * gui_screen_height;
    else box->ty = text_y * gui_screen_height;
    scroll_y_pixels = scroll_y * gui_screen_height;
    whole_pixels = scroll_y_pixels;
    box->ty += whole_pixels;
    box->h = 0;
    box->w = 0;
    box->flags = flags;
    sixteenths = (scroll_y_pixels - whole_pixels) * 16.0f;
    if (scroll_x != 0.0f || scroll_y != 0.0f) box->flags = flags | 8;
    box->sixteenths = sixteenths;
    box->f30 = line_spacing * gui_screen_height;
    box->f34 = (s32)(scroll_x * gui_screen_width) << 4;
    ((void (*)(void *, unsigned long, s32, s32, s32, s32, unsigned long, f32))text_box_draw_scaled)(box, color, text, -1, 0, current_font_tables, shadow_color, scale);
    *width = box->w / gui_screen_width;
    *height = box->h / gui_screen_height;
    gui_set_gs_test();
}

/*
 * Draws a text box widget, with alignment and drop shadow. With scrolling on, text taller than the
 * box is scrolled up over time, pausing at the start and end. A second string is drawn by the
 * other text path when its value is set.
 */
void text_box_widget_draw(struct GuiTextBoxElement *widget, s32 parent_rect) {
    f32 bounds[4];
    TextPrintArea box;
    s32 center_x;
    s32 center_y;
    f32 width;
    f32 height;
    f32 x;
    f32 y;
    f32 shadow_dx;
    f32 shadow_dy;
    s32 flags;
    struct GuiTextBoxContent *settings;

    if (widget->content->text == 0 && widget->content->cursor_text == 0) return;
    switch (widget->content->font) {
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
    widget->methods->get_bounds(widget, parent_rect, bounds, 1);
    gui_element_apply_rect_stub(widget, bounds);
    {
        f32 dx;
        dx = bounds[2] - bounds[0];
        x = bounds[0];
        if (widget->content->flags & 1) x += dx * 0.5f;
    }
    y = bounds[1];
    width = 0.0f;
    height = 0.0f;
    text_box_widget_get_alignment(widget, &center_x, &center_y);
    flags = center_x == 1;
    if (center_y == 1) flags |= 2;
    if (gui_element_test_flags(widget, 0x40)) flags |= 0x20;
    shadow_dx = widget->shadow_x;
    shadow_dy = widget->shadow_y;
    if (gui_element_test_flags(widget, 0x40)) {
        if (widget->content->cursor_length == 0) goto check4;
        font_color_codes_off();
        {
        struct GuiTextBoxContent *q = widget->content;
        TextA_3EB728(&box, q->line_height, y + shadow_dy, &width, &q->cursor_x, widget->shadow_colour, q->cursor_length, q->cursor_index, bounds[0] + shadow_dx, x + shadow_dx, q->cursor_text, bounds[1] + shadow_dy, widget->shadow_colour, bounds[2] + shadow_dx, q->scroll_x, &height, q->scroll_y, &q->cursor_y, bounds[3] + shadow_dy, q->scale, flags);
        }
        font_color_codes_on();
    }
    settings = widget->content;
    if (settings->cursor_length == 0) {
check4:
        if (widget->content->flags & 4) {
            flags |= 4;
            TextB_3EB728(&box, x, &width, bounds[0], flags, shadow_dx, widget->content->line_height, widget->content->text, bounds[1], bounds[2], &height, widget->content->colour, bounds[3], widget->content->scroll_x, shadow_dy, y, widget->content->scroll_y, widget->shadow_colour, widget->content->scale);
            flags &= ~4;
            if (bounds[3] - bounds[1] < height) {
                /* Scroll states: 0 waiting at the start, 1 scrolling up, 2 waiting at the end
                   before starting over. */
                switch (widget->content->scroll_state) {
                case 0:
                    if (widget->content->scrolled_once == 0 && (widget->content->flags & 0x40)) widget->content->scroll_y = (bounds[3] - bounds[1]) + 0.005f;
                    if ((s16)--widget->content->scroll_timer > 0) break;
                    widget->content->scroll_timer = 0;
                    widget->content->scroll_state++;
                    if (widget->content->scrolled_once != 0) {
                        f32 v;
                        f32 z;
                        if (widget->content->flags & 0x40) v = (bounds[3] - bounds[1]) + 0.005f;
                        else v = widget->content->scroll_y;
                        z = 0.0f;
                        if (!(widget->content->flags & 0x10)) z = v;
                        widget->content->scroll_y = z;
                    } else {
                        widget->content->scrolled_once = 1;
                    }
                    /* fallthrough */
                case 1:
                    if (height + bounds[1] + widget->content->scroll_y < bounds[1]) {
                        widget->content->scroll_y = widget->content->scroll_y - widget->content->scroll_speed;
                        widget->content->scroll_timer = widget->content->end_delay;
                        widget->content->scroll_state++;
                    } else {
                        widget->content->scroll_y = widget->content->scroll_y - widget->content->scroll_speed;
                    }
                    break;
                case 2:
                    if ((s16)--widget->content->scroll_timer > 0) break;
                    widget->content->scroll_timer = widget->content->start_delay;
                    widget->content->scroll_state = 0;
                    {
                        f32 v;
                        struct GuiTextBoxContent *q = widget->content;
                        if (!(q->flags & 0x10)) v = (bounds[3] - bounds[1]) + 0.005f;
                        else v = 0.0f;
                        q->scroll_y = v;
                    }
                    break;
                }
            }
        }
        TextB_3EB728(&box, x, &width, bounds[0], flags, shadow_dx, widget->content->line_height, widget->content->text, bounds[1], bounds[2], &height, widget->content->colour, bounds[3], widget->content->scroll_x, shadow_dy, y, widget->content->scroll_y, widget->shadow_colour, widget->content->scale);
        widget->height_valid = 1;
        widget->text_height = height;

    } else {
        TextA_3EB728(&box, settings->line_height, y, &width, &settings->cursor_x, settings->colour, settings->cursor_length, settings->cursor_index, bounds[0], x, settings->cursor_text, bounds[1], settings->cursor_colour, bounds[2], settings->scroll_x, &height, settings->scroll_y, &settings->cursor_y, bounds[3], settings->scale, flags);
    }
}
/* localdecomp:end func_003F0CF0 */
