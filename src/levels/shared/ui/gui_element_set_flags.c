#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/gui_element_set_flags.h"
#include "structs/shared_ui_records.h"
#include "structs/ui_types.h"
#include "structs/gui.h"


/* localdecomp:start func_L01_00517340 */

extern CardScreenRecheckGuiManager gui_manager_l01_00517340;
extern s32 gui_manager_current_page_l01(void *);
extern s32 gui_page_find_element_l01();
extern void *gui_manager_init_l01();
extern s32 gui_element_type_id_l01;
extern u8 gui_l01_handlers_find_corner_colors[];
extern u8 gui_corner_color_handlers_l01[];

/* Finds a GUI element by id and passes four values to its type's handler from the table
   `gui_corner_color_handlers_l01`; callers pass color words, probably one per corner. Returns the handler's
   result, 0 without element or handler. */
s32 gui_element_set_corner_colours(s32 element_id, s32 value0, s32 value1, s32 value2, s32 value3) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32, s32, s32, s32);
    s32 result;
    s32 element_type;
    struct GuiElementSetCornerColoursElement *element;
    CardScreenRecheckGuiManager *manager;

    result = 0;
    manager = &gui_manager_l01_00517340;
    if (manager->unk_04 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = gui_manager_init_l01(manager);
    }
    element = (void *)gui_page_find_element_l01(gui_manager_current_page_l01(ready_manager), element_id);
    if ((element == 0) || (element->methods->is_kind(element, gui_element_type_id_l01) == 0)) {
        element = 0;
    }
    if (element != 0) {
        element_type = element->methods->get_kind(element);
        handler = ((void *(*)(void *, s32))gui_l01_handlers_find_corner_colors)(gui_corner_color_handlers_l01, element_type);
        if (handler != 0) {
            result = handler(element, value0, value1, value2, value3);
        }
    }
    return result;
}
/* localdecomp:end func_L01_00517340 */

/* localdecomp:start func_L01_00517448 */
extern s32 gui_element_set_flags_l01(s32, s32, s32);
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();

extern u8 gui_handler_table_find_a[];
extern CardScreenRecheckGuiManager gui_manager_l01;
extern u8 gui_model_handlers_l01[];
/* Finds a GUI element by id and passes two values to its type's handler from the table
   `gui_model_handlers_l01`. Returns the handler's result, 0 without element or handler. */
s32 gui_element_set_flags_l01(s32 element_id, s32 value0, s32 value1) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32, s32);
    s32 result;
    s32 element_type;
    struct GuiElementSetCornerColoursElement *element;
    CardScreenRecheckGuiManager *manager;

    result = 0;
    manager = &gui_manager_l01;
    if (manager->unk_04 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = gui_manager_init(manager);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    if ((element == 0) || (element->methods->is_kind(element, gui_element_type_id_l01) == 0)) {
        element = 0;
    }
    if (element != 0) {
        element_type = element->methods->get_kind(element);
        handler = (void *)((void *(*)(void *, s32))gui_handler_table_find_a)(gui_model_handlers_l01, element_type);
        if (handler != 0) {
            result = handler(element, value0, value1);
        }
    }
    return result;
}
/* localdecomp:end func_L01_00517448 */

LINKER_REMNANT("asm/levels", func_L01_00517530);

/* localdecomp:start func_L01_00517538 */
extern s32 gui_element_set_size(s32, f32, f32);

extern u8 gui_l01_handlers_find_f32x2[];
extern u8 gui_size_handlers_l01[];
/* Sets a GUI element's width and height (screen fractions; text takes them as its scale) through
   its type's handler. Returns the handler's result, 0 without element or handler. */
s32 gui_element_set_size(s32 element_id, f32 width, f32 height) {
    s32 *ready_manager;
    s32 (*handler)(void *, f32, f32);
    s32 result;
    s32 element_type;
    struct GuiElementSetCornerColoursElement *element;
    CardScreenRecheckGuiManager *manager;

    result = 0;
    manager = &(*(CardScreenRecheckGuiManager *)&gui_manager_l01);
    if (manager->unk_04 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)gui_manager_init(manager);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    if ((element == 0) || (element->methods->is_kind(element, gui_element_type_id_l01) == 0)) {
        element = 0;
    }
    if (element != 0) {
        element_type = element->methods->get_kind(element);
        handler = (void *)((void *(*)(void *, s32))gui_l01_handlers_find_f32x2)(gui_size_handlers_l01, element_type);
        if (handler != 0) {
            result = handler(element, width, height);
        }
    }
    return result;
}
/* localdecomp:end func_L01_00517538 */
