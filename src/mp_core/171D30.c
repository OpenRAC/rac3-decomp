#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern SessionApi D_001D86A0;
extern SessionApi *D_001A1B70;
extern DmeClient *func_0014F8E8(DmeConnection *connection, s32 client);

/* localdecomp:start func_00171D30 */
s32 func_00171D30(void) {
    DmeConnection *connection = D_001D86A0.connection;
    DmeClient *local;
    DmeClient *client;
    SessionEvent event;
    s32 i = 0;

    if (connection == 0) {
        return 0;
    }
    if (D_001A1B70->count == 0) {
        local = connection->local;
        if (local == 0) {
            return 8;
        }
        if ((u32)(local->state - 4) >= 2) {
            return 0;
        }
        for (i = 0; i < 256; i++) {
            if (i == connection->index) {
                continue;
            }
            client = func_0014F8E8(connection, i);
            if (client == 0) {
                continue;
            }
            if (client->connected != 1) {
                continue;
            }
            if (client->state == 0) {
                return 0;
            }
        }
        D_001A1B70->count = 1;
        if (D_001D86A0.onLeave != 0) {
            event.status = 0;
            event.user = D_001D86A0.leaveUser;
            D_001D86A0.onLeave(&event);
            D_001D86A0.onLeave = 0;
            D_001D86A0.leaveUser = 0;
        }
    }
    return 0;
}
/* localdecomp:end func_00171D30 */
