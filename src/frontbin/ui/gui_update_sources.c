#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/gui_update_sources.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void card_set_buffer(void *);
extern void gui_update_sources(void);
extern void front_gui_update_context();
extern void gui_run_deferred_calls(void);
extern void front_gui_draw_context(s32);
extern void gui_run_deferred_calls_2(void);
extern void card_screen_open();
/* --- end of declarations from other files --- */

extern void widget3d_set_aspect_correction();
extern void *gui_manager_init();

/* localdecomp:start func_003B3050 */
extern void gui_manager_update_image_sources(void *);
extern u8 gui_manager[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} GuiUpdateSourcesGui;

 
/* Updates the image sources registered with the GUI manager. */
void gui_update_sources(void) {
    GuiUpdateSourcesGui *gui = gui_manager;
    if (gui->unk_04 == 0) {
        gui = gui_manager_init();
    }
    gui_manager_update_image_sources(gui);
}
/* localdecomp:end func_003B3050 */

extern u8 front_gui_update_blocked;
extern void gui_context_select();
extern void gui_manager_update();
extern s32 gui_page_element_sweep();
extern s32 gui_sweep_step();

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} GuiUpdateSourcesManager;

/* localdecomp:start func_003B3088 */
/* Updates the GUI for the given context, unless `front_gui_update_blocked` is set: selects the context, runs its
   current screen and then does 0x14 steps of `gui_sweep_step`. */
void front_gui_update_context(s32 context) {
    if (front_gui_update_blocked == 0) {
        GuiUpdateSourcesManager *manager;
        void *gui;
        ((s32 (*)(s32))gui_context_select)(context);
        manager = gui_manager;
        if (manager->unk_04 != 0) gui = manager; else gui = gui_manager_init(manager);
        gui_manager_update(gui);
        gui_sweep_step(gui_page_element_sweep(0), 0x14);
    }
}
/* localdecomp:end func_003B3088 */

/* localdecomp:start func_003B30E8 */
extern void gui_manager_run_deferred_calls();
 
/* Runs and empties one of the GUI manager's deferred call lists (`gui_manager_run_deferred_calls`). */
void gui_run_deferred_calls(void) {
    GuiUpdateSourcesGui *gui = gui_manager;
    if (gui->unk_04 == 0) {
        gui = gui_manager_init();
    }
    gui_manager_run_deferred_calls(gui);
}
/* localdecomp:end func_003B30E8 */

/* localdecomp:start func_003B3120 */
extern void gui_manager_run_deferred_calls_2(void *);

/* Runs and empties one of the GUI manager's deferred call lists (`gui_manager_run_deferred_calls_2`). */
void gui_run_deferred_calls_2(void) {
    GuiUpdateSourcesGui *gui = gui_manager;
    if (gui->unk_04 == 0) {
        gui = gui_manager_init();
    }
    gui_manager_run_deferred_calls_2(gui);
}
/* localdecomp:end func_003B3120 */

extern void gui_manager_select_page();
extern void gui_manager_draw();
extern s32 front_gui_hidden;
extern s32 front_letterbox_requested;
extern u8 front_gui_draw_blocked;
extern CardScreenRecheckGuiManager gui_manager_003B3158;
/* localdecomp:start func_003B3158 */
__asm__(".extern D_001D9EC0, 16");
__asm__(".extern D_001D9BDC, 16");
extern struct ClankRingChoice7Available clank_ring_choice_7_available;
__asm__(".extern D_001D9EBC_003B3158, 16");
/* Draws the current screen of the given GUI context, unless `front_gui_draw_blocked` is set. While `front_gui_hidden`
   or `front_letterbox_requested` is set it only clears `front_gui_hidden`. */
void front_gui_draw_context(s32 context) {
    CardScreenRecheckGuiManager *manager;
    void *gui;
    if (front_gui_hidden || front_letterbox_requested) {
        clank_ring_choice_7_available.unk_04 = 0;
        return;
    }
    widget3d_set_aspect_correction(1);
    if (front_gui_draw_blocked) return;
    manager = &gui_manager_003B3158;
    if (manager->unk_04 != 0) gui = manager; else gui = gui_manager_init(manager);
    gui_manager_select_page(gui, context);
    manager = &gui_manager_003B3158;
    if (manager->unk_04 != 0) gui = manager; else gui = gui_manager_init(manager);
    gui_manager_draw(gui);
}
/* localdecomp:end func_003B3158 */

LINKER_REMNANT("asm/remnants", func_003B3210);

extern s32 front_task_current;
extern s32 front_task_step;
/* localdecomp:start func_003B3218 */
/* Opens one of the memory card screens (see `card_screen_update`) at its first step. */
void card_screen_open(s32 screen) { front_task_current = screen; front_task_step = 0; }
/* localdecomp:end func_003B3218 */

/* localdecomp:start func_003B3228 */
extern void *card_save_buffer;
/* Sets the buffer used for saved game data. */
void card_set_buffer(void *buffer) {
    card_save_buffer = buffer;
}
/* localdecomp:end func_003B3228 */

/* localdecomp:start func_003B3230 */
extern void card_request_write(void *, s32);
/* Writes the current game to save slot 0 from the card buffer, if one is set. */
void card_save_to_slot_0(void) {
    if (card_save_buffer != 0) card_request_write(card_save_buffer, 0);
}
/* localdecomp:end func_003B3230 */
