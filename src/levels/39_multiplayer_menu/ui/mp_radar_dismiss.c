#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005E0450 */
/*
 * Part of the per-player GUI setup (see `mp_menu_start`): selects GUI context a0
 * (`gui_context_select`), sets flags 0x30000 on (gui_element_set_flags) and calls `gui_screen_pause` on
 * the result of `mp_radar_screen_get`(a0).
 */
extern void gui_context_select(char *);
extern s32 gui_element_set_flags(int, int, int);
extern s32 mp_radar_screen_get(char *);
extern s32 gui_screen_pause(char *);
void mp_radar_dismiss(char *player)
{
    gui_context_select(player);
    gui_element_set_flags(0x30000, 1, 0);
    gui_screen_pause(mp_radar_screen_get(player));
}
/* localdecomp:end func_L39_005E0450 */
