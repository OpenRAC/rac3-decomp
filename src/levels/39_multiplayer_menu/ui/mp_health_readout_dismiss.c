#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_health_readout_dismiss.h"

/* localdecomp:start func_L39_005D7360 */
/*
 * Part of the per-player GUI setup the lobby screens run for each local player (see
 * `mp_menu_start`, screen states 5 and 9). If the flag `mp_health_readout_open`[arg0] is set it selects GUI
 * context arg0 (`gui_context_select`), sets flags 0x90000 on (gui_element_set_flags,
 * `gui_element_set_flags`) and calls `gui_screen_pause` on the element `hud_bolts_screen` finds for
 * arg0. Returns 1 if it did, else 0.
 */
extern u8 mp_health_readout_enabled[] __attribute__((section(".sdata")));
__asm__(".extern D_001D7EE8_sda, 8");
extern void gui_context_select(s32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 hud_bolts_screen(s32);
extern s32 gui_screen_pause(s32);

s32 mp_health_readout_dismiss(s32 player) {
    if (mp_health_readout_enabled[player] != 0) {
        gui_context_select(player);
        gui_element_set_flags(0x90000, 1, 0);
        gui_screen_pause(hud_bolts_screen(player));
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_005D7360 */
