/* Near miss of func_0016F7D8 (src/mp_core/16F130.c), flags @ee296 @newas -O2 -G0 (the file's
   line): 16 diff (tools/check.py --target mp_core, the draft in place of the INCLUDE_ASM).
   What differs: only the block that copies the request's callbacks into D_001A1B70 and the
   connection's words at 0x450 to 0x45C (retail loads more of the request fields before the
   stores: here `api->leaving` is stored right after its load and the 0x28/0x30/0x38/0x40
   loads come later), and with it &D_001D86A0 in $t1 for retail's $t2. Everything else
   matches: the join loop, the client info setup, the broadcast and the wait.
   What closed the rest: one `client` variable for conn->local and the loop's clients;
   objectBase/objectCount/streamBase/streamCount in that order; the wait inside
   `if (D_001D86A0.onLeave == 0)` with `return count != 0 ? 0 : 7` and the timeout after it
   through a goto; and the request fields' types, which decide which loads gcc may move
   above which stores (the types here are read off retail's order; void * for the user
   pointers, distinct function pointer types for 0x28, 0x30, 0x38, 0x40). Tried: s32 for every
   request word (96), other function pointer types for 0x38-0x44 (20-26), s32 or u8 * for
   0x3C/0x454 (24, 17). Needs ObjectTime/D_001A1B38 not at all; uses D_001D86A0 (SessionApi)
   and func_0014CE08 as 16F130.c declares them. */
#include "common.h"
#include "structs/mp_dme_item.h"
#include "structs/mp_dme.h"
#include "structs/mp_dme_transport.h"

extern SessionApi D_001D86A0;
extern s32 func_0014CE08(DmeConnection *, s32, s32, s32, void *);
typedef struct HostEvent_16F7D8 HostEvent_16F7D8;
typedef void (*SessionFn_16F7D8)(s32);
typedef void (*SessionDataFn_16F7D8)(void *, s32);

/* What func_0016F770 passes to func_0016F7D8: the session to join and its callbacks. */
typedef struct {
    void *data;
    DmeConnection *connection;
    char name[12];
    u32 objectCount;
    u32 streamCount;
    s32 leaving;
    void (*onLeave)(SessionEvent *);
    void *leaveUser;
    void (*onClientLeave)(void *event);
    void *clientLeaveUser;
    void (*onHostChange)(HostEvent_16F7D8 *event);
    void *hostUser;
    SessionDataFn_16F7D8 field38;
    void *field3C;
    SessionFn_16F7D8 field40;
    void *field44;
} SessionJoinRequest;

/* A DmeConnection with the four session words that follow it. */
typedef struct {
    DmeConnection base;
    SessionDataFn_16F7D8 field450;
    void *field454;
    SessionFn_16F7D8 field458;
    void *field45C;
} SessionConnection;

extern SessionApi *D_001A1B70;
extern ClientInfo *func_0014A4F0(DmeConnection *connection, s32 client);
extern DmeClient *func_0014F8E8(DmeConnection *connection, s32 client);
extern s32 func_00171D18(DmeConnection *connection, u32 client);
extern void func_00172020(DmeConnection *context, s32 key);
extern s32 func_0014EAD0(DmeConnection *connection, s32 value);
extern u32 func_0014C690(void);
extern s32 func_0014F0A8(void);
extern void func_0014BDB0(DmeConnection *connection, s32 target);
extern s32 func_00171EE8(DmeConnection *connection);
extern char *func_00120D28(char *, const char *, u32);
extern s32 func_0014FEF8(s32 client);

s32 func_0016F7D8(ObjectRequest *request) {
    SessionJoinRequest *req = (SessionJoinRequest *)request;
    SessionConnection *conn;
    ClientInfo *info;
    DmeClient *client;
    s32 self;
    s32 i;
    s32 sent;
    s32 result;
    u32 deadline;
    u8 message[4];

    if (req == 0) {
        return 0x17;
    }
    if (req->data == 0) {
        return 0x26;
    }
    conn = (SessionConnection *)req->connection;
    if (conn == 0) {
        return 0x17;
    }
    if (req->objectCount > 0x1000) {
        return 0x17;
    }
    if (req->streamCount > 0x800) {
        return 0x17;
    }
    if (D_001D86A0.connection != 0) {
        return 0x10;
    }
    if (conn->base.state == 4) {
        return 0xF;
    }
    if (conn->base.active != 1) {
        return 0x17;
    }
    D_001D86A0.leaveUser = req->leaveUser;
    D_001A1B70->lastPing = 0;
    D_001A1B70->clientLeaveUser = req->clientLeaveUser;
    D_001A1B70->fielddc = 0;
    D_001A1B70->hostUser = req->hostUser;
    conn->field454 = req->field3C;
    conn->field458 = req->field40;
    conn->field45C = req->field44;
    D_001A1B70->onClientLeave = req->onClientLeave;
    D_001A1B70->onHostChange = (void (*)(void *))req->onHostChange;
    conn->field450 = req->field38;
    D_001A1B70->leaving = req->leaving;
    D_001A1B70->connection = &conn->base;
    D_001D86A0.onLeave = req->onLeave;
    info = func_0014A4F0(&conn->base, conn->base.index);
    if (info == 0) {
        return 0x16;
    }
    self = conn->base.index;
    if (self == 0x100) {
        return 8;
    }
    client = conn->base.local;
    if (client == 0) {
        return 0x17;
    }
    client->state = 3;
    for (i = 0; i < conn->base.capacity; i++) {
        client = func_0014F8E8(&conn->base, i);
        if (client != 0 && client->connected != 0 && i != self) {
            client->state = 0;
        }
    }
    info->objectBase = 0x1000;
    info->objectCount = (u16)req->objectCount;
    info->streamBase = 0x800;
    info->streamCount = (u16)req->streamCount;
    func_00120D28(info->name, req->name, 11);
    info->name[11] = 0;
    client = conn->base.local;
    if (client == 0) {
        return 0x17;
    }
    client->field0c = req->objectCount;
    client->field10 = req->streamCount;
    message[0] = 3;
    message[1] = func_0014FEF8(conn->base.index);
    message[2] = req->objectCount;
    message[3] = req->streamCount;
    sent = 0;
    for (i = 0; i < conn->base.capacity; i++) {
        client = func_0014F8E8(&conn->base, i);
        if (client != 0 && client->connected != 0 && i != self) {
            func_0014CE08(&conn->base, i, 0x15, 4, message);
            sent++;
        }
    }
    client = conn->base.local;
    if (client == 0) {
        return 0x17;
    }
    if ((sent | conn->base.pending) == 0) {
        client->state = 5;
        client->joinOrder = 1;
        result = func_00171D18(&conn->base, self);
        if (result != 0) {
            return result;
        }
        info->objectBase = 0;
        info->streamBase = 0;
        D_001A1B70->running = 1;
        func_00172020(&conn->base, self);
        func_0014EAD0(&conn->base, 1);
    }
    if (D_001D86A0.onLeave == 0) {
        deadline = func_0014C690() + 30000;
        while (D_001A1B70->count == 0) {
            func_0014F0A8();
            if (func_0014C690() > deadline) {
                goto timeout;
            }
        }
        return D_001A1B70->count != 0 ? 0 : 7;
    }
    return 0;
timeout:
    client->state = 2;
    func_0014BDB0(&conn->base, -1);
    func_00171EE8(&conn->base);
    return 0xE;
}
