#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_006C9528 */
extern struct MpMatchSettings *mp_match_settings_ptr_us;
extern s32 mp_slot_update_channel_us;
extern void dme_send_app_us(s32, s32, s32, s32, s32, void *);

struct S_006CC018 {
    s32 w;
    u8 local_index;
    u8 flags;
    u8 state;
    u8 pad[0x19];
};

extern struct MpNetworkState mp_network_state_us;

/* When a global is set and the session flag is on, sends a 0x20-byte message for each of seven
 * slots in use (with a byte from the slot) via `dme_send_app_us` and marks each slot as -1. */
void mp_team_skin_flush_updates_us(void *object)
{
    s32 i;
    struct S_006CC018 st;

    if (mp_match_settings_ptr_us != 0) {
        if (mp_network_state_us.host != 0) {
            for (i = 0; i < 7; i++) {
                if (((s32 *)&mp_network_state_us.request_clients[1])[i] != -1) {
                    st.state = *(u8 *)&(&((s32 *)&mp_network_state_us.request_clients[1])[i])[8];
                    st.w = 0;
                    st.flags = 0;
                    st.local_index = 0;
                    dme_send_app_us(0x50, mp_network_state_us.connection, ((s32 *)&mp_network_state_us.request_clients[1])[i], mp_slot_update_channel_us, 0x20, &st);
                    ((s32 *)&mp_network_state_us.request_clients[1])[i] = -1;
                }
            }
        }
    }
}
/* localdecomp:end func_L39_006C9528 */
