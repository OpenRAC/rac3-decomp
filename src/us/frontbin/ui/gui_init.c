#include "common.h"
#include "names/us/frontbin.h"

/* NTSC-U counterpart of func_003B2E50 (src/frontbin/3B2E50.c): `gui_screen_metrics_setup` gets 0 where PAL passes 1 */
/* localdecomp:start func_U_003AD8A8 */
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
extern u8 gui_manager_us[];
extern u8 front_gui_heap_0_buffer_us[];
extern u8 front_gui_heap_1_buffer_us[];
extern s32 *gui_context_get(s32 idx);
s32 gui_init(void) {
    s32 ok = 1;
    s32 i;
    s32 r;
    void *x;
    u8 *p;
    widget3d_set_aspect_correction(1);
    gui_handlers_register();
    gui_screen_metrics_setup(0);
    gui_manager_init();
    p = gui_manager_us;
    if (*(s32 *)(p + 0x4) != 0) {
        x = p;
    } else {
        x = gui_manager_init();
    }
    for (i = 0; i < 1; i++) {
        gui_page_init(gui_context_get(i), i);
        gui_manager_add_page(x, i, gui_context_get(i));
    }
    gui_manager_set_image_source(x, 0, icon_source_get());
    gui_manager_set_image_source(x, 1, image_loader_get(0));
    gui_manager_set_image_source(x, 2, image_loader_get(1));
    gui_manager_set_image_source(x, 3, image_loader_get(2));
    gui_manager_set_image_source(x, 4, image_loader_get(3));
    gui_manager_set_image_source(x, 5, image_source_get());
    gui_manager_set_image_source(x, 6, image_unpacker_get(0));
    gui_manager_set_image_source(x, 7, image_unpacker_get(1));
    gui_manager_set_image_source(x, 8, image_unpacker_get(2));
    gui_manager_set_image_source(x, 9, image_unpacker_get(3));
    r = gui_manager_init_pool(x, 0, 0x400, front_gui_heap_0_buffer_us, 0x10);
    ok = (ok != 0) & (r != 0);
    r = gui_manager_init_pool(x, 1, 0x12000, front_gui_heap_1_buffer_us, 0xC0);
    ok = (ok != 0) & (r != 0);
    gui_manager_select_page(x, 0);
    return ok;
}
/* localdecomp:end func_U_003AD8A8 */
