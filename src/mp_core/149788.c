#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct { u8 pad[0x10]; u32 handle; } SendContext;
typedef struct { const void *data; u32 size; } Segment;
typedef struct { Segment segments[8]; u32 total; u32 count; } SegmentList;
typedef struct { u32 command; u32 handle; u32 size; u8 pad[8]; u32 offset; u8 tail[0x18]; } SendRequest;
extern void *func_0011D534(void *, s32, u32);
extern s32 func_0014A070(void *, u32, void *);

/* localdecomp:start func_00149788 */
s32 func_00149788(void *arg0, void *arg1, void *context, const void *data, u32 size, u32 *offset, s32 unused) {
    SendContext *ctx = context;
    SendRequest req;
    SegmentList list;
    *offset = 0;
    list.count = 0;
    list.total = 0;
    list.segments[list.count].data = data;
    list.segments[list.count].size = size;
    list.count++;
    list.total += size;
    func_0011D534(&req, 0, sizeof(req));
    req.command = 9;
    req.handle = ctx->handle;
    req.size = size;
    req.offset = *offset;
    if (func_0014A070(&req, sizeof(req), &list)) {
        return 0;
    }
    return size;
}
/* localdecomp:end func_00149788 */
