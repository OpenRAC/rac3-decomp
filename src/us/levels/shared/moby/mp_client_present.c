#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_0061A800 */

extern struct MpNetworkState mp_network_state_us;

/* Returns 1 when the value is in the global list (`mp_network_state_us`.list, count entries), else 0. */
s32 mp_client_present_us(s32 value) {
    s32 i;
    for (i = 0; i < mp_network_state_us.client_count; i++) {
        if (mp_network_state_us.clients[i] == value) return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_0061A800 */
