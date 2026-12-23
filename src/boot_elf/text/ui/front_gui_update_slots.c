#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/front_gui_update_slots.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void gui_update_sources(void);
extern void front_gui_update_context();
extern void gui_run_deferred_calls(void);
extern void gui_run_deferred_calls_2(void);
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

typedef struct { s32 f0; s32 f4; } S_003AD8A8;
extern u8 gui_manager_003B3068[];
extern void widget3d_set_aspect_correction();
extern void gui_handlers_register();
extern void *gui_manager_init();
extern void *gui_context_get();
extern void gui_page_init();
extern void gui_manager_add_page();
extern s32 *icon_source_get();
extern void *image_loader_get();
extern s32 *image_source_get();
extern s32 *image_unpacker_get();
extern s32 gui_manager_set_image_source();
extern s32 gui_manager_init_pool();
extern void gui_manager_select_page();

/* localdecomp:start func_003B3408 */
extern void *gui_manager_init();
extern void gui_manager_update_image_sources(void *);
extern u8 gui_manager[];
 
/* Calls the update method of every object registered in the GUI manager's twelve slots. */
void gui_update_sources(void) {
    void *manager = gui_manager;
    if (*(s32 *)((u8 *)manager + 0x4) == 0) {
        manager = gui_manager_init();
    }
    gui_manager_update_image_sources(manager);
}
/* localdecomp:end func_003B3408 */

extern u8 front_gui_update_blocked;
extern void gui_context_select();
extern void *gui_manager_init();
extern void gui_manager_update();
extern s32 gui_page_element_sweep();
extern s32 gui_sweep_step();
/* localdecomp:start func_003B3440 */
extern u8 front_gui_update_blocked;
extern u8 gui_manager[];
extern s32 gui_context_select_003B3440();
extern void *gui_manager_init();
extern void gui_manager_update();
extern s32 gui_page_element_sweep();
extern s32 gui_sweep_step();

/* Unless `front_gui_update_blocked` is set, updates the front-end GUI: selects the page given in the first
   argument register (passed through), updates the current page and runs up to 20 queued jobs. */
void front_gui_update_context(void) {
    void *manager;
    u8 *global_manager;

    if (front_gui_update_blocked == 0) {
        gui_context_select_003B3440();
        global_manager = gui_manager;
        if (*(s32 *)(global_manager + 0x4) != 0) {
            manager = global_manager;
        } else {
            manager = gui_manager_init(global_manager);
        }
        gui_manager_update(manager);
        gui_sweep_step(gui_page_element_sweep(0), 0x14);
    }
}
/* localdecomp:end func_003B3440 */

/* localdecomp:start func_003B34A0 */
extern u8 gui_manager[];
extern void *gui_manager_init();
extern void gui_manager_run_deferred_calls();
 
/* Runs and clears the GUI manager's deferred callback list at +0x64. */
void gui_run_deferred_calls(void) {
    void *manager = gui_manager;
    if (*(s32 *)((u8 *)manager + 0x4) == 0) {
        manager = gui_manager_init();
    }
    gui_manager_run_deferred_calls(manager);
}
/* localdecomp:end func_003B34A0 */

/* localdecomp:start func_003B34D8 */
extern u8 gui_manager[];
extern void *gui_manager_init();
extern void gui_manager_run_deferred_calls_2(void *);

/* Runs and clears the GUI manager's deferred callback list at +0x50. */
void gui_run_deferred_calls_2(void) {
    void *manager = gui_manager;
    if (*(s32 *)((u8 *)manager + 0x4) == 0) {
        manager = gui_manager_init();
    }
    gui_manager_run_deferred_calls_2(manager);
}
/* localdecomp:end func_003B34D8 */
