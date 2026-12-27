#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_00645998 */

typedef struct {
    u8 pad00[0x1A14];
    u8 is_local;
    u8 pad1A15[0x2558 - 0x1A15];
    s32 *net_data;
} P_00645998;

extern struct MpNetworkState mp_network_state_us;

/* Returns 1 when `mp_network_state_us` field 0x170 is set; otherwise, for non-null p returns 1 or tests
 * whether a difference of `mp_network_state_us` values is under 0x97, else 0. */
s32 mp_hero_is_connected_us(P_00645998 *p) {
    s32 r = 0;
    s32 t;

    if (mp_network_state_us.offline != 0) {
        return 1;
    }
    if (p != 0) {
        r = 1;
        if (p->is_local == 0) {
            t = mp_network_state_us.time - mp_network_state_us.last_state[((u8 *)&mp_network_state_us)[*p->net_data + 0x6AD]];
            r = t < 0x97;
        }
    }
    return r;
}
/* localdecomp:end func_L39_00645998 */
