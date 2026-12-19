#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/mp_core/remnants", func_0011FFA0);
/* localdecomp:start func_0011FFA8 */
typedef struct {
    u8 *p;
    s32 r;
    s32 w;
    s16 flags;
    s16 file;
    u8 *base;
    s32 size;
    u8 pad18[0x54 - 0x18];
    void *data;
} F_0011FFA8;
typedef char *va_list_0011FFA8;
extern void *D_0019D880[];
extern s32 func_00123540_0011FFA8(F_0011FFA8 *, const char *, va_list_0011FFA8);

s32 func_0011FFA8(char *str, u32 size, const char *fmt, ...) {
    s32 ret;
    va_list_0011FFA8 ap;
    F_0011FFA8 f;

    f.flags = 0x208;
    f.base = f.p = (u8 *)str;
    f.size = f.w = (size > 0 ? size - 1 : 0);
    f.data = D_0019D880[0];
    ap = (char *)__builtin_next_arg(fmt)
         - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    ret = func_00123540_0011FFA8(&f, fmt, ap);
    if (size > 0)
        *f.p = 0;
    return ret;
}
/* localdecomp:end func_0011FFA8 */
