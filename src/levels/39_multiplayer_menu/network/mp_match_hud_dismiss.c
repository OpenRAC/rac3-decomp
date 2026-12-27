#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/network/mp_match_hud_dismiss.h"

/* localdecomp:start func_L39_005D8DB8 */
__asm__(".extern D_L39_00241120, 16");
extern u8 mp_match_hud_open_flag;
extern s32 *mp_local_player_count;
extern void gui_context_select(s32);
extern s32 gui_element_set_flags(s32, s32, s32);

/*
 * Hides the match display. Returns 1 if it was open, else 0. Part of the per-player GUI setup (see
 * `mp_menu_start`).
 */
s32 mp_match_hud_dismiss(void) {
    if (mp_match_hud_open_flag != 0) {
        gui_context_select(*mp_local_player_count < 2 ? 0 : 4);
        gui_element_set_flags(0x70000, 1, 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_005D8DB8 */
