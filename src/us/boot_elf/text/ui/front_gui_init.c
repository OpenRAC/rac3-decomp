#include "common.h"
#include "names/us/boot_elf.h"
#include "structs/ui_types.h"

/* NTSC-U version of `gui_init`: func_003E7670 is called with 0, not 1. */
/* localdecomp:start func_U_003B3068 */
extern void widget3d_set_aspect_correction(s32);
extern s32 gui_handlers_register(void);
extern void gui_screen_metrics_setup(s32);
extern void *gui_manager_init();
extern u8 gui_manager_us[];
extern s32 gui_page_init();
extern s32 gui_manager_add_page();
extern s32 *icon_source_get();
extern void *image_loader_get(s32);
extern s32 *image_source_get();
extern s32 *image_unpacker_get();
extern s32 gui_manager_set_image_source();
extern s32 gui_manager_init_pool();
extern s32 gui_manager_select_page();
extern u8 front_gui_heap_0_buffer_us[];
extern u8 front_gui_heap_1_buffer_us[];
extern s32 *gui_context_get(s32 idx);


/* Sets up the front-end GUI: registers the element methods, sets the screen metrics, registers
   page 0 and ten static objects in the manager's slots, creates two memory pools and selects page
   0. Returns nonzero if both pools were created. */
s32 gui_init(void) {
    s32 ok = 1;
    void *p;
    s32 i;
    s32 r;
    s32 t;
    FrontGuiInitGlobalManager *x;

    widget3d_set_aspect_correction(1);
    gui_handlers_register();
    gui_screen_metrics_setup(0);
    gui_manager_init();
    x = gui_manager_us;
    if (x->unk_04 != 0) {
        p = x;
    } else {
        p = gui_manager_init();
    }
    r = ok != 0;
    for (i = 0; i < 1; i++) {
        gui_page_init(gui_context_get(i), i);
        gui_manager_add_page(p, i, gui_context_get(i));
    }
    gui_manager_set_image_source(p, 0, icon_source_get());
    gui_manager_set_image_source(p, 1, image_loader_get(0));
    gui_manager_set_image_source(p, 2, image_loader_get(1));
    gui_manager_set_image_source(p, 3, image_loader_get(2));
    gui_manager_set_image_source(p, 4, image_loader_get(3));
    gui_manager_set_image_source(p, 5, image_source_get());
    gui_manager_set_image_source(p, 6, image_unpacker_get(0));
    gui_manager_set_image_source(p, 7, image_unpacker_get(1));
    gui_manager_set_image_source(p, 8, image_unpacker_get(2));
    gui_manager_set_image_source(p, 9, image_unpacker_get(3));
    t = gui_manager_init_pool(p, 0, 0x400, front_gui_heap_0_buffer_us, 0x10) != 0;
    ok = r & t;
    t = gui_manager_init_pool(p, 1, 0x12000, front_gui_heap_1_buffer_us, 0xC0) != 0;
    ok = ok & t;
    gui_manager_select_page(p, 0);
    return ok;
}
/* localdecomp:end func_U_003B3068 */
