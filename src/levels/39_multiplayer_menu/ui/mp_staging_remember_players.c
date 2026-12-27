#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_staging_remember_players.h"
#include "structs/globals_ui.h"
#include "structs/globals_network.h"
#include "structs/ui_types.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_006C4148 */

extern struct MpMatchSettings *mp_match_settings_ptr;
extern struct MpRecentPlayers mp_recent_players[11];
extern struct MpNetworkState mp_network_state;
extern char *mp_strcpy(char *, char *);


/*
 * Record other participants in the eleven recent slots and reuse the oldest entry when necessary.
 */
void mp_staging_remember_players(void *screen) {
    s32 i;
    s32 recentIndex;
    s32 j;

    if (mp_match_settings_ptr == 0) {
        return;
    }
    for (j = 0; j < 11; j++) {
        mp_recent_players[j].unk_04++;
    }
    for (i = 0; i < 8; i++) {
        s16 clientId;
        if (mp_match_settings_ptr->clients[i] == -1) {
            mp_network_state.unk_7D5[i] = 2;
        } else {
            mp_network_state.unk_7D5[i] = 0;
        }
        clientId = mp_match_settings_ptr->clients[i];
        if (clientId != -1 && clientId != mp_network_state.client) {
            s32 *ids = mp_match_settings_ptr->account_ids;
            s32 found = 0;
            s32 oldest = 0;
            s32 replaceIndex = -1;
            for (recentIndex = 0; recentIndex < 11; recentIndex++) {
                if (mp_recent_players[recentIndex].id == *(s32 *)((u8 *)ids + (i << 2))) {
                    mp_recent_players[recentIndex].unk_04 = 1;
                    found = 1;
                }
                if (oldest < mp_recent_players[recentIndex].unk_04) {
                    oldest = mp_recent_players[recentIndex].unk_04;
                    replaceIndex = recentIndex;
                }
                /* Use an empty record before evicting the oldest player. */
                if (mp_recent_players[recentIndex].id < 0) {
                    replaceIndex = recentIndex;
                    break;
                }
            }
            if (!found && replaceIndex >= 0) {
                mp_recent_players[replaceIndex].id = mp_match_settings_ptr->account_ids[i];
                mp_recent_players[replaceIndex].unk_04 = 1;
                mp_strcpy((&mp_recent_players[replaceIndex].name), mp_match_settings_ptr->names[i]);
            }
        }
    }
}
/* localdecomp:end func_L39_006C4148 */
