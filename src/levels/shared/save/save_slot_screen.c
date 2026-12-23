#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00482588 */
extern s32 save_slot_screen(void);

extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 save_slot_screen_record_ready;
extern s32 save_slot_screen_record[2];
extern void save_screen_enter();
extern void save_screen_exit();
extern void save_screen_update();
extern void save_screen_draw_first(void);
extern void save_screen_draw();
/* Returns the save slot screen's record, setting up its callbacks on the first call. */
s32 save_slot_screen(void) {
    if (save_slot_screen_record_ready == 0) {
        gui_screen_init(save_slot_screen_record, (s32)save_screen_enter, (s32)save_screen_exit, (s32)save_screen_update, (s32)save_screen_draw_first, (s32)save_screen_draw);
        save_slot_screen_record_ready = 1;
    }
    return (s32)save_slot_screen_record;
}
/* localdecomp:end func_L01_00482588 */
