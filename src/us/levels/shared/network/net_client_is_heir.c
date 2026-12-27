#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_00669BD0 */
typedef struct {
    u8 reserved0[8];
    s32 current;
} NetHeirState;

extern NetHeirState mp_network_state_us;
extern s32 mp_client_present_us(s32);

/* Starting after the given selection, scans the 8 slots cyclically with `mp_client_present_us`; returns
 * 1 when the scan reaches the current slot, else 0 after calling it on the slot where it stopped. */
s32 net_client_is_heir_us(s32 selection) {
    s32 index;
    NetHeirState *state;
    if (mp_client_present_us(selection) != 0) {
        return 0;
    }
    index = selection + 1;
    state = &mp_network_state_us;
    while (index != selection) {
        if (index >= 8) {
            index = 0;
        }
        if (index == state->current) {
            return 1;
        }
        if (mp_client_present_us(index) != 0) {
            break;
        }
        index++;
    }
    mp_client_present_us(index);
    return 0;
}
/* localdecomp:end func_L39_00669BD0 */
