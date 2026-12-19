#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00160378();
/* --- end of declarations from other files --- */

typedef struct { u8 data[0x44]; s32 status; } QueryResponse;

/* The pending name query at D_001D3A18 (0x220 bytes, see 00160668). */
typedef struct {
    DmeItem *handle;
    DmeTime timer;
    u32 destination;
    u8 payload[0x200];
    u32 length;
    u16 id;
    u8 pad216[2];
    u32 attempts;
    void (*callback)(QueryResponse *);
} PendingQuery;

typedef struct {
    char name[0x100];
    u32 server;
    void (*callback)(QueryResponse *);
} QueryRequest;

extern u16 D_001A2A54;
extern PendingQuery D_001D3A18;
extern void *func_0011D534(void *, s32, u32);
extern s32 func_00152518(u8 *, u16);
extern s32 func_001523D0(u8 *, u8);
extern s32 func_001532B0(DmeTime *);
extern s32 func_0015FB40(DmeItem **, u32, s32, SocketOptions *);
extern void func_0015FC18(DmeItem *);
extern s32 func_0015FD48(DmeItem *, u32, s32, const void *, u32, u32 *);
extern s32 func_00160C60(s32);
s32 func_001604F0(PendingQuery *query, const char *name);

/* localdecomp:start func_00160378 */
s32 func_00160378(QueryRequest *request)
{
    SocketOptions options;
    u32 sent = 0;
    s32 result;

    if (request == 0) {
        return 2;
    }
    if (request->callback == 0) {
        return 2;
    }
    if (request->name[0] == 0) {
        return 2;
    }
    if (request->server == 0) {
        return 2;
    }
    if (D_001D3A18.callback != 0) {
        goto busy;
    }
    D_001D3A18.callback = request->callback;
    if (func_00160C60(request->name[0]) != 0 || request->server == 0) {
        func_0011D534(&D_001D3A18, 0, sizeof(D_001D3A18));
        return 2;
    }
    D_001D3A18.destination = request->server;
    func_0011D534(&options, 0, sizeof(options));
    options.flags = 1;
    options.capacity = 0x200;
    if (func_0015FB40(&D_001D3A18.handle, 0, 0, &options) != 0) {
        result = func_0015FB40(&D_001D3A18.handle, 0, 0x35, &options);
        if (result != 0) {
            func_0011D534(&D_001D3A18, 0, sizeof(D_001D3A18));
            return result;
        }
    }
    func_001604F0(&D_001D3A18, request->name);
    result = func_0015FD48(D_001D3A18.handle, D_001D3A18.destination, 0x35, D_001D3A18.payload, D_001D3A18.length, &sent);
    if (result != 0) {
        func_0015FC18(D_001D3A18.handle);
        func_0011D534(&D_001D3A18, 0, sizeof(D_001D3A18));
        return result;
    }
    func_001532B0(&D_001D3A18.timer);
    D_001D3A18.attempts = 0;
    return 0;
busy:
    return 14;
}
/* localdecomp:end func_00160378 */
/* localdecomp:start func_001604F0 */
s32 func_001604F0(PendingQuery *query, const char *name)
{
    u8 *buf = query->payload;
    u32 label = 12;
    u32 pos = 13;
    s32 count = 0;
    u16 i;

    query->id = D_001A2A54++;
    func_00152518(buf, query->id);
    func_00152518(&query->payload[2], 0x100);
    func_00152518(&query->payload[4], 1);
    func_00152518(&query->payload[6], 0);
    func_00152518(&query->payload[8], 0);
    func_00152518(&query->payload[10], 0);
    i = 1;
    do {
        if (*name == '.') {
            func_001523D0(buf + label, count);
            label = pos;
            count = 0;
            pos++;
        } else if (*name == 0) {
            func_001523D0(buf + label, count);
            func_001523D0(buf + pos, 0);
            pos++;
            break;
        } else {
            func_001523D0(buf + pos, *name);
            count++;
            pos++;
        }
        i++;
        name++;
    } while (i < 0x100);
    func_00152518(buf + pos, 1);
    pos += 2;
    func_00152518(buf + pos, 1);
    pos += 2;
    query->length = pos;
    return 0;
}
/* localdecomp:end func_001604F0 */
