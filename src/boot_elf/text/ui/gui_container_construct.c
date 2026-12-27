#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_container_construct.h"
#include "structs/gui.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 gui_container_construct_front();
extern CardScreenRecheckGuiManager gui_manager[];
/* --- end of declarations from other files --- */

/* localdecomp:start func_003EE310 */
extern u8 gui_container_vtable[8];
extern struct GuiElement *gui_element_init(struct GuiElement *);
extern void *gui_manager_init();
extern s32 gui_manager_pool(void *, s32);
extern void container_widget_set_flag(void *p, s32, s32);
/* Constructs a container element: a base element with an empty 16-slot child block, the whole of
   its rectangle as inner rectangle, and clipping off. Returns it. */
s32 gui_container_construct_front(GuiContainerConstructView *container) {
    /* `operator_new_placement` is operator new, which gcc treats as malloc: naming it
     * malloc lets the object's stores move past p->x2C, as in retail. */
    extern void *malloc(s32, s32) __asm__("func_003F2740");
    CardScreenRecheckGuiManager *q;
    void **allocator;
    GuiContainerBlock *block;
    s32 i;
    s32 **slot;
    gui_element_init((struct GuiElement *)container);
    container->unk_08 = &gui_container_vtable;
    if (gui_manager->unk_04 != 0) q = gui_manager;
    else q = gui_manager_init(gui_manager);
    allocator = (void **)gui_manager_pool(q, 1);
    if (allocator != 0) {
        block = malloc(0x60, ((GuiHeapAllocVtable *)*allocator)->unk_08(allocator, 0x60));
        slot = block->arr;
        i = 15;
        do { *slot++ = 0; } while (--i != -1);
        container->unk_2C = block;
        block->unk_40 = 0;
        block->unk_54 = 0;
        block->unk_5C = 1.0f;
        block->unk_50 = 0;
        block->unk_44 = 0;
        block->unk_58 = 1.0f;
        block->unk_48 = 0;
        container_widget_set_flag(container, 1, 0);
    }
    return (s32)container;
}
/* localdecomp:end func_003EE310 */
