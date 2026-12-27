#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L39_005D3F98 */
__asm__(".extern D_L39_0024145C, 16");
extern CardScreenRecheckGuiManager mp_gui_manager_us __attribute__((section(".data")));
extern u8 mp_gui_pool_small_memory_us[];
extern u8 mp_gui_pool_large_memory_us[];
extern s32 current_level_mp_us;
extern u8 D_001A4854[];
extern void map_reveal_set_disabled(s32);
extern void gui_handlers_register_us(void);
extern void gui_screen_metrics_setup_us(s32);
extern void *gui_manager_init_us(void);
extern s32 *weapon_panel_construct_us(s32);
extern s32 gui_page_init_us(void *, u32);
extern s32 gui_manager_add_page_us(void *, u32, s32);
extern s32 icon_source_get_us(void);
extern s32 image_loader_get_us(s32);
extern s32 image_source_get_us(void);
extern s32 image_unpacker_get_us(s32);
extern void gui_manager_set_image_source_us(void *, s32, s32);
extern s32 gui_manager_init_pool_us(void *, s32, s32, void *, s32);
extern void gui_manager_select_page_us(void *, s32);
extern void mp_gui_screens_reopen(void);

/* Sets up the multiplayer GUI: registers the element types, creates five contexts and their
   buffer objects and allocates two pools. When the current level is 39 and `current_level_mp` is
   not, it then calls `mp_gui_screens_reopen`. Returns 1 if both pools were made. */
s32 mp_gui_setup_us(void) {
    s32 ok = 1;
    void *obj;
    s32 i;

    map_reveal_set_disabled(1);
    gui_handlers_register_us();
    gui_screen_metrics_setup_us(0);
    gui_manager_init_us();
    if (mp_gui_manager_us.unk_04 != 0) {
        obj = &mp_gui_manager_us;
    } else {
        obj = gui_manager_init_us();
    }
    for (i = 0; i < 5; i++) {
        gui_page_init_us(weapon_panel_construct_us(i), i);
        gui_manager_add_page_us(obj, i, (s32)weapon_panel_construct_us(i));
    }
    gui_manager_set_image_source_us(obj, 0, icon_source_get_us());
    gui_manager_set_image_source_us(obj, 1, image_loader_get_us(0));
    gui_manager_set_image_source_us(obj, 2, image_loader_get_us(1));
    gui_manager_set_image_source_us(obj, 3, image_loader_get_us(2));
    gui_manager_set_image_source_us(obj, 4, image_loader_get_us(3));
    gui_manager_set_image_source_us(obj, 5, image_source_get_us());
    gui_manager_set_image_source_us(obj, 6, image_unpacker_get_us(0));
    gui_manager_set_image_source_us(obj, 7, image_unpacker_get_us(1));
    gui_manager_set_image_source_us(obj, 8, image_unpacker_get_us(1));
    gui_manager_set_image_source_us(obj, 9, image_unpacker_get_us(1));
    ok = (ok != 0) & (gui_manager_init_pool_us(obj, 0, 0x400, mp_gui_pool_small_memory_us, 0x10) != 0);
    ok = (ok != 0) & (gui_manager_init_pool_us(obj, 1, 0x1E800, mp_gui_pool_large_memory_us, 0x64) != 0);
    gui_manager_select_page_us(obj, 0);
    if (current_level_mp_us != 0x27 && D_001A4854[0] == 0x27) {
        mp_gui_screens_reopen();
    }
    return ok;
}
/* localdecomp:end func_L39_005D3F98 */
