#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/front_gui_init.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 gui_init(void);
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3B2DB8.c's earlier functions */
extern s32 *gui_context_get(s32 idx);

/* localdecomp:start func_003B3208 */
extern void widget3d_set_aspect_correction(s32);
extern s32 gui_handlers_register(void);
extern void gui_screen_metrics_setup(s32);
extern void *gui_manager_init();
extern u8 gui_manager[];
extern s32 gui_page_init();
extern s32 gui_manager_add_page();
extern s32 *icon_source_get();
extern void *image_loader_get(s32);
extern s32 *image_source_get();
extern s32 *image_unpacker_get();
extern s32 gui_manager_set_image_source();
extern s32 gui_manager_init_pool();
extern s32 gui_manager_select_page();
extern u8 front_gui_heap_0_buffer[];
extern u8 front_gui_heap_1_buffer[];

/* Sets up the front-end GUI: registers the element methods, sets the screen metrics, registers
   page 0 and ten static objects in the manager's slots, creates two memory pools and selects
   page 0. Returns nonzero if both pools were created. */
s32 gui_init(void) {
    s32 ok = 1;
    void *manager;
    s32 i;
    s32 ok_so_far;
    s32 pool_ok;
    u8 *global_manager;

    widget3d_set_aspect_correction(1);
    gui_handlers_register();
    gui_screen_metrics_setup(1);
    gui_manager_init();
    global_manager = gui_manager;
    if (*(s32 *)(global_manager + 4) != 0) {
        manager = global_manager;
    } else {
        manager = gui_manager_init();
    }
    ok_so_far = ok != 0;
    for (i = 0; i < 1; i++) {
        gui_page_init(gui_context_get(i), i);
        gui_manager_add_page(manager, i, gui_context_get(i));
    }
    gui_manager_set_image_source(manager, 0, icon_source_get());
    gui_manager_set_image_source(manager, 1, image_loader_get(0));
    gui_manager_set_image_source(manager, 2, image_loader_get(1));
    gui_manager_set_image_source(manager, 3, image_loader_get(2));
    gui_manager_set_image_source(manager, 4, image_loader_get(3));
    gui_manager_set_image_source(manager, 5, image_source_get());
    gui_manager_set_image_source(manager, 6, image_unpacker_get(0));
    gui_manager_set_image_source(manager, 7, image_unpacker_get(1));
    gui_manager_set_image_source(manager, 8, image_unpacker_get(2));
    gui_manager_set_image_source(manager, 9, image_unpacker_get(3));
    pool_ok = gui_manager_init_pool(manager, 0, 0x400, front_gui_heap_0_buffer, 0x10) != 0;
    ok = ok_so_far & pool_ok;
    pool_ok = gui_manager_init_pool(manager, 1, 0x12000, front_gui_heap_1_buffer, 0xC0) != 0;
    ok = ok & pool_ok;
    gui_manager_select_page(manager, 0);
    return ok;
}
/* localdecomp:end func_003B3208 */
