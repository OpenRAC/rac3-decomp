#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_rules_screen_input.h"

/* localdecomp:start func_L39_0068D6D8 */
/*
 * mp_rules_screen_input: Handles one menu event for the rules page (screen 1, vtable
 * `mp_rules_screen_vtable`). It finds the local player's slot in the room's player table (`mp_match_settings_ptr`,
 * eight ids) and returns 0 when there is none. Unless the player's state is 5, the player is
 * signed out or the game has started (slot 0 state 7 or more), or the event is Cross (7), the
 * event goes to mp_menu_input and its result is returned. In the other cases it asks for back
 * (0x2C) and returns 1.
 */
typedef struct {
    u8 pad0[8];
    s32 w8;
    u8 pad1[0x169 - 0xC];
    u8 b169;
    u8 pad2[0x2EC - 0x16A];
    s32 w2EC;
} S_0068D6D8_g;

typedef struct {
    u8 pad[0xE0];
    s16 eE0[8];
    s16 eF0[8];
} S_0068D6D8_p;

extern S_0068D6D8_g mp_network_state;
__asm__(".extern D_L39_00241640, 16");
extern S_0068D6D8_p *mp_match_settings_ptr;
extern u8 *mp_menu_manager_sda;
__asm__(".extern D_L39_00247914, 16");
extern u8 *mp_menu_manager;
extern s32 mp_menu_input(void *, s32);

s32 mp_rules_screen_input(void *menu, s32 event)
{
    s32 slot_index = -1;
    s32 i;
    u8 *manager;

    for (i = 0; i < 8; i++) {
        if (mp_match_settings_ptr->eE0[i] == mp_network_state.w8) {
            slot_index = i;
            break;
        }
    }
    if (slot_index < 0) {
        return 0;
    }
    if ((mp_match_settings_ptr == 0 || mp_match_settings_ptr->eF0[slot_index] != 5) && mp_network_state.b169 == 0 && mp_network_state.w2EC == 0) {
        if ((mp_match_settings_ptr == 0 || mp_match_settings_ptr->eF0[0] < 7) && event != 7) {
            return mp_menu_input(menu, event) != 0;
        }
        manager = mp_menu_manager;
    } else {
        manager = mp_menu_manager_sda;
    }
    *(s32 *)(manager + 0x284) = 0x2C;
    return 1;
}
/* localdecomp:end func_L39_0068D6D8 */
