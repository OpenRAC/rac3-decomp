#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_006CC018 */
extern s32 mp_match_settings_ptr;
extern s32 mp_slot_update_channel;
extern void dme_send_app(s32, s32, s32, s32, s32, void *);

struct TeamSkinPlayerData {
    s32 player;
    u8 localIndex;
    u8 flags;
    u8 state;
    u8 pad[0x19];
};

typedef struct TeamSkinConnectionData {
    u8 pad0[4];
    s32 connection;
    u8 pad8[0x168 - 8];
    u8 isHost;
    u8 pad169[0x644 - 0x169];
    s32 destinations[8];
    u8 pad664[8];
} TeamSkinConnectionData;
extern TeamSkinConnectionData mp_network_state;

/* mp_team_skin_flush_updates: (screen) While the picker is open, let the host send queued slot
 * notices to up to seven peers. Clear each destination after sending. */
void mp_team_skin_flush_updates(void *screen)
{
    s32 i;
    struct TeamSkinPlayerData update;

    if (mp_match_settings_ptr != 0) {
        if (mp_network_state.isHost != 0) {
            for (i = 0; i < 7; i++) {
                if (mp_network_state.destinations[i] != -1) {
                    update.state = *(u8 *)(&mp_network_state.destinations[i] + 8);
                    update.player = 0;
                    update.flags = 0;
                    update.localIndex = 0;
                    dme_send_app(0x50, mp_network_state.connection, mp_network_state.destinations[i], mp_slot_update_channel, 0x20, &update);
                    mp_network_state.destinations[i] = -1;
                }
            }
        }
    }
}
/* localdecomp:end func_L39_006CC018 */
