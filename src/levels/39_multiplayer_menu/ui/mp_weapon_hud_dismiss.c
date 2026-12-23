#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005DA820 */
/*
 * Part of the per-player GUI setup (see `mp_menu_start`): selects GUI context arg0
 * (`gui_context_select`), hides the element 0x20001 (gui_element_set_visible, `gui_element_set_visible`) and
 * calls `gui_screen_pause` on the result of `hud_health_screen`(arg0).
 */
extern void gui_context_select(char *);
extern s32 gui_element_set_visible(int, int);
extern s32 hud_health_screen(char *);
extern s32 gui_screen_pause(char *);

void mp_weapon_hud_dismiss(char *player) {
    gui_context_select(player);
    gui_element_set_visible(0x20001, 0);
    gui_screen_pause(hud_health_screen(player));
}
/* localdecomp:end func_L39_005DA820 */
