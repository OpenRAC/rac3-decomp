#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_gui_element_call_s32_s16_s16_s32.h"

/* localdecomp:start func_L39_00611728 */
/*
 * mp_gui_element_call_s32_s16_s16_s32: Looks up the GUI element arg0 on the multiplayer menu's
 * own GUI manager (`mp_gui_manager`, set up by `gui_manager_init` when it has no pages yet;
 * `gui_manager_current_page` gives the current page and `gui_page_find_element` finds the element by id). The element
 * counts only if its class answers a type check: the virtual call at class +0x10 with the type
 * word. Then it takes the element's type id (virtual call at class +0xC), finds the handler for
 * that type in a hash table with `gui_l01_handlers_find_s32_s16_s16_s32` (table `mp_gui_s32_s16_s16_s32_handlers`) and calls it with the
 * extra arguments. Returns the handler's result, or 0 when there is no such element or handler.
 * It is level 39's copy of one of the gui_element_set_* functions of level 1. Extra arguments:
 * an s32, two s16 and an s32 (colour or size style values).
 */
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_00611728_mgr;
typedef s32 (*S_00611728_cb)(void *, s32, s32, s32, s32);
extern S_00611728_mgr mp_gui_manager;
extern u8 mp_gui_s32_s16_s16_s32_handlers[];
extern s32 mp_gui_element_type_word_s32x2;
extern void *gui_manager_init();
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_l01_handlers_find_s32_s16_s16_s32(void *, u32);

s32 mp_gui_element_call_s32_s16_s16_s32(s32 element_id, s32 a1, s16 a2, s16 a3, s32 a4)
{
    s32 result;
    s32 type_id;
    void *pages;
    void *element;
    S_00611728_cb handler;
    S_00611728_mgr *manager;

    result = 0;
    manager = &mp_gui_manager;
    if (manager->f4 != 0) {
        pages = manager;
    } else {
        pages = gui_manager_init();
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(pages), element_id);
    if (element == 0 || (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, mp_gui_element_type_word_s32x2) == 0) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (S_00611728_cb)gui_l01_handlers_find_s32_s16_s16_s32(mp_gui_s32_s16_s16_s32_handlers, type_id);
        if (handler != 0) {
            result = handler(element, a1, a2, a3, a4);
        }
    }
    return result;
}
/* localdecomp:end func_L39_00611728 */
