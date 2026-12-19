/* Near miss of func_0016D4D0 (src/mp_core/16CDD8.c), flags @ee296 @newas -O2 -G0 (the file's
   line): 8 diff (tools/check.py --target mp_core).
   What differs: in the setKey arm the key table pointer gets $v1 (retail $v0), and the id and
   the 0x7FFFFFFF mask swap registers with it (`and $a0, $v0, $a0` against retail's
   `and $a0, $a0, $v1`); the clearKey arm matches. Same 8 with a (u32) cast, the mask first,
   ~0x80000000, the table in a local, braces around the else arm. The key table's entries at
   0x18 and 0x50 and the key callback at 0x88 are local types. */
#include "structs/mp_dme_item.h"

extern u32 func_00151FA8(const char *text);
extern s32 func_00152440(u8 *src, u16 *value);
extern s32 func_0016C5D8(u32);
/* The client key table at D_001A1DE0 (the two entries used here). */
typedef struct {
    u8 pad00[0x18];
    void (*setKey)(u32 id, u32 client, u8 *key);
    u8 pad1C[0x50 - 0x1C];
    void (*clearKey)(u32 id, u32 client);
} ClientKeyApi_16D4D0;

/* A transport connection with its key callback at 0x88. */
typedef struct {
    u8 pad00[0x88];
    void (*onKey)(void *, u32, u32, s32);
} TransportKeyHandlers;

extern ClientKeyApi_16D4D0 *D_001A1DE0;
extern void *func_0011D380(void *, const void *, u32);

s32 func_0016D4D0(TransportConnection *conn, s32 type, u8 *data, u32 size)
{
    u8 key[0x40];
    u16 value;
    u32 client;
    s32 secure = 0;
    u32 address;
    s32 id;
    u32 minimum = 1;

    if (type == 8) {
        secure = 1;
    } else if (type != 9) {
        return 2;
    }
    if (size <= minimum) {
        return 1;
    }
    func_00152440(data, &value);
    client = value;
    data += 2;
    if (secure) {
        if ((s32)(size - 2) != 0x50) {
            return 1;
        }
    } else if ((s32)(size - 2) != 0x10) {
        return 1;
    }
    address = func_00151FA8((const char *)data);
    data += 0x10;
    if (secure) {
        func_0011D380(key, data, sizeof(key));
        if (D_001A1DE0 != 0) {
            D_001A1DE0->setKey(conn->id & 0x7FFFFFFF, client, key);
        }
    } else if (D_001A1DE0 != 0) {
        D_001A1DE0->clearKey(conn->id & 0x7FFFFFFF, client);
    }
    if (((TransportKeyHandlers *)conn)->onKey != 0) {
        id = conn->id;
        ((TransportKeyHandlers *)conn)->onKey(conn->context, client, address, secure);
        if (func_0016C5D8(id) == 0) {
            return 11;
        }
    }
    return 0;
}
