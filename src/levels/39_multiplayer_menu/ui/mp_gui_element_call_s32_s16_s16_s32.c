#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_gui_element_call_s32_s16_s16_s32.h"
#include "structs/shared_ui_records.h"
#include "structs/ui_types.h"
#include "structs/gui.h"

/* localdecomp:start func_L39_00611728 */
typedef s32 (*S_00611728_cb)(void *, s32, s32, s32, s32);
extern CardScreenRecheckGuiManager mp_gui_manager;
extern u8 mp_gui_s32_s16_s16_s32_handlers[];
extern s32 mp_gui_element_type_word_s32x2;
extern void *gui_manager_init();
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_l01_handlers_find_s32_s16_s16_s32(void *, u32);

/*
 * Finds a GUI element by its number and calls the function that its type has for this. Returns 0
 * if the element or the function is missing. Looks up the GUI element arg0 on the multiplayer
 * menu's own GUI manager (`mp_gui_manager`, set up by `gui_manager_init` when it has no pages yet;
 * `gui_manager_current_page` gives the current page and `gui_page_find_element` finds the element
 * by id).
 */
s32 mp_gui_element_call_s32_s16_s16_s32(s32 element_id, s32 a1, s16 a2, s16 a3, s32 a4)
{
    s32 result;
    s32 type_id;
    void *pages;
    struct GuiElementSetCornerColoursElement *element;
    S_00611728_cb handler;
    CardScreenRecheckGuiManager *manager;

    result = 0;
    manager = &mp_gui_manager;
    if (manager->unk_04 != 0) {
        pages = manager;
    } else {
        pages = gui_manager_init();
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(pages), element_id);
    if (element == 0 || element->methods->is_kind(element, mp_gui_element_type_word_s32x2) == 0) {
        element = 0;
    }
    if (element != 0) {
        type_id = element->methods->get_kind(element);
        handler = (S_00611728_cb)gui_l01_handlers_find_s32_s16_s16_s32(mp_gui_s32_s16_s16_s32_handlers, type_id);
        if (handler != 0) {
            result = handler(element, a1, a2, a3, a4);
        }
    }
    return result;
}
/* localdecomp:end func_L39_00611728 */
