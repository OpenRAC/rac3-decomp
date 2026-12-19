#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 index;
    u8 pad01[7];
    u16 playerObject;
    u16 objectBase;
    u16 objectCount;
    u16 streamBase;
    u16 streamCount;
    u8 pad12[4];
    char name[12];
    u8 pad22[2];
} ClientRecord;

extern ClientInfo **D_001CCD20;
extern SessionApi *D_001A1B70;
extern const char D_001B6C48[];

extern void func_0014C228(void *slot);
extern DmeConnection *func_0014F738(u32 index);
extern s32 func_0014FEF8(s32 client);
extern char *func_00120D28(char *dst, const char *src, u32 size);
extern s32 func_0014CE08(DmeConnection *connection, s32 target, s32 id, s32 size, void *payload);
extern s32 func_00120048(char *dst, const char *format, ...);

/* localdecomp:start func_0014A540 */
void func_0014A540(DmeConnection *connection, s32 index) {
    if ((u32)index >= 256) {
        return;
    }
    if (connection) {
        func_0014C228(&D_001CCD20[index]);
    }
}
/* localdecomp:end func_0014A540 */

/* localdecomp:start func_0014A578 */
void func_0014A578(DmeConnection *connection) {
    s32 i;

    if (connection && D_001CCD20) {
        for (i = 0; i < 256; i++) {
            func_0014A540(connection, i);
        }
    }
    if (D_001A1B70) {
        D_001A1B70->count = 0;
    }
}
/* localdecomp:end func_0014A578 */

/* localdecomp:start func_0014A5E8 */
void func_0014A5E8(void) {
    u32 i;

    if (D_001CCD20) {
        for (i = 0; i < 4; i++) {
            func_0014A578(func_0014F738(i));
        }
    }
    if (D_001A1B70) {
        D_001A1B70->count = 0;
    }
}
/* localdecomp:end func_0014A5E8 */

/* localdecomp:start func_0014A648 */
void func_0014A648(void) {
    func_0014C228(&D_001CCD20);
}
/* localdecomp:end func_0014A648 */

/* localdecomp:start func_0014A668 */
s32 func_0014A668(DmeConnection *connection, s32 target) {
    ClientRecord record;
    ClientInfo *info = 0;
    DmeClient *session;

    if (target < -1 || target > 255) {
        return 23;
    }
    if (!connection) {
        return 8;
    }
    session = connection->local;
    if (!session) {
        return 8;
    }
    if (D_001A1B70) {
        info = D_001A1B70->getClient(connection, connection->index);
    }
    if (!info || !D_001A1B70) {
        return 21;
    }

    /* The client record is sent only once the session has joined. */
    if (session->state == 4 || session->state == 5) {
        record.index = func_0014FEF8(connection->index);
        record.playerObject = info->playerObject;
        record.objectBase = info->objectBase;
        record.objectCount = info->objectCount;
        record.streamBase = info->streamBase;
        record.streamCount = info->streamCount;
        func_00120D28(record.name, info->name, sizeof(record.name));
        func_0014CE08(D_001A1B70->connection, target, 15, sizeof(record), &record);
        return 0;
    }
    return 21;
}
/* localdecomp:end func_0014A668 */
TEXT_FILL(1);

/* localdecomp:start func_0014A788 */
s32 func_0014A788(char *version) {
    if (!version) {
        return 23;
    }
    func_00120048(version, D_001B6C48, 2, 7, 10);
    return 0;
}
/* localdecomp:end func_0014A788 */

LINKER_REMNANT("asm/mp_core/remnants", func_0014A7C0);
