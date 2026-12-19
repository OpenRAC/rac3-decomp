#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    s32 result;
    s32 value;
    u32 size;
    s32 flags;
} SendCommand;
extern s32 func_001485B8(void *, void *, s32, const void *, s32);
extern s32 func_00148508(void *, s32, void *, s32, s32);

/* localdecomp:start func_001489B8 */
s32 func_001489B8(void *ctx, SendCommand *req, s32 command, const void *data, u32 size, s32 *value, s32 flags) {
    s32 status;

    req->result = command;
    if (value != 0)
        req->value = *value;
    else
        req->value = 0;
    req->size = size;
    req->flags = flags;

    status = func_001485B8(ctx, req, 4, data, size);
    if (status < 0) {
        return status;
    }
    if (func_00148508(ctx, 5, req, size + 16U, 8) < 0) {
        return -542;
    }
    if (value != 0)
        *value = req->value;
    return req->result;
}
/* localdecomp:end func_001489B8 */
