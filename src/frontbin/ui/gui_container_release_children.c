#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/gui_container_release_children.h"
#include "structs/gui.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 operator_delete();
extern s32 gui_container_construct_front();
extern void container_widget_set_flag(void *p, s32, s32);
extern s32 gui_container_add_element_by_id_front(struct GuiContainerElement *a, s32 b);
extern void gui_container_release_children();
/* --- end of declarations from other files --- */

extern CardScreenRecheckGuiManager gui_manager_003EDDA0[];
extern s32 *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_page_find_element();
extern s32 gui_element_type_id;
extern s32 gui_object_release();
extern void gui_object_add_ref();

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ void *unk_08;
} GuiContainerReleaseChildrenFound;

/* localdecomp:start func_003EDDA0 */
/* Adds the element with the given id to a container, taking a reference. Returns 1 when added; 0
   if the element does not exist, is already a child or the container holds 16. */
s32 gui_container_add_element_by_id_front(struct GuiContainerElement *element, s32 child_id) {
    GuiContainerChildView *container = (GuiContainerChildView *)element;
    CardScreenRecheckGuiManager *ready_manager;
    CardScreenRecheckGuiManager *manager;
    GuiContainerReleaseChildrenFound *found;
    s32 child;
    s32 i, matches;
    s32 *entry;
    manager = gui_manager_003EDDA0;
    if (manager->unk_04) ready_manager = manager;
    else ready_manager = (CardScreenRecheckGuiManager *)gui_manager_init(manager);
    found = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), child_id);
    if (found == 0 || (*(s32 (**)(void *, s32))((u8 *)(found->unk_08) + 0x10))(found, gui_element_type_id) == 0) found = 0;
    child = (s32)found;
    if (child == 0) return 0;
    matches = 0;
    for (i = 0; i < container->unk_2C->n; i++) {
        if (((s32 *)container->unk_2C)[i] == child) matches++;
    }
    if (matches != 0) return 0;
    if (container->unk_2C->n < 16) {
        entry = (s32 *)((container->unk_2C->n << 2) + (s32)container->unk_2C);
        if (*entry != 0) gui_object_release(*entry);
        *entry = child;
        if (child != 0) gui_object_add_ref(child);
        container->unk_2C->n = container->unk_2C->n + 1;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EDDA0 */

/* localdecomp:start func_003EDED8 */
typedef struct {
    /* 0x00 */ s32 a[0x12];
    /* 0x48 */ s32 unk_48;
} S_E8;
typedef struct {
    /* 0x00 */ u8 p[0x2C];
    /* 0x2C */ S_E8 *unk_2C;
} T_E8;
/* Releases every child of a container and empties its entries; the count is left as it was. */
void gui_container_release_children(T_E8 *container) {
    s32 i;
    for (i = 0; i < container->unk_2C->unk_48; i++) {
        s32 *entry = (s32 *)((u8 *)(i << 2) + (s32)container->unk_2C);
        if (*entry != 0) {
            gui_object_release(*entry);
        }
        *entry = 0;
    }
}
/* localdecomp:end func_003EDED8 */

typedef struct {
    /* 0x00 */ s32 *arr[16];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
} GuiContainerReleaseChildrenGuiContainerBlock;
typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ void *unk_08;
    /* 0x0C */ u8 p1[0x2C - 0xC];
    /* 0x2C */ GuiContainerReleaseChildrenGuiContainerBlock *unk_2C;
} GuiContainerReleaseChildrenGuiContainerConstructView;
extern u8 gui_container_vtable[8];
void **gui_manager_pool(s32 *, s32);
/* localdecomp:start func_003EDF58 */
/* `operator_new_placement` is operator new (size, heap): under the name malloc gcc knows its result aliases nothing */
extern void *malloc(s32, s32) __asm__("func_003F2388");
/* Constructs a container element: the base element plus a child list from the GUI's heap
   covering the whole rectangle, with clipping off. Returns the element. */
s32 gui_container_construct_front(GuiContainerReleaseChildrenGuiContainerConstructView *element) {
    CardScreenRecheckGuiManager *manager;
    void **heap;
    GuiContainerReleaseChildrenGuiContainerBlock *list;
    s32 i;
    s32 **entry;
    gui_element_init(element);
    element->unk_08 = &gui_container_vtable;
    if (gui_manager_003EDDA0->unk_04 != 0) manager = gui_manager_003EDDA0;
    else manager = (CardScreenRecheckGuiManager *)gui_manager_init(gui_manager_003EDDA0);
    heap = gui_manager_pool((s32 *)manager, 1);
    if (heap != 0) {
        list = malloc(0x60, ((GuiHeapAllocVtable *)*heap)->unk_08(heap, 0x60));
        entry = list->arr;
        i = 15;
        do { *entry++ = 0; } while (--i != -1);
        element->unk_2C = list;
        list->unk_40 = 0;
        list->unk_54 = 0;
        list->unk_5C = 1.0f;
        list->unk_50 = 0;
        list->unk_44 = 0;
        list->unk_58 = 1.0f;
        list->unk_48 = 0;
        container_widget_set_flag(element, 1, 0);
    }
    return (s32)element;
}
/* localdecomp:end func_003EDF58 */

typedef struct {
    /* 0x00 */ s32 *arr[16];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
} GuiContainerReleaseChildrenGuiContainerTeardownBlock;
extern u8 gui_object_vtable[8];
extern CardScreenRecheckGuiManager gui_manager_003EE038[];
extern s32 **gui_manager_pool_003EE038();
/* localdecomp:start func_003EE038 */
/* Destroys a container: releases its children and the other reference it holds (+0x44 of the
   child list), returns the list to the GUI's heap and, if bit 0 of flags is set, frees the
   element. */
void gui_container_destroy_front(GuiContainerReleaseChildrenGuiContainerDestroyView *element, s32 flags) {
    GuiContainerReleaseChildrenGuiContainerTeardownBlock *list, *list_again;
    s32 *manager;
    s32 **heap;
    s32 **entry;
    element->unk_08 = gui_container_vtable;
    gui_container_release_children(element);
    list = element->unk_2C;
    if (list->unk_44 != 0) gui_object_release(list->unk_44);
    list->unk_44 = 0;
    list_again = element->unk_2C;
    if (list_again->unk_44 != 0) gui_object_release(list_again->unk_44);
    list_again->unk_44 = 0;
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
        CardScreenRecheckGuiManager *gui_state = gui_manager_003EE038;
        if (gui_state->unk_04 != 0) {
            manager = (s32 *)gui_state;
        } else {
            manager = gui_manager_init(gui_state);
        }
    }
    heap = gui_manager_pool_003EE038(manager, 1);
    if (heap != 0) {
        ((GuiHeapFreeVtable *)*heap)->unk_0C(heap, element->unk_2C);
        element->unk_2C = 0;
    }
    element->unk_08 = gui_object_vtable;
    if (flags & 1) operator_delete(element);
}
/* localdecomp:end func_003EE038 */
