#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_menu_highlight_set.h"

/* localdecomp:start func_L39_00689F00 */
/*
 * mp_menu_highlight_set: Places the selection highlight of a menu: three elements (a bar and
 * two end pieces). The elements are the screen's own (+0x78, +0x7C, +0x80) when it owns them
 * (+0x29C is set, as popups do), otherwise the shared ones (ids 0x14 to 0x16 of the frame
 * table). The bar goes to (x, y) at size (sx, sy) in colour 0x332299DE. The other two sit half
 * a size smaller above and below it, offset by h, and take a fade from the bar's width. a2 and
 * a3 are the alignment codes for all three. Does nothing before the shared frame is built. The
 * port calls it to draw its own cursor.
 */
extern s32 mp_menu_shared_elements[];
extern u8 mp_menu_timeout_enabled;
extern f32 mp_highlight_cap_offset_x;
extern f32 mp_highlight_cap_offset_y;
extern f32 mp_highlight_blend_scale;
extern f32 mp_highlight_blend_bias;
extern s32 gui_element_set_flags(s32, s32, s32);
s32 gui_l01_element_set_alignment(s32, s32, s32);
s32 gui_element_set_colour(s32, s32);
s32 gui_element_set_position(s32, f32, f32);
s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_model_set_frame(s32, f32);
extern s32 colour_lerp(s32, s32, f32);

typedef struct {
    u8 pad0[0x78];
    s32 bar;
    s32 upper_end;
    s32 lower_end;
    u8 pad84[0x29C - 0x84];
    u8 is_popup;
    u8 pad29D[3];
    f32 arrow_offset;
} MpMenuHighlightOwner;

void mp_menu_highlight_set(MpMenuHighlightOwner *menu, s32 arrow_flags, s32 align_h, s32 align_v, f32 x, f32 y, f32 sx, f32 sy, f32 offset) {
    f32 fade;

    menu->arrow_offset = offset;
    if (mp_menu_timeout_enabled == 0) {
        return;
    }
    if (menu->is_popup) {
        s32 end_color;

        gui_element_set_flags(menu->bar, 1, 1);
        gui_element_set_flags(menu->upper_end, 1, 0);
        gui_element_set_flags(menu->lower_end, 1, 0);
        gui_element_set_position(menu->bar, x, y);
        gui_element_set_size(menu->bar, sx, sy);
        gui_element_set_position(menu->upper_end, x + mp_highlight_cap_offset_x, y - menu->arrow_offset + mp_highlight_cap_offset_y);
        gui_element_set_position(menu->lower_end, x + mp_highlight_cap_offset_x, y + menu->arrow_offset + mp_highlight_cap_offset_y);
        gui_element_set_size(menu->upper_end, 0.5f, 0.5f);
        gui_element_set_size(menu->lower_end, 0.5f, -0.5f);
        fade = (sx + mp_highlight_blend_bias) * mp_highlight_blend_scale;
        if (fade > 1.0f) {
            fade = 1.0f;
        } else if (fade < 0.0f) {
            fade = 0.0f;
        }
        gui_model_set_frame(menu->upper_end, fade);
        gui_model_set_frame(menu->lower_end, fade);
        end_color = colour_lerp(0x332299DE, 0x2299DE, 0.5f);
        gui_element_set_colour(menu->upper_end, end_color);
        gui_element_set_colour(menu->bar, 0x332299DE);
        gui_element_set_colour(menu->lower_end, end_color);
        gui_l01_element_set_alignment(menu->bar, align_h, align_v);
        gui_l01_element_set_alignment(menu->upper_end, align_h, align_v);
        gui_l01_element_set_alignment(menu->lower_end, align_h, align_v);
    } else {
        s32 end_color;

        gui_element_set_flags(mp_menu_shared_elements[0x14], 1, 1);
        gui_element_set_flags(mp_menu_shared_elements[0x15], 1, 0);
        gui_element_set_flags(mp_menu_shared_elements[0x16], 1, 0);
        gui_element_set_position(mp_menu_shared_elements[0x14], x, y);
        gui_element_set_size(mp_menu_shared_elements[0x14], sx, sy);
        gui_element_set_position(mp_menu_shared_elements[0x15], x + mp_highlight_cap_offset_x, y - menu->arrow_offset + mp_highlight_cap_offset_y);
        gui_element_set_position(mp_menu_shared_elements[0x16], x + mp_highlight_cap_offset_x, y + menu->arrow_offset + mp_highlight_cap_offset_y);
        gui_element_set_size(mp_menu_shared_elements[0x15], 0.5f, 0.5f);
        gui_element_set_size(mp_menu_shared_elements[0x16], 0.5f, -0.5f);
        fade = (sx + mp_highlight_blend_bias) * mp_highlight_blend_scale;
        if (fade > 1.0f) {
            fade = 1.0f;
        } else if (fade < 0.0f) {
            fade = 0.0f;
        }
        gui_model_set_frame(mp_menu_shared_elements[0x15], fade);
        gui_model_set_frame(mp_menu_shared_elements[0x16], fade);
        end_color = colour_lerp(0x332299DE, 0x2299DE, 0.5f);
        gui_element_set_colour(mp_menu_shared_elements[0x15], end_color);
        gui_element_set_colour(mp_menu_shared_elements[0x14], 0x332299DE);
        gui_element_set_colour(mp_menu_shared_elements[0x16], end_color);
        gui_l01_element_set_alignment(mp_menu_shared_elements[0x14], align_h, align_v);
        gui_l01_element_set_alignment(mp_menu_shared_elements[0x15], align_h, align_v);
        gui_l01_element_set_alignment(mp_menu_shared_elements[0x16], align_h, align_v);
    }
}
/* localdecomp:end func_L39_00689F00 */

/* localdecomp:start func_L39_0068A2D0 */
/*
 * mp_menu_highlight_move: Like mp_menu_highlight_set (`mp_menu_highlight_set`) but only places the
 * three highlight elements at (x, y) and sets their alignment (a2, a3); it leaves their size
 * and colour alone.
 */
extern s32 mp_menu_shared_elements[];
extern u8 mp_menu_timeout_enabled;
extern f32 mp_highlight_cap_offset_x;
extern f32 mp_highlight_cap_offset_y;
extern s32 gui_element_set_flags(s32, s32, s32);
s32 gui_l01_element_set_alignment(s32, s32, s32);
s32 gui_element_set_position(s32, f32, f32);

typedef struct {
    u8 pad0[0x78];
    s32 bar;
    s32 upper_end;
    s32 lower_end;
    u8 pad84[0x29C - 0x84];
    u8 is_popup;
    u8 pad29D[3];
    f32 arrow_offset;
} S_0068A2D0;

void mp_menu_highlight_move(S_0068A2D0 *menu, s32 arrow_flags, s32 align_h, s32 align_v, f32 x, f32 y) {
    if (mp_menu_timeout_enabled == 0) {
        return;
    }
    if (menu->is_popup) {
        gui_element_set_flags(menu->bar, 1, 1);
        gui_element_set_flags(menu->upper_end, 1, 0);
        gui_element_set_flags(menu->lower_end, 1, 0);
        gui_l01_element_set_alignment(menu->bar, align_h, align_v);
        gui_l01_element_set_alignment(menu->upper_end, align_h, align_v);
        gui_l01_element_set_alignment(menu->lower_end, align_h, align_v);
        gui_element_set_position(menu->bar, x, y);
        gui_element_set_position(menu->upper_end, x + mp_highlight_cap_offset_x, y - menu->arrow_offset + mp_highlight_cap_offset_y);
        gui_element_set_position(menu->lower_end, x + mp_highlight_cap_offset_x, y + menu->arrow_offset + mp_highlight_cap_offset_y);
    } else {
        gui_element_set_flags(mp_menu_shared_elements[0x14], 1, 1);
        gui_element_set_flags(mp_menu_shared_elements[0x15], 1, 0);
        gui_element_set_flags(mp_menu_shared_elements[0x16], 1, 0);
        gui_l01_element_set_alignment(mp_menu_shared_elements[0x14], align_h, align_v);
        gui_l01_element_set_alignment(mp_menu_shared_elements[0x15], align_h, align_v);
        gui_l01_element_set_alignment(mp_menu_shared_elements[0x16], align_h, align_v);
        gui_element_set_position(mp_menu_shared_elements[0x14], x, y);
        gui_element_set_position(mp_menu_shared_elements[0x15], x + mp_highlight_cap_offset_x, y - menu->arrow_offset + mp_highlight_cap_offset_y);
        gui_element_set_position(mp_menu_shared_elements[0x16], x + mp_highlight_cap_offset_x, y + menu->arrow_offset + mp_highlight_cap_offset_y);
    }
}
/* localdecomp:end func_L39_0068A2D0 */

/* localdecomp:start func_L39_0068A4A8 */
/*
 * mp_menu_row_bars_set: Draws a screen's separator lines under its list rows: up to 15 line
 * elements of the group idx (0 to 4 in the shared frame, 0 to 1 in a screen's own table), for
 * count rows starting at (x, y) and spaced dy apart, all in colour a3 with width sx. Elements
 * past count are hidden. The staging room uses it with one line under each player row.
 */
typedef struct {
    s32 v[5];
} MpRowLineFirstIds;
typedef struct {
    s32 v[2];
} MpPopupRowLineFirstIds;

typedef struct {
    u8 pad0[0x64];
    s32 elements[30];
    u8 padDC[0x29C - 0xDC];
    u8 is_popup;
} MpMenuRowLines;

extern s32 mp_menu_shared_elements[];
extern MpRowLineFirstIds mp_menu_row_line_first_ids;
extern MpPopupRowLineFirstIds mp_menu_popup_row_line_first_ids __attribute__((section(".data")));
extern f32 D_001DC31C_sda;
extern s32 gui_element_set_flags(s32, s32, s32);
s32 gui_element_set_colour(s32, s32);
s32 gui_element_set_position(s32, f32, f32);
s32 gui_element_set_size(s32, f32, f32);

void mp_menu_row_bars_set(MpMenuRowLines *menu, s32 group, s32 rows, s32 colour, f32 x, f32 y, f32 pitch, f32 width) {
    MpRowLineFirstIds shared_first = mp_menu_row_line_first_ids;
    MpPopupRowLineFirstIds own_first = mp_menu_popup_row_line_first_ids;
    s32 i;
    s32 first;
    f32 row_y = y;

    if (menu->is_popup) {
        if (group > 1) {
            group = 1;
        } else if (group < 0) {
            group = 0;
        }
        first = own_first.v[group];
        for (i = 0; i < 15; i++) {
            if (i < rows) {
                gui_element_set_flags(menu->elements[first + i], 1, 1);
                gui_element_set_colour(menu->elements[first + i], colour);
                gui_element_set_position(menu->elements[first + i], x, row_y);
                gui_element_set_size(menu->elements[first + i], width, D_001DC31C_sda);
            } else {
                gui_element_set_flags(menu->elements[first + i], 1, 0);
            }
            row_y += pitch;
        }
    } else {
        if (group > 4) {
            group = 4;
        } else if (group < 0) {
            group = 0;
        }
        first = shared_first.v[group];
        for (i = 0; i < 15; i++) {
            if (i < rows) {
                gui_element_set_flags(mp_menu_shared_elements[first + i], 1, 1);
                gui_element_set_colour(mp_menu_shared_elements[first + i], colour);
                gui_element_set_position(mp_menu_shared_elements[first + i], x, row_y);
                gui_element_set_size(mp_menu_shared_elements[first + i], width, D_001DC31C_sda);
            } else {
                gui_element_set_flags(mp_menu_shared_elements[first + i], 1, 0);
            }
            row_y += pitch;
        }
    }
}
/* localdecomp:end func_L39_0068A4A8 */

/* localdecomp:start func_L39_0068A6D0 */
/*
 * mp_menu_scroll_arrow_set: Shows one of the eight scroll arrows (idx 0 to 7 of the shared
 * frame, or the screen's own at +0xFC) at (x, y) with size (sx, sy) and colour arg2, with the
 * arrow's angle taken from D_001DC314_sda and D_001DC318_sda.
 */
extern s32 mp_menu_shared_elements[];
extern f32 D_001DC314_sda;
extern f32 D_001DC318_sda;
extern s32 gui_element_set_flags(s32, s32, s32);
s32 gui_element_set_colour(s32, s32);
s32 gui_element_set_position(s32, f32, f32);
s32 gui_element_set_size(s32, f32, f32);
s32 gui_frame_set_thickness(s32, f32, f32);

void mp_menu_scroll_arrow_set(u8 *menu, s32 arrow, s32 colour, f32 x, f32 y, f32 width, f32 height) {
    s32 element;

    if (arrow > 7) {
        arrow = 7;
    } else if (arrow < 0) {
        arrow = 0;
    }
    element = mp_menu_shared_elements[arrow + 0x62];
    if (menu[0x29C]) {
        element = *(s32 *)(menu + 0xFC);
    }
    gui_element_set_flags(element, 1, 1);
    gui_element_set_colour(element, colour);
    gui_element_set_position(element, x, y);
    gui_element_set_size(element, width, height);
    gui_frame_set_thickness(element, D_001DC314_sda, D_001DC318_sda);
}
/* localdecomp:end func_L39_0068A6D0 */

/* localdecomp:start func_L39_0068A7B8 */
/*
 * mp_menu_row_text_set: Shows a pair of text elements (group idx 0 to 3 of the shared frame, or
 * the screen's own two at +0x100) at (x, y), the second dy below. With colour arg2 = 0 it hides
 * them. Each text is scaled by sx.
 */
extern s32 mp_menu_shared_elements[];
extern f32 D_001DC31C_sda;
extern s32 gui_element_set_flags(s32, s32, s32);
s32 gui_element_set_colour(s32, s32);
s32 gui_element_set_position(s32, f32, f32);
s32 gui_element_set_size(s32, f32, f32);

typedef struct {
    u8 pad0[0x100];
    s32 text_elements[2];
    u8 pad108[0x29C - 0x108];
    u8 is_popup;
} MpMenuRowText;

void mp_menu_row_text_set(MpMenuRowText *menu, s32 group, s32 colour, f32 x, f32 y, f32 pitch, f32 width) {
    s32 i;
    s32 element;
    s32 first_id;

    if (group >= 4) {
        group = 3;
    } else if (group < 0) {
        group = 0;
    }
    first_id = 0x6A + group * 2;
    for (i = 0; i < 2; i++) {
        if (menu->is_popup) {
            element = menu->text_elements[i];
        } else {
            element = mp_menu_shared_elements[first_id + i];
        }
        if (colour == 0) {
            gui_element_set_flags(element, 1, 0);
        } else {
            gui_element_set_flags(element, 1, 1);
            gui_element_set_colour(element, colour);
            gui_element_set_position(element, x, y);
            gui_element_set_size(element, width, D_001DC31C_sda);
            y += pitch;
        }
    }
}
/* localdecomp:end func_L39_0068A7B8 */
