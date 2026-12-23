#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/text/text_box_widget_draw.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003F0CF0 */
typedef struct {
    u8 p00[0x10];
    s32 text;
    s32 f14;
    s16 h18;
    s16 h1A;
    u8 p1C[0xC];
    f32 scale;
    f32 end_x;
    f32 end_y;
    u32 color;
    u32 shadow_color;
    f32 scroll_x;
    f32 scroll_y;
    f32 line_spacing;
    u16 flags;
    u16 p4A;
    u16 start_delay;
    u16 p4E;
    f32 scroll_speed;
    u16 end_delay;
    u16 delay_left;
    u8 font;
    u8 scroll_state;
    u8 wrapped_once;
} GuiTextBoxBlock;

typedef struct {
    u8 p00[0x20];
    void (*get_bounds)(void *, s32, f32 *, s32);
} TextBoxVtable;

typedef struct {
    u8 p00[8];
    TextBoxVtable *vt;
    u8 p0C[0x14];
    f32 shadow_dx;
    f32 shadow_dy;
    u32 shadow_color;
    GuiTextBoxBlock *settings;
    u8 layout_valid;
    u8 p31[3];
    f32 text_height;
} GuiTextBoxElement;

typedef struct {
    s16 y0, y1, x0, x1, tx, ty, w, h, f30, flags, f34, f36, f38, f3A;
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
    box->f36 = sixteenths;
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
    box->f36 = sixteenths;
    box->f30 = line_spacing * gui_screen_height;
    box->f34 = (s32)(scroll_x * gui_screen_width) << 4;
    ((void (*)(void *, unsigned long, s32, s32, s32, s32, unsigned long, f32))text_box_draw_scaled)(box, color, text, -1, 0, current_font_tables, shadow_color, scale);
    *width = box->w / gui_screen_width;
    *height = box->h / gui_screen_height;
    gui_set_gs_test();
}

/* Draws a text box widget, with alignment and drop shadow. With scrolling on, text taller than
   the box is scrolled up over time, pausing at the start and end. A second string (+0x14) is
   drawn by the other text path when its value at +0x18 is set. */
void text_box_widget_draw(GuiTextBoxElement *widget, s32 parent_rect) {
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
    GuiTextBoxBlock *settings;

    if (widget->settings->text == 0 && widget->settings->f14 == 0) return;
    switch (widget->settings->font) {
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
    widget->vt->get_bounds(widget, parent_rect, bounds, 1);
    gui_element_apply_rect_stub(widget, bounds);
    {
        f32 dx;
        dx = bounds[2] - bounds[0];
        x = bounds[0];
        if (widget->settings->flags & 1) x += dx * 0.5f;
    }
    y = bounds[1];
    width = 0.0f;
    height = 0.0f;
    text_box_widget_get_alignment(widget, &center_x, &center_y);
    flags = center_x == 1;
    if (center_y == 1) flags |= 2;
    if (gui_element_test_flags(widget, 0x40)) flags |= 0x20;
    shadow_dx = widget->shadow_dx;
    shadow_dy = widget->shadow_dy;
    if (gui_element_test_flags(widget, 0x40)) {
        if (widget->settings->h18 == 0) goto check4;
        font_color_codes_off();
        {
        GuiTextBoxBlock *q = widget->settings;
        TextA_3EB728(&box, q->line_spacing, y + shadow_dy, &width, &q->end_x, widget->shadow_color, q->h18, q->h1A, bounds[0] + shadow_dx, x + shadow_dx, q->f14, bounds[1] + shadow_dy, widget->shadow_color, bounds[2] + shadow_dx, q->scroll_x, &height, q->scroll_y, &q->end_y, bounds[3] + shadow_dy, q->scale, flags);
        }
        font_color_codes_on();
    }
    settings = widget->settings;
    if (settings->h18 == 0) {
check4:
        if (widget->settings->flags & 4) {
            flags |= 4;
            TextB_3EB728(&box, x, &width, bounds[0], flags, shadow_dx, widget->settings->line_spacing, widget->settings->text, bounds[1], bounds[2], &height, widget->settings->color, bounds[3], widget->settings->scroll_x, shadow_dy, y, widget->settings->scroll_y, widget->shadow_color, widget->settings->scale);
            flags &= ~4;
            if (bounds[3] - bounds[1] < height) {
                /* Scroll states: 0 waiting at the start, 1 scrolling up, 2 waiting at the end
                   before starting over. */
                switch (widget->settings->scroll_state) {
                case 0:
                    if (widget->settings->wrapped_once == 0 && (widget->settings->flags & 0x40)) widget->settings->scroll_y = (bounds[3] - bounds[1]) + 0.005f;
                    if ((s16)--widget->settings->delay_left > 0) break;
                    widget->settings->delay_left = 0;
                    widget->settings->scroll_state++;
                    if (widget->settings->wrapped_once != 0) {
                        f32 v;
                        f32 z;
                        if (widget->settings->flags & 0x40) v = (bounds[3] - bounds[1]) + 0.005f;
                        else v = widget->settings->scroll_y;
                        z = 0.0f;
                        if (!(widget->settings->flags & 0x10)) z = v;
                        widget->settings->scroll_y = z;
                    } else {
                        widget->settings->wrapped_once = 1;
                    }
                    /* fallthrough */
                case 1:
                    if (height + bounds[1] + widget->settings->scroll_y < bounds[1]) {
                        widget->settings->scroll_y = widget->settings->scroll_y - widget->settings->scroll_speed;
                        widget->settings->delay_left = widget->settings->end_delay;
                        widget->settings->scroll_state++;
                    } else {
                        widget->settings->scroll_y = widget->settings->scroll_y - widget->settings->scroll_speed;
                    }
                    break;
                case 2:
                    if ((s16)--widget->settings->delay_left > 0) break;
                    widget->settings->delay_left = widget->settings->start_delay;
                    widget->settings->scroll_state = 0;
                    {
                        f32 v;
                        GuiTextBoxBlock *q = widget->settings;
                        if (!(q->flags & 0x10)) v = (bounds[3] - bounds[1]) + 0.005f;
                        else v = 0.0f;
                        q->scroll_y = v;
                    }
                    break;
                }
            }
        }
        TextB_3EB728(&box, x, &width, bounds[0], flags, shadow_dx, widget->settings->line_spacing, widget->settings->text, bounds[1], bounds[2], &height, widget->settings->color, bounds[3], widget->settings->scroll_x, shadow_dy, y, widget->settings->scroll_y, widget->shadow_color, widget->settings->scale);
        widget->layout_valid = 1;
        widget->text_height = height;

    } else {
        TextA_3EB728(&box, settings->line_spacing, y, &width, &settings->end_x, settings->color, settings->h18, settings->h1A, bounds[0], x, settings->f14, bounds[1], settings->shadow_color, bounds[2], settings->scroll_x, &height, settings->scroll_y, &settings->end_y, bounds[3], settings->scale, flags);
    }
}
/* localdecomp:end func_003F0CF0 */
