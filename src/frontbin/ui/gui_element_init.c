#include "common.h"
#include "version.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/gui_element_init.h"
#include "structs/boot_elf_records.h"
#include "structs/shared_ui_records.h"
#include "structs/gui.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 operator_delete();
extern s32 gui_element_update_if_visible();
extern void gui_element_draw_if_visible();
extern void gui_element_get_position_front();
extern s32 gui_element_test_flags();
extern void gui_element_get_alignment_front();
/* --- end of declarations from other files --- */

extern u8 gui_element_vtable[];
extern void **gui_object_construct();
/* localdecomp:start func_003ED988 */
extern void gui_element_set_flags_front(struct GuiElement *, s32, s32);
extern void gui_element_set_alignment_front(struct GuiElement *, s32, s32);
extern void gui_element_set_position_front(struct GuiElement *, f32, f32);
extern void gui_element_set_size_front(struct GuiElement *, f32, f32);
/* Constructs the base of a GUI element: white, visible, centered, at position (0.5, 0.5) with
   size (1, 1), and a faint shadow offset of 0.005 that is off. Returns the element. */
struct GuiElement *gui_element_init(struct GuiElement *element) {
    gui_object_construct(element);
    element->methods = gui_element_vtable;
    element->shadow_colour = 0x80808080;
    element->x = 0;
    element->y = 0;
    element->width = 0;
    element->height = 0;
    element->shadow_x = 0;
    element->shadow_y = 0;
    gui_element_set_flags_front(element, 1, 1);
    gui_element_set_flags_front(element, 2, 0);
    gui_element_set_flags_front(element, 4, 1);
    gui_element_set_flags_front(element, 8, 1);
    gui_element_set_flags_front(element, 0x20, 0);
    gui_element_set_flags_front(element, 0x10, 0);
    gui_element_set_flags_front(element, 0x40, 0);
    gui_element_set_flags_front(element, 0x80, 0);
    gui_element_set_flags_front(element, 0x100, 0);
#ifdef VERSION_ASIA
    gui_element_set_flags_front(element, 0x2000, 0);
#endif
    gui_element_set_alignment_front(element, 3, 3);
    gui_element_set_position_front(element, 0.5f, 0.5f);
    gui_element_set_size_front(element, 1.0f, 1.0f);
    element->shadow_colour = 0x40000000;
    element->shadow_x = 0.005f;
    element->shadow_y = 0.005f;
    return element;
}
/* localdecomp:end func_003ED988 */

LINKER_REMNANT("asm/remnants", func_003EDAC8);

/* localdecomp:start func_003EDAD0 */
/* Sets (set nonzero) or clears the mask bits in the element's flags word. Bit 0 is visible, bit
   6 is the drop shadow. */
void gui_element_set_flags_front(struct GuiElement *element, s32 mask, s32 set) {
    if (set != 0) {
        element->flags |= mask;
    } else {
        element->flags &= ~mask;
    }
}
/* localdecomp:end func_003EDAD0 */

/* localdecomp:start func_003EDAF8 */
/* Returns 1 if any of the mask bits is set in the element's flags word, else 0. */
s32 gui_element_test_flags(struct GuiElement *element, s32 mask) {
    return (element->flags & mask) != 0;
}
/* localdecomp:end func_003EDAF8 */

/* localdecomp:start func_003EDB08 */
/* Sets the element's alignment in its flags word: horizontal in bits 9-10, vertical in bits
   11-12 (1 start, 2 end, 3 center). */
void gui_element_set_alignment_front(struct GuiElement *element, s32 horizontal, s32 vertical) {
    element->flags = (((element->flags & ~0x600) | (horizontal << 9)) & ~0x1800) | (vertical << 11);
}
/* localdecomp:end func_003EDB08 */

/* localdecomp:start func_003EDB40 */
/* Returns the element's horizontal and vertical alignment from its flags word. */
void gui_element_get_alignment_front(struct GuiElement *element, s32 *out_horizontal, s32 *out_vertical) {
    *out_horizontal = (element->flags >> 9) & 3;
    *out_vertical = (element->flags >> 11) & 3;
}
/* localdecomp:end func_003EDB40 */

/* localdecomp:start func_003EDB68 */
/* Sets the element's position in screen fractions. */
void gui_element_set_position_front(struct GuiElement *element, f32 x, f32 y) {
    element->x = x;
    element->y = y;
}
/* localdecomp:end func_003EDB68 */

/* localdecomp:start func_003EDB78 */
/* Returns the element's position. */
void gui_element_get_position_front(struct GuiElement *element, f32 *out_x, f32 *out_y) {
    *out_x = element->x;
    *out_y = element->y;
}
/* localdecomp:end func_003EDB78 */

/* localdecomp:start func_003EDB90 */
/* Sets the element's width and height in screen fractions. */
void gui_element_set_size_front(struct GuiElement *element, f32 width, f32 height) {
    element->width = width;
    element->height = height;
}
/* localdecomp:end func_003EDB90 */

/* localdecomp:start func_003EDBA0 */
/* Returns 1, the type id of the base element (probably). */
s32 gui_element_get_kind_front(void) {
    return 1;
}
/* localdecomp:end func_003EDBA0 */

/* localdecomp:start func_003EDBA8 */
/* Returns whether an element of this type counts as the given type id: 1 for type 1, otherwise
   whatever `gui_object_is_kind` says. */
s32 gui_element_is_kind_front(s32 element, s32 type_id) {
    if (type_id == 1) {
        return 1;
    }
    return gui_object_is_kind(element, type_id);   /* defined earlier in text.c */
}
/* localdecomp:end func_003EDBA8 */

/* localdecomp:start func_003EDBD8 */
/*
 * Calls the element's virtual method with the argument, only while the element is visible. Returns
 * its result, else 0.
 */
s32 gui_element_update_if_visible(struct GuiElement *element, s32 arg) {
    if (gui_element_test_flags(element, 1) != 0) return element->methods->update(element, arg);
    return 0;
}
/* localdecomp:end func_003EDBD8 */

/* localdecomp:start func_003EDC30 */
/* Calls the element's virtual method with the argument, only while the element is visible. */
void gui_element_center_on_if_visible(struct GuiElement *element, s32 arg) {
    if (gui_element_test_flags(element, 1)) element->methods->center_on(element, arg);
}
/* localdecomp:end func_003EDC30 */

/* localdecomp:start func_003EDC80 */
extern void gui_draw_section_begin_front(void);
extern void gui_draw_section_end(void);
extern s32 gui_element_test_flags(struct GuiElement *, s32);
/*
 * Draws a visible element through its virtual method; with flag 0x4000 it then flushes the drawing
 * and resets the effect texture state.
 */
void gui_element_draw_if_visible(struct GuiElement *element, s32 arg) {
    if (gui_element_test_flags(element, 1) != 0) {
        element->methods->draw(element, arg);
    }
    if (gui_element_test_flags(element, 0x4000) != 0) {
        gui_draw_section_end();
        gui_draw_section_begin_front();
    }
}
/* localdecomp:end func_003EDC80 */

/* localdecomp:start func_003EDCF0 */
/* Empty hook that receives an element and its rectangle and does nothing. */
void gui_element_apply_rect_stub(void *element, f32 *rect) {
}
/* localdecomp:end func_003EDCF0 */

/* localdecomp:start func_003EDCF8 */
extern char gui_object_vtable[];
/* Destroys a base element: restores the base vtable and frees the memory if bit 0 of the flags
   is set. */
void gui_element_destroy_front(struct BarWidgetDestroyRecord *element, s32 flags) { element->block_8 = gui_object_vtable; if (flags & 1) operator_delete(element); }
/* localdecomp:end func_003EDCF8 */

LINKER_REMNANT("asm/remnants", func_003EDD28);

extern void packet_set_scissor(s32, s32, s32, s32);
/* localdecomp:start func_003EDD40 */
extern f32 gui_screen_width[], gui_screen_height[];
/* Clips drawing to a rectangle given in screen fractions. */
void gui_set_scissor_front(f32 left, f32 top, f32 right, f32 bottom) {
    packet_set_scissor((s32)(left * gui_screen_width[0]), (s32)(right * gui_screen_width[0]), (s32)(top * gui_screen_height[0]), (s32)(bottom * gui_screen_height[0]));
}
/* localdecomp:end func_003EDD40 */
