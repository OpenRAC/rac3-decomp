#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00518590 */
extern s32 gui_container_set_flags(s32 arg0, s32 arg1, s32 arg2);
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern s32 gui_manager_current_page();

typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E37F0;
extern S_003E37F0 gui_manager_l01[];
extern s32 gui_l01_container_type_id;
extern void container_widget_set_flag(void *p, s32, s32);
/* Sets or clears mask bits in a container element's block flags (bit 1 clips children to its
   rectangle). Returns 1 for a container, else 0. */
s32 gui_container_set_flags(s32 element_id, s32 mask, s32 set) {
    S_003E37F0 *ready_manager;
    S_003E37F0 *manager;
    void *element;
    void *container;
    s32 result = 0;
    manager = gui_manager_l01;
    if (manager->x4) ready_manager = manager;
    else ready_manager = gui_manager_init(manager);
    element = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    container = (element != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, gui_l01_container_type_id) != 0) ? element : 0;
    if (container != 0) {
        result = 1;
        container_widget_set_flag(container, mask, set);
    }
    return result;
}
/* localdecomp:end func_L01_00518590 */

LINKER_REMNANT("asm/levels", func_L01_00518648);
