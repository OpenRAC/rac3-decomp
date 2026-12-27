#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"

extern struct MpNetworkState mp_network_state_us;

/* localdecomp:start func_L39_00669CA8 */

extern struct NetUnits net_units_us[];
extern s32 net_client_is_heir_us(s32);
extern void unit_send_ownership_us(void *);

/* Loops over the 50 entries of `net_units_us` and, for each one marked 1 whose time check passes,
 * copies the mark, stores the time and calls `unit_send_ownership_us` on its object. */
void unit_adopt_orphans_us(void) {
    s32 i;

    for (i = 0; i < 50; i++) {
        u8 f = net_units_us[i].active;
        if (f == 1 && net_client_is_heir_us(net_units_us[i].owner) != 0) {
            net_units_us[i].owned = f;
            net_units_us[i].owner = mp_network_state_us.client;
            unit_send_ownership_us((void *)net_units_us[i].uid);
        }
    }
}
/* localdecomp:end func_L39_00669CA8 */
