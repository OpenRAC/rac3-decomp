#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005D7670 */
extern s32 gui_context_index(void);
extern void gui_slot_release_mp(s32);
extern u8 mp_health_readout_enabled[8];
/* Marks the current player's health panel as disabled and releases GUI slot 7. */
void mp_health_readout_disable(void) {
    mp_health_readout_enabled[gui_context_index()] = 0;
    gui_slot_release_mp(7);
}
/* localdecomp:end func_L39_005D7670 */
