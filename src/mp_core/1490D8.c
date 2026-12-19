#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct DiscoveryNode_1490E0 {
    u32 field00;
    s32 field04;
    s32 status;
    s32 ready;
    u32 id;
    s32 value;
    s32 param08;
    s32 param0C;
    s32 param20;
    s32 param14;
    u8 pad28[8];
    struct DiscoveryNode_1490E0 *next;
} DiscoveryNode_1490E0;

typedef struct {
    u8 pad00[8];
    s32 f08;
    s32 f0C;
    u8 pad10[4];
    s32 f14;
    u8 pad18[8];
    s32 f20;
} DiscoveryParams_1490E0;

typedef struct {
    u8 pad00[0x40];
    s32 count;
    s32 status;
} DiscoveryReply_1490E0;

extern u32 D_001A1B24;
extern DiscoveryNode_1490E0 *D_001A1B30;
extern DiscoveryNode_1490E0 *D_001A1B34;
extern void *func_0011D534(void *, s32, u32);
extern s32 func_0014A070(void *, u32, void *);
extern s32 func_0014A3A0(void *, s32);
extern s32 func_0014A3C8(void *);

LINKER_REMNANT("asm/mp_core/remnants", func_001490D8);
/* localdecomp:start func_001490E0 */
s32 func_001490E0(s32 arg0, s32 arg1, DiscoveryNode_1490E0 **out, DiscoveryParams_1490E0 *params) {
    DiscoveryReply_1490E0 reply;
    DiscoveryNode_1490E0 *node;
    s32 ret;
    u32 id;
    DiscoveryNode_1490E0 *p;

    node = 0;
    *out = 0;
    while (reply.status = 0, reply.count = 0,
           func_0014A3A0(&node, sizeof(DiscoveryNode_1490E0)) == 0) {
        func_0011D534(node, 0, sizeof(DiscoveryNode_1490E0));
        p = node;
        id = D_001A1B24;
        p->id = id++;
        p->field00 = 0;
        D_001A1B24 = id;
        p->value = -1;
        p->param08 = params->f08;
        p->param0C = params->f0C;
        p->param20 = params->f20;
        p->param14 = params->f14;
        ret = func_0014A070(node, sizeof(DiscoveryNode_1490E0), &reply);
        *out = node;
        p = *out;
        if (D_001A1B34 != 0) {
            D_001A1B34->next = p;
            D_001A1B34 = p;
        } else {
            D_001A1B30 = p;
            D_001A1B34 = p;
        }
        goto done;
    }
    ret = -0x21F;
done:
    if (ret != 0 && node != 0) {
        func_0014A3C8(&node);
        *out = 0;
    }
    return ret;
}
/* localdecomp:end func_001490E0 */
