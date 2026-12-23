#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_005A74F8 */
extern int mp_player_settings_us[];
extern void func_L01_004C8A80(int);

/* Calls func_L01_004C8A80 with whether the first entry of `mp_player_settings_us` is nonzero. */
void hud_gui_apply_aspect_mp(void)
{
    func_L01_004C8A80(mp_player_settings_us[0] != 0);
}
/* localdecomp:end func_L39_005A74F8 */
