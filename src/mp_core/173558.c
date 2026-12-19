#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00125F40();
extern s32 func_00125F40(s32 cause, s32 (*handler)(void), s32 next);
/* --- end of declarations from other files --- */

typedef struct {
    DmeConnection *session;
    s32 client;
    s32 id;
    void *context;
} OwnerRequest;

typedef struct {
    DmeConnection connection;
    void (*onOwnerChange)(ObjectOwnerEvent *);
    void *ownerContext;
    s32 (*onOwnerRequest)(OwnerRequest *);
    void *requestContext;
} RequestSession;

typedef struct {
    u8 client;
    u8 pad01;
    u16 id;
    u8 status;
} OwnerReply;

typedef struct {
    u8 state;
    u8 mode;
    u8 flag;
    u8 type;
    u8 pending;
    u8 enabled;
    u8 pad06[6];
    s32 owner;
    u8 *data;
    u8 *end;
    u8 *cursor;
    s32 field1C;
    s32 timeout;
    u8 pad24[4];
    u32 time;
    DmeRing ring;
} StreamSlot;

typedef struct {
    u8 index;
    u8 enabled;
    u8 type;
    u8 mode;
    u8 flag;
    u8 pad05;
    u16 size;
    u8 pad08[2];
    u16 length;
    u8 data[1];
} StreamPacket;

typedef void (*StreamHandler)(s32 client, s32 index, u8 *data, s32 length);

typedef struct {
    u8 pad[0xF550];
    StreamHandler handlers[16];
} StreamSession;

extern SessionApi *D_001A1B70;
extern DmeRuntime *D_001A1B38;
extern StreamSlot *func_0016F130(u32 index);
extern s32 func_0016F1E0(s32 *out, DmeConnection *connection);
extern ClientInfo *func_0014A490(DmeConnection *connection, s32 client);
extern void *func_0014C1E8(u32 size);
extern void func_0014C228(void *address);
extern s32 func_00151598(DmeRing *ring, u32 capacity, u8 *scratch);
extern s32 func_001516A8(DmeRing *, u32);
extern s32 func_001517F8(DmeRing *, u8 *, u32);
extern s32 func_001519E8(DmeRing *, s32);
extern s32 func_00151B80(DmeRing *, u32 *);
extern void *func_0011D380(void *, const void *, u32);
extern NetObject *func_0016F020(u32);
extern void func_0016F278(s32, s32, s32);
extern void *func_0011D534(void *, s32, u32);
extern s32 func_0014FEF8(s32 client);
extern s32 func_0014CE08(DmeConnection *, s32, s32, s32, void *);

/* localdecomp:start func_00173558 */
s32 func_00173558(RequestSession *session, s32 index, s32 client, u16 *packet) {
    OwnerReply reply;
    OwnerRequest request;
    ObjectOwnerEvent event;
    NetObject *entry;
    u16 id;
    s32 status;

    if ((DmeConnection *)session != D_001A1B70->connection) {
        return -1;
    }
    id = *packet;
    entry = func_0016F020(id);
    if (entry == 0) {
        return -1;
    }
    if (session == 0) {
        return -1;
    }
    if (entry->creator == session->connection.index) {
    if (entry->owner == -1) {
        if (session->onOwnerRequest == 0) {
            entry->owner = client;
            func_0016F278(client, id, -2);
            reply.client = func_0014FEF8(client);
            reply.id = id;
            reply.status = 1;
            func_0014CE08(&session->connection, -1, 12, 6, &reply);
        } else {
            func_0011D534(&request, 0, sizeof(request));
            request.session = D_001A1B70->connection;
            request.client = client;
            request.id = id;
            request.context = session->requestContext;
            reply.client = func_0014FEF8(client);
            reply.id = id;
            status = session->onOwnerRequest(&request);
            if (status == 1) {
                entry->owner = client;
                if (session->onOwnerChange == 0) {
                    func_0016F278(client, id, -2);
                } else {
                    func_0011D534(&event, 0, sizeof(event));
                    event.session = D_001A1B70->connection;
                    event.owner = entry->owner;
                    event.id = id;
                    event.type = status;
                    event.context = session->ownerContext;
                    session->onOwnerChange(&event);
                }
                reply.status = status;
                func_0014CE08(&session->connection, -1, 12, 6, &reply);
            } else {
                reply.status = 2;
                func_0014CE08(&session->connection, client, 12, 6, &reply);
            }
        }
    } else {
        reply.client = func_0014FEF8(client);
        reply.id = id;
        reply.status = 3;
        func_0014CE08(&session->connection, client, 12, 6, &reply);
    }
    }
    return 2;
}
/* localdecomp:end func_00173558 */
/* localdecomp:start func_001737A8 */
s32 func_001737A8(RequestSession *session, s32 index, s32 client, OwnerReply *reply) {
    ObjectOwnerEvent event;
    NetObject *entry;
    s32 owner;

    if (session->onOwnerChange == 0) {
        if (reply->status == 1) {
            owner = reply->client;
            entry = func_0016F020(reply->id);
            if (entry != 0) {
                entry->owner = owner;
                func_0016F278(owner, reply->id, -2);
            }
        }
    } else {
        if (reply->status == 1) {
            entry = func_0016F020(reply->id);
            if (entry != 0) {
                owner = reply->client;
                entry->owner = owner;
            }
        }
        func_0011D534(&event, 0, sizeof(event));
        event.session = D_001A1B70->connection;
        event.owner = reply->client;
        event.id = reply->id;
        event.type = reply->status;
        event.context = session->ownerContext;
        session->onOwnerChange(&event);
    }
    return 6;
}
/* localdecomp:end func_001737A8 */
/* localdecomp:start func_00173898 */
s32 func_00173898(RequestSession *session, s32 index, s32 client, u16 *packet) {
    ObjectOwnerEvent event;
    NetObject *entry;

    if (packet == 0) {
        return -1;
    }
    entry = func_0016F020(*packet);
    if (entry == 0) {
        return 2;
    }
    entry->owner = -1;
    if (session->onOwnerChange == 0) {
        func_0016F278(-1, *packet, -2);
    } else {
        func_0011D534(&event, 0, sizeof(event));
        event.session = D_001A1B70->connection;
        event.owner = entry->owner;
        event.id = *packet;
        event.type = 4;
        event.context = session->ownerContext;
        session->onOwnerChange(&event);
    }
    return 2;
}
/* localdecomp:end func_00173898 */
/* localdecomp:start func_00173960 */
s32 func_00173960(DmeConnection *connection, s32 index, s32 client, StreamPacket *packet) {
    s32 host = 0x100;
    u32 avail;
    StreamSlot *slot;
    ClientInfo *info;
    StreamHandler handler;
    s32 i;
    u8 *data;

    if (connection == 0) {
        return -1;
    }
    slot = func_0016F130(packet->index);
    if (slot == 0) {
        return packet->length + 12;
    }
    if (slot->state != 2) {
        if (packet->flag != 0) {
            slot->data = func_0014C1E8(packet->size);
            if (slot->data == 0) {
                slot->state = 0;
                return packet->length + 12;
            }
            if (func_00151598(&slot->ring, packet->size, slot->data) != 0) {
                func_0014C228(&slot->data);
                return packet->length + 12;
            }
            slot->end = slot->data + packet->size;
            slot->type = packet->type;
            slot->enabled = packet->enabled;
            slot->cursor = slot->data;
            slot->field1C = 0;
            slot->mode = packet->mode;
            slot->flag = packet->flag;
            slot->pending = 0;
            slot->timeout = 90000;
            slot->time = 0;
        }
        slot->state = 2;
        func_0016F1E0(&host, connection);
        if (client != host) {
            slot->owner = client;
        } else {
            for (i = 0; i < 0x100; i++) {
                info = func_0014A490(connection, i);
                if (info != 0 && packet->index - info->streamBase < info->streamCount) {
                    slot->owner = i;
                    break;
                }
            }
        }
    }
    data = packet->data;
    if (packet->flag != 0) {
        avail = 0;
        if (func_00151B80(&slot->ring, &avail) == 0) {
            if (packet->mode != 0) {
                if (func_001516A8(&slot->ring, packet->length - avail) == 0) {
                    func_001517F8(&slot->ring, data, packet->length);
                    func_001519E8(&slot->ring, 1);
                    func_0011D380(slot->data, slot->ring.data, slot->ring.capacity);
                }
            } else if (avail != 0) {
                avail = packet->length < avail ? packet->length : avail;
                func_001517F8(&slot->ring, data, avail);
                func_0011D380(slot->data, slot->ring.data, slot->ring.capacity);
            }
        }
    }
    handler = ((StreamSession *)D_001A1B70)->handlers[packet->type];
    if (handler != 0) {
        handler(client, packet->index, data, packet->length);
    }
    slot->time = D_001A1B38->time;
    return packet->length + 12;
}
/* localdecomp:end func_00173960 */
