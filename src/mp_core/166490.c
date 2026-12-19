#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00166490(DmeEndpointState *, DmeRemote *);
extern void func_00166490();
/* --- end of declarations from other files --- */

extern void func_00167530(DmeEndpointState *, DmeRemote *, u8, DmePacketHeader *);
extern s32 func_00167608(DmeEndpointState *, DmeRemote *, DmePacketHeader *, s32, s32);

/* localdecomp:start func_00166490 */
void func_00166490(DmeEndpointState *ctx, DmeRemote *entry) {
    DmePacketHeader msg;

    if (!ctx || !entry) {
        return;
    }

    if (entry->state == 12 || entry->state == 3) {
        entry->state = 5;
        func_00167530(ctx, entry, 4, &msg);
        msg.flags |= 0x10;
        func_00167608(ctx, entry, &msg, 0, 0);
    } else {
        entry->state = 4;
    }
}
/* localdecomp:end func_00166490 */
