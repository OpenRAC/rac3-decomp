#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_text_box_destroy.h"
#include "structs/boot_elf_records.h"
#include "structs/shared_ui_records.h"
#include "structs/frontbin_records.h"
#include "structs/gui.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void text_box_widget_set_text();
extern s32 text_box_widget_get_line_spacing();
extern s32 text_box_widget_get_end_position();
/* --- end of declarations from other files --- */

extern void text_box_widget_set_scroll_offset(struct GuiTextBoxElement *, s32, f32, f32);
extern s32 text_box_widget_set_alignment(struct GuiTextBoxElement *arg0, s32, s32);
extern void text_box_widget_set_second_text(struct GuiTextBoxElement *, s32, s16, s16, s32);
extern void text_box_widget_set_color(struct GuiTextBoxElement *, s32);
extern void text_box_widget_set_scale(struct GuiTextBoxElement *, f32);
extern void text_box_widget_set_line_spacing(struct GuiTextBoxElement *, f32);
extern void text_box_widget_set_font(struct GuiTextBoxElement *, s32);
extern void text_box_widget_set_scroll_speed(struct GuiTextBoxElement *, f32);
extern void text_box_widget_set_start_delay(struct GuiTextBoxElement *, s32);
extern void text_box_widget_set_end_delay(struct GuiTextBoxElement *, s32);
extern void text_box_widget_set_flag(struct GuiTextBoxElement *, s32, s32);

/* localdecomp:start func_003F0C98 */
/* the copy of `text_box_widget_destroy` */
s32 *gui_manager_init(s32 *);                  /* extern */
void **gui_manager_pool(s32 *, s32);           /* extern */
void operator_delete(void *);
extern u8 gui_object_vtable;
extern u8 gui_text_box_vtable;
/* Retail reaches `gui_text_box_vtable` through lui/addiu, so it must not be small data:
   an unsized array is never small data (docs/wiki/Matching-Patterns.md). */
extern CardScreenRecheckGuiManager gui_manager[];

/* Destructor of the text box element: returns the text block to the allocator, restores the base
   virtual table and frees the element when bit 0 of flags is set. Same as `text_box_widget_destroy`. */
void text_box_widget_destroy(struct GuiTextBoxElement *element, s32 flags) {
    s32 *manager;
    void **allocator;

    (element->methods) = &gui_text_box_vtable;
    if (gui_manager->unk_04 != 0) {
        manager = (s32 *)gui_manager;
    } else {
        manager = gui_manager_init((s32 *)gui_manager);
    }
    allocator = gui_manager_pool(manager, 1);
    if (allocator != 0) {
        (*(s32 (**)(void **, s32))((u8 *)(*allocator) + 0xC))(allocator, ((s32)element->content));
        (element->content) = 0;
    }
    (element->methods) = &gui_object_vtable;
    if (flags & 1) {
        operator_delete(element);
    }
}
/* localdecomp:end func_003F0C98 */

/* localdecomp:start func_003F0D38 */
/* Sets the text box's text color (RGBA). */
void text_box_widget_set_color(struct GuiTextBoxElement *element, s32 color) {
    element->content->colour = color;
}
/* localdecomp:end func_003F0D38 */

/* localdecomp:start func_003F0D48 */
/* Restarts the text box's scrolling: goes back to the waiting state with the scroll offset at 0,
   and loads the start delay when flag 8 is set (otherwise no delay). */
void text_box_widget_reset_scroll(struct GuiTextBoxElement *element) {
    struct GuiTextBoxContent *box;
    s32 delay;
    (*(u8 **)&element->content)[0x59] = 0;
    box = element->content;
    delay = 0;
    if (box->flags & 8) delay = box->start_delay;
    box->scroll_timer = delay;
    (*(u8 **)&element->content)[0x5A] = 0;
    *(s32 *)&((struct GuiTextBoxContent *)element->content)->scroll_y = 0;
}
/* localdecomp:end func_003F0D48 */

/* localdecomp:start func_003F0D80 */
extern void text_box_widget_reset_scroll();

typedef struct {
    /* 0x00 */ float cursor_x;
} GuiTextBoxDestroyOutX;

typedef struct {
    /* 0x00 */ float cursor_y;
} GuiTextBoxDestroyOutY;


/* Sets the string the text box shows; the pointer is kept, not copied. If it changes and flag
   0x20 is set, scrolling restarts and the measured height is discarded. */
void text_box_widget_set_text(struct GuiTextBoxElement *element, s32 text) {
    struct GuiTextBoxContent *box = element->content;
    if (box->text != text && (box->flags & 0x20)) {
        text_box_widget_reset_scroll(element);
        element->height_valid = 0;
        element->text_height = 0;
    }
    element->content->text = text;
}
/* localdecomp:end func_003F0D80 */

/* localdecomp:start func_003F0DE8 */
/* Sets the text box's text scale. */
void text_box_widget_set_scale(struct GuiTextBoxElement *element, f32 scale) {
    struct GuiTextBoxContent *box = element->content;
    box->scale = scale;
    element->height_valid = 0;
    element->text_height = 0;
}
/* localdecomp:end func_003F0DE8 */

/* localdecomp:start func_003F0E00 */
/* Sets the text box's second string, which is drawn instead of the plain one while length is
   nonzero, with one character marked in its own color (index -1 is the default). Probably used
   for typing text with a cursor. */
void text_box_widget_set_second_text(struct GuiTextBoxElement *element, s32 text, s16 length, s16 cursor_index, s32 cursor_color) {
    element->content->cursor_length = length;
    element->content->cursor_text = text;
    element->content->cursor_index = cursor_index;
    element->content->cursor_colour = cursor_color;
}
/* localdecomp:end func_003F0E00 */

/* localdecomp:start func_003F0E28 */
/* Sets the text box's line height, as a fraction of the screen height. */
void text_box_widget_set_line_spacing(struct GuiTextBoxElement *element, f32 line_height) {
    struct GuiTextBoxContent *box = element->content;
    box->line_height = line_height;
    element->height_valid = 0;
    element->text_height = 0;
}
/* localdecomp:end func_003F0E28 */

/* localdecomp:start func_003F0E40 */
/* Stores the text box's line height in *out and returns 1. */
s32 text_box_widget_get_line_spacing(struct GuiTextBoxElement *element, f32 *out) {
    struct GuiTextBoxContent *box = element->content;
    *out = box->line_height;
    return 1;
}
/* localdecomp:end func_003F0E40 */

/* localdecomp:start func_003F0E58 */
/* Stores the screen position of the marked character, as measured by the last draw, in *out_x
   and *out_y. Returns 1. */
s32 text_box_widget_get_end_position(u32 element, u32 out_x, u32 out_y) {
    u32 box;

    box = (u32)((struct GuiTextBoxElement *)element)->content;
    ((GuiTextBoxDestroyOutX *)out_x)->cursor_x = ((struct GuiTextBoxContent *)box)->cursor_x;

    box = (u32)((struct GuiTextBoxElement *)element)->content;
    ((GuiTextBoxDestroyOutY *)out_y)->cursor_y = ((struct GuiTextBoxContent *)box)->cursor_y;

    return 1;
}
/* localdecomp:end func_003F0E58 */

/* localdecomp:start func_003F0E78 */
/* Sets the text box's scroll offset and clears the scroll timer. With wait nonzero it starts in
   the waiting state, otherwise it scrolls at once. */
void text_box_widget_set_scroll_offset(struct GuiTextBoxElement *element, s32 wait, f32 scroll_x, f32 scroll_y) {
    element->content->scroll_x = scroll_x;
    element->content->scroll_y = scroll_y;
    element->content->scroll_timer = 0;
    {
        u8 *box = element->content;
        if (wait != 0) box[0x59] = 0;
        else box[0x59] = 1;
    }
    element->height_valid = 0;
    element->text_height = 0;
}
/* localdecomp:end func_003F0E78 */

/* localdecomp:start func_003F0EB8 */
/* Sets the scroll speed per frame. The value is scaled by 5/6, probably converting a 60 Hz
   figure to 50 Hz. Same code as `text_box_widget_set_scroll_speed` in frontbin. */
void text_box_widget_set_scroll_speed(struct GuiTextBoxElement *element, f32 speed) {
    element->content->scroll_speed = speed * 0.8333333f;
}
/* localdecomp:end func_003F0EB8 */

/* localdecomp:start func_003F0ED8 */
/* Sets how long scrolling text waits before it starts to move. frames is converted by 5/6,
   rounded, probably from 60 Hz to 50 Hz. */
void text_box_widget_set_start_delay(struct GuiTextBoxElement *element, s32 frames) {
    element->content->start_delay = (s16) ((s32) ((frames * 5) + 2) / 6);
}
/* localdecomp:end func_003F0ED8 */

/* localdecomp:start func_003F0F00 */
/* Sets how long scrolling text rests after it has scrolled past. frames is converted by 5/6,
   rounded, probably from 60 Hz to 50 Hz. */
void text_box_widget_set_end_delay(struct GuiTextBoxElement *element, s32 frames) {
    element->content->end_delay = (s16) ((s32) ((frames * 5) + 2) / 6);
}
/* localdecomp:end func_003F0F00 */

/* localdecomp:start func_003F0F28 */
/* Sets or clears the mask bits in the text box's flags and discards the measured height. Bit 0
   centers horizontally, a clear bit 1 centers vertically, 4 enables scrolling, 8 delays on
   restart, 0x10 restarts from the top, 0x20 restarts on a new string, 0x40 scrolls in from
   below. */
void text_box_widget_set_flag(struct GuiTextBoxElement *element, s32 mask, s32 set) {
    if (set) element->content->flags |= mask;
    else element->content->flags &= ~mask;
    element->height_valid = 0;
    element->text_height = 0;
}
/* localdecomp:end func_003F0F28 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003F0F68);

/* localdecomp:start func_003F0F70 */
/* Reads the text box's alignment: stores 1 in *center_x when centered horizontally and 1 in
   *center_y when centered vertically, else 0. */
void text_box_widget_get_alignment(struct GuiTextBoxElement *element, s32 *center_x, s32 *center_y) {
    *center_x = element->content->flags & 1;
    *center_y = ((element->content->flags >> 1) ^ 1) & 1;
}
/* localdecomp:end func_003F0F70 */

/* localdecomp:start func_003F0FA0 */
void text_box_widget_set_flag_003F0FA0(void *, s32, s32);

/* Sets the text box's alignment from two 0 or 1 values (1 centers on that axis). Returns 0 if
   either is something else; a bad center_x then means not centered, a bad center_y centered. */
s32 text_box_widget_set_alignment(struct GuiTextBoxElement *element, s32 center_x, s32 center_y) {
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
    element->height_valid = 0;
    element->text_height = 0;
    return valid;
}
/* localdecomp:end func_003F0FA0 */

/* localdecomp:start func_003F1030 */
extern void gui_element_set_position_front(void *, f32, f32);
/* Moves the element to the center of bounds (left, top, right, bottom) and discards the measured
   height. */
void text_box_widget_center_on(struct GuiTextBoxElement *element, f32 *bounds) {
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
    *(volatile s32 *)&element->text_height = 0;
    *(volatile u8 *)&element->height_valid = 0;
}
/* localdecomp:end func_003F1030 */

/* localdecomp:start func_003F1090 */
/* Selects the text box's font (1 uses font 1, other values font 0) and discards the measured
   height. */
void text_box_widget_set_font(struct GuiTextBoxElement *element, s32 font) {
    struct GuiTextBoxContent *box = element->content;
    box->font = font;
    element->height_valid = 0;
    element->text_height = 0;
}
/* localdecomp:end func_003F1090 */
