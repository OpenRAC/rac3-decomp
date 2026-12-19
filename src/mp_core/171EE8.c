#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00171EE8 */
/* Words 0xF8..0x10C of the session interface. mp_dme.h keeps 0xF8 and 0xFC as padding: naming them
 * there changes how ee-gcc 2.96 compiles 14BDB0.c. */
typedef struct {
    u8 pad00[0xF8];
    void *fieldf8;
    void *fieldfc;
    void *onHostChange;
    void *hostUser;
    s32 running;
    s32 count;
} SessionTail_171EE8;
/* The connection is the first member of an owner session (173558.c's RequestSession). */
typedef struct {
    DmeConnection connection;
    void (*onOwnerChange)(void *event);
    void *ownerContext;
    s32 (*onOwnerRequest)(void *request);
    void *requestContext;
} OwnerSession_171EE8;
extern SessionTail_171EE8 *D_001A1B70;
extern SessionApi D_001D86A0;
extern s32 func_0014EAD0(DmeConnection *connection, s32 value);
extern s32 func_0014FEF8(s32 client);
extern s32 func_0014CE08(DmeConnection *connection, s32 target, s32 id, s32 size, void *data);
extern s32 func_00171E40(void);
extern s32 func_0016F700(void);
extern void func_0014A578(DmeConnection *connection);
extern void func_0014BDB0(DmeConnection *connection, s32 target);
extern DmeConnection *func_0014F738(u32 slot);
extern s32 func_00171D18(DmeConnection *connection, u32 client);

/* Leaves the session: tells the others (message 0x12), drops the objects, resets the local client to
 * state 2 and the host of every open connection, then clears the session callbacks. */
s32 func_00171EE8(DmeConnection *connection) {
    u8 message;
    DmeClient *local;
    DmeConnection *other;
    s32 i;

    if (connection == 0) {
        return 23;
    }
    func_0014EAD0(connection, 0);
    message = func_0014FEF8(connection->index);
    func_0014CE08(connection, -1, 0x12, 1, &message);
    func_00171E40();
    func_0016F700();
    func_0014A578(connection);
    D_001D86A0.connection = 0;
    D_001A1B70->running = 0;
    D_001A1B70->count = 0;
    local = connection->local;
    if (local == 0) {
        return 23;
    }
    local->state = 2;
    local->field0c = 0;
    local->field10 = 0;
    func_0014BDB0(connection, -1);
    for (i = 0; i < 4; i++) {
        other = func_0014F738(i);
        if (other != 0) {
            func_00171D18(other, 256);
            ((OwnerSession_171EE8 *)connection)->onOwnerChange = 0;
            ((OwnerSession_171EE8 *)connection)->ownerContext = 0;
            ((OwnerSession_171EE8 *)connection)->onOwnerRequest = 0;
            ((OwnerSession_171EE8 *)connection)->requestContext = 0;
        }
    }
    D_001D86A0.fielddc = 0;
    D_001D86A0.onLeave = 0;
    D_001D86A0.leaveUser = 0;
    D_001A1B70->fieldf8 = 0;
    D_001A1B70->fieldfc = 0;
    D_001A1B70->onHostChange = 0;
    D_001A1B70->hostUser = 0;
    return 0;
}
/* localdecomp:end func_00171EE8 */
