#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/front_gui_draw.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void front_gui_draw_context(s32);
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3B3408.c's earlier functions */
extern void widget3d_set_aspect_correction();
extern void *gui_manager_init();

extern void widget3d_set_aspect_correction();
extern s32 gui_manager_select_page();
extern void gui_manager_draw();
extern void *gui_manager_init();
extern s32 front_gui_hidden;
extern s32 letterbox_active;
extern u8 front_gui_draw_blocked;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } GuiManager;
extern GuiManager gui_manager;
/* localdecomp:start func_003B3510 */
__asm__(".extern D_001D8881, 1");
typedef struct { s16 h0; s16 h2; s32 f4; } V_003B3510;
extern V_003B3510 clank_ring_choice_7_available;
/* Draws GUI page `page` of the front end. Skips drawing while `front_gui_hidden` or `letterbox_active` is set
   (clearing a word at `clank_ring_choice_7_available`), or while `front_gui_draw_blocked` is set. */
void front_gui_draw_context(s32 page) {
    GuiManager *global_manager;
    void *manager;
    if (front_gui_hidden || letterbox_active) {
        clank_ring_choice_7_available.f4 = 0;
        return;
    }
    widget3d_set_aspect_correction(1);
    if (front_gui_draw_blocked) return;
    global_manager = &gui_manager;
    if (global_manager->f4 != 0) manager = global_manager; else manager = gui_manager_init(global_manager);
    gui_manager_select_page(manager, page);
    global_manager = &gui_manager;
    if (global_manager->f4 != 0) manager = global_manager; else manager = gui_manager_init(global_manager);
    gui_manager_draw(manager);
}
/* localdecomp:end func_003B3510 */
