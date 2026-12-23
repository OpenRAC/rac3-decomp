#include "common.h"

/* localdecomp:start func_L39_006C4308 */
__asm__(".extern D_L39_00240640, 16");

typedef struct {
    char pad0[4];
    s32 w4;
    char pad8[0x164];
    s32 w16C;
} S_1A5CD0_006C4308;

typedef struct {
    s32 player;
    u8 localIndex;
    u8 flags;
    u8 state;
    char pad[0x11];
} StagingPlayerData;

extern void func_0014AD08(s32, s32, s32, s32, s32, void *);
extern S_1A5CD0_006C4308 D_001A5CD0;
extern s32 D_L39_00240640;

/* mp_staging_request_slot_change: (screen, action, localIndex) Save the pending local action
 * and send a state 1 slot update to the host. */
void func_L39_006C4308(u8 *screen, s32 action, s32 localIndex) {
    StagingPlayerData update;

    *(s32 *)(screen + 0x2B8) = action;
    update.player = localIndex;
    update.state = 1;
    update.flags = 0;
    update.localIndex = 0;
    func_0014AD08(0x50, D_001A5CD0.w4, D_001A5CD0.w16C, D_L39_00240640, 0x20, &update);
}
/* localdecomp:end func_L39_006C4308 */

/* localdecomp:start func_L39_006C4360 */
__asm__(".extern D_L39_00240640_006C4360, 16");
extern s32 D_L39_00240640_006C4360;
__asm__(".extern D_L39_00241640_006C4360, 16");
extern u8 *D_L39_00241640_006C4360;
typedef struct { u8 player[4]; s32 connection; u8 clientId[0x160]; u8 isHost; } StagingPlayerData3;
extern StagingPlayerData3 D_001A5CD0_006C4360;
extern s32 func_L39_006C46F0(void *, s32);

typedef struct {
    s32 player;
    u8 localIndex;
    u8 flags;
    u8 state;
    u8 pad[0x19];
} StagingPlayerData4;

/* mp_staging_request_team_change: (screen, row) As host, translate the row to the target
 * console's local player index and send state 4. */
void func_L39_006C4360(void *screen, s32 row) {
    StagingPlayerData4 update;
    s16 *cursor;
    s16 *target;
    s32 localIndex;
    s32 visibleRow;
    s32 i;
    s32 clientId;
    s32 slot;
    s16 *clientIds;
    if (D_001A5CD0_006C4360.isHost == 0) {
        return;
    }
    if (D_L39_00241640_006C4360 == 0) {
        return;
    }
    slot = func_L39_006C46F0(screen, row);
    clientIds = (s16 *)(D_L39_00241640_006C4360 + 0xE0);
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
    func_0014AD08(0x50, D_001A5CD0_006C4360.connection, *target, D_L39_00240640_006C4360, 0x20, &update);
}
/* localdecomp:end func_L39_006C4360 */
