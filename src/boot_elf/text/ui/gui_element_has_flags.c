#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_element_has_flags.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern s32 operator_delete();
extern s32 gui_element_update_if_visible();
extern void gui_element_draw_if_visible();
extern void gui_element_set_flags_front(void *p, s32, s32);
extern void gui_element_get_position_front();
extern void gui_element_set_flags_front(void *, s32, s32);
extern s32 gui_element_test_flags();
extern void gui_element_set_alignment_front(void *, s32, s32);
extern void gui_element_get_alignment_front();
extern void gui_element_set_position_front(void *, f32, f32);
extern void gui_element_set_size_front(void *, f32, f32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003EDE88 */
/* Sets the bits of mask in the element's flags word when set is nonzero, and clears them
   otherwise. */
void gui_element_set_flags_front(void *element, s32 mask, s32 set) {
    if (set != 0) {
        *(s32 *)((u8 *)element + 0xC) |= mask;
    } else {
        *(s32 *)((u8 *)element + 0xC) &= ~mask;
    }
}
/* localdecomp:end func_003EDE88 */

/* localdecomp:start func_003EDEB0 */
/* Returns 1 if the element has any of the flag bits in mask. */
s32 gui_element_test_flags(void *element, s32 mask) {
    return (*(s32 *)((u8 *)element + 0xC) & mask) != 0;
}
/* localdecomp:end func_003EDEB0 */

/* localdecomp:start func_003EDEC0 */
/* Stores the element's alignment in its flags word: horizontal in bits 9-10 and vertical in bits
   11-12. */
void gui_element_set_alignment_front(void *element, s32 horizontal, s32 vertical) {
    *(u32 *)((u8 *)element + 0xC) = (((*(u32 *)((u8 *)element + 0xC) & ~0x600) | (horizontal << 9)) & ~0x1800) | (vertical << 11);
}
/* localdecomp:end func_003EDEC0 */

/* localdecomp:start func_003EDEF8 */
/* Reads the element's horizontal and vertical alignment out of its flags word. */
void gui_element_get_alignment_front(void *element, s32 *out_horizontal, s32 *out_vertical) {
    *out_horizontal = (*(u32 *)((u8 *)element + 0xC) >> 9) & 3;
    *out_vertical = (*(u32 *)((u8 *)element + 0xC) >> 11) & 3;
}
/* localdecomp:end func_003EDEF8 */

/* localdecomp:start func_003EDF20 */
/* Sets the element's position, in fractions of the parent rectangle. */
void gui_element_set_position_front(void *element, f32 x, f32 y) {
    *(f32 *)((u8 *)element + 0x10) = x;
    *(f32 *)((u8 *)element + 0x14) = y;
}
/* localdecomp:end func_003EDF20 */

/* localdecomp:start func_003EDF30 */
/* Writes the element's position to the two outputs. */
void gui_element_get_position_front(void *element, f32 *out_x, f32 *out_y) {
    *out_x = *(f32 *)((u8 *)element + 0x10);
    *out_y = *(f32 *)((u8 *)element + 0x14);
}
/* localdecomp:end func_003EDF30 */

/* localdecomp:start func_003EDF48 */
/* Sets the element's width and height. */
void gui_element_set_size_front(void *element, f32 width, f32 height) {
    *(f32 *)((u8 *)element + 0x18) = width;
    *(f32 *)((u8 *)element + 0x1C) = height;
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
typedef struct GuiElementVtable { u8 pad[0x14]; s32 (*fn)(void *, s32); } GuiElementVtable;
typedef struct { u8 pad[8]; GuiElementVtable *vt; } GuiElement;
extern s32 gui_element_test_flags();
/* Calls the element's virtual method at vtable +0x14 with rect, but only while the element is
   visible (flag 1). Returns that method's result, or 0 when hidden. */
s32 gui_element_update_if_visible(GuiElement *element, s32 rect) {
    if (gui_element_test_flags(element, 1) != 0) return element->vt->fn(element, rect);
    return 0;
}
/* localdecomp:end func_003EDF90 */

/* localdecomp:start func_003EDFE8 */
typedef struct { u8 pad[0x18]; void (*fn)(void *, s32); } V_3E86C8;
typedef struct { u8 pad[8]; V_3E86C8 *vt; } S_3E86C8;
extern s32 gui_element_test_flags();
/* Calls the element's virtual method at vtable +0x18 with rect, but only while the element is
   visible (flag 1). */
void gui_element_center_on_if_visible(S_3E86C8 *element, s32 rect) {
    if (gui_element_test_flags(element, 1)) element->vt->fn(element, rect);
}
/* localdecomp:end func_003EDFE8 */

/* localdecomp:start func_003EE038 */
extern void gui_draw_section_begin_front(void);
extern void gui_draw_section_end(void);
extern s32 gui_element_test_flags(void *, s32);
/* Draws a visible element within rect through its vtable method at +0x1C. An element with flag
   0x4000 then has the current DMA section closed and a new one opened. */
void gui_element_draw_if_visible(void *element, s32 rect) {
    if (gui_element_test_flags(element, 1) != 0) {
        (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x1C))(element, rect);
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
void gui_element_destroy_front(u8 *element, s32 destroy_flags) { *(u8 **)(element + 8) = gui_object_vtable; if (destroy_flags & 1) operator_delete(element); }
/* localdecomp:end func_003EE0B0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003EE0E0);
