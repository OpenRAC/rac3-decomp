#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/save/save_screen_gui_get.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3B7B20.c's earlier functions */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 save_screen_gui_get(void);
extern void save_screen_exit(void);
extern void save_screen_draw_first(void);
extern void save_screen_draw(void);

extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 save_screen_gui_ready;
extern s32 save_screen_gui[2];
extern void save_screen_enter();
extern void save_screen_update();
/* localdecomp:start func_003B7F80 */
extern void save_screen_exit(void);
extern void save_screen_draw_first(void);
extern void save_screen_draw(void);
/* Returns the save slot screen object, constructing it with its callbacks on first use. */
s32 save_screen_gui_get(void) {
    if (save_screen_gui_ready == 0) {
        gui_screen_init(save_screen_gui, (s32)save_screen_enter, (s32)save_screen_exit, (s32)save_screen_update, (s32)save_screen_draw_first, (s32)save_screen_draw);
        save_screen_gui_ready = 1;
    }
    return (s32)save_screen_gui;
}
/* localdecomp:end func_003B7F80 */
