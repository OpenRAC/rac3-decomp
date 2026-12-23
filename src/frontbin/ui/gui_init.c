#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/gui_init.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 gui_init(void);
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3B2A00.c's earlier functions */
extern s32 *gui_context_get(s32 idx);

/* localdecomp:start func_003B2E50 */
extern void widget3d_set_aspect_correction();
extern s32 gui_handlers_register();
extern void gui_screen_metrics_setup(s32);
extern void *gui_manager_init();
extern s32 gui_page_init();
extern s32 gui_manager_add_page();
extern s32 *icon_source_get();
extern void *image_loader_get(s32);
extern s32 *image_source_get();
extern s32 *image_unpacker_get(s32);
extern s32 gui_manager_set_image_source();
extern s32 gui_manager_init_pool();
extern s32 gui_manager_select_page();
extern u8 gui_manager[];
extern u8 gui_pool0_memory[];
extern u8 gui_element_pool_memory[];
/* Initializes the GUI: registers the element types, sets up context 0, installs the ten image
   sources in the manager and gives it two memory pools. Returns 0 if a pool could not be set up. */
s32 gui_init(void) {
    s32 ok = 1;
    s32 i;
    s32 result;
    void *gui;
    u8 *manager;
    widget3d_set_aspect_correction(1);
    gui_handlers_register();
    gui_screen_metrics_setup(1);
    gui_manager_init();
    manager = gui_manager;
    if (*(s32 *)(manager + 0x4) != 0) {
        gui = manager;
    } else {
        gui = gui_manager_init();
    }
    for (i = 0; i < 1; i++) {
        gui_page_init(gui_context_get(i), i);
        gui_manager_add_page(gui, i, gui_context_get(i));
    }
    gui_manager_set_image_source(gui, 0, icon_source_get());
    gui_manager_set_image_source(gui, 1, image_loader_get(0));
    gui_manager_set_image_source(gui, 2, image_loader_get(1));
    gui_manager_set_image_source(gui, 3, image_loader_get(2));
    gui_manager_set_image_source(gui, 4, image_loader_get(3));
    gui_manager_set_image_source(gui, 5, image_source_get());
    gui_manager_set_image_source(gui, 6, image_unpacker_get(0));
    gui_manager_set_image_source(gui, 7, image_unpacker_get(1));
    gui_manager_set_image_source(gui, 8, image_unpacker_get(2));
    gui_manager_set_image_source(gui, 9, image_unpacker_get(3));
    result = gui_manager_init_pool(gui, 0, 0x400, gui_pool0_memory, 0x10);
    ok = (ok != 0) & (result != 0);
    result = gui_manager_init_pool(gui, 1, 0x12000, gui_element_pool_memory, 0xC0);
    ok = (ok != 0) & (result != 0);
    gui_manager_select_page(gui, 0);
    return ok;
}
/* localdecomp:end func_003B2E50 */
