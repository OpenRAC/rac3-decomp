#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_rules_screen_input.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_ui.h"
#include "structs/globals_network.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_0068D6D8 */


extern struct MpNetworkState mp_network_state;
__asm__(".extern D_L39_00241640, 16");
extern struct MpMatchSettings *mp_match_settings_ptr;
extern u8 *mp_menu_manager_sda;
__asm__(".extern D_L39_00247914, 16");
extern u8 *mp_menu_manager;
extern s32 mp_menu_input(void *, s32);

/*
 * Input of the rules screen for the player's own place in the match. Returns 1 if used. It finds
 * the local player's slot in the room's player table (`mp_match_settings_ptr`, eight ids) and
 * returns 0 when there is none.
 */
s32 mp_rules_screen_input(void *menu, s32 event)
{
    s32 slot_index = -1;
    s32 i;
    struct MpMenuManager *manager;

    for (i = 0; i < 8; i++) {
        if (mp_match_settings_ptr->clients[i] == mp_network_state.client) {
            slot_index = i;
            break;
        }
    }
    if (slot_index < 0) {
        return 0;
    }
    if ((mp_match_settings_ptr == 0 || mp_match_settings_ptr->slot_states[slot_index] != 5) && mp_network_state.changed == 0 && mp_network_state.leave_flag == 0) {
        if ((mp_match_settings_ptr == 0 || mp_match_settings_ptr->slot_states[0] < 7) && event != 7) {
            return mp_menu_input(menu, event) != 0;
        }
        manager = mp_menu_manager;
    } else {
        manager = mp_menu_manager_sda;
    }
    manager->goto_id = 0x2C;
    return 1;
}
/* localdecomp:end func_L39_0068D6D8 */
