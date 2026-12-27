#include "common.h"
#include "names/boot_elf.h"
#include "structs/pad.h"
#include "structs/save_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 save_screen_gui_get(void);
/* --- end of declarations from other files --- */

/* declarations of 3B6CD8.c's earlier functions (tools/port_from_us.py) */

/* localdecomp:start func_003B8338 */
extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 save_screen_gui_ready;
extern s32 save_screen_gui[2];
extern void save_screen_enter();
extern void save_screen_exit();
extern void save_screen_update();
extern void save_screen_draw_first(void);
extern void save_screen_draw();
/* Returns the save slot screen object, constructing it with its callbacks on first use. */
s32 save_screen_gui_get(void) {
    if (save_screen_gui_ready == 0) {
        gui_screen_init(save_screen_gui, (s32)save_screen_enter, (s32)save_screen_exit, (s32)save_screen_update, (s32)save_screen_draw_first, (s32)save_screen_draw);
        save_screen_gui_ready = 1;
    }
    return (s32)save_screen_gui;
}
/* localdecomp:end func_003B8338 */
