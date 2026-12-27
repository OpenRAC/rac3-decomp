#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_005A74F8 */
extern int mp_player_settings_us[];
extern void gui_set_aspect_mode_l01_us(int);

/* Calls `gui_set_aspect_mode_l01_us` with whether the first entry of `mp_player_settings_us` is nonzero. */
void hud_gui_apply_aspect_mp_us(void)
{
    gui_set_aspect_mode_l01_us(mp_player_settings_us[0] != 0);
}
/* localdecomp:end func_L39_005A74F8 */
