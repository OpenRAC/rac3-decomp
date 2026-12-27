#include "common.h"
#include "names/boot_elf.h"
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

extern void gui_element_set_flags_front(struct GuiElement *p, s32, s32);
extern void gui_element_set_flags_front(struct GuiElement *, s32, s32);
extern void gui_element_set_alignment_front(struct GuiElement *, s32, s32);
extern void gui_element_set_position_front(struct GuiElement *, f32, f32);
extern void gui_element_set_size_front(struct GuiElement *, f32, f32);

/* localdecomp:start func_003EDE88 */
/* Sets the bits of mask in the element's flags word when set is nonzero, and clears them
   otherwise. */
void gui_element_set_flags_front(struct GuiElement *element, s32 mask, s32 set) {
    if (set != 0) {
        element->flags |= mask;
    } else {
        element->flags &= ~mask;
    }
}
/* localdecomp:end func_003EDE88 */

/* localdecomp:start func_003EDEB0 */
/* Returns 1 if the element has any of the flag bits in mask. */
s32 gui_element_test_flags(struct GuiElement *element, s32 mask) {
    return (element->flags & mask) != 0;
}
/* localdecomp:end func_003EDEB0 */

/* localdecomp:start func_003EDEC0 */
/* Stores the element's alignment in its flags word: horizontal in bits 9-10 and vertical in bits
   11-12. */
void gui_element_set_alignment_front(struct GuiElement *element, s32 horizontal, s32 vertical) {
    element->flags = (((element->flags & ~0x600) | (horizontal << 9)) & ~0x1800) | (vertical << 11);
}
/* localdecomp:end func_003EDEC0 */

/* localdecomp:start func_003EDEF8 */
/* Reads the element's horizontal and vertical alignment out of its flags word. */
void gui_element_get_alignment_front(struct GuiElement *element, s32 *out_horizontal, s32 *out_vertical) {
    *out_horizontal = (element->flags >> 9) & 3;
    *out_vertical = (element->flags >> 11) & 3;
}
/* localdecomp:end func_003EDEF8 */

/* localdecomp:start func_003EDF20 */
/* Sets the element's position, in fractions of the parent rectangle. */
void gui_element_set_position_front(struct GuiElement *element, f32 x, f32 y) {
    element->x = x;
    element->y = y;
}
/* localdecomp:end func_003EDF20 */

/* localdecomp:start func_003EDF30 */
/* Writes the element's position to the two outputs. */
void gui_element_get_position_front(struct GuiElement *element, f32 *out_x, f32 *out_y) {
    *out_x = element->x;
    *out_y = element->y;
}
/* localdecomp:end func_003EDF30 */

/* localdecomp:start func_003EDF48 */
/* Sets the element's width and height. */
void gui_element_set_size_front(struct GuiElement *element, f32 width, f32 height) {
    element->width = width;
    element->height = height;
}
/* localdecomp:end func_003EDF48 */

/* localdecomp:start func_003EDF58 */
/* Returns 1, the kind number of the plain GUI element. */
s32 gui_element_get_kind_front(void) {
    return 1;
}
/* localdecomp:end func_003EDF58 */

/* localdecomp:start func_003EDF60 */
/* Returns whether the element is of the given kind: 1 is the plain element; anything else is
   passed on to the root object's test. */
s32 gui_element_is_kind_front(s32 element, s32 kind) {
    if (kind == 1) {
        return 1;
    }
    return gui_object_is_kind(element, kind);   /* defined earlier in text.c */
}
/* localdecomp:end func_003EDF60 */

/* localdecomp:start func_003EDF90 */
/* Calls the element's virtual method at vtable +0x14 with rect, but only while the element is
   visible (flag 1). Returns that method's result, or 0 when hidden. */
s32 gui_element_update_if_visible(struct GuiElement *element, s32 rect) {
    if (gui_element_test_flags(element, 1) != 0) return element->methods->update(element, rect);
    return 0;
}
/* localdecomp:end func_003EDF90 */

/* localdecomp:start func_003EDFE8 */
/* Calls the element's virtual method at vtable +0x18 with rect, but only while the element is
   visible (flag 1). */
void gui_element_center_on_if_visible(struct GuiElement *element, s32 rect) {
    if (gui_element_test_flags(element, 1)) element->methods->center_on(element, rect);
}
/* localdecomp:end func_003EDFE8 */

/* localdecomp:start func_003EE038 */
extern void gui_draw_section_begin_front(void);
extern void gui_draw_section_end(void);
extern s32 gui_element_test_flags(struct GuiElement *, s32);
/*
 * Draws a visible element within rect through its vtable method. An element with flag 0x4000 then
 * has the current DMA section closed and a new one opened.
 */
void gui_element_draw_if_visible(struct GuiElement *element, s32 rect) {
    if (gui_element_test_flags(element, 1) != 0) {
        element->methods->draw(element, rect);
    }
    if (gui_element_test_flags(element, 0x4000) != 0) {
        gui_draw_section_end();
        gui_draw_section_begin_front();
    }
}
/* localdecomp:end func_003EE038 */

/* localdecomp:start func_003EE0A8 */
/* Does nothing. The draw functions call it with an element and its computed rectangle. */
s32 gui_element_apply_rect_stub(void) {
}
/* localdecomp:end func_003EE0A8 */

/* localdecomp:start func_003EE0B0 */
extern char gui_object_vtable[];
/* Destructor of the GUI element: puts back the root object's vtable and frees the memory when
   bit 0 of the flags argument is set. */
void gui_element_destroy_front(struct BarWidgetDestroyRecord *element, s32 destroy_flags) { element->block_8 = gui_object_vtable; if (destroy_flags & 1) operator_delete(element); }
/* localdecomp:end func_003EE0B0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003EE0E0);
