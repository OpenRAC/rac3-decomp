/* Near miss of func_00167150 (src/mp_core/166FD8.c), flags @ee296 @newas -O2 -G0 (the file's
   line): 88 diff (tools/check.py --target mp_core; 86 with a one-parameter declaration).
   What differs: cases 8 and 9 test the timeout the other way round (`beqz` to the shared
   `remote->state = 2`, then `b` to the loop end, where the original has `bnel` to the loop end
   and `b` to the store), and the shared store in case 12 has no reload of ctx->count before its
   branch (the original's has one), so everything after it is one word off. Written with the
   same test as case 5 (which matches), cases 8 and 9 are merged into case 5 (89); a direct
   store in each case, `continue` or the order of the locals give the same or more; the
   cast below costs the two words before the service pass.
   The callbacks of cases 1, 2, 3, 11 and 12 jump into case 7's (`goto notify`), and cases 5, 8
   and 9 into case 12's timeout, as in the original.
   The original calls func_00166FD8 with ctx alone ($a1 is not set), hence the cast: 166FD8.c
   defines it with (ctx, time), and time is not used. It runs a
   service pass, then steps every remote of the endpoint by its state: the callbacks for the
   state changes, the 30 s timeouts, the release of a closed remote, and the resend check of a
   connected one; then the callback for a waiting collection. */
#include "common.h"
#include "structs/mp_dme_item.h"

extern s32 func_001532E0(DmeTime *timer, u32 *elapsed);
extern void *func_0011D534(void *, s32, u32);

/* What 00167150 calls of D_001A1DE0: the slot at 0x50, which lets a remote's handle go. */
typedef struct {
    u8 pad00[0x50];
    void (*release)(s32 handle, s32 client);
} ClientApi_167150;

extern s32 D_001A2A84;
extern ClientApi_167150 *D_001A1DE0;
extern s32 func_00157000(DmeRequest *session);
extern void func_00161F20(DmeWriteCursor *);
extern void func_00161EB0(DmeWriteCursor *);
extern DmeBlock *func_00162300(DmeWriteCursor *);
extern u8 *func_00162610(u8 *);

s32 func_00167150(void *context) {
    DmeEndpointState *ctx = context;
    DmeRemote *remote;
    DmeBlock *node;
    DmePacketHeader *header;
    u32 elapsed;
    u32 i;
    u32 j;
    s32 found;
    s32 result;
    s32 event;

    if (ctx == 0) {
        return 2;
    }
    if (ctx->request != 0) {
        func_00157000(ctx->request);
    }
    if (ctx->slot.index < 8) {
        if (D_001A2A84 != 0) {
            return 0;
        }
    } else if (ctx->active != 0) {
        return 0;
    }
    result = ((s32 (*)(DmeEndpointState *))func_00166FD8)(ctx);
    if (result != 0) {
        return result;
    }
    remote = ctx->entries;
    for (i = 0; i < ctx->count; i++, remote++) {
        switch (remote->state) {
        case 0:
            break;
        case 1:
            event = 7;
            goto notify;
        case 2:
            func_00161F20(&remote->first);
            event = 6;
            goto notify;
        case 3:
            event = 8;
            goto notify;
        case 4:
            func_001532E0(&remote->timeout, &elapsed);
            found = 0;
            if (elapsed != 0) {
                for (j = 0; j < ctx->count; j++) {
                    if (remote == &ctx->entries[j] && remote->state != 0) {
                        found = 1;
                        break;
                    }
                }
                if (!found && D_001A1DE0 != 0) {
                    D_001A1DE0->release(-1, remote->handle);
                }
                func_00161EB0(&remote->first);
                func_00161EB0(&remote->second);
                func_0011D534(remote, 0, sizeof(DmeRemote));
            }
            break;
        case 5:
            func_001532E0(&remote->timeout, &elapsed);
            if (elapsed > 30000) {
                goto timeout;
            }
            break;
        case 6:
            ctx->callback(ctx, (s32)remote, 9, remote->tag, ctx->context);
            remote->state = 4;
            break;
        case 7:
            event = 2;
        notify:
            ctx->callback(ctx, (s32)remote, event, remote->tag, ctx->context);
            break;
        case 8:
        case 9:
            func_001532E0(&remote->timeout, &elapsed);
            if (elapsed <= 30000) {
                break;
            }
            goto timeout;
        case 10:
            break;
        case 11:
            remote->state = 12;
            event = 4;
            goto notify;
        case 12:
            func_001532E0(&remote->timeout, &elapsed);
            if (elapsed > 30000) {
            timeout:
                remote->state = 2;
                break;
            }
            if (ctx->capacity + 32 < remote->first.size - remote->first.used) {
                ctx->callback(ctx, (s32)remote, 1, remote->tag, ctx->context);
            }
            for (node = func_00162300(&remote->second); node != 0; node = node->next) {
                if (node->size != 0) {
                    header = (DmePacketHeader *)func_00162610((u8 *)node);
                    event = 0;
                    if (!(header->flags & 4) || header->sequence == remote->detail + 1 || remote->detail == 0) {
                        goto notify;
                    }
                }
            }
            break;
        }
    }
    node = func_00162300(&ctx->collection);
    if (node != 0 && node->size != 0) {
        ctx->callback(ctx, 0, 0, 0, ctx->context);
    }
    return 0;
}
