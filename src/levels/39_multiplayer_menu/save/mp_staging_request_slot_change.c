#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/save/mp_staging_request_slot_change.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"
#include "structs/ui_types.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_006C4308 */
__asm__(".extern D_L39_00240640, 16");


extern void dme_send_app(s32, s32, s32, s32, s32, void *);
extern struct MpNetworkState mp_network_state;
extern s32 mp_slot_update_channel;

/* Save the pending local action and send a state 1 slot update to the host. */
void mp_staging_request_slot_change(struct MpStagingScreen *screen, s32 action, s32 localIndex) {
    StagingPlayerData update;

    screen->action = action;
    update.player = localIndex;
    update.state = 1;
    update.flags = 0;
    update.localIndex = 0;
    dme_send_app(0x50, mp_network_state.connection, mp_network_state.host_client, mp_slot_update_channel, 0x20, &update);
}
/* localdecomp:end func_L39_006C4308 */

/* localdecomp:start func_L39_006C4360 */
__asm__(".extern D_L39_00240640_006C4360, 16");
extern s32 mp_slot_update_channel_006C4360;
__asm__(".extern D_L39_00241640_006C4360, 16");
extern struct MpMatchSettings *mp_match_settings_ptr;
extern struct MpNetworkState mp_network_state_006C4360;
extern s32 mp_staging_row_to_slot(void *, s32);

typedef struct {
    s32 player;
    u8 localIndex;
    u8 flags;
    u8 state;
    u8 pad[0x19];
} StagingPlayerData4;

/* As host, translate the row to the target console's local player index and send state 4. */
void mp_staging_request_team_change(struct MpStagingScreen *screen, s32 row) {
    StagingPlayerData4 update;
    s16 *cursor;
    s16 *target;
    s32 localIndex;
    s32 visibleRow;
    s32 i;
    s32 clientId;
    s32 slot;
    s16 *clientIds;
    if (mp_network_state_006C4360.host == 0) {
        return;
    }
    if (mp_match_settings_ptr == 0) {
        return;
    }
    slot = mp_staging_row_to_slot(screen, row);
    clientIds = mp_match_settings_ptr->clients;
    target = clientIds + slot;
    cursor = clientIds;
    clientId = *target;
    localIndex = -1;
    visibleRow = -1;
    i = 0;
    do {
        if (*cursor == clientId) {
            localIndex++;
        }
        if (*cursor >= 0) {
            visibleRow++;
        }
        if (visibleRow == row) {
            break;
        }
        cursor++;
    } while (++i < 8);
    update.player = localIndex;
    /* State 4 asks the selected local player to change teams. */
    update.state = 4;
    update.flags = 0;
    update.localIndex = 0;
    dme_send_app(0x50, mp_network_state_006C4360.connection, *target, mp_slot_update_channel_006C4360, 0x20, &update);
}
/* localdecomp:end func_L39_006C4360 */
