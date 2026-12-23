#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/gui_container_release_children.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 operator_delete();
extern s32 gui_container_construct_front();
extern void container_widget_set_flag(void *p, s32, s32);
typedef struct GuiContainerElement GuiContainerElement;
typedef struct { u8 pad[0x10]; s32 (*f10)(GuiContainerElement *, s32); } GuiContainerVtable;
struct GuiContainerElement { u8 pad[8]; GuiContainerVtable *vt; };
extern s32 gui_container_add_element_by_id_front(GuiContainerElement *a, s32 b);
extern void gui_container_release_children();
typedef struct { u8 p0[8]; void *f8; u8 pC[4]; s32 f10, f14, f18, f1C; f32 f20, f24; s32 f28; } GuiElementData;
/* --- end of declarations from other files --- */

typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } GuiManagerRef;
typedef struct { s32 *e[16]; s32 pad[2]; s32 n; } GuiContainerChildList;
typedef struct { u8 p0[0x2C]; GuiContainerChildList *x2C; } GuiContainerChildView;
extern GuiManagerRef gui_manager_003EDDA0[];
extern s32 *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_page_find_element();
extern s32 gui_element_type_id;
extern s32 gui_object_release();
extern void gui_object_add_ref();
/* localdecomp:start func_003EDDA0 */
/* Adds the element with the given id to a container, taking a reference. Returns 1 when added; 0
   if the element does not exist, is already a child or the container holds 16. */
s32 gui_container_add_element_by_id_front(GuiContainerElement *element, s32 child_id) {
    GuiContainerChildView *container = (GuiContainerChildView *)element;
    GuiManagerRef *ready_manager;
    GuiManagerRef *manager;
    void *found;
    s32 child;
    s32 i, matches;
    s32 *entry;
    manager = gui_manager_003EDDA0;
    if (manager->x4) ready_manager = manager;
    else ready_manager = (GuiManagerRef *)gui_manager_init(manager);
    found = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), child_id);
    if (found == 0 || (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)found + 8)) + 0x10))(found, gui_element_type_id) == 0) found = 0;
    child = (s32)found;
    if (child == 0) return 0;
    matches = 0;
    for (i = 0; i < container->x2C->n; i++) {
        if (*(s32 *)((i << 2) + (s32)container->x2C) == child) matches++;
    }
    if (matches != 0) return 0;
    if (container->x2C->n < 16) {
        entry = (s32 *)((container->x2C->n << 2) + (s32)container->x2C);
        if (*entry != 0) gui_object_release(*entry);
        *entry = child;
        if (child != 0) gui_object_add_ref(child);
        container->x2C->n = container->x2C->n + 1;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EDDA0 */

/* localdecomp:start func_003EDED8 */
extern s32 gui_object_release();
typedef struct { s32 a[0x12]; s32 x48; } S_E8;
typedef struct { u8 p[0x2C]; S_E8 *x2C; } T_E8;
/* Releases every child of a container and empties its entries; the count is left as it was. */
void gui_container_release_children(T_E8 *container) {
    s32 i;
    for (i = 0; i < container->x2C->x48; i++) {
        s32 *entry = (s32 *)((u8 *)(i << 2) + (s32)container->x2C);
        if (*entry != 0) {
            gui_object_release(*entry);
        }
        *entry = 0;
    }
}
/* localdecomp:end func_003EDED8 */

typedef struct { s32 *arr[16]; s32 x40, x44, x48, x4C, x50, x54; f32 x58, x5C; } GuiContainerBlock;
typedef struct { u8 p0[8]; void *f8; u8 p1[0x2C - 0xC]; GuiContainerBlock *x2C; } GuiContainerConstructView;
typedef struct { s32 (*f0)(); s32 (*f4)(); s32 (*f8)(); } GuiHeapAllocVtable;
extern u8 gui_container_vtable[8];
void **gui_manager_pool(s32 *, s32);
/* localdecomp:start func_003EDF58 */
/* `operator_new_placement` is operator new (size, heap): under the name malloc gcc knows its result aliases nothing */
extern void *malloc(s32, s32) __asm__("func_003F2388");
/* Constructs a container element: the base element plus a child list from the GUI's heap
   covering the whole rectangle, with clipping off. Returns the element. */
s32 gui_container_construct_front(GuiContainerConstructView *element) {
    GuiManagerRef *manager;
    void **heap;
    GuiContainerBlock *list;
    s32 i;
    s32 **entry;
    gui_element_init((GuiElementData *)element);
    element->f8 = &gui_container_vtable;
    if (gui_manager_003EDDA0->x4 != 0) manager = gui_manager_003EDDA0;
    else manager = (GuiManagerRef *)gui_manager_init(gui_manager_003EDDA0);
    heap = gui_manager_pool((s32 *)manager, 1);
    if (heap != 0) {
        list = (GuiContainerBlock *)malloc(0x60, ((GuiHeapAllocVtable *)*heap)->f8(heap, 0x60));
        entry = list->arr;
        i = 15;
        do { *entry++ = 0; } while (--i != -1);
        element->x2C = list;
        list->x40 = 0;
        list->x54 = 0;
        list->x5C = 1.0f;
        list->x50 = 0;
        list->x44 = 0;
        list->x58 = 1.0f;
        list->x48 = 0;
        container_widget_set_flag(element, 1, 0);
    }
    return (s32)element;
}
/* localdecomp:end func_003EDF58 */

typedef struct { s32 *arr[16]; s32 x40; s32 x44; } GuiContainerTeardownBlock;
typedef struct { u8 p0[8]; void *f8; u8 p1[0x2C - 0xC]; GuiContainerTeardownBlock *x2C; } GuiContainerDestroyView;
typedef struct { u8 p0[4]; s32 f4; } GuiManagerDataView;
typedef struct { s32 (*f0)(); s32 (*f4)(); s32 (*f8)(); s32 (*fC)(); } GuiHeapFreeVtable;
extern u8 gui_container_vtable[8];
extern u8 gui_object_vtable[8];
extern GuiManagerDataView gui_manager_003EE038[];
extern s32 *gui_manager_init();
extern s32 **gui_manager_pool_003EE038();
extern s32 gui_object_release();
/* localdecomp:start func_003EE038 */
/* Destroys a container: releases its children and the other reference it holds (+0x44 of the
   child list), returns the list to the GUI's heap and, if bit 0 of flags is set, frees the
   element. */
void gui_container_destroy_front(GuiContainerDestroyView *element, s32 flags) {
    GuiContainerTeardownBlock *list, *list_again;
    s32 *manager;
    s32 **heap;
    s32 **entry;
    element->f8 = gui_container_vtable;
    gui_container_release_children(element);
    list = element->x2C;
    if (list->x44 != 0) gui_object_release(list->x44);
    list->x44 = 0;
    list_again = element->x2C;
    if (list_again->x44 != 0) gui_object_release(list_again->x44);
    list_again->x44 = 0;
    if (list_again->arr != 0) {
        entry = list_again->arr + 16;
        if (list_again->arr != entry) {
            do {
                entry--;
                if (*entry) gui_object_release(*entry);
                *entry = 0;
            } while (list_again->arr != entry);
        }
    }
    {
        GuiManagerDataView *gui_state = gui_manager_003EE038;
        if (gui_state->f4 != 0) {
            manager = (s32 *)gui_state;
        } else {
            manager = gui_manager_init(gui_state);
        }
    }
    heap = gui_manager_pool_003EE038(manager, 1);
    if (heap != 0) {
        ((GuiHeapFreeVtable *)*heap)->fC(heap, element->x2C);
        element->x2C = 0;
    }
    element->f8 = gui_object_vtable;
    if (flags & 1) operator_delete(element);
}
/* localdecomp:end func_003EE038 */
