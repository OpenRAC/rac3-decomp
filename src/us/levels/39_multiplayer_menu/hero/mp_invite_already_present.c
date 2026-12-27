#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/globals_ui.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_006A4128 */
extern struct MpMatchSettings *mp_match_settings_ptr_us;
extern struct MpNetworkState mp_network_state_us;

/* Returns 1 when any of 8 entries of the global state is active (nonnegative) and either its stored
 * value or a global value equals a1, else 0. */
s32 mp_invite_already_present_us(s32 a0, s32 a1)
{
    s32 i;
    for (i = 0; i < 8; i++) {
        if (mp_match_settings_ptr_us->clients[i] >= 0 && (mp_match_settings_ptr_us->account_ids[i] == a1 || mp_network_state_us.account == a1)) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_006A4128 */
