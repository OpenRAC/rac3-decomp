#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad00[0x10];
    s32 id;
} DiscoveryResult;
typedef struct {
    s32 kind;
    s32 id;
    s32 value;
} DiscoveryRequest;
typedef struct {
    u8 pad00[0x40];
    s32 count;
    s32 status;
} DiscoveryReply;
extern s32 func_0014A070(void *, u32, void *);
extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start func_00149218 */
s32 func_00149218(s32 first, s32 second, DiscoveryResult *result, s32 timeout) {
    DiscoveryRequest request;
    DiscoveryReply reply;

    reply.status = 0;
    reply.count = 0;
    func_0011D534(&request, 0, sizeof(request));
    request.kind = 2;
    request.id = result->id;
    return func_0014A070(&request, sizeof(request), &reply);
}
/* localdecomp:end func_00149218 */
