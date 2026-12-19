#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern DmeConnection *D_001D8788;
extern ClientInfo *func_0014A490(DmeConnection *, s32);
extern NetObject *func_0016F020(u32);
extern s32 func_0014A668(DmeConnection *, s32);

/* localdecomp:start func_00172528 */
s32 func_00172528(s32 playerId) {
    DmeConnection *session = D_001D8788;
    ClientInfo *slot;
    NetObject *player;

    if (!session) {
        return 8;
    }
    slot = func_0014A490(session, session->index);
    if (!slot) {
        return 21;
    }
    player = func_0016F020(playerId);
    if (!player) {
        return 30;
    }
    if (player->owner != session->index) {
        return 8;
    }
    slot->playerObject = playerId;
    func_0014A668(session, -1);
    return 0;
}
/* localdecomp:end func_00172528 */
