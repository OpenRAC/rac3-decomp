#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/front_gui_update_slots.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void gui_update_sources(void);
extern void front_gui_update_context();
extern void gui_run_deferred_calls(void);
extern void gui_run_deferred_calls_2(void);
/* --- end of declarations from other files --- */

extern void *gui_manager_init();

/* localdecomp:start func_003B3408 */
extern void gui_manager_update_image_sources(void *);
extern u8 gui_manager[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} FrontGuiUpdateSlotsManager;

 
/* Calls the update method of every object registered in the GUI manager's twelve slots. */
void gui_update_sources(void) {
    FrontGuiUpdateSlotsManager *manager = gui_manager;
    if (manager->unk_04 == 0) {
        manager = gui_manager_init();
    }
    gui_manager_update_image_sources(manager);
}
/* localdecomp:end func_003B3408 */

extern u8 front_gui_update_blocked;
extern void gui_manager_update();
extern s32 gui_page_element_sweep();
extern s32 gui_sweep_step();
/* localdecomp:start func_003B3440 */
extern s32 gui_context_select();

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} FrontGuiUpdateSlotsGlobalManager;


/* Unless `front_gui_update_blocked` is set, updates the front-end GUI: selects the page given in the first
   argument register (passed through), updates the current page and runs up to 20 queued jobs. */
void front_gui_update_context(void) {
    void *manager;
    FrontGuiUpdateSlotsGlobalManager *global_manager;

    if (front_gui_update_blocked == 0) {
        gui_context_select();
        global_manager = gui_manager;
        if (global_manager->unk_04 != 0) {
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
extern void gui_manager_run_deferred_calls();
 
/* Runs and clears the GUI manager's deferred callback list. */
void gui_run_deferred_calls(void) {
    FrontGuiUpdateSlotsManager *manager = gui_manager;
    if (manager->unk_04 == 0) {
        manager = gui_manager_init();
    }
    gui_manager_run_deferred_calls(manager);
}
/* localdecomp:end func_003B34A0 */

/* localdecomp:start func_003B34D8 */
extern void gui_manager_run_deferred_calls_2(void *);

/* Runs and clears the GUI manager's deferred callback list. */
void gui_run_deferred_calls_2(void) {
    FrontGuiUpdateSlotsManager *manager = gui_manager;
    if (manager->unk_04 == 0) {
        manager = gui_manager_init();
    }
    gui_manager_run_deferred_calls_2(manager);
}
/* localdecomp:end func_003B34D8 */
