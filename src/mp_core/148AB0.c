#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 func_00148508(void *, s32, void *, s32, s32);
extern s32 func_00148610(void *, void *, void *, s32, s32);
typedef struct { s32 result; s32 argument; u32 size; } Request;
extern s32 func_001485B8(void *, void *, s32, const void *, s32);
extern s32 func_00148508(void *, s32, void *, s32, s32);
extern s32 func_00148610(void *, void *, void *, s32, s32);

/* localdecomp:start func_00148AB0 */
s32 func_00148AB0(void *arg0, s32 *arg1, void *arg2, s32 arg3) {
    s32 res;

    *arg1 = arg3;
    if (func_00148508(arg0, 8, arg1, 4, arg3 * 4 + 4) < 0) {
        return -542;
    }
    if (*arg1 < 0) {
        return *arg1;
    }
    res = func_00148610(arg0, arg2, arg1, 1, *arg1 * 4);
    if (res < 0) {
        return res;
    }
    return *arg1;
}
/* localdecomp:end func_00148AB0 */

/* localdecomp:start func_00148B40 */
s32 func_00148B40(void *context, void *packet, s32 command, s32 argument, void *data, u32 size) {
    Request *request = packet;
    s32 status;

    request->result = command;
    request->argument = argument;
    request->size = size;
    status = func_001485B8(context, request, 3, data, size);
    if (status < 0) {
        return status;
    }
    if (func_00148508(context, 9, request, size + 12, size + 12) < 0) {
        return -0x21E;
    }
    status = func_00148610(context, data, request, 3, size);
    if (status < 0) {
        return status;
    }
    return request->result;
}
/* localdecomp:end func_00148B40 */
