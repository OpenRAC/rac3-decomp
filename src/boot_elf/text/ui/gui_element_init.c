#include "common.h"
#include "names/boot_elf.h"
#include "structs/gui.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern u8 gui_element_vtable[];
extern void **gui_object_construct();
/* localdecomp:start func_003EDD40 */
extern void gui_element_set_flags_front(void *, s32, s32);
extern void gui_element_set_alignment_front(void *, s32, s32);
extern void gui_element_set_position_front(void *, f32, f32);
extern void gui_element_set_size_front(void *, f32, f32);
/* Constructs a GUI element with the defaults: visible, centered in its parent at full size,
   alignment 3 on both axes, and a translucent black drop shadow offset by 0.005 that starts
   switched off. Returns the element. */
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
    /* Flag 1 is visible, 0x40 (cleared below) draws the drop shadow. */
    gui_element_set_flags_front(element, 1, 1);
    gui_element_set_flags_front(element, 2, 0);
    gui_element_set_flags_front(element, 4, 1);
    gui_element_set_flags_front(element, 8, 1);
    gui_element_set_flags_front(element, 0x20, 0);
    gui_element_set_flags_front(element, 0x10, 0);
    gui_element_set_flags_front(element, 0x40, 0);
    gui_element_set_flags_front(element, 0x80, 0);
    gui_element_set_flags_front(element, 0x100, 0);
    gui_element_set_alignment_front(element, 3, 3);
    gui_element_set_position_front(element, 0.5f, 0.5f);
    gui_element_set_size_front(element, 1.0f, 1.0f);
    element->shadow_colour = 0x40000000;
    element->shadow_x = 0.005f;
    element->shadow_y = 0.005f;
    return element;
}
/* localdecomp:end func_003EDD40 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003EDE80);
