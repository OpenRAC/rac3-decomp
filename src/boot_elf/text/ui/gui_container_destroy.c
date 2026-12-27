#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_container_destroy.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3EE290.c's earlier functions */
extern s32 *gui_manager_init();
extern s32 gui_object_release();
extern u8 gui_container_vtable[8];
void **gui_manager_pool(s32 *, s32);
extern void gui_container_release_children(GuiContainerReleaseChildrenGuiContainerDestroyView *a0);

extern u8 gui_object_vtable[8];
extern CardScreenRecheckGuiManager gui_manager[];
/* localdecomp:start func_003EE3F0 */
extern s32 operator_delete();
/* Returns the GUI manager, setting it up through `gui_manager_init` first if it is not ready yet. */
static __inline__ CardScreenRecheckGuiManager *get_003EE3F0(void) {
    CardScreenRecheckGuiManager *manager = gui_manager;
    if (manager->unk_04 != 0) return manager;
    return (CardScreenRecheckGuiManager *)gui_manager_init(manager);
}
/* Destructor of a container: releases its layout object and children, frees the child block, and
   frees the container itself when bit 0 of flags is set. */
void gui_container_destroy_front(GuiContainerReleaseChildrenGuiContainerDestroyView *container, s32 flags) {
    GuiContainerTeardownBlock *block, *block_again;
    void **allocator;
    s32 **slot;
    container->unk_08 = gui_container_vtable;
    gui_container_release_children(container);
    block = container->unk_2C;
    if (block->unk_44 != 0) gui_object_release(block->unk_44);
    block->unk_44 = 0;
    block_again = container->unk_2C;
    if (block_again->unk_44 != 0) gui_object_release(block_again->unk_44);
    block_again->unk_44 = 0;
    if (block_again != 0) {
        slot = block_again->arr + 16;
        while (block_again->arr != slot) {
            slot--;
            if (*slot) gui_object_release(*slot);
            *slot = 0;
        }
    }
    allocator = gui_manager_pool((s32 *)get_003EE3F0(), 1);
    if (allocator != 0) {
        ((GuiHeapFreeVtable *)*allocator)->unk_0C(allocator, container->unk_2C);
        container->unk_2C = 0;
    }
    container->unk_08 = gui_object_vtable;
    if (flags & 1) operator_delete(container);
}
/* localdecomp:end func_003EE3F0 */
