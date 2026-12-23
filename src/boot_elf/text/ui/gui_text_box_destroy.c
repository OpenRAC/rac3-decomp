#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_text_box_destroy.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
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
extern void text_box_widget_set_scroll_speed(u8 *, f32);
extern void text_box_widget_set_start_delay(void *, s32);
extern void text_box_widget_set_end_delay(void *, s32);
extern void text_box_widget_set_flag(u8 *, s32, s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003F0C98 */
/* the copy of func_003F08E0 */
s32 *gui_manager_init(s32 *);                  /* extern */
void **gui_manager_pool(s32 *, s32);           /* extern */
void operator_delete(void *);
extern u8 gui_object_vtable_003F0C98;
extern u8 gui_text_box_vtable;
extern char gui_object_vtable[];
/* Retail reaches `gui_text_box_vtable` through lui/addiu, so it must not be small data:
   an unsized array is never small data (docs/wiki/Matching-Patterns.md). */
extern u8 gui_text_box_vtable_003F0C98[];
typedef struct { u8 pad0[0x4]; s32 f4; } S_001DA9B8_003EB358;
extern S_001DA9B8_003EB358 gui_manager[];

/* Destructor of the text box element: returns the text block to the allocator, restores the base
   virtual table and frees the element when bit 0 of flags is set. Same as func_003F08E0. */
void text_box_widget_destroy(void *element, s32 flags) {
    s32 *manager;
    void **allocator;

    (*(s32 **)((u8 *)(element) + 8)) = (s32 *)&gui_text_box_vtable;
    if (gui_manager->f4 != 0) {
        manager = (s32 *)gui_manager;
    } else {
        manager = gui_manager_init((s32 *)gui_manager);
    }
    allocator = gui_manager_pool(manager, 1);
    if (allocator != 0) {
        (*(s32 (**)(void **, s32))((u8 *)(*allocator) + 0xC))(allocator, (*(s32 *)((u8 *)(element) + 0x2C)));
        (*(s32 *)((u8 *)(element) + 0x2C)) = 0;
    }
    (*(s32 **)((u8 *)(element) + 8)) = (s32 *)&gui_object_vtable_003F0C98;
    if (flags & 1) {
        operator_delete(element);
    }
}
/* localdecomp:end func_003F0C98 */

/* localdecomp:start func_003F0D38 */
/* Sets the text box's text color (RGBA). */
void text_box_widget_set_color(void *element, s32 color) {
    *(s32 *)(*(u8 **)((u8 *)element + 0x2C) + 0x34) = color;
}
/* localdecomp:end func_003F0D38 */

/* localdecomp:start func_003F0D48 */
/* Restarts the text box's scrolling: goes back to the waiting state with the scroll offset at 0,
   and loads the start delay when flag 8 is set (otherwise no delay). */
void text_box_widget_reset_scroll(u8 *element) {
    u8 *box;
    s32 delay;
    (*(u8 **)(element + 0x2C))[0x59] = 0;
    box = *(u8 **)(element + 0x2C);
    delay = 0;
    if (*(u16 *)(box + 0x48) & 8) delay = *(u16 *)(box + 0x4C);
    *(s16 *)(box + 0x56) = delay;
    (*(u8 **)(element + 0x2C))[0x5A] = 0;
    *(s32 *)(*(u8 **)(element + 0x2C) + 0x40) = 0;
}
/* localdecomp:end func_003F0D48 */

/* localdecomp:start func_003F0D80 */
typedef struct { u8 pad[0x10]; s32 text; u8 p2[0x48-0x14]; u16 flags; } Q_3EB440;
typedef struct { u8 pad[0x2C]; Q_3EB440 *box; u8 height_valid; u8 p3[3]; s32 text_height; } S_3EB440;
extern void text_box_widget_reset_scroll();
/* Sets the string the text box shows; the pointer is kept, not copied. If it changes and flag
   0x20 is set, scrolling restarts and the measured height is discarded. */
void text_box_widget_set_text(S_3EB440 *element, s32 text) {
    Q_3EB440 *box = element->box;
    if (box->text != text && (box->flags & 0x20)) {
        text_box_widget_reset_scroll((u8 *)element);
        element->height_valid = 0;
        element->text_height = 0;
    }
    element->box->text = text;
}
/* localdecomp:end func_003F0D80 */

/* localdecomp:start func_003F0DE8 */
/* Sets the text box's text scale. */
void text_box_widget_set_scale(void *element, f32 scale) {
    void *box = *(void **)((u8 *)element + 0x2c);
    *(f32 *)((u8 *)box + 0x28) = scale;
    *(u8 *)((u8 *)element + 0x30) = 0;
    *(s32 *)((u8 *)element + 0x34) = 0;
}
/* localdecomp:end func_003F0DE8 */

/* localdecomp:start func_003F0E00 */
/* Sets the text box's second string, which is drawn instead of the plain one while length is
   nonzero, with one character marked in its own color (index -1 is the default). Probably used
   for typing text with a cursor. */
void text_box_widget_set_second_text(void *element, s32 text, s16 length, s16 cursor_index, s32 cursor_color) {
    *(s16 *)(*(u8 **)((u8 *)element + 0x2C) + 0x18) = length;
    *(s32 *)(*(u8 **)((u8 *)element + 0x2C) + 0x14) = text;
    *(s16 *)(*(u8 **)((u8 *)element + 0x2C) + 0x1A) = cursor_index;
    *(s32 *)(*(u8 **)((u8 *)element + 0x2C) + 0x38) = cursor_color;
}
/* localdecomp:end func_003F0E00 */

/* localdecomp:start func_003F0E28 */
/* Sets the text box's line height, as a fraction of the screen height. */
void text_box_widget_set_line_spacing(void *element, f32 line_height) {
    void *box = *(void **)((u8 *)element + 0x2c);
    *(f32 *)((u8 *)box + 0x44) = line_height;
    *(u8 *)((u8 *)element + 0x30) = 0;
    *(s32 *)((u8 *)element + 0x34) = 0;
}
/* localdecomp:end func_003F0E28 */

/* localdecomp:start func_003F0E40 */
/* Stores the text box's line height in *out and returns 1. */
s32 text_box_widget_get_line_spacing(void *element, f32 *out) {
    void *box = *(void **)((u8 *)element + 0x2c);
    *out = *(f32 *)((u8 *)box + 0x44);
    return 1;
}
/* localdecomp:end func_003F0E40 */

/* localdecomp:start func_003F0E58 */
/* Stores the screen position of the marked character, as measured by the last draw, in *out_x
   and *out_y. Returns 1. */
s32 text_box_widget_get_end_position(u32 element, u32 out_x, u32 out_y) {
    u32 box;

    box = *(u32 *)(element + 0x2C);
    *(float *)(out_x + 0x00) = *(float *)(box + 0x2C);

    box = *(u32 *)(element + 0x2C);
    *(float *)(out_y + 0x00) = *(float *)(box + 0x30);

    return 1;
}
/* localdecomp:end func_003F0E58 */

/* localdecomp:start func_003F0E78 */
/* Sets the text box's scroll offset and clears the scroll timer. With wait nonzero it starts in
   the waiting state, otherwise it scrolls at once. */
void text_box_widget_set_scroll_offset(u8 *element, s32 wait, f32 scroll_x, f32 scroll_y) {
    *(f32 *)(*(u8 **)(element + 0x2C) + 0x3C) = scroll_x;
    *(f32 *)(*(u8 **)(element + 0x2C) + 0x40) = scroll_y;
    *(s16 *)(*(u8 **)(element + 0x2C) + 0x56) = 0;
    {
        u8 *box = *(u8 **)(element + 0x2C);
        if (wait != 0) box[0x59] = 0;
        else box[0x59] = 1;
    }
    element[0x30] = 0;
    *(s32 *)(element + 0x34) = 0;
}
/* localdecomp:end func_003F0E78 */

/* localdecomp:start func_003F0EB8 */
/* Sets the scroll speed per frame. The value is scaled by 5/6, probably converting a 60 Hz
   figure to 50 Hz. Same code as func_003F0B00 in frontbin. */
void text_box_widget_set_scroll_speed(u8 *element, f32 speed) {
    *(f32 *)(*(u8 **)(element + 0x2C) + 0x50) = speed * 0.8333333f;
}
/* localdecomp:end func_003F0EB8 */

/* localdecomp:start func_003F0ED8 */
/* Sets how long scrolling text waits before it starts to move. frames is converted by 5/6,
   rounded, probably from 60 Hz to 50 Hz. */
void text_box_widget_set_start_delay(void *element, s32 frames) {
    *(s16 *)((u8 *)((*(void **)((u8 *)element + 0x2C))) + 0x4C) = (s16) ((s32) ((frames * 5) + 2) / 6);
}
/* localdecomp:end func_003F0ED8 */

/* localdecomp:start func_003F0F00 */
/* Sets how long scrolling text rests after it has scrolled past. frames is converted by 5/6,
   rounded, probably from 60 Hz to 50 Hz. */
void text_box_widget_set_end_delay(void *element, s32 frames) {
    *(s16 *)((u8 *)((*(void **)((u8 *)element + 0x2C))) + 0x54) = (s16) ((s32) ((frames * 5) + 2) / 6);
}
/* localdecomp:end func_003F0F00 */

/* localdecomp:start func_003F0F28 */
/* Sets or clears the mask bits in the text box's flags and discards the measured height. Bit 0
   centers horizontally, a clear bit 1 centers vertically, 4 enables scrolling, 8 delays on
   restart, 0x10 restarts from the top, 0x20 restarts on a new string, 0x40 scrolls in from
   below. */
void text_box_widget_set_flag(u8 *element, s32 mask, s32 set) {
    if (set) *(u16 *)(*(u8 **)(element + 0x2C) + 0x48) |= mask;
    else *(u16 *)(*(u8 **)(element + 0x2C) + 0x48) &= ~mask;
    element[0x30] = 0;
    *(s32 *)(element + 0x34) = 0;
}
/* localdecomp:end func_003F0F28 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003F0F68);

/* localdecomp:start func_003F0F70 */
/* Reads the text box's alignment: stores 1 in *center_x when centered horizontally and 1 in
   *center_y when centered vertically, else 0. */
void text_box_widget_get_alignment(void *element, s32 *center_x, s32 *center_y) {
    *center_x = *(u16 *)(*(u8 **)((u8 *)element + 0x2C) + 0x48) & 1;
    *center_y = ((*(u16 *)(*(u8 **)((u8 *)element + 0x2C) + 0x48) >> 1) ^ 1) & 1;
}
/* localdecomp:end func_003F0F70 */

/* localdecomp:start func_003F0FA0 */
void text_box_widget_set_flag_003F0FA0(void *, s32, s32);

/* Sets the text box's alignment from two 0 or 1 values (1 centers on that axis). Returns 0 if
   either is something else; a bad center_x then means not centered, a bad center_y centered. */
s32 text_box_widget_set_alignment(u8 *element, s32 center_x, s32 center_y) {
    s32 set_bit0 = 0;
    s32 valid = 1;
    s32 set_bit1 = 0;

    if (center_x != 0) {
        if (center_x == 1) {
            set_bit0 = 1;
        } else {
            valid = 0;
        }
    }
    if (center_y == 0) {
        set_bit1 = 1;
    } else if (center_y != 1) {
        valid = 0;
    }
    text_box_widget_set_flag_003F0FA0(element, 1, set_bit0);
    text_box_widget_set_flag_003F0FA0(element, 2, set_bit1);
    *(s8 *)(element + 0x30) = 0;
    *(s32 *)(element + 0x34) = 0;
    return valid;
}
/* localdecomp:end func_003F0FA0 */

/* localdecomp:start func_003F1030 */
extern void gui_element_set_position_front(void *, f32, f32);
/* Moves the element to the center of bounds (left, top, right, bottom) and discards the measured
   height. */
void text_box_widget_center_on(u8 *element, f32 *bounds) {
    register f32 x __asm__("$f12") = bounds[0];
    register f32 half __asm__("$f2") = 0.5f;
    register f32 width __asm__("$f1") = bounds[2];
    register f32 y __asm__("$f13") = bounds[1];
    register f32 height __asm__("$f0") = bounds[3];
    width -= x;
    height -= y;
    width *= half;
    x += width;
    width = height * half;
    y += width;
    gui_element_set_position_front(element, x, y);
    *(volatile s32 *)(element + 0x34) = 0;
    *(volatile u8 *)(element + 0x30) = 0;
}
/* localdecomp:end func_003F1030 */

/* localdecomp:start func_003F1090 */
/* Selects the text box's font (1 uses font 1, other values font 0) and discards the measured
   height. */
void text_box_widget_set_font(void *element, s32 font) {
    void *box = *(void **)((u8 *)element + 0x2c);
    *(u8 *)((u8 *)box + 0x58) = (u8)font;
    *(u8 *)((u8 *)element + 0x30) = 0;
    *(s32 *)((u8 *)element + 0x34) = 0;
}
/* localdecomp:end func_003F1090 */
