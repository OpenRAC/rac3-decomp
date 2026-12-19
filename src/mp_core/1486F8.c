#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_001486F8 */
/* A request header: the flags, two values, an optional value read from the
 * variable arguments when flag 0x80 is set, then the name's length and the
 * name from word 5. */
typedef struct {
    u32 flags;
    s32 field04;
    s32 field08;
    s32 extra;
    s32 length;
    char name[1];
} Request_001486F8;

extern s32 func_00148668();
extern s32 func_00148508(void *handle, s32 command, void *buffer, s32 sendSize, s32 recvSize);
extern s32 func_00148610(s32 *buffer, void *dst, s32 data, s32 index, s32 size);

s32 func_001486F8(s32 *handle, Request_001486F8 *request, u32 flags, void *out, const char *name,
                  s32 field04, s32 field08, ...) {
    char *ap;
    s32 result;

    request->flags = flags;
    request->field04 = field04;
    request->field08 = field08;
    request->extra = 0;
    if (flags & 0x80) {
        ap = (char *)__builtin_next_arg(field08)
             - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
        request->extra = *(s32 *)ap;
    }
    result = func_00148668(handle, request, 5, name);
    if (result < 0) {
        return result;
    }
    request->length = result;
    if (func_00148508(handle, 6, request, result + 0x14, 0x14) < 0) {
        return -0x21E;
    }
    result = func_00148610(handle, out, (s32)request, 1, 0x10);
    if (result < 0) {
        return result;
    }
    return request->flags;
}
/* localdecomp:end func_001486F8 */
LINKER_REMNANT("asm/mp_core/remnants", func_001487E0);
