#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00171B78 */
/* NetObject (structs/mp_dme.h) with the words at 0x30, 0x34 and 0x38 named. Naming them in
   mp_dme.h changes the code gcc 2.96 gives 0014E418 in 14BDB0.c. */
typedef struct {
    u8 pad00[4];
    s32 owner;
    s32 creator;
    u8 pad0c[0x30 - 0x0C];
    u32 lifetime;
    u32 updated;
    void **copies;
} NetObjectTimes_171B78;

extern SessionApi D_001D86A0;
extern DmeRuntime *D_001A1B38;
extern NetObject *func_0016F020(u32);
extern ClientInfo *func_0014A490(DmeConnection *, s32);
extern s32 func_001709A0(s32, s32, s32);
extern void func_00170AE0(s32, s32);

/* For every live object (state 2) this client owns, or created while unowned: an object never
   updated, or past its lifetime, goes to everyone (-1); otherwise it goes to each connected
   client that has no copy yet, then is marked sent. */
void func_00171B78(void) {
    DmeConnection *connection = D_001D86A0.connection;
    NetObjectTimes_171B78 *object;
    NetObjectTimes_171B78 *copy;
    s32 self;
    s32 i;
    s32 client;

    if (connection == 0)
        return;
    self = connection->index;
    if ((u32)self >= 256)
        return;
    for (i = 0; i < D_001D86A0.fielddc; i++) {
        if (D_001D86A0.objectState.states[i] != 2)
            continue;
        object = (NetObjectTimes_171B78 *)func_0016F020(i);
        if (object == 0)
            continue;
        if (self != object->owner && (object->owner != -1 || self != object->creator))
            continue;
        if (object->updated == 0 ||
            (object->lifetime != 0 && object->updated + object->lifetime < D_001A1B38->time)) {
            func_00170AE0(-1, i);
            continue;
        }
        for (client = 0; client < connection->capacity; client++) {
            if (func_0014A490(connection, client) == 0)
                continue;
            copy = (NetObjectTimes_171B78 *)func_0016F020(i);
            if (copy == 0)
                continue;
            if (client == self)
                continue;
            if (copy->copies[client] != 0)
                continue;
            func_00170AE0(client, i);
        }
        func_001709A0(i, 0, 0);
    }
}
/* localdecomp:end func_00171B78 */
