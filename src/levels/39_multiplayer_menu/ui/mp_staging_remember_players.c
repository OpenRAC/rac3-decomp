#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_staging_remember_players.h"

/* localdecomp:start func_L39_006C4148 */
typedef struct {
    s32 accountId;
    s32 age;
    char name[0x20];
} StagingRecentPlayer;

extern u8 *mp_match_settings_ptr;
extern StagingRecentPlayer mp_recent_players[11];
typedef struct {
    u8 pad0[8];
    s32 clientId;
    u8 pad[0x7C9];
    u8 slotFlags[8];
} StagingClientIdData;
extern StagingClientIdData mp_network_state;
extern char *mp_strcpy(char *, char *);

/* mp_staging_remember_players: (screen) Record other participants in the eleven recent slots
 * and reuse the oldest entry when necessary. */
void mp_staging_remember_players(void *screen) {
    s32 i;
    s32 recentIndex;
    s32 j;

    if (mp_match_settings_ptr == 0) {
        return;
    }
    for (j = 0; j < 11; j++) {
        mp_recent_players[j].age++;
    }
    for (i = 0; i < 8; i++) {
        s16 clientId;
        if (*(s16 *)(mp_match_settings_ptr + (i << 1) + 0xE0) == -1) {
            mp_network_state.slotFlags[i] = 2;
        } else {
            mp_network_state.slotFlags[i] = 0;
        }
        clientId = *(s16 *)(mp_match_settings_ptr + (i << 1) + 0xE0);
        if (clientId != -1 && clientId != mp_network_state.clientId) {
            s32 *ids = (s32 *)(mp_match_settings_ptr + 0x150);
            s32 found = 0;
            s32 oldest = 0;
            s32 replaceIndex = -1;
            for (recentIndex = 0; recentIndex < 11; recentIndex++) {
                if (mp_recent_players[recentIndex].accountId == *(s32 *)((u8 *)ids + (i << 2))) {
                    mp_recent_players[recentIndex].age = 1;
                    found = 1;
                }
                if (oldest < mp_recent_players[recentIndex].age) {
                    oldest = mp_recent_players[recentIndex].age;
                    replaceIndex = recentIndex;
                }
                /* Use an empty record before evicting the oldest player. */
                if (mp_recent_players[recentIndex].accountId < 0) {
                    replaceIndex = recentIndex;
                    break;
                }
            }
            if (!found && replaceIndex >= 0) {
                mp_recent_players[replaceIndex].accountId = *(s32 *)(mp_match_settings_ptr + (i << 2) + 0x150);
                mp_recent_players[replaceIndex].age = 1;
                mp_strcpy(mp_recent_players[replaceIndex].name, (char *)(mp_match_settings_ptr + i * 16));
            }
        }
    }
}
/* localdecomp:end func_L39_006C4148 */
