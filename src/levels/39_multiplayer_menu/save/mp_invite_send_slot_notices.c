#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "structs/globals_network.h"
#include "structs/mp_match.h"


/* localdecomp:start func_L39_006A5F30 */
typedef struct InviteHeaderData {
    s32 header;
    u8 localIndex;
    u8 flags;
    u8 state;
    u8 payload[0x11];
} InviteHeaderData;


extern struct MpNetworkState mp_network_state;
extern struct MpMatchSettings *mp_match_settings_ptr;
extern s32 mp_slot_update_channel;
extern void dme_send_app(s32, s32, s32, s32, s32, void *);

/* Keep sending queued host slot updates while the invite popup covers staging. */
void mp_invite_send_slot_notices(void) {
    InviteHeaderData update;
    s32 i;

    if (mp_match_settings_ptr != 0) {
        if (mp_network_state.host != 0) {
            for (i = 0; i < 7; i++) {
                s32 *destination = &((s32 *)&mp_network_state.request_clients[1])[i];

                if (*destination != -1) {
                    update.state = *(u8 *)&destination[8];
                    update.header = 0;
                    update.flags = 0;
                    update.localIndex = 0;
                    dme_send_app(0x50, mp_network_state.connection, *destination, mp_slot_update_channel, 0x20, &update);
                    *destination = -1;
                }
            }
        }
    }
}
/* localdecomp:end func_L39_006A5F30 */
