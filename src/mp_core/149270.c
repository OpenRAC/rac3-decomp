#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct DiscoveryNode_149270 {
    u32 field00;
    s32 field04;
    s32 status;
    s32 ready;
    u32 id;
    s32 value;
    u8 pad18[0x18];
    struct DiscoveryNode_149270 *next;
} DiscoveryNode_149270;

typedef struct {
    s32 kind;
    s32 id;
    s32 value;
} DiscoveryRequest_149270;

typedef struct {
    u8 pad00[0x40];
    s32 count;
    s32 status;
} DiscoveryReply_149270;

extern DiscoveryNode_149270 *D_001A1B30;
extern DiscoveryNode_149270 *D_001A1B34;
extern void *func_0011D534(void *, s32, u32);
extern s32 func_0014A070(void *, u32, void *);
extern s32 func_0014A3C8(void *);

/* localdecomp:start func_00149270 */
s32 func_00149270(s32 arg0, s32 arg1, DiscoveryNode_149270 *node) {
    DiscoveryRequest_149270 request;
    DiscoveryReply_149270 reply;
    DiscoveryNode_149270 *cur;
    DiscoveryNode_149270 *next;
    s32 ret;

    reply.status = 0;
    reply.count = 0;
    cur = D_001A1B30;
    func_0011D534(&request, 0, sizeof(request));
    request.kind = 4;
    request.id = node->id;
    ret = func_0014A070(&request, sizeof(request), &reply);
    if (cur->id == node->id) {
        D_001A1B30 = cur->next;
        if (cur->next == 0)
            D_001A1B34 = 0;
    } else {
        while (cur != 0 && (next = cur->next) != 0) {
            if (next->id == node->id) {
                cur->next = next->next;
                if (D_001A1B34 == next)
                    D_001A1B34 = cur;
                break;
            }
            cur = next;
        }
    }
    func_0014A3C8(&node);
    return ret;
}
/* localdecomp:end func_00149270 */
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_00149388);
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_00149590);
