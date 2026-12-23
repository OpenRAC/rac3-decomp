#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_element_init.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

typedef struct { u8 p0[8]; void *f8; u8 pC[4]; s32 f10, f14, f18, f1C; f32 f20, f24; s32 f28; } GuiElementData;
extern u8 gui_element_vtable[];
extern void **gui_object_construct();
/* localdecomp:start func_003EDD40 */
extern u8 gui_element_vtable[];
extern void **gui_object_construct();
extern void gui_element_set_flags_front(void *, s32, s32);
extern void gui_element_set_alignment_front(void *, s32, s32);
extern void gui_element_set_position_front(void *, f32, f32);
extern void gui_element_set_size_front(void *, f32, f32);
/* Constructs a GUI element with the defaults: visible, centered in its parent at full size,
   alignment 3 on both axes, and a translucent black drop shadow offset by 0.005 that starts
   switched off. Returns the element. */
GuiElementData *gui_element_init(GuiElementData *element) {
    gui_object_construct(element);
    element->f8 = gui_element_vtable;
    element->f28 = 0x80808080;
    element->f10 = 0;
    element->f14 = 0;
    element->f18 = 0;
    element->f1C = 0;
    element->f20 = 0;
    element->f24 = 0;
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
    element->f28 = 0x40000000;
    element->f20 = 0.005f;
    element->f24 = 0.005f;
    return element;
}
/* localdecomp:end func_003EDD40 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003EDE80);
