#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

typedef struct { s32 f0; s32 f4; s32 f8[4]; } GuiManager;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2808;

LINKER_REMNANT("asm/levels", func_L01_00516EC0);

/* localdecomp:start func_L01_00516EC8 */
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern s32 gui_element_type_id_l01;
extern s32 gui_manager_current_page();

extern u8 gui_l01_handlers_find_get_bounds[];
extern GuiManager gui_manager_l01;
extern u8 gui_get_bounds_handlers_l01[];
/* Gets a GUI element's bounds: finds element_id in the GUI manager and calls its type's handler
   with four output pointers (left, top, right, bottom). Returns the handler's result, 0 without
   element or handler. */
s32 gui_l01_element_get_bounds(s32 element_id, s32 left_out, s32 top_out, s32 right_out, s32 bottom_out) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32, s32, s32, s32);
    s32 result;
    s32 element_type;
    void *element;
    GuiManager *manager;

    result = 0;
    manager = &gui_manager_l01;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)gui_manager_init(manager);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, gui_element_type_id_l01) == 0)) {
        element = 0;
    }
    if (element != 0) {
        element_type = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_l01_handlers_find_get_bounds)(gui_get_bounds_handlers_l01, element_type);
        if (handler != 0) {
            result = handler(element, left_out, top_out, right_out, bottom_out);
        }
    }
    return result;
}
/* localdecomp:end func_L01_00516EC8 */

LINKER_REMNANT("asm/levels", func_L01_00516FD0);

/* localdecomp:start func_L01_00516FD8 */
extern GuiManager gui_manager_l01;
extern s32 gui_element_set_text(s32, s32);
extern s32 gui_element_set_text();
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern s32 gui_element_type_id_l01;
extern s32 gui_manager_current_page();

extern u8 gui_l01_handlers_find_set_text[];
extern u8 gui_text_handlers_l01[];
/* Sets the string of a text element. The pointer is kept, not copied. Returns the type handler's
   result, 0 without element or handler. */
s32 gui_element_set_text(s32 element_id, s32 text) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32);
    s32 result;
    s32 element_type;
    void *element;
    S_003E2808 *manager;

    result = 0;
    manager = &(*(S_003E2808 *)&gui_manager_l01);
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)gui_manager_init(manager);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, gui_element_type_id_l01) == 0)) {
        element = 0;
    }
    if (element != 0) {
        element_type = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_l01_handlers_find_set_text)(gui_text_handlers_l01, element_type);
        if (handler != 0) {
            result = handler(element, text);
        }
    }
    return result;
}
/* localdecomp:end func_L01_00516FD8 */

LINKER_REMNANT("asm/levels", func_L01_005170B0);

/* localdecomp:start func_L01_005170B8 */
extern GuiManager gui_manager_l01;
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_element_set_colour();
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern s32 gui_element_type_id_l01;
extern s32 gui_manager_current_page();

extern u8 gui_l01_handlers_find_value[];
extern u8 gui_color_handlers_l01[];
/* Sets a GUI element's color (an RGBA word) through its type's handler. Returns the handler's
   result, 0 without element or handler. */
s32 gui_element_set_colour(s32 element_id, s32 colour) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32);
    s32 result;
    s32 element_type;
    void *element;
    S_003E2808 *manager;

    result = 0;
    manager = &(*(S_003E2808 *)&gui_manager_l01);
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)gui_manager_init(manager);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, gui_element_type_id_l01) == 0)) {
        element = 0;
    }
    if (element != 0) {
        element_type = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_l01_handlers_find_value)(gui_color_handlers_l01, element_type);
        if (handler != 0) {
            result = handler(element, colour);
        }
    }
    return result;
}
/* localdecomp:end func_L01_005170B8 */

/* localdecomp:start func_L01_00517190 */
extern GuiManager gui_manager_l01;
extern s32 gui_element_set_sprite(s32, s32);
extern s32 gui_element_set_sprite();
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern s32 gui_element_type_id_l01;
extern s32 gui_manager_current_page();

extern u8 gui_l01_handlers_find_value[];
extern u8 gui_image_handlers_l01[];
/* Sets the sprite of a sprite element through its type's handler. Returns the handler's result,
   0 without element or handler. */
s32 gui_element_set_sprite(s32 element_id, s32 sprite) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32);
    s32 result;
    s32 element_type;
    void *element;
    S_003E2808 *manager;

    result = 0;
    manager = &(*(S_003E2808 *)&gui_manager_l01);
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)gui_manager_init(manager);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, gui_element_type_id_l01) == 0)) {
        element = 0;
    }
    if (element != 0) {
        element_type = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_l01_handlers_find_value)(gui_image_handlers_l01, element_type);
        if (handler != 0) {
            result = handler(element, sprite);
        }
    }
    return result;
}
/* localdecomp:end func_L01_00517190 */
