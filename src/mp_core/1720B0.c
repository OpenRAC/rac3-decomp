#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    s32 status;
    DmeConnection *connection;
    s32 client;
    void *user;
} ClientEvent_1720B0;

typedef struct {
    u8 pad00[0xF8];
    void (*onClient)(ClientEvent_1720B0 *event);
    void *clientUser;
} Session_1720B0;

extern DmeRuntime *D_001A1B38;
extern Session_1720B0 *D_001A1B70;
extern ClientInfo *func_0014A490(DmeConnection *connection, s32 client);
extern ClientInfo *func_0014A4F0(DmeConnection *connection, s32 client);
extern DmeClient *func_0014F8E8(DmeConnection *connection, s32 client);
extern void func_00172178(ClientInfo *);
extern s32 func_0014A668(DmeConnection *connection, s32 target);

/* localdecomp:start func_001720B0 */
void func_001720B0(DmeConnection *connection, u32 client) {
    ClientInfo *info;
    ClientEvent_1720B0 event;

    if (client >= 0x100) {
        return;
    }
    if (connection == 0) {
        return;
    }
    info = func_0014A490(connection, client);
    if (info == 0) {
        info = func_0014A4F0(connection, client);
    }
    if (func_0014F8E8(connection, client) == 0) {
        return;
    }
    info->field00 = D_001A1B38->time;
    func_00172178(info);
    if (D_001A1B70->onClient != 0) {
        event.status = 0;
        event.connection = connection;
        event.client = client;
        event.user = D_001A1B70->clientUser;
        D_001A1B70->onClient(&event);
    }
    func_0014A668(connection, client);
}
/* localdecomp:end func_001720B0 */
