#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/network/mp_match_rules_input.h"
#include "structs/globals_ui.h"
#include "structs/globals_network.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_006A03B0 */

extern struct MpMatchSettings *mp_match_settings_ptr;
extern struct MpMenuManager *mp_menu_manager;
extern struct MpNetworkState mp_network_state;
extern void mp_match_rules_send_slot_notices(void *);
extern s32 mp_menu_input(void *, s32);

/*
 * Service slot notices and dismiss on confirmation, removal, a room change or match start. Return
 * 1 for a handled event, 0 otherwise.
 */
s32 mp_match_rules_input(void *screen, s32 event) {
    s32 i;
    s32 localSlot;

    mp_match_rules_send_slot_notices(screen);
    if (mp_match_settings_ptr != 0) {
        localSlot = -1;
        for (i = 0; i < 8; i++) {
            if (mp_match_settings_ptr->clients[i] == mp_network_state.client) {
                localSlot = i;
                break;
            }
        }
        if (localSlot < 0) {
            return 0;
        }
        if ((mp_match_settings_ptr != 0 && mp_match_settings_ptr->slot_states[localSlot] == 5) || mp_network_state.changed != 0
            || mp_network_state.leave_flag != 0 || (mp_match_settings_ptr != 0 && mp_match_settings_ptr->slot_states[0] >= 7)) {
            mp_menu_manager->goto_id = 0x2C;
            return 1;
        }
    }
    if (event == 7) {
        mp_menu_manager->goto_id = 0x2C;
        return 1;
    }
    return mp_menu_input(screen, event) != 0;
}
/* localdecomp:end func_L39_006A03B0 */
