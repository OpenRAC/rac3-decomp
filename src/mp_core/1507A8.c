#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 client;
    u8 pad01[7];
    u16 playerObject;
    u16 objectBase;
    u16 objectCount;
    u16 streamBase;
    u16 streamCount;
    u8 pad12[4];
    char name[14];
} ClientUpdate;

extern SessionApi *D_001A1B70;
extern char *func_001206F4(char *dst, const char *src);
extern ClientInfo *func_0014A4F0(DmeConnection *connection, s32 client);

/* localdecomp:start func_001507A8 */
s32 func_001507A8(void *ptr, s32 index, s32 client, void *payload) {
    DmeConnection *connection = ptr;
    ClientUpdate *message = payload;
    ClientInfo *info = 0;
    s32 target;

    if (!connection) {
        return sizeof(*message);
    }
    if (!connection->local) {
        return sizeof(*message);
    }
    if (connection->local->state == 4 || connection->local->state == 5) {
        target = message->client;
        if ((u32)target >= 256) {
            return sizeof(*message);
        }
        if (D_001A1B70) {
            info = D_001A1B70->getClient(connection, target);
        }
        if (!info) {
            info = func_0014A4F0(connection, target);
            if (!info) {
                return sizeof(*message);
            }
        }
        info->playerObject = message->playerObject;
        info->objectBase = message->objectBase;
        info->objectCount = message->objectCount;
        info->streamBase = message->streamBase;
        info->streamCount = message->streamCount;
        func_001206F4(info->name, message->name);
        if (!info->field00) {
            D_001A1B70->updateClient(connection, target);
        }
    }
    return sizeof(*message);
}
/* localdecomp:end func_001507A8 */
