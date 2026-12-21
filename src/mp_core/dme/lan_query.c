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

extern DmeRuntime *dme_runtime;
extern LanSearch dme_lan_search;
extern s32 (*dme_lan_responder)(LanRequest *request, LanReply *reply);
extern DmeConnection *dme_advertised_room;
extern s32 dme_advertised_port;
extern const char dme_lan_version_format[];

extern void *func_0011D534(void *dst, s32 fill, u32 size);
extern void *func_0011D380(void *dst, const void *src, u32 size);
extern s32 dme_check_lan_responder(s32 *enabled);
extern s32 dme_read_le16(u8 *src, u16 *value);
extern s32 dme_write_le16(u8 *dst, u16 value);
extern u32 dme_local_address(void);
extern DmeConnection *dme_connection_at(u32 slot);
extern s32 dme_count_clients(s32 *count, DmeConnection *connection);
extern s32 dme_send_address_record(s8 kind, u32 address, s32 port, s32 id, s32 size, void *payload);
extern s32 func_00120048(char *dst, const char *format, ...);
extern void dme_print_ipv4(char *dst, u32 address);

/* The packet starts with its total size, then type and length pairs.
 * Tag 0x8001 carries the query or room info. Tag 0x8002 carries user data. */
/* localdecomp:start dme_answer_lan_query */
/* dme_answer_lan_query: Read the LAN query in payload and send room details and optional
 * application data as message 26. Return the input packet size even if suppressed. */
s32 dme_answer_lan_query(void *unusedConnection, s32 unusedIndex, s32 unusedClient, void *payload) {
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
    if (dme_check_lan_responder(&enabled)) {
        return packet->size;
    }
    if (!dme_advertised_room && !enabled) {
        return packet->size;
    }

    cursor = (u8 *)packet + sizeof(*packet);
    out += 2;
    while (cursor - (u8 *)packet < packet->size) {
        dme_read_le16(cursor, &tag.type);
        cursor += 2;
        dme_read_le16(cursor, &tag.length);
        cursor += 2;
        switch (tag.type) {
        /* The first tag requests protocol and room details. */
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
            application = dme_runtime->application;
            info.version = 1;
            info.application = application;
            info.protocol = 0x0207000a;
            info.profile = dme_runtime->profile;
            info.mode = 2;
            if (dme_advertised_room) {
                info.address = dme_advertised_room->local->address;
                info.port = dme_advertised_port;
                room = dme_advertised_room;
            } else {
                info.address = dme_local_address();
                info.port = dme_runtime->port;
                room = dme_connection_at(0);
                if (!room) {
                    return packet->size;
                }
            }
            dme_count_clients(&info.clients, room);
            info.capacity = room->capacity;

            dme_write_le16(out, 0x8001);
            out += 2;
            dme_write_le16(out, sizeof(info));
            out += 2;
            __builtin_memcpy(out, &info, sizeof(info));
            out += sizeof(info);
            break;
        /* The responder sees the application bytes separately. */
        case 0x8002:
            func_0011D380(data, cursor, tag.length);
            request.size = tag.length;
            request.data = data;
            cursor += tag.length;
            break;
        }
    }

    if (dme_lan_responder) {
        if (!dme_lan_responder(&request, &reply)) {
            return packet->size;
        }
        if (reply.size > 0) {
            if (reply.size > 256) {
                return packet->size;
            }
            dme_write_le16(out, 0x8002);
            out += 2;
            dme_write_le16(out, reply.size);
            out += 2;
            func_0011D380(out, reply.data, reply.size);
            out += reply.size;
        }
    }

    size = out - (u8 *)response;
    response->size = size;
    dme_send_address_record(0, dme_runtime->address, 0, 26, size, response);
    return packet->size;
}
/* localdecomp:end dme_answer_lan_query */

/* localdecomp:start dme_handle_lan_reply */
/* dme_handle_lan_reply: Decode room details from payload. Apply the configured application and
 * version filters before calling the search callback. Return the input packet size. */
s32 dme_handle_lan_reply(void *unusedConnection, s32 unusedIndex, s32 unusedClient, void *payload) {
    LanPacket *packet = payload;
    u8 data[256];
    LanResult result;
    LanTag tag;
    LanInfo info;
    u8 *cursor;
    s32 length;
    u32 infoSize;

    func_0011D534(&result, 0, sizeof(result));
    if (!dme_lan_search.callback) {
        return packet->size;
    }
    cursor = (u8 *)packet + sizeof(*packet);
    while (cursor - (u8 *)packet < packet->size) {
        dme_read_le16(cursor, &tag.type);
        cursor += 2;
        dme_read_le16(cursor, &tag.length);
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
            func_00120048(result.versionText, dme_lan_version_format, info.protocol >> 24,
                          (info.protocol >> 16) & 255, info.protocol & 0xffff);
            result.mode = info.mode;
            dme_print_ipv4(result.address, info.address);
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

    if ((dme_lan_search.flags & 1) && result.application != dme_lan_search.application) {
        return packet->size;
    }
    if ((dme_lan_search.flags & 2) && result.version != 1) {
        return packet->size;
    }
    result.user = dme_lan_search.user;
    dme_lan_search.callback(&result);
    return packet->size;
}
/* localdecomp:end dme_handle_lan_reply */
