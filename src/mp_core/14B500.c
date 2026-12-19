#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u16 size;
} LanPacket;

typedef struct {
    u16 type;
    u16 length;
} LanTag;

typedef struct {
    s32 version;
    s32 application;
} LanQuery;

struct LanRequest {
    s32 version;
    s32 application;
    s32 size;
    void *data;
};

struct LanReply {
    s32 size;
    void *data;
};

typedef struct {
    s32 version;
    s32 application;
    s32 clients;
    s32 capacity;
    u32 protocol;
    LanProfile profile;
    s32 mode;
    u32 address;
    s32 port;
} LanInfo;

typedef struct {
    s32 version;
    s32 application;
    LanProfile profile;
    u16 clients;
    u16 capacity;
    u32 protocol;
    char versionText[16];
    s32 mode;
    char address[16];
    s32 port;
    s32 size;
    void *data;
    void *user;
} LanResult;

typedef struct {
    u32 flags;
    s32 application;
    void (*callback)(LanResult *result);
    void *user;
} LanSearch;

extern DmeRuntime *D_001A1B38;
extern LanSearch D_001A1B48;
extern s32 (*D_001A1B58)(LanRequest *request, LanReply *reply);
extern DmeConnection *D_001A1B5C;
extern s32 D_001A1B60;
extern const char D_001B6D28[];

extern void *func_0011D534(void *dst, s32 fill, u32 size);
extern void *func_0011D380(void *dst, const void *src, u32 size);
extern s32 func_0014FB18(s32 *enabled);
extern s32 func_00152440(u8 *src, u16 *value);
extern s32 func_00152418(u8 *dst, u16 value);
extern u32 func_0014BD10(void);
extern DmeConnection *func_0014F738(u32 slot);
extern s32 func_0014C728(s32 *count, DmeConnection *connection);
extern s32 func_0014C848(s8 kind, u32 address, s32 port, s32 id, s32 size, void *payload);
extern s32 func_00120048(char *dst, const char *format, ...);
extern void func_00152028(char *dst, u32 address);

/* The packet starts with its total size, then type and length pairs.
 * Tag 0x8001 carries the query or room info. Tag 0x8002 carries user data. */
/* localdecomp:start func_0014B500 */
s32 func_0014B500(void *connection, s32 index, s32 client, void *payload) {
    LanPacket *packet = payload;
    u8 buffer[512];
    u8 data[256];
    LanRequest request;
    LanReply reply;
    LanTag tag;
    LanQuery query;
    LanInfo info;
    s32 enabled = 0;
    u8 *cursor;
    LanPacket *response = (LanPacket *)buffer;
    u8 *out = (u8 *)response;
    u16 size;
    DmeConnection *room;
    s32 length;
    s32 application;

    func_0011D534(&request, 0, sizeof(request));
    __builtin_memset(&reply, 0, sizeof(reply));
    if (func_0014FB18(&enabled)) {
        return packet->size;
    }
    if (!D_001A1B5C && !enabled) {
        return packet->size;
    }

    cursor = (u8 *)packet + sizeof(*packet);
    out += 2;
    while (cursor - (u8 *)packet < packet->size) {
        func_00152440(cursor, &tag.type);
        cursor += 2;
        func_00152440(cursor, &tag.length);
        cursor += 2;
        switch (tag.type) {
        case 0x8001:
            __builtin_memset(&query, 0, sizeof(query));
            length = tag.length < sizeof(query) ? tag.length : sizeof(query);
            func_0011D380(&query, cursor, length);
            cursor += length;
            if ((unsigned long)length < tag.length) {
                cursor += tag.length - length;
            }
            request.version = query.version;
            request.application = query.application;

            func_0011D534(&info, 0, sizeof(info));
            application = D_001A1B38->application;
            info.version = 1;
            info.application = application;
            info.protocol = 0x0207000a;
            info.profile = D_001A1B38->profile;
            info.mode = 2;
            if (D_001A1B5C) {
                info.address = D_001A1B5C->local->address;
                info.port = D_001A1B60;
                room = D_001A1B5C;
            } else {
                info.address = func_0014BD10();
                info.port = D_001A1B38->port;
                room = func_0014F738(0);
                if (!room) {
                    return packet->size;
                }
            }
            func_0014C728(&info.clients, room);
            info.capacity = room->capacity;

            func_00152418(out, 0x8001);
            out += 2;
            func_00152418(out, sizeof(info));
            out += 2;
            __builtin_memcpy(out, &info, sizeof(info));
            out += sizeof(info);
            break;
        case 0x8002:
            func_0011D380(data, cursor, tag.length);
            request.size = tag.length;
            request.data = data;
            cursor += tag.length;
            break;
        }
    }

    if (D_001A1B58) {
        if (!D_001A1B58(&request, &reply)) {
            return packet->size;
        }
        if (reply.size > 0) {
            if (reply.size > 256) {
                return packet->size;
            }
            func_00152418(out, 0x8002);
            out += 2;
            func_00152418(out, reply.size);
            out += 2;
            func_0011D380(out, reply.data, reply.size);
            out += reply.size;
        }
    }

    size = out - (u8 *)response;
    response->size = size;
    func_0014C848(0, D_001A1B38->address, 0, 26, size, response);
    return packet->size;
}
/* localdecomp:end func_0014B500 */

/* localdecomp:start func_0014B998 */
s32 func_0014B998(void *connection, s32 index, s32 client, void *payload) {
    LanPacket *packet = payload;
    u8 data[256];
    LanResult result;
    LanTag tag;
    LanInfo info;
    u8 *cursor;
    s32 length;
    u32 infoSize;

    func_0011D534(&result, 0, sizeof(result));
    if (!D_001A1B48.callback) {
        return packet->size;
    }
    cursor = (u8 *)packet + sizeof(*packet);
    while (cursor - (u8 *)packet < packet->size) {
        func_00152440(cursor, &tag.type);
        cursor += 2;
        func_00152440(cursor, &tag.length);
        cursor += 2;
        switch (tag.type) {
        case 0x8001:
            func_0011D534(&info, 0, sizeof(info));
            infoSize = sizeof(info);
            length = infoSize;
            if (tag.length < sizeof(info)) {
                length = tag.length;
            }
            func_0011D380(&info, cursor, length);
            cursor += length;
            if (length < tag.length) {
                cursor += tag.length - length;
            }
            result.version = info.version;
            result.application = info.application;
            result.profile = info.profile;
            result.clients = info.clients;
            result.capacity = info.capacity;
            result.protocol = info.protocol;
            func_00120048(result.versionText, D_001B6D28, info.protocol >> 24,
                          (info.protocol >> 16) & 255, info.protocol & 0xffff);
            result.mode = info.mode;
            func_00152028(result.address, info.address);
            result.port = info.port;
            break;
        case 0x8002:
            func_0011D380(data, cursor, tag.length);
            result.size = tag.length;
            result.data = data;
            cursor += tag.length;
            break;
        }
    }

    if ((D_001A1B48.flags & 1) && result.application != D_001A1B48.application) {
        return packet->size;
    }
    if ((D_001A1B48.flags & 2) && result.version != 1) {
        return packet->size;
    }
    result.user = D_001A1B48.user;
    D_001A1B48.callback(&result);
    return packet->size;
}
/* localdecomp:end func_0014B998 */
