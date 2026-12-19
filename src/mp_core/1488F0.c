#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    s32 result;
    s32 value;
    u32 length;
    s32 flags;
} ReceiveRequest;
extern s32 func_00148508(void *, s32, void *, s32, s32);
extern s32 func_00148610(void *, void *, void *, s32, s32);

/* localdecomp:start func_001488F0 */
s32 func_001488F0(void *handle, ReceiveRequest *req, s32 command, void *buffer, u32 length, s32 *value, s32 flags) {
    s32 ret;

    req->result = command;
    if (value != 0)
        req->value = *value;
    else
        req->value = 0;
    req->length = length;
    req->flags = flags;

    if (func_00148508(handle, 4, req, 16, length + 8) < 0) {
        return -0x21E;
    }
    if (req->result < 0) {
        return req->result;
    }
    if (value != 0)
        *value = req->value;

    ret = func_00148610(handle, buffer, req, 2, req->result);
    if (ret < 0) {
        return ret;
    }
    return req->result;
}
/* localdecomp:end func_001488F0 */
