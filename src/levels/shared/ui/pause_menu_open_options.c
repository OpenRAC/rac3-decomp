#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005E7430 */
extern s32 level_sound_play_mp(s32, s32, s32);
extern s32 gui_context_index(void);
extern s32 options_menu_get_screen(s32);
extern void gui_screen_set_next(s32);
extern s32 options_menu_get_screen(s32);
extern s32 pause_options_menu_get(s32);
extern void func_L01_00353C80(s32);

/* Menu action: plays sound 4, queues the current context's options menu screen and resets its
   pause options screen. */
void pause_menu_open_options(void) {
    s32 value;
    level_sound_play_mp(4, 0, 0);
    value = gui_context_index();
    value = options_menu_get_screen(value);
    gui_screen_set_next(value);
    value = gui_context_index();
    value = pause_options_menu_get(value);
    func_L01_00353C80(value);
}
/* localdecomp:end func_L39_005E7430 */
