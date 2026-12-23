#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_container_construct.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern s32 gui_container_construct_front();
typedef struct { u8 p0[8]; void *f8; u8 pC[4]; s32 f10, f14, f18, f1C; f32 f20, f24; s32 f28; } GuiElementData;
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } GuiManagerRef;
extern GuiManagerRef gui_manager[];
/* --- end of declarations from other files --- */

/* localdecomp:start func_003EE310 */
typedef struct { s32 *arr[16]; s32 x40, x44, x48, x4C, x50, x54; f32 x58, x5C; } GuiContainerBlock;
typedef struct { u8 p0[8]; void *f8; u8 p1[0x2C - 0xC]; GuiContainerBlock *x2C; } GuiContainerConstructView;
typedef struct { s32 (*f0)(); s32 (*f4)(); s32 (*f8)(); } GuiHeapAllocVtable;
extern u8 gui_container_vtable[8];
extern GuiElementData *gui_element_init(GuiElementData *);
extern void *gui_manager_init();
extern s32 gui_manager_pool(void *, s32);
extern void container_widget_set_flag(void *p, s32, s32);
/* Constructs a container element: a base element with an empty 16-slot child block, the whole of
   its rectangle as inner rectangle, and clipping off. Returns it. */
s32 gui_container_construct_front(GuiContainerConstructView *container) {
    /* `operator_new_placement` is operator new, which gcc treats as malloc: naming it
     * malloc lets the object's stores move past p->x2C, as in retail. */
    extern void *malloc(s32, s32) __asm__("func_003F2740");
    GuiManagerRef *q;
    void **allocator;
    GuiContainerBlock *block;
    s32 i;
    s32 **slot;
    gui_element_init((GuiElementData *)container);
    container->f8 = &gui_container_vtable;
    if (gui_manager->x4 != 0) q = gui_manager;
    else q = (GuiManagerRef *)gui_manager_init(gui_manager);
    allocator = (void **)gui_manager_pool(q, 1);
    if (allocator != 0) {
        block = (GuiContainerBlock *)malloc(0x60, ((GuiHeapAllocVtable *)*allocator)->f8(allocator, 0x60));
        slot = block->arr;
        i = 15;
        do { *slot++ = 0; } while (--i != -1);
        container->x2C = block;
        block->x40 = 0;
        block->x54 = 0;
        block->x5C = 1.0f;
        block->x50 = 0;
        block->x44 = 0;
        block->x58 = 1.0f;
        block->x48 = 0;
        container_widget_set_flag(container, 1, 0);
    }
    return (s32)container;
}
/* localdecomp:end func_003EE310 */
