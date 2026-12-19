#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00165CF8(void *);
extern void func_00165CF8();
/* --- end of declarations from other files --- */

extern s32 func_00169C00(DmeEndpointState *);
extern void func_00161EB0(DmeWriteCursor *);
extern s32 func_001521C0(void *);

/* localdecomp:start func_00165CF8 */
void func_00165CF8(void *context) {
    DmeEndpointState *ctx = context;
    DmeRemote *entry;
    u32 i = 0;

    if (ctx == 0) {
        return;
    }

    if (ctx->handle) {
        func_00169C00(ctx);
    }

    if (ctx->entries) {
        entry = ctx->entries;
        while (i < ctx->count) {
            if (entry->state) {
                func_00161EB0(&entry->first);
                func_00161EB0(&entry->second);
                entry->state = 0;
            }
            i++;
            entry++;
        }
        func_001521C0(&ctx->entries);
    }

    if (ctx->queue.data) {
        func_00161EB0(&ctx->queue);
    }
    func_00161EB0(&ctx->collection);
    func_001521C0(&ctx);
}
/* localdecomp:end func_00165CF8 */
