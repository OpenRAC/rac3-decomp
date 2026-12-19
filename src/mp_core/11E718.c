#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0011E718 */
typedef struct { u8 *p; s32 r; s32 w; s16 flags; s16 file; u8 *base; s32 size; s32 lbfsize; void *cookie; void *read; void *write; void *seek; void *close; u8 pad[0x24]; void *data; } F_118838;
typedef struct Reent_11AF48 {
    u8 pad0[8];
    F_118838 *out;
} Reent_11AF48;
typedef char *va_list_0011E718;
extern void *D_0019D880[];
extern s32 func_00123540_0011E718(F_118838 *, const char *, va_list_0011E718);

s32 func_0011E718(const char *fmt, ...) {
    s32 ret;
    va_list_0011E718 ap;
    Reent_11AF48 *ptr;
    ap = (char *)__builtin_next_arg(fmt)
         - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    ptr = D_0019D880[0];
    ptr->out->data = ptr;
    ret = func_00123540_0011E718(ptr->out, fmt, ap);
    return ret;
}
/* localdecomp:end func_0011E718 */
