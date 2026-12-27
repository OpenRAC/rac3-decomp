#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/hero/mp_staging_local_player.h"
#include "structs/globals_network.h"
#include "structs/mp_match.h"

/* declared by functions of L39_006C40A8.c, which this file was cut from */
extern struct MpNetworkState mp_network_state;

/* localdecomp:start func_L39_006C45C8 */
extern struct MpMatchSettings *mp_match_settings_ptr;
extern s32 mp_strcmp(u8 *, char *);
typedef struct {
    char _p0[0x110];
    u8 *items[1];
} StagingItemsData;

/*
 * Match the displayed name to an occupied slot and count preceding local players. Return 1 for a
 * local row or 0 with -1 in the output. Tried >=0, >-1, -1<, !(<0), ~x<0, ?:, (<0)^1, != -1
 * (sltu), return types u8/s8/s16/u32/long.
 */
s32 mp_staging_local_player(StagingItemsData *screen, s32 row, s32 *localOut) {
    u8 *name;
    s32 i;

    *localOut = -1;
    name = screen->items[row + 15] + 0x14;
    if (name == 0) {
        return 0;
    }
    if (name[0] != 0) {
        for (i = 0; i < 8; i++) {
            if (mp_match_settings_ptr != 0 && mp_match_settings_ptr->clients[i] != -1) {
                if (mp_match_settings_ptr->clients[i] == ((struct MpNetworkState *)&mp_network_state)->client) {
                    (*localOut)++;
                }
                if (mp_strcmp(name, mp_match_settings_ptr->names[i]) == 0) {
                    if (mp_match_settings_ptr->clients[i] != ((struct MpNetworkState *)&mp_network_state)->client) {
                        *localOut = -1;
                    }
                    return ~*localOut >> 31 != 0;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L39_006C45C8 */
