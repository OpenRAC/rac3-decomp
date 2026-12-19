#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00151438(void);
extern void func_00150FF0(void);
/* --- end of declarations from other files --- */

typedef struct {
    u32 time;
    u16 objectBase;
    u16 streamBase;
} StartMessage;

typedef struct {
    u32 time;
    u8 id;
    s8 request;
    u8 pad06[2];
} PingMessage;

typedef void (*PingCallback)(s32, char *, u32, u32, DmeConnection *, s32);

typedef void (*ExternalPingCallback)(s32, char *, u32);

typedef struct {
    u32 address;
    s32 port;
    s32 internal;
    PingCallback callback;
    u32 sent;
    DmeConnection *connection;
    s32 client;
} PingSlot;

typedef struct {
    u8 kind;
    u8 id;
    u16 length;
    u16 count;
    u16 index;
    u8 tag;
    u8 pad09[3];
    u32 total;
    u32 offset;
} Fragment;

typedef struct {
    s32 state;
    u32 count;
    u32 total;
    u32 received;
    DmeConnection *connection;
    s32 client;
    u32 tag;
    u8 kind;
    u8 id;
    u8 pad1e[2];
    u32 time;
    u8 *present;
    u8 *data;
} Assembly;

typedef struct {
    u8 state;
    u8 client;
    u8 field02;
    u8 field03;
    u16 status;
    u8 pad06[2];
    s32 joinOrder;
    s32 field0c;
} ClientStatus;

typedef struct {
    u8 state;
    u8 client;
    u8 first;
    u8 second;
} ClientReply;

extern DmeRuntime *D_001A1B38;
extern SessionApi *D_001A1B70;
extern PingSlot D_001EA598[127];
extern Assembly D_001CF5F0[256];
extern void *func_0011D534(void *dst, s32 fill, u32 size);
extern void *func_0011D380(void *dst, const void *src, u32 size);
extern void func_00152028(char *dst, u32 addr);
extern s32 func_00153250(u32 *time);
extern s32 func_00151550(u32 id, u32 kind, ReceiveHandler handler);
extern s32 func_001531C8(u32 kind, u32 id, ReceiveHandler *out);
extern DmeClient *func_0014F8E8(DmeConnection *connection, s32 client);
extern s32 func_0014FEF8(s32 client);
extern s32 func_0014A668(DmeConnection *connection, s32 target);
extern s32 func_0014B500(void *connection, s32 index, s32 client, void *payload);
extern s32 func_0014B998(void *connection, s32 index, s32 client, void *payload);
extern void func_0014BDB0(DmeConnection *connection, s32 target);
extern void func_0014C1D8(u32 time);
extern void *func_0014C1E8(u32 size);
extern void func_0014C228(void *slot);
extern s32 func_0014C340(char *dst, const u8 *address);
extern u32 func_0014C690(void);
extern u32 func_0014C6B0(void);
extern s32 func_0014CB98(s8 kind, DmeConnection *connection, s32 target, s32 group, s32 id, s32 size, void *data);
extern s32 func_0014CE08(DmeConnection *connection, s32 target, s32 id, s32 size, void *data);
extern s32 func_0014EAD0(DmeConnection *connection, s32 value);
extern s32 func_00150650(void *connection, s32 index, s32 client, void *payload);
extern s32 func_00150738(DmeConnection *connection, s32 index, s32 client, char *name);
extern s32 func_00150770(void *connection, s32 index, s32 client);
extern s32 func_001507A8(void *connection, s32 index, s32 client, void *payload);
extern s32 func_001508C0(void);
extern s32 func_001508C8(void);
extern Assembly *func_001511F0(DmeConnection *connection, s32 client, Fragment *fragment);

/* localdecomp:start func_001508D0 */
s32 func_001508D0(void *ptr, s32 index, s32 client, void *payload) {
    DmeConnection *connection = ptr;
    StartMessage *message = payload;
    ClientInfo *info;
    SessionEvent event;
    s32 local;

    if (!connection) {
        return -1;
    }
    if ((u32)client >= 256) {
        return -1;
    }
    if (D_001A1B70 && D_001A1B70->running) {
        return sizeof(*message);
    }
    local = connection->index;
    if (local == 256) {
        return -1;
    }
    info = D_001A1B70 ? D_001A1B70->getClient(connection, local) : 0;
    if (!info) {
        return -1;
    }
    if (D_001A1B70 && D_001A1B70->leaving == 1) {
        D_001A1B70->leave(connection);
        if (D_001A1B70->onLeave) {
            event.status = 7;
            event.user = D_001A1B70->leaveUser;
            D_001A1B70->onLeave(&event);
            D_001A1B70->onLeave = 0;
            D_001A1B70->leaveUser = 0;
        }
    } else {
        if (!connection->local) {
            return -1;
        }
        connection->local->state = 4;
        func_0014BDB0(connection, -1);
        if (D_001A1B70) {
            D_001A1B70->setClient(connection, client);
        }
        if (D_001A1B70) {
            D_001A1B70->running = 1;
        }
        func_0014C1D8(message->time);
        info->field00 = D_001A1B38->time;
        info->objectBase = message->objectBase;
        info->streamBase = message->streamBase;
        func_0014A668(connection, -1);
        if (D_001A1B70) {
            D_001A1B70->activateClient(connection, local);
        }
        func_0014EAD0(connection, 1);
    }
    return sizeof(*message);
}
/* localdecomp:end func_001508D0 */

/* localdecomp:start func_00150AA0 */
s32 func_00150AA0(void *ptr, s32 index, s32 client, void *payload) {
    DmeConnection *connection = ptr;
    PingMessage *message = payload;
    PingMessage reply;
    DmeClient *peer;
    char address[16];
    PingCallback callback;
    u32 elapsed;

    if (message->request) {
        if (!connection || client == 256) {
            return sizeof(*message);
        }
        peer = func_0014F8E8(connection, client);
        if (!peer) {
            return sizeof(*message);
        }
        if (peer->connected) {
            reply.time = func_0014C6B0();
            reply.id = message->id;
            reply.request = 0;
            func_0014CB98(-128, connection, client, 0, 1, sizeof(reply), &reply);
        }
    } else {
        func_0014C690();
        callback = D_001EA598[message->id].callback;
        if (callback) {
            elapsed = func_0014C690() - D_001EA598[message->id].sent;
            func_0014C340(address, (u8 *)&D_001EA598[message->id].address);
            D_001A1B38->address = D_001EA598[message->id].address;
            D_001A1B38->peerPort = D_001EA598[message->id].port;
            if (D_001EA598[message->id].internal == 1) {
                callback(0, address, elapsed, message->time,
                         D_001EA598[message->id].connection, D_001EA598[message->id].client);
            } else {
                ((ExternalPingCallback)callback)(0, address, elapsed);
            }
            D_001EA598[message->id].callback = 0;
        }
    }
    return sizeof(*message);
}
/* localdecomp:end func_00150AA0 */

/* localdecomp:start func_00150C90 */
s32 func_00150C90(void *ptr, s32 index, s32 client, void *payload) {
    DmeConnection *connection = ptr;
    Fragment *fragment = payload;
    Assembly *entry;
    s32 complete = 1;
    u32 i;

    if (!connection) {
        return -1;
    }
    entry = func_001511F0(connection, client, fragment);
    if (entry) {
        func_0011D380(entry->data + fragment->offset, fragment + 1, fragment->length);
        entry->received += fragment->length;
        func_00153250(&entry->time);
        entry->present[fragment->index] = 1;
        for (i = 0; i < entry->count; i++) {
            if (!entry->present[i]) {
                complete = 0;
                break;
            }
        }
        if (complete) {
            ReceiveHandler handler = 0;

            func_001531C8(fragment->kind, fragment->id, &handler);
            if (handler) {
                handler(connection, index, client, entry->data);
            }
            func_0014C228(&entry->data);
            func_0014C228(&entry->present);
            entry->state = 0;
        }
    }
    return sizeof(*fragment) + fragment->length;
}
/* localdecomp:end func_00150C90 */

/* localdecomp:start func_00150DD8 */
s32 func_00150DD8(void *ptr, s32 index, s32 client, void *payload) {
    DmeConnection *connection = ptr;
    ClientStatus *message = payload;
    DmeClient *peer;
    DmeClient *local;
    char address[16];
    DmeClientEvent event;
    ClientReply reply;
    s32 state;

    if (!connection) {
        return sizeof(*message);
    }
    if ((u32)client >= 256) {
        return sizeof(*message);
    }
    peer = func_0014F8E8(connection, message->client);
    if (!peer) {
        return -1;
    }
    if (!peer->connected) {
        return sizeof(*message);
    }
    local = connection->local;
    if (!local) {
        return sizeof(*message);
    }
    peer->state = message->state;
    peer->field0c = message->field02;
    peer->field10 = message->field03;
    peer->field14 = message->status;
    if (peer->state == 5) {
        D_001A1B70->setClient(connection, message->client);
    }
    if (connection->onConnect && !peer->notified) {
        func_00152028(address, peer->address);
        func_0011D534(&event, 0, sizeof(event));
        event.connection = connection;
        event.client = message->client;
        event.state = peer->state;
        event.address = address;
        event.user = connection->connectUser;
        event.field10 = message->field0c;
        connection->onConnect(&event);
        peer->notified = 1;
        state = local->state;
        if (state == 3) {
            peer->state = 0;
            reply.state = state;
            reply.client = func_0014FEF8(connection->index);
            reply.first = local->field0c;
            reply.second = local->field10;
            func_0014CE08(connection, message->client, 21, sizeof(reply), &reply);
            return sizeof(*message);
        }
    }
    if (message->joinOrder) {
        peer->joinOrder = message->joinOrder;
    }
    switch (local->state) {
    case 0:
    case 1:
    case 2:
    case 4:
        break;
    case 3:
        D_001A1B70->update(connection, message->client, message->field02, message->field03);
        break;
    case 5:
        if (message->state == 3) {
            D_001A1B70->updatePeer(connection, message->client, message->field02, message->field03);
        }
        break;
    }
    return sizeof(*message);
}
/* localdecomp:end func_00150DD8 */

/* localdecomp:start func_00150FF0 */
void func_00150FF0(void) {
    func_00151550(0, 0, (ReceiveHandler)func_00150738);
    func_00151550(1, 0, func_00150AA0);
    func_00151550(2, 0, func_00150C90);
    func_00151550(15, 0, func_001507A8);
    func_00151550(16, 0, func_00150650);
    func_00151550(18, 0, (ReceiveHandler)func_00150770);
    func_00151550(19, 0, (ReceiveHandler)func_001508C0);
    func_00151550(20, 0, (ReceiveHandler)func_001508C8);
    func_00151550(22, 0, func_00150DD8);
    func_00151550(25, 0, func_0014B500);
    func_00151550(26, 0, func_0014B998);
    if (D_001A1B70) {
        func_00151550(3, 0, D_001A1B70->handlers[0]);
        func_00151550(4, 0, D_001A1B70->handlers[1]);
        func_00151550(5, 0, D_001A1B70->handlers[2]);
        func_00151550(9, 0, D_001A1B70->handlers[3]);
        func_00151550(10, 0, D_001A1B70->handlers[4]);
        func_00151550(11, 0, D_001A1B70->handlers[5]);
        func_00151550(12, 0, D_001A1B70->handlers[6]);
        func_00151550(13, 0, D_001A1B70->handlers[7]);
        func_00151550(14, 0, D_001A1B70->handlers[8]);
        func_00151550(21, 0, D_001A1B70->handlers[9]);
        func_00151550(23, 0, D_001A1B70->handlers[10]);
        func_00151550(24, 0, D_001A1B70->handlers[11]);
    }
}
/* localdecomp:end func_00150FF0 */

/* localdecomp:start func_001511F0 */
Assembly *func_001511F0(DmeConnection *connection, s32 client, Fragment *fragment) {
    Assembly *entry = 0;
    s32 available = -1;
    u32 i;

    if ((u32)(client + 1) > 256 && client != 65535) {
        return 0;
    }
    for (i = 0; i < 256; i++) {
        switch (D_001CF5F0[i].state) {
        case 2:
            if (connection == D_001CF5F0[i].connection &&
                client == D_001CF5F0[i].client &&
                fragment->count == D_001CF5F0[i].count &&
                fragment->total == D_001CF5F0[i].total &&
                fragment->tag == (u8)D_001CF5F0[i].tag &&
                fragment->kind == D_001CF5F0[i].kind &&
                fragment->id == D_001CF5F0[i].id) {
                entry = &D_001CF5F0[i];
            }
            break;
        case 0:
            if (available == -1) {
                available = i;
            }
            break;
        default:
            func_0014C228(&D_001CF5F0[i].data);
            func_0014C228(&D_001CF5F0[i].present);
            D_001CF5F0[i].state = 0;
            if (available == -1) {
                available = i;
            }
        }
    }
    if (!entry && available != -1) {
        entry = &D_001CF5F0[available];
        entry->state = 2;
        entry->count = fragment->count;
        entry->total = fragment->total;
        entry->connection = connection;
        entry->client = client;
        entry->received = 0;
        entry->tag = fragment->tag;
        entry->kind = fragment->kind;
        entry->id = fragment->id;
        entry->data = func_0014C1E8(fragment->total);
        entry->present = func_0014C1E8(fragment->count);
        if (!entry->data || !entry->present) {
            func_0014C228(&entry->data);
            func_0014C228(&entry->present);
            entry->state = 0;
            entry = 0;
        }
    }
    return entry;
}
/* localdecomp:end func_001511F0 */

/* localdecomp:start func_00151438 */
s32 func_00151438(void) {
    u32 now;
    u32 i;

    func_00153250(&now);
    for (i = 0; i < 256; i++) {
        if (D_001CF5F0[i].state == 2 && now - D_001CF5F0[i].time > 30000) {
            func_0014C228(&D_001CF5F0[i].data);
            func_0014C228(&D_001CF5F0[i].present);
            D_001CF5F0[i].state = 0;
        }
    }
    return 0;
}
/* localdecomp:end func_00151438 */
