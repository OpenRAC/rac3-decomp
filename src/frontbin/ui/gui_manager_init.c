#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/gui_manager_init.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void *gui_manager_init();
/* --- end of declarations from other files --- */

void fill_words(void *, s32, s32);
typedef struct { u8 pad0[0x4]; u8 *f4; } GuiManager;
extern GuiManager gui_manager[];
extern u8 gui_manager_static_data[];
/* localdecomp:start func_003E6C08 */
/* Initializes the GUI manager at `gui_manager`: points it at its data block `gui_manager_static_data` and clears
   the pool, page, object and callback tables. Returns the manager. */
void *gui_manager_init() {
    gui_manager->f4 = gui_manager_static_data;
    fill_words(gui_manager_static_data + 0x18, 0, 8);
    fill_words(gui_manager->f4, 0, 0x14);
    fill_words(gui_manager->f4 + 0x20, 0, 0x30);
    fill_words(gui_manager->f4 + 0x50, 0, 0x10);
    fill_words(gui_manager->f4 + 0x64, 0, 0x10);
    (*(s32 *)((u8 *)(gui_manager->f4) + 0x60)) = 0;
    (*(s32 *)((u8 *)(gui_manager->f4) + 0x74)) = 0;
    (*(s32 *)((u8 *)(gui_manager->f4) + 0x14)) = 0;
    return gui_manager;
}
/* localdecomp:end func_003E6C08 */
