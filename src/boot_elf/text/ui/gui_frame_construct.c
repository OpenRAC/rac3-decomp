#include "common.h"
#include "names/boot_elf.h"
#include "structs/boot_elf_records.h"
#include "structs/gui.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void *frame_widget_construct();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003EEB18 */
extern void gui_element_init(void);
extern unsigned char gui_frame_vtable[];

/* Constructs a frame element (a rectangle outline): a base element, half the parent's size, with
   bars 0.01 thick in color 0x80F00000 and no update callback. Returns it. */
void *frame_widget_construct(struct GuiFrameElement *element) {
    /* FAKEMATCH: register pins; plain C leaves the vtable in $v0 and the result move after its store (every plain wording tried gave 4-6 differences) */
    register float half __asm__("$f0");
    register float small __asm__("$f1");
    register void *vtable __asm__("$4");
    register void *result __asm__("$2");
    register int color __asm__("$3");

    gui_element_init();
    half = 0.5f;
    vtable = gui_frame_vtable;
    small = 0.01f;
    color = 0x80F00000;
    result = element;
    /* FAKEMATCH: empty asm barrier; keeps the result move before the vtable store */
    __asm__ volatile("" : "+r"(result));
    element->methods = vtable;
    element->colour = color;
    element->width = half;
    element->bar_width = small;
    element->height = half;
    element->bar_height = small;
    element->children = 0;
    /* FAKEMATCH: empty asm barrier; keeps object live in $s0 to the end */
    __asm__ volatile("" : "+r"(element));
    return result;
}
/* localdecomp:end func_003EEB18 */
