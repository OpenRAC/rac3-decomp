#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/front_gui_draw.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void front_gui_draw_context(s32);
/* --- end of declarations from other files --- */

/* declarations of 3B3408.c's earlier functions */
extern void widget3d_set_aspect_correction();
extern void *gui_manager_init();

extern s32 gui_manager_select_page();
extern void gui_manager_draw();
extern s32 front_gui_hidden;
extern s32 letterbox_active;
extern u8 front_gui_draw_blocked;
extern CardScreenRecheckGuiManager gui_manager;
/* localdecomp:start func_003B3510 */
__asm__(".extern D_001D8881, 1");
extern struct ClankRingChoice7Available clank_ring_choice_7_available;
/* Draws GUI page `page` of the front end. Skips drawing while `front_gui_hidden` or `letterbox_active` is set
   (clearing a word at `clank_ring_choice_7_available`), or while `front_gui_draw_blocked` is set. */
void front_gui_draw_context(s32 page) {
    CardScreenRecheckGuiManager *global_manager;
    void *manager;
    if (front_gui_hidden || letterbox_active) {
        clank_ring_choice_7_available.unk_04 = 0;
        return;
    }
    widget3d_set_aspect_correction(1);
    if (front_gui_draw_blocked) return;
    global_manager = &gui_manager;
    if (global_manager->unk_04 != 0) manager = global_manager; else manager = gui_manager_init(global_manager);
    gui_manager_select_page(manager, page);
    global_manager = &gui_manager;
    if (global_manager->unk_04 != 0) manager = global_manager; else manager = gui_manager_init(global_manager);
    gui_manager_draw(manager);
}
/* localdecomp:end func_003B3510 */
