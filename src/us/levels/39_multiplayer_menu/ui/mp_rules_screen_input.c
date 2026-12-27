#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"
#include "structs/globals_network.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_0068AFE8 */


extern struct MpNetworkState mp_network_state_us;
__asm__(".extern D_L39_002417C0, 16");
extern struct MpMatchSettings *mp_match_settings_ptr_us;
extern u8 *D_001DC1E4_sda;
__asm__(".extern D_L39_00247A74_0068AFE8, 16");
extern u8 *D_L39_00247A74_0068AFE8;
extern s32 mp_menu_input(void *, s32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x284];
    /* 0x284 */ s32 goto_id;
} MpRulesScreenInputSlot;


/* Finds the entry index in `mp_match_settings_ptr_us` matching `mp_network_state_us`.w8; returns 0 when none, otherwise
 * returns `mp_menu_input`(a0, a1) != 0 when allowed, else sets 0x2C at offset 0x284 of a slot and
 * returns 1. */
s32 mp_rules_screen_input_us(void *a0, s32 a1)
{
    s32 idx = -1;
    s32 i;
    MpRulesScreenInputSlot *slot;

    for (i = 0; i < 8; i++) {
        if (mp_match_settings_ptr_us->clients[i] == mp_network_state_us.client) {
            idx = i;
            break;
        }
    }
    if (idx < 0) {
        return 0;
    }
    if ((mp_match_settings_ptr_us == 0 || mp_match_settings_ptr_us->slot_states[idx] != 5) && mp_network_state_us.changed == 0 && mp_network_state_us.leave_flag == 0) {
        if ((mp_match_settings_ptr_us == 0 || mp_match_settings_ptr_us->slot_states[0] < 7) && a1 != 7) {
            return mp_menu_input(a0, a1) != 0;
        }
        slot = D_L39_00247A74_0068AFE8;
    } else {
        slot = D_001DC1E4_sda;
    }
    slot->goto_id = 0x2C;
    return 1;
}
/* localdecomp:end func_L39_0068AFE8 */
