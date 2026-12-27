#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_container_add_element_by_id.h"
#include "structs/gui.h"
#include "structs/ui_types.h"
#include "structs/gui_handlers.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 gui_container_add_element_by_id_front(struct GuiContainerElement *a, s32 b);
/* --- end of declarations from other files --- */


/* localdecomp:start func_003EE158 */
extern CardScreenRecheckGuiManager gui_manager[];
extern s32 *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_page_find_element();
extern s32 gui_element_type_id;
extern s32 gui_object_release();
extern void gui_object_add_ref();
/* Adds the element with id element_id to a container. Returns 0 if there is no such element, it
   is already a child, or the 16 slots are used; otherwise takes a reference to it and returns 1. */
s32 gui_container_add_element_by_id_front(struct GuiContainerElement *container, s32 element_id) {
    GuiContainerChildView *self = (GuiContainerChildView *)container;
    CardScreenRecheckGuiManager *manager;
    CardScreenRecheckGuiManager *manager_global;
    struct GuiElement *element;
    s32 child;
    s32 i, duplicates;
    s32 *slot;
    manager_global = gui_manager;
    if (manager_global->unk_04) manager = manager_global;
    else manager = (CardScreenRecheckGuiManager *)gui_manager_init(manager_global);
    element = (void *)gui_page_find_element(gui_manager_current_page(manager), element_id);
    if (element == 0 || element->methods->is_kind(element, gui_element_type_id) == 0) element = 0;
    child = (s32)element;
    if (child == 0) return 0;
    duplicates = 0;
    for (i = 0; i < self->unk_2C->n; i++) {
        if (((s32 *)self->unk_2C)[i] == child) duplicates++;
    }
    if (duplicates != 0) return 0;
    if (self->unk_2C->n < 16) {
        slot = (s32 *)((self->unk_2C->n << 2) + (s32)self->unk_2C);
        if (*slot != 0) gui_object_release(*slot);
        *slot = child;
        if (child != 0) gui_object_add_ref(child);
        self->unk_2C->n = self->unk_2C->n + 1;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EE158 */
