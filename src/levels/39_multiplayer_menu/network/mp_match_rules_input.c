#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/network/mp_match_rules_input.h"

/* localdecomp:start func_L39_006A03B0 */
typedef struct {
    char _p0[0xE0];
    s16 clientIds[8];
    s16 slotStates[8];
} MatchRulesClientIdsData;
typedef struct {
    char _p0[0x8];
    s32 clientId;
    char _p1[0x169 - 0xC];
    u8 hostChanged;
    char _p2[0x2EC - 0x16A];
    s32 leaveFlag;
} MatchRulesClientIdData;
typedef struct {
    char _p0[0x284];
    s32 nextScreen;
} MatchRulesMenuStack;

extern MatchRulesClientIdsData *mp_match_settings_ptr;
extern MatchRulesMenuStack *mp_menu_manager;
extern MatchRulesClientIdData mp_network_state;
extern void mp_match_rules_send_slot_notices(void *);
extern s32 mp_menu_input(void *, s32);

/* mp_match_rules_input: (screen, event) Service slot notices and dismiss on confirmation,
 * removal, a room change or match start. Return 1 for a handled event, 0 otherwise. */
s32 mp_match_rules_input(void *screen, s32 event) {
    s32 i;
    s32 localSlot;

    mp_match_rules_send_slot_notices(screen);
    if (mp_match_settings_ptr != 0) {
        localSlot = -1;
        for (i = 0; i < 8; i++) {
            if (mp_match_settings_ptr->clientIds[i] == mp_network_state.clientId) {
                localSlot = i;
                break;
            }
        }
        if (localSlot < 0) {
            return 0;
        }
        if ((mp_match_settings_ptr != 0 && mp_match_settings_ptr->slotStates[localSlot] == 5) || mp_network_state.hostChanged != 0
            || mp_network_state.leaveFlag != 0 || (mp_match_settings_ptr != 0 && mp_match_settings_ptr->slotStates[0] >= 7)) {
            mp_menu_manager->nextScreen = 0x2C;
            return 1;
        }
    }
    if (event == 7) {
        mp_menu_manager->nextScreen = 0x2C;
        return 1;
    }
    return mp_menu_input(screen, event) != 0;
}
/* localdecomp:end func_L39_006A03B0 */
