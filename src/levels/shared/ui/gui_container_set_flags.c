#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/gui.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L01_00518590 */
extern s32 gui_container_set_flags(s32 arg0, s32 arg1, s32 arg2);
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern s32 gui_manager_current_page();

extern CardScreenRecheckGuiManager gui_manager_l01[];
extern s32 gui_l01_container_type_id;
extern void container_widget_set_flag(void *p, s32, s32);
/* Sets or clears mask bits in a container element's block flags (bit 1 clips children to its
   rectangle). Returns 1 for a container, else 0. */
s32 gui_container_set_flags(s32 element_id, s32 mask, s32 set) {
    CardScreenRecheckGuiManager *ready_manager;
    CardScreenRecheckGuiManager *manager;
    struct GuiElement *element;
    void *container;
    s32 result = 0;
    manager = gui_manager_l01;
    if (manager->unk_04) ready_manager = manager;
    else ready_manager = gui_manager_init(manager);
    element = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    container = (element != 0 && element->methods->is_kind(element, gui_l01_container_type_id) != 0) ? element : 0;
    if (container != 0) {
        result = 1;
        container_widget_set_flag(container, mask, set);
    }
    return result;
}
/* localdecomp:end func_L01_00518590 */

LINKER_REMNANT("asm/levels", func_L01_00518648);
