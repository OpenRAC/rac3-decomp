#include "common.h"
#include "version.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"
#include "structs/hero.h"
#include "structs/globals_network.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_0069DBA0 */
extern struct MpMatchSettings *D_001D5F30_sda_0069DBA0;
KOREA_ONLY(KOREA_ONLY(__asm__(".extern D_001DC1E4_sda, 4");))
extern struct MpMenuManager *D_001DC1E4_sda;
extern struct MpNetworkState mp_network_state_us;
extern void mp_match_rules_send_slot_notices_us(void *);
extern s32 mp_menu_input(void *, s32);

/* Returns 1 when the entry is accepted: checks D_001D5F30 against `mp_network_state_us`.w8 and sets D_001DC1E4
 * field 0x284 to 0x2C in some cases, or else returns whether `mp_menu_input` succeeds. */
s32 mp_match_rules_input_us(void *a0, s32 a1) {
    s32 i;
    s32 idx;

    mp_match_rules_send_slot_notices_us(a0);
    if (D_001D5F30_sda_0069DBA0 != 0) {
        idx = -1;
        for (i = 0; i < 8; i++) {
            if (D_001D5F30_sda_0069DBA0->clients[i] == mp_network_state_us.client) {
                idx = i;
                break;
            }
        }
        if (idx < 0) {
            return 0;
        }
        if ((D_001D5F30_sda_0069DBA0 != 0 && D_001D5F30_sda_0069DBA0->slot_states[idx] == 5) || mp_network_state_us.changed != 0
            || mp_network_state_us.leave_flag != 0 || (D_001D5F30_sda_0069DBA0 != 0 && D_001D5F30_sda_0069DBA0->slot_states[0] >= 7)) {
            D_001DC1E4_sda->goto_id = 0x2C;
            return 1;
        }
    }
    if (a1 == 7 KOREA_ONLY(|| a1 == 6)) {
        D_001DC1E4_sda->goto_id = 0x2C;
        return 1;
    }
    return mp_menu_input(a0, a1) != 0;
}
/* localdecomp:end func_L39_0069DBA0 */
