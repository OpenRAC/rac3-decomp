#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005DA7A8 */
extern s32 mp_weapon_hud_timer[2];
extern s8 mp_weapon_hud_expired[8];
extern s32 hud_health_screen(void);
extern s32 gui_screen_get_state_mp(s32);
extern void gui_context_select(s32);
extern void gui_element_set_visible(s32, s32);
/* If `gui_screen_get_state_mp` reports 1 for the screen from `hud_health_screen`, selects context
   `player`, records `value` for that player, clears its byte in `mp_weapon_hud_expired` and shows HUD
   element 0x20001. */
void mp_weapon_hud_keep_alive(s32 player, s32 value) {
    if (gui_screen_get_state_mp(hud_health_screen()) == 1) {
        s32 *p;
        s8 *q;
        gui_context_select(player);
        q = mp_weapon_hud_expired;
        p = mp_weapon_hud_timer;
        p[player] = value;
        q[player] = 0;
        gui_element_set_visible(0x20001, 1);
    }
}
/* localdecomp:end func_L39_005DA7A8 */
