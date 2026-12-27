#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_006C1630 */

extern struct MpMatchSettings *mp_match_settings_ptr_us;
extern struct MpRecentPlayers mp_recent_players_us_l39[11];
typedef struct {
    u8 pad0[8];
    s32 unk_08;
    u8 pad[0x7C9];
    u8 unk_7D5[8];
} StagingClientIdData;
extern StagingClientIdData D_001A5E50_006C1630;
extern char *mp_strcpy_us(char *, char *);


/* Ages the 11 recent entries of `mp_recent_players_us_l39` and updates the per-slot flags for 8 players from
 * the ids in `mp_match_settings_ptr_us`, recording new ids in the table with replacement of the oldest. */
void mp_staging_remember_players_us(void *obj) {
    s32 i;
    s32 k;
    s32 j;

    if (mp_match_settings_ptr_us == 0) {
        return;
    }
    for (j = 0; j < 11; j++) {
        mp_recent_players_us_l39[j].unk_04++;
    }
    for (i = 0; i < 8; i++) {
        s16 v;
        if (mp_match_settings_ptr_us->clients[i] == -1) {
            D_001A5E50_006C1630.unk_7D5[i] = 2;
        } else {
            D_001A5E50_006C1630.unk_7D5[i] = 0;
        }
        v = mp_match_settings_ptr_us->clients[i];
        if (v != -1 && v != D_001A5E50_006C1630.unk_08) {
            s32 *ids = mp_match_settings_ptr_us->account_ids;
            s32 found = 0;
            s32 best = 0;
            s32 bi = -1;
            for (k = 0; k < 11; k++) {
                if (mp_recent_players_us_l39[k].id == *(s32 *)((u8 *)ids + (i << 2))) {
                    mp_recent_players_us_l39[k].unk_04 = 1;
                    found = 1;
                }
                if (best < mp_recent_players_us_l39[k].unk_04) {
                    best = mp_recent_players_us_l39[k].unk_04;
                    bi = k;
                }
                if (mp_recent_players_us_l39[k].id < 0) {
                    bi = k;
                    break;
                }
            }
            if (!found && bi >= 0) {
                mp_recent_players_us_l39[bi].id = mp_match_settings_ptr_us->account_ids[i];
                mp_recent_players_us_l39[bi].unk_04 = 1;
                mp_strcpy_us((&mp_recent_players_us_l39[bi].name), mp_match_settings_ptr_us->names[i]);
            }
        }
    }
}
/* localdecomp:end func_L39_006C1630 */
