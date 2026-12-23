#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_container_destroy.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3EE290.c's earlier functions */
extern s32 *gui_manager_init();
extern s32 gui_object_release();
typedef struct { s32 a[0x12]; s32 x48; } S_E8;
typedef struct { u8 p[0x2C]; S_E8 *x2C; } T_E8;
extern u8 gui_container_vtable[8];
void **gui_manager_pool(s32 *, s32);
extern void gui_container_release_children(T_E8 *a0);

typedef struct { s32 *arr[16]; s32 x40; s32 x44; } GuiContainerTeardownBlock;
typedef struct { u8 p0[8]; void *f8; u8 p1[0x2C - 0xC]; GuiContainerTeardownBlock *x2C; } GuiContainerDestroyView;
typedef struct { u8 p0[4]; s32 f4; } S_3E8AD0;
typedef struct { s32 (*f0)(); s32 (*f4)(); s32 (*f8)(); s32 (*fC)(); } GuiHeapFreeVtable;
extern u8 gui_container_vtable[8];
extern u8 gui_object_vtable[8];
extern S_3E8AD0 gui_manager[];
extern s32 *gui_manager_init();
extern s32 **gui_manager_pool_003EE3F0();
extern s32 gui_object_release();
/* localdecomp:start func_003EE3F0 */
extern s32 operator_delete();
/* Returns the GUI manager, setting it up through `gui_manager_init` first if it is not ready yet. */
static __inline__ S_3E8AD0 *get_003EE3F0(void) {
    S_3E8AD0 *manager = gui_manager;
    if (manager->f4 != 0) return manager;
    return (S_3E8AD0 *)gui_manager_init(manager);
}
/* Destructor of a container: releases its layout object and children, frees the child block, and
   frees the container itself when bit 0 of flags is set. */
void gui_container_destroy_front(GuiContainerDestroyView *container, s32 flags) {
    GuiContainerTeardownBlock *block, *block_again;
    void **allocator;
    s32 **slot;
    container->f8 = gui_container_vtable;
    gui_container_release_children((T_E8 *)container);
    block = container->x2C;
    if (block->x44 != 0) gui_object_release(block->x44);
    block->x44 = 0;
    block_again = container->x2C;
    if (block_again->x44 != 0) gui_object_release(block_again->x44);
    block_again->x44 = 0;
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
        ((GuiHeapFreeVtable *)*allocator)->fC(allocator, container->x2C);
        container->x2C = 0;
    }
    container->f8 = gui_object_vtable;
    if (flags & 1) operator_delete(container);
}
/* localdecomp:end func_003EE3F0 */
