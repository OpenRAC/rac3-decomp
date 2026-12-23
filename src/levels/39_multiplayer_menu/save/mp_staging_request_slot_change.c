#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/save/mp_staging_request_slot_change.h"

/* localdecomp:start func_L39_006C4308 */
__asm__(".extern D_L39_00240640, 16");

typedef struct {
    char pad0[4];
    s32 w4;
    char pad8[0x164];
    s32 w16C;
} MpSlotRequestNetState;

typedef struct {
    s32 player;
    u8 localIndex;
    u8 flags;
    u8 state;
    char pad[0x11];
} StagingPlayerData;

extern void dme_send_app(s32, s32, s32, s32, s32, void *);
extern MpSlotRequestNetState mp_network_state;
extern s32 mp_slot_update_channel;

/* mp_staging_request_slot_change: (screen, action, localIndex) Save the pending local action
 * and send a state 1 slot update to the host. */
void mp_staging_request_slot_change(u8 *screen, s32 action, s32 localIndex) {
    StagingPlayerData update;

    *(s32 *)(screen + 0x2B8) = action;
    update.player = localIndex;
    update.state = 1;
    update.flags = 0;
    update.localIndex = 0;
    dme_send_app(0x50, mp_network_state.w4, mp_network_state.w16C, mp_slot_update_channel, 0x20, &update);
}
/* localdecomp:end func_L39_006C4308 */

/* localdecomp:start func_L39_006C4360 */
__asm__(".extern D_L39_00240640_006C4360, 16");
extern s32 mp_slot_update_channel_006C4360;
__asm__(".extern D_L39_00241640_006C4360, 16");
extern u8 *mp_match_settings_ptr;
typedef struct { u8 player[4]; s32 connection; u8 clientId[0x160]; u8 isHost; } StagingPlayerData3;
extern StagingPlayerData3 mp_network_state_006C4360;
extern s32 mp_staging_row_to_slot(void *, s32);

typedef struct {
    s32 player;
    u8 localIndex;
    u8 flags;
    u8 state;
    u8 pad[0x19];
} StagingPlayerData4;

/* mp_staging_request_team_change: (screen, row) As host, translate the row to the target
 * console's local player index and send state 4. */
void mp_staging_request_team_change(void *screen, s32 row) {
    StagingPlayerData4 update;
    s16 *cursor;
    s16 *target;
    s32 localIndex;
    s32 visibleRow;
    s32 i;
    s32 clientId;
    s32 slot;
    s16 *clientIds;
    if (mp_network_state_006C4360.isHost == 0) {
        return;
    }
    if (mp_match_settings_ptr == 0) {
        return;
    }
    slot = mp_staging_row_to_slot(screen, row);
    clientIds = (s16 *)(mp_match_settings_ptr + 0xE0);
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
