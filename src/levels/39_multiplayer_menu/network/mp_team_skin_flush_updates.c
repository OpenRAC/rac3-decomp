#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "structs/globals_network.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_006CC018 */
extern struct MpMatchSettings *mp_match_settings_ptr;
extern s32 mp_slot_update_channel;
extern void dme_send_app(s32, s32, s32, s32, s32, void *);

struct TeamSkinPlayerData {
    s32 player;
    u8 localIndex;
    u8 flags;
    u8 state;
    u8 pad[0x19];
};

extern struct MpNetworkState mp_network_state;

/*
 * While the picker is open, let the host send queued slot notices to up to seven peers. Clear each
 * destination after sending.
 */
void mp_team_skin_flush_updates(void *screen)
{
    s32 i;
    struct TeamSkinPlayerData update;

    if (mp_match_settings_ptr != 0) {
        if (mp_network_state.host != 0) {
            for (i = 0; i < 7; i++) {
                if (((s32 *)&mp_network_state.request_clients[1])[i] != -1) {
                    update.state = *(u8 *)&(&((s32 *)&mp_network_state.request_clients[1])[i])[8];
                    update.player = 0;
                    update.flags = 0;
                    update.localIndex = 0;
                    dme_send_app(0x50, mp_network_state.connection, ((s32 *)&mp_network_state.request_clients[1])[i], mp_slot_update_channel, 0x20, &update);
                    ((s32 *)&mp_network_state.request_clients[1])[i] = -1;
                }
            }
        }
    }
}
/* localdecomp:end func_L39_006CC018 */
