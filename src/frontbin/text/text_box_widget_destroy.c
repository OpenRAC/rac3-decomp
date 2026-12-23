#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/text/text_box_widget_destroy.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 text_box_widget_set_alignment(u8 *arg0, s32, s32);
extern void text_box_widget_set_text();
extern void text_box_widget_set_second_text(void *, s32, s16, s16, s32);
extern void text_box_widget_set_color(void *, s32);
extern void text_box_widget_set_scroll_offset(u8 *, s32, f32, f32);
extern void text_box_widget_set_scale(void *, f32);
extern void text_box_widget_set_line_spacing(void *, f32);
extern s32 text_box_widget_get_line_spacing();
extern s32 text_box_widget_get_end_position();
extern void text_box_widget_set_font(void *, s32);
typedef struct {
    s32 f0, f4, f8, fC, f10, f14;
    s16 f18, f1A;
    s32 f1C;
    u8 f20;
    s16 f22;
    f32 f24, f28;
    s32 f2C, f30;
    u32 f34, f38;
    s32 f3C, f40, f44;
    u8 p48[2];
    u8 f4A;
    u8 p4B[0x56 - 0x4B];
    s16 f56;
    u8 p58;
    u8 f59, f5A;
} TextBoxSettings;
typedef struct { u8 p0[8]; void *f8; u8 pC[0x2C - 0xC]; TextBoxSettings *f2C; u8 f30; s32 f34; } TextBoxWidget;
extern void text_box_widget_set_scroll_speed(u8 *, f32);
extern void text_box_widget_set_start_delay(TextBoxWidget *, s32);
extern void text_box_widget_set_end_delay(u8 *, s32);
extern void text_box_widget_set_flag(u8 *, s32, s32);
/* --- end of declarations from other files --- */

/* declarations of 3ED988.c's earlier functions */
extern void gui_element_set_position_front(void *, f32, f32);
typedef struct GuiElementVtable { u8 pad[0x14]; s32 (*fn)(void *, s32); } GuiElementVtable;
typedef struct { u8 pad[8]; GuiElementVtable *vt; } GuiElement;
extern s32 gui_element_test_flags();
typedef struct { u8 pad[0x18]; void (*fn)(void *, s32); } GuiElementCenterVtable;
typedef struct { u8 pad[8]; GuiElementCenterVtable *vt; } S_3E86C8;
extern s32 gui_element_test_flags(void *, s32);
extern char gui_object_vtable[];
extern f32 gui_screen_width;
extern f32 gui_screen_height;
extern s32 *gui_manager_init();
void **gui_manager_pool(s32 *, s32);
extern s32 gui_element_test_flags(void *p, s32 mask);
extern void gui_element_get_alignment_front(void *p, s32 *a, s32 *b);
extern void gui_element_set_position_front(void *p, f32 x, f32 y);
extern s32 gui_element_is_kind_front(s32 p, s32 k);
extern s32 gui_element_update_if_visible(GuiElement *a, s32 b);
extern void gui_element_center_on_if_visible(S_3E86C8 *a, s32 b);
extern void gui_element_draw_if_visible(void *arg0, s32 arg1);
extern void gui_element_apply_rect_stub(void *a, f32 *b);
extern void gui_set_scissor_front(f32 a, f32 b, f32 c, f32 d);

/* Near miss of `text_box_widget_destroy` with its file's own flags: tools/check.py reports 5 diff
   (the version it replaces: 38).
   What differs: Only the materialization of &`gui_manager` differs: retail `lui $v1,
   %hi(`gui_manager`)` (high half in a scratch, computed at the top) + `addiu $a0, $v1,
   %lo(`gui_manager`)` (low half added into $a0) — the split-address form; ours `lui $a0,
   %hi(`gui_manager`)` + `addiu $a0, $a0, %lo(`gui_manager`)` — the whole address in one register,
   which is what `-mno-split-addresses` (this file's flag) makes gcc emit; every other
   instruction now matches.
*/

/* US draft of `text_box_widget_destroy` (rac3-uya-decomp func_003EB358, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: flags: the US matched it with `@ps2as` and without `-mno-split-addresses` (a single-function override). */


/* localdecomp:start func_003F08E0 */
s32 *gui_manager_init(s32 *);                  /* extern */
void **gui_manager_pool(s32 *, s32);           /* extern */
void operator_delete(void *);
extern u8 gui_object_vtable_003F08E0;
extern u8 text_box_widget_vtable;
extern char gui_object_vtable[];
/* Retail reaches `text_box_widget_vtable` through lui/addiu, so it must not be small data:
   an unsized array is never small data (docs/wiki/Matching-Patterns.md). */
extern u8 text_box_widget_vtable_003F08E0[];
typedef struct { u8 pad0[0x4]; s32 f4; } GuiManagerHeader;
extern GuiManagerHeader gui_manager[];

/* Destroys a text box widget: returns its text settings to the allocator, restores the root
   vtable and frees the widget if bit 0 of flags is set. */
void text_box_widget_destroy(void *widget, s32 flags) {
    s32 *gui;
    void **allocator;

    (*(s32 **)((u8 *)(widget) + 8)) = (s32 *)&text_box_widget_vtable;
    if (gui_manager->f4 != 0) {
        gui = (s32 *)gui_manager;
    } else {
        gui = gui_manager_init((s32 *)gui_manager);
    }
    allocator = gui_manager_pool(gui, 1);
    if (allocator != 0) {
        (*(s32 (**)(void **, s32))((u8 *)(*allocator) + 0xC))(allocator, (*(s32 *)((u8 *)(widget) + 0x2C)));
        (*(s32 *)((u8 *)(widget) + 0x2C)) = 0;
    }
    (*(s32 **)((u8 *)(widget) + 8)) = (s32 *)&gui_object_vtable_003F08E0;
    if (flags & 1) {
        operator_delete(widget);
    }
}
/* localdecomp:end func_003F08E0 */

/* localdecomp:start func_003F0980 */
/* Sets the text box's text color. */
void text_box_widget_set_color(void *widget, s32 color) {
    *(s32 *)(*(u8 **)((u8 *)widget + 0x2C) + 0x34) = color;
}
/* localdecomp:end func_003F0980 */

/* localdecomp:start func_003F0990 */
/* Restarts the text box's scrolling: state and vertical offset are cleared and the start delay
   is reloaded if flag 8 is set (else 0). */
void text_box_widget_reset_scroll(u8 *widget) {
    u8 *settings;
    s32 delay;
    (*(u8 **)(widget + 0x2C))[0x59] = 0;
    settings = *(u8 **)(widget + 0x2C);
    delay = 0;
    if (*(u16 *)(settings + 0x48) & 8) delay = *(u16 *)(settings + 0x4C);
    *(s16 *)(settings + 0x56) = delay;
    (*(u8 **)(widget + 0x2C))[0x5A] = 0;
    *(s32 *)(*(u8 **)(widget + 0x2C) + 0x40) = 0;
}
/* localdecomp:end func_003F0990 */

/* localdecomp:start func_003F09C8 */
typedef struct { u8 pad[0x10]; s32 w10; u8 p2[0x48-0x14]; u16 h48; } TextBoxStringSettings;
typedef struct { u8 pad[0x2C]; TextBoxStringSettings *q; u8 b30; u8 p3[3]; s32 w34; } TextBoxTextView;
extern void text_box_widget_reset_scroll();
/* Sets the text box's string. With flag 0x20, a different string also restarts the scrolling and
   invalidates the cached layout. */
void text_box_widget_set_text(TextBoxTextView *widget, s32 text) {
    TextBoxStringSettings *settings = widget->q;
    if (settings->w10 != text && (settings->h48 & 0x20)) {
        text_box_widget_reset_scroll((u8 *)widget);
        widget->b30 = 0;
        widget->w34 = 0;
    }
    widget->q->w10 = text;
}
/* localdecomp:end func_003F09C8 */

/* localdecomp:start func_003F0A30 */
/* Sets the text box's text scale and invalidates the cached layout. */
void text_box_widget_set_scale(void *widget, f32 scale) {
    void *settings = *(void **)((u8 *)widget + 0x2c);
    *(f32 *)((u8 *)settings + 0x28) = scale;
    *(u8 *)((u8 *)widget + 0x30) = 0;
    *(s32 *)((u8 *)widget + 0x34) = 0;
}
/* localdecomp:end func_003F0A30 */

/* localdecomp:start func_003F0A48 */
/* Sets the text box's second string (+0x14), the two values that go with it and its secondary
   color. */
void text_box_widget_set_second_text(void *widget, s32 text, s16 value_18, s16 value_1a, s32 color) {
    *(s16 *)(*(u8 **)((u8 *)widget + 0x2C) + 0x18) = value_18;
    *(s32 *)(*(u8 **)((u8 *)widget + 0x2C) + 0x14) = text;
    *(s16 *)(*(u8 **)((u8 *)widget + 0x2C) + 0x1A) = value_1a;
    *(s32 *)(*(u8 **)((u8 *)widget + 0x2C) + 0x38) = color;
}
/* localdecomp:end func_003F0A48 */

/* localdecomp:start func_003F0A70 */
/* Sets the text box's line spacing and invalidates the cached layout. */
void text_box_widget_set_line_spacing(void *widget, f32 spacing) {
    void *settings = *(void **)((u8 *)widget + 0x2c);
    *(f32 *)((u8 *)settings + 0x44) = spacing;
    *(u8 *)((u8 *)widget + 0x30) = 0;
    *(s32 *)((u8 *)widget + 0x34) = 0;
}
/* localdecomp:end func_003F0A70 */

/* localdecomp:start func_003F0A88 */
/* Stores the text box's line spacing in *a1 and returns 1. */
s32 text_box_widget_get_line_spacing(void *widget, f32 *spacing) {
    void *settings = *(void **)((u8 *)widget + 0x2c);
    *spacing = *(f32 *)((u8 *)settings + 0x44);
    return 1;
}
/* localdecomp:end func_003F0A88 */

/* localdecomp:start func_003F0AA0 */
/* Stores the two floats the draw saves for the end of the text (probably where a cursor would
   go) in *a1 and *a2 and returns 1. */
s32 text_box_widget_get_end_position(u32 widget, u32 x, u32 y) {
    u32 settings;

    settings = *(u32 *)(widget + 0x2C);
    *(float *)(x + 0x00) = *(float *)(settings + 0x2C);

    settings = *(u32 *)(widget + 0x2C);
    *(float *)(y + 0x00) = *(float *)(settings + 0x30);

    return 1;
}
/* localdecomp:end func_003F0AA0 */

/* localdecomp:start func_003F0AC0 */
/* Sets the text box's scroll offset, clears the scroll delay countdown, stops the automatic
   scroll if a is zero (state 1, else 0) and invalidates the cached layout. */
void text_box_widget_set_scroll_offset(u8 *widget, s32 scroll_from_start, f32 x, f32 y) {
    *(f32 *)(*(u8 **)(widget + 0x2C) + 0x3C) = x;
    *(f32 *)(*(u8 **)(widget + 0x2C) + 0x40) = y;
    *(s16 *)(*(u8 **)(widget + 0x2C) + 0x56) = 0;
    {
        u8 *settings = *(u8 **)(widget + 0x2C);
        if (scroll_from_start != 0) settings[0x59] = 0;
        else settings[0x59] = 1;
    }
    widget[0x30] = 0;
    *(s32 *)(widget + 0x34) = 0;
}
/* localdecomp:end func_003F0AC0 */

/* localdecomp:start func_003F0B00 */
/* Sets the text box's scroll speed per frame; the value is multiplied by 5/6, the 60 Hz to 50 Hz
   factor. */
void text_box_widget_set_scroll_speed(u8 *widget, f32 speed) {
    *(f32 *)(*(u8 **)(widget + 0x2C) + 0x50) = speed * 0.8333333f;
}
/* localdecomp:end func_003F0B00 */

/* localdecomp:start func_003F0B20 */
/* Sets the delay before scrolling starts, converting 60 Hz frames to 50 Hz frames with rounding. */
void text_box_widget_set_start_delay(TextBoxWidget *widget, s32 frames) {
    *(u16 *)((u8 *)widget->f2C + 0x4C) = (frames * 5 + 2) / 6;
}
/* localdecomp:end func_003F0B20 */

/* localdecomp:start func_003F0B48 */
/* `text_box_widget_set_end_delay` */

/* Sets the delay at the end of a scroll, converting 60 Hz frames to 50 Hz frames with rounding. */
void text_box_widget_set_end_delay(u8 *widget, s32 frames) {
    *(s16 *)(*(u8 **)(widget + 0x2C) + 0x54) = (frames * 5 + 2) / 6;
}
/* localdecomp:end func_003F0B48 */

/* localdecomp:start func_003F0B70 */
/* Sets or clears flag bits of the text box and invalidates the cached layout. Flags: 1 center
   horizontally, 2 align to the top (clear centers vertically), 4 scroll overflowing text, 8 wait
   before scrolling, 0x10 scroll mode, 0x20 restart on a new string, 0x40 scroll in from below. */
void text_box_widget_set_flag(u8 *widget, s32 mask, s32 on) {
    if (on) *(u16 *)(*(u8 **)(widget + 0x2C) + 0x48) |= mask;
    else *(u16 *)(*(u8 **)(widget + 0x2C) + 0x48) &= ~mask;
    widget[0x30] = 0;
    *(s32 *)(widget + 0x34) = 0;
}
/* localdecomp:end func_003F0B70 */

LINKER_REMNANT("asm/remnants", func_003F0BB0);

/* localdecomp:start func_003F0BB8 */
/* Reads the text box's alignment: a is 1 for horizontally centered, b is 1 for vertically
   centered. */
void text_box_widget_get_alignment(void *widget, s32 *center_x, s32 *center_y) {
    *center_x = *(u16 *)(*(u8 **)((u8 *)widget + 0x2C) + 0x48) & 1;
    *center_y = ((*(u16 *)(*(u8 **)((u8 *)widget + 0x2C) + 0x48) >> 1) ^ 1) & 1;
}
/* localdecomp:end func_003F0BB8 */

/* localdecomp:start func_003F0BE8 */
void text_box_widget_set_flag_003F0BE8(void *, s32, s32);

/* Sets the text box's alignment (0 or 1 per axis; 1 means centered) and invalidates the cached
   layout. Returns 0 if either value is out of range; a bad horizontal value then means left, a
   bad vertical one centered. */
s32 text_box_widget_set_alignment(u8 *widget, s32 align_x, s32 align_y) {
    s32 center_x = 0;
    s32 valid = 1;
    s32 top_flag = 0;

    if (align_x != 0) {
        if (align_x == 1) {
            center_x = 1;
        } else {
            valid = 0;
        }
    }
    if (align_y == 0) {
        top_flag = 1;
    } else if (align_y != 1) {
        valid = 0;
    }
    text_box_widget_set_flag_003F0BE8(widget, 1, center_x);
    text_box_widget_set_flag_003F0BE8(widget, 2, top_flag);
    *(s8 *)(widget + 0x30) = 0;
    *(s32 *)(widget + 0x34) = 0;
    return valid;
}
/* localdecomp:end func_003F0BE8 */

/* localdecomp:start func_003F0C78 */
extern void gui_element_set_position_front(void *, f32, f32);
/* Moves the text box's position to the center of bounds (left, top, right, bottom) and
   invalidates the cached layout. */
void text_box_widget_center_on(u8 *widget, f32 *rect) {
    register f32 x __asm__("$f12") = rect[0];
    register f32 half __asm__("$f2") = 0.5f;
    register f32 temp __asm__("$f1") = rect[2];
    register f32 y __asm__("$f13") = rect[1];
    register f32 other __asm__("$f0") = rect[3];
    temp -= x;
    other -= y;
    temp *= half;
    x += temp;
    temp = other * half;
    y += temp;
    gui_element_set_position_front(widget, x, y);
    *(volatile s32 *)(widget + 0x34) = 0;
    *(volatile u8 *)(widget + 0x30) = 0;
}
/* localdecomp:end func_003F0C78 */

/* localdecomp:start func_003F0CD8 */
/* Sets the text box's font and invalidates the cached layout. */
void text_box_widget_set_font(void *widget, s32 font) {
    void *settings = *(void **)((u8 *)widget + 0x2c);
    *(u8 *)((u8 *)settings + 0x58) = (u8)font;
    *(u8 *)((u8 *)widget + 0x30) = 0;
    *(s32 *)((u8 *)widget + 0x34) = 0;
}
/* localdecomp:end func_003F0CD8 */

typedef struct {
    u8 p00[0x10];
    s32 f10;
    s32 f14;
    s16 h18;
    s16 h1A;
    u8 p1C[0xC];
    f32 f28;
    f32 f2C;
    f32 f30;
    u32 f34;
    u32 f38;
    f32 f3C;
    f32 f40;
    f32 f44;
    u16 h48;
    u16 p4A;
    u16 h4C;
    u16 p4E;
    f32 f50;
    u16 h54;
    u16 h56;
    u8 b58;
    u8 b59;
    u8 b5A;
} GuiTextBoxBlock;
typedef struct {
    u8 p00[0x20];
    void (*f20)(void *, s32, f32 *, s32);
} TextBoxVtable;
typedef struct {
    u8 p00[8];
    TextBoxVtable *vt;
    u8 p0C[0x14];
    f32 f20;
    f32 f24;
    u32 f28;
    GuiTextBoxBlock *p;
    u8 b30;
    u8 p31[3];
    f32 f34;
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
extern void text_box_draw_list_forward();
extern void text_box_draw_scaled();
extern void font_color_codes_off(void);
extern void font_color_codes_on(void);
extern void gui_set_gs_test(void);
extern long fx_tex0(s32);
